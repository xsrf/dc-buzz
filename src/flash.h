#pragma once

#include "ch32v003fun.h"
#include <string.h>
#include <stdint.h>

#define FLASH_PAGE_SIZE   64
#define FLASH_USER_ADDR   0x08003FC0  // last 64 bytes

typedef struct {
    uint32_t crc;
    uint32_t version;
    uint8_t  data[FLASH_PAGE_SIZE - 8];
} flash_record_t;

static uint32_t crc32(const void *buf, size_t len)
{
    const uint8_t *p = buf;
    uint32_t crc = 0xFFFFFFFF;
    for (size_t i = 0; i < len; i++) {
        crc ^= p[i];
        for (int j = 0; j < 8; j++) {
            if (crc & 1)
                crc = (crc >> 1) ^ 0xEDB88320;
            else
                crc >>= 1;
        }
    }
    return ~crc;
}

static void flash_wait(void) { while (FLASH->STATR & FLASH_STATR_BSY); }
static void flash_unlock(void) {
    if (FLASH->CTLR & FLASH_CTLR_LOCK) {
        FLASH->KEYR = 0x45670123;
        FLASH->KEYR = 0xCDEF89AB;
    }
    if (FLASH->CTLR & FLASH_CTLR_LOCK) {
        printf("Flash Unlock failed!\n");
    }
    if (FLASH->CTLR & FLASH_CTLR_FLOCK) {
        FLASH->MODEKEYR = 0x45670123;
        FLASH->MODEKEYR = 0xCDEF89AB;
    }
    if (FLASH->CTLR & FLASH_CTLR_FLOCK) {
        printf("FLOCK Unlock failed!\n");
    }
}
static void flash_lock(void) { FLASH->CTLR |= FLASH_CTLR_LOCK; }
static void flash_page_erase(uint32_t addr) {
    flash_wait();
    FLASH->CTLR |= FLASH_CTLR_PAGE_ER;
    FLASH->ADDR = addr;
    FLASH->CTLR |= FLASH_CTLR_STRT;
    flash_wait();
    FLASH->CTLR &= ~FLASH_CTLR_PAGE_ER;
}

int flash_load(flash_record_t *rec)
{
    const flash_record_t *stored = (const flash_record_t *)FLASH_USER_ADDR;
    uint32_t calc = crc32(&stored->version, sizeof(flash_record_t) - 4);
    if (calc == stored->crc) {
        memcpy(rec, stored, sizeof(flash_record_t));
        return 1; // valid
    }
    return 0; // invalid
}

void flash_save(const flash_record_t *rec)
{
    flash_record_t temp = *rec;
    temp.crc = crc32(&temp.version, sizeof(flash_record_t) - 4);

    flash_unlock();
    flash_page_erase(FLASH_USER_ADDR);

    FLASH->CTLR |= FLASH_CTLR_PAGE_PG;
    FLASH->CTLR |= FLASH_CTLR_BUF_RST;
    flash_wait();
    const uint32_t *src = (const uint32_t *)&temp;
    uint32_t *dst = (uint32_t *)FLASH_USER_ADDR;
    for (int i = 0; i < sizeof(flash_record_t) / 4; i++) {
        dst[i] = src[i];
        FLASH->CTLR |= FLASH_CTLR_BUF_LOAD;
        flash_wait();
    }
    FLASH->ADDR = FLASH_USER_ADDR;
    FLASH->CTLR |= FLASH_CTLR_STRT;
    flash_wait();
    FLASH->CTLR &= ~FLASH_CTLR_PAGE_PG;
    flash_lock();
}


void flash_hexdump(uint32_t addr, size_t len)
{
    const uint8_t *p = (const uint8_t *)addr;

    for (size_t i = 0; i < len; i += 16) {
        // Addr
        printf("%08lX: ", (unsigned long)(addr + i));

        // 16 Bytes Hex
        for (size_t j = 0; j < 16 && (i + j) < len; j++) {
            printf("%02X ", p[i + j]);
        }

        // Padding 
        for (size_t j = len - i; j < 16 && j > 0 && j < 16; j++) {
            printf("   ");
        }

        // ASCII
        printf(" |");
        for (size_t j = 0; j < 16 && (i + j) < len; j++) {
            char c = p[i + j];
            if (c >= 32 && c <= 126)
                putchar(c);
            else
                putchar('.');
        }
        printf("|\n");
    }
}