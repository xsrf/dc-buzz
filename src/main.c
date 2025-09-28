#include "ch32v003fun.h"
#include <stdio.h>
#include <string.h>
#include "flash.h"

#define PORT_OUT GPIOA
#define PIN_OUT 1

#define PORT_BTN GPIOD
#define PIN_BTN 4

uint8_t PWM_DUTY = 90;
uint8_t PWM_FREQ = 100;
uint16_t PWM_DUR = 10;
uint16_t HOLD_FREQ = 8000;
uint8_t HOLD_DUTY = 100;

uint32_t OUT_START_TIME = 0;
uint32_t OUT_START_FLAG = 1;

flash_record_t FLASH_DATA;


typedef enum {
    MODE_OP = 0,
    MODE_CONF_PWM_DUTY,
    MODE_CONF_PWM_FREQ,
    MODE_CONF_PWM_DUR,
    MODE_CONF_HOLD_DUTY,
    MODE_MAX
} deviceMode_t;

deviceMode_t MODE = MODE_OP;

/*
    Modes: OP, CONF_PWM_DUTY, CONF_PWM_FREQ, CONF_PWM_DUR, CONF_HOLD_DUTY

*/
void initPWM();

uint32_t millis() {
    return (uint32_t)(SysTick->CNT / (48e3));
}

uint8_t btnPressed() {
    PORT_BTN->CFGLR |= (GPIO_Speed_In | GPIO_CNF_IN_PUPD)<<(4*PIN_BTN); //
    PORT_BTN->BSHR = 1<<(PIN_BTN+0); // Pull-Up D4
    Delay_Us(10);
    if(PORT_BTN->INDR & (1<<PIN_BTN)) return 0;
    PORT_BTN->CFGLR &= ~((0x0F)<<(4*PIN_BTN)); // Reset Pin Config
    return 1;
}


void beepLed(uint8_t times) {
    for(uint8_t i=0; i<times; i++) {
        pwmSetFreq(1000);
        pwmSetDuty(30);
        Delay_Us(100e3);
        pwmSetDuty(0);
        Delay_Us(100e3);
    }
}

void btnHandlerShortPress() {
    // Switch Setting
    beepLed(1);

    if(MODE == MODE_OP) {
    }

    if(MODE == MODE_CONF_PWM_DUTY) {
        if(PWM_DUTY > 90) {
            PWM_DUTY -= 2;
        } else {
            PWM_DUTY -= 5;
        }
        if(PWM_DUTY > 100 || PWM_DUTY < 50) {
            beepLed(2);
            PWM_DUTY = 100;
        }
    }

    if(MODE == MODE_CONF_PWM_FREQ) {
        PWM_FREQ += 20;
        if(PWM_FREQ > 200) {
            beepLed(2);
            PWM_FREQ = 40;
        }
    }

    if(MODE == MODE_CONF_PWM_DUR) {
        if(PWM_DUR >= 10) {
            PWM_DUR += 5;
        } else {
            PWM_DUR += 1;
        }
        if(PWM_DUR > 30) {
            PWM_DUR = 1;
            beepLed(2);
        }
    }

    if(MODE == MODE_CONF_HOLD_DUTY) {
        HOLD_DUTY -= 20;
        if(HOLD_DUTY > 100) {
            HOLD_DUTY = 100;
            beepLed(2);
        }
    }

    outRestart();
}

void btnHandlerLongPress() {
    // Switch Mode (OP -> CONF1 -> CONF2 -> OP ...)
    beepLed(2);
    MODE++;
    if(MODE >= MODE_MAX) {
        MODE = MODE_OP;
        beepLed(2);
        saveConfig();
    }
}

void btnHandler() {
    static uint32_t btnPressTime = 0;
    static uint8_t btnLastState = 0;
    static uint8_t btnArmed = 0;
    if(btnPressed()) {
        if(btnLastState == 0) {
            btnPressTime = millis();
            btnArmed = 1;
        } else {
            if(millis() - btnPressTime > 1000) {
                // Long press detected
                if(btnArmed) btnHandlerLongPress();
                btnArmed = 0;
            }
        }
        btnLastState = 1;
    } else {
        if(btnLastState == 1) {
            if(millis() - btnPressTime > 4) {
                // Short press detected
                if(btnArmed) btnHandlerShortPress();
                btnArmed = 0;
            }
        }
        btnLastState = 0;
    }
}

void pwmSetDuty(uint8_t duty) {
    // duty is 0-100
    // asume ATRLR is 100
    if(duty > 100) duty = 100;
    TIM1->CH2CVR = duty;
}

void pwmSetFreq(uint16_t freq) {
    // freq in Hz
    if(freq < 1) freq = 1;
    if(freq > 48000) freq = 48000;
    TIM1->PSC = (48000000/(freq*100)) - 1; // Prescaler (48MHz Base) -> freq*100
}

void initPWM() {
    PORT_OUT->CFGLR = (GPIO_Speed_2MHz | GPIO_CNF_OUT_PP_AF)<<(4*PIN_OUT); // A1 Output

    // Reset TIM1 to init all regs
    RCC->APB2PRSTR |= RCC_APB2Periph_TIM1;
    RCC->APB2PRSTR &= ~RCC_APB2Periph_TIM1;

    TIM1->PSC = 4000-1; // Prescaler (48MHz Base) -> 12kHz
    TIM1->ATRLR = 100-1; // Reload every 1000ms
    TIM1->CH2CVR = 0; // CH2 mapped to PA1
    TIM1->CCER |= TIM_CC2E; // Enable CH2 output
    TIM1->CHCTLR1 |= TIM_OC2M_2 | TIM_OC2M_1 | TIM_OC2PE; // PWM Mode 1
    TIM1->CNT = 0;
    TIM1->BDTR |= TIM_MOE; // Main Output Enable
    TIM1->CTLR1 |= TIM_CEN; // Enable Timer
}


void outRestart() {
    OUT_START_TIME = millis();
    OUT_START_FLAG = 1;
}


void outHandler() {
    if(MODE == MODE_OP) {
        if(OUT_START_FLAG) {
            if(millis() - OUT_START_TIME < 100) {
                // Phase 1: Initial Burst
                pwmSetFreq(PWM_FREQ);
                pwmSetDuty(100);
            } else if(millis() - OUT_START_TIME < PWM_DUR*1000) {
                // Phase 2: Main Output
                pwmSetFreq(PWM_FREQ);
                pwmSetDuty(PWM_DUTY);
            } else {
                // Phase 3: Hold
                OUT_START_FLAG = 0;
                pwmSetFreq(HOLD_FREQ);
                pwmSetDuty(HOLD_DUTY);
            }
        }
    }
    // Preview Main Mode for short time
    if(MODE == MODE_CONF_PWM_DUTY || MODE == MODE_CONF_PWM_FREQ) {
        if(OUT_START_FLAG) {
            if(millis() - OUT_START_TIME < 100) {
                // Phase 1: Initial Burst
                pwmSetFreq(PWM_FREQ);
                pwmSetDuty(100);
            } else if(millis() - OUT_START_TIME < 500) {
                // Phase 2: Main Output
                pwmSetFreq(PWM_FREQ);
                pwmSetDuty(PWM_DUTY);
            } else {
                // Phase 3: off
                OUT_START_FLAG = 0;
                pwmSetFreq(HOLD_FREQ);
                pwmSetDuty(0);
            }
        }
    }
    // Preview Hold Mode
    if(MODE == MODE_CONF_HOLD_DUTY) {
        if(OUT_START_FLAG) {
            if(millis() - OUT_START_TIME < 100) {
                // Phase 1: Initial Burst
                pwmSetFreq(PWM_FREQ);
                pwmSetDuty(100);
            } else if(millis() - OUT_START_TIME < 2000) {
                // Phase 3: Hold
                pwmSetFreq(HOLD_FREQ);
                pwmSetDuty(HOLD_DUTY);
            } else {
                // Phase 4: off
                OUT_START_FLAG = 0;
                pwmSetFreq(HOLD_FREQ);
                pwmSetDuty(0);
            }
        }
    }

}


void loadConfig() {
    // Load Data from Flash
    if(flash_load(&FLASH_DATA)) {
        // Valid Data
        if(FLASH_DATA.version == 1) {
            PWM_DUTY = FLASH_DATA.data[0];
            PWM_FREQ = FLASH_DATA.data[1];
            PWM_DUR = (FLASH_DATA.data[2] << 8) | FLASH_DATA.data[3];
            HOLD_DUTY = FLASH_DATA.data[4];
            HOLD_FREQ = (FLASH_DATA.data[5] << 8) | FLASH_DATA.data[6];
            if(PWM_DUTY < 50 || PWM_DUTY > 100) PWM_DUTY = 94;
            if(PWM_FREQ < 40 || PWM_FREQ > 200) PWM_FREQ = 100;
            if(PWM_DUR < 1 || PWM_DUR > 30) PWM_DUR = 10;
            if(HOLD_DUTY > 100) HOLD_DUTY = 100;
            if(HOLD_FREQ < 1000 || HOLD_FREQ > 20000) HOLD_FREQ = 8000;
        }
    } else {
    }
    //flash_hexdump(FLASH_USER_ADDR, FLASH_PAGE_SIZE);
    //flash_hexdump(&FLASH_DATA, FLASH_PAGE_SIZE);
    //Delay_Ms(500);
}

void saveConfig() {
    // Save Data to Flash
    FLASH_DATA.version = 1;
    FLASH_DATA.data[0] = PWM_DUTY;
    FLASH_DATA.data[1] = PWM_FREQ;
    FLASH_DATA.data[2] = (PWM_DUR >> 8) & 0xFF;
    FLASH_DATA.data[3] = PWM_DUR & 0xFF;
    FLASH_DATA.data[4] = HOLD_DUTY;
    FLASH_DATA.data[5] = (HOLD_FREQ >> 8) & 0xFF;
    FLASH_DATA.data[6] = HOLD_FREQ & 0xFF;
    flash_save(&FLASH_DATA);
    flash_hexdump(FLASH_USER_ADDR, FLASH_PAGE_SIZE);
    flash_hexdump(&FLASH_DATA, FLASH_PAGE_SIZE);

}

int main()
{
    SystemInit();
    RCC->APB2PCENR |= RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD | RCC_APB2Periph_TIM1 | RCC_APB2Periph_AFIO;
    //RCC->APB1PCENR |= RCC_APB1Periph_TIM2;

    // Enable GPIO A1:
    PORT_OUT->CFGLR = (GPIO_Speed_2MHz | GPIO_CNF_OUT_PP)<<(4*PIN_OUT); // A1 Output
    initPWM();

    loadConfig();
    //saveConfig();

    outRestart();

    while(1) {
        btnHandler();
        outHandler();
    }

}