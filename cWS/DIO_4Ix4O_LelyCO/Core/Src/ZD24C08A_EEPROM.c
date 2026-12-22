
/**
  ******************************************************************************

  EEPROM.c Using the HAL I2C Functions
  Author:   ControllersTech
  Updated:  Feb 16, 2021

  ******************************************************************************
  Copyright (C) 2017 ControllersTech.com

  This is a free software under the GNU license, you can redistribute it and/or modify it under the terms
  of the GNU General Public License version 3 as published by the Free Software Foundation.
  This software library is shared with public for educational purposes, without WARRANTY and Author is not liable for any damages caused directly
  or indirectly by this software, read more about this on the GNU General Public License.

  ******************************************************************************
  Updated:  Dec 20, 2026
  by jgnoss
  changed to match Zetta ZD24C08A
*/

#include "main.h"


// Define the I2C
extern I2C_HandleTypeDef hi2c1;
#define EEPROM_I2C &hi2c1

// EEPROM BASE ADDRESS (7-bit: 0x50..0x53)
#define EEPROM_BASE_ADDR 0x50

// Define the Page Size and number of pages (16 bytes * 64 pages = 1024 bytes)
#define PAGE_SIZE  16     // in Bytes
#define PAGE_NUM   64     // number of pages
#define PAGE_SHIFT 4      // log2(16) = 4

// Helper to compute the 8-bit I2C device address for a 10-bit memory address (0..1023)
static inline uint16_t EEPROM_GetDevAddr(uint16_t memAddr)
{
    uint8_t block = (memAddr >> 8) & 0x03; // Upper 2 bits select block 0..3 (0x50..0x53)
    return (uint16_t)((EEPROM_BASE_ADDR | block) << 1);
}

/*****************************************************************************************************************************************/
uint8_t bytes_temp[4];

// function to determine the remaining bytes in the current 16-byte page
uint16_t bytestowrite(uint16_t size, uint16_t offset)
{
    if ((size + offset) < PAGE_SIZE) return size;
    else return PAGE_SIZE - offset;
}

/* write the data to the EEPROM
 * @page is the number of the start page. Range from 0 to PAGE_NUM-1 (0..63)
 * @offset is the start byte offset in the page. Range from 0 to PAGE_SIZE-1 (0..15)
 * @data is the pointer to the data to write in bytes
 * @size is the size of the data
 */
int EEPROM_Write(uint16_t page, uint16_t offset, uint8_t *data, uint16_t size)
{
    if (size == 0) return HAL_OK;

    int ret = HAL_OK;
    uint16_t startPage = page;
    uint16_t endPage = page + ((size + offset - 1) / PAGE_SIZE);
    uint16_t numofpages = (endPage - startPage) + 1;
    uint16_t pos = 0;

    for (uint16_t i = 0; i < numofpages; i++) {
        if (ret == HAL_OK) {
            uint16_t fullAddr = (startPage << PAGE_SHIFT) | offset;
            uint16_t devAddr  = EEPROM_GetDevAddr(fullAddr);
            uint8_t  wordAddr = (uint8_t)(fullAddr & 0xFF);
            uint16_t bytesremaining = bytestowrite(size, offset);

            ret = HAL_I2C_Mem_Write(EEPROM_I2C, devAddr, wordAddr, I2C_MEMADD_SIZE_8BIT, &data[pos], bytesremaining, 1000);

            startPage += 1;
            offset = 0;
            size -= bytesremaining;
            pos += bytesremaining;

            HAL_Delay(5); // Write cycle delay (ZD24C08A max tWR is 3ms)
        }
    }
    return ret;
}

void float2Bytes(uint8_t *ftoa_bytes_temp, float float_variable)
{
    union {
        float a;
        uint8_t bytes[4];
    } thing;

    thing.a = float_variable;

    for (uint8_t i = 0; i < 4; i++) {
        ftoa_bytes_temp[i] = thing.bytes[i];
    }
}

float Bytes2float(uint8_t *ftoa_bytes_temp)
{
    union {
        float a;
        uint8_t bytes[4];
    } thing;

    for (uint8_t i = 0; i < 4; i++) {
        thing.bytes[i] = ftoa_bytes_temp[i];
    }

    return thing.a;
}

void EEPROM_Write_NUM(uint16_t page, uint16_t offset, float data)
{
    float2Bytes(bytes_temp, data);
    EEPROM_Write(page, offset, bytes_temp, 4);
}

float EEPROM_Read_NUM(uint16_t page, uint16_t offset)
{
    uint8_t buffer[4];
    EEPROM_Read(page, offset, buffer, 4);
    return Bytes2float(buffer);
}

/* READ the data from the EEPROM
 * @page is the number of the start page. Range from 0 to PAGE_NUM-1 (0..63)
 * @offset is the start byte offset in the page. Range from 0 to PAGE_SIZE-1 (0..15)
 * @data is the pointer to the data buffer
 * @size is the size of the data
 */
int EEPROM_Read(uint16_t page, uint16_t offset, uint8_t *data, uint16_t size)
{
    if (size == 0) return HAL_OK;

    int ret = HAL_OK;
    uint16_t startPage = page;
    uint16_t endPage = page + ((size + offset - 1) / PAGE_SIZE);
    uint16_t numofpages = (endPage - startPage) + 1;
    uint16_t pos = 0;

    for (uint16_t i = 0; i < numofpages; i++) {
        if (ret == HAL_OK) {
            uint16_t fullAddr = (startPage << PAGE_SHIFT) | offset;
            uint16_t devAddr  = EEPROM_GetDevAddr(fullAddr);
            uint8_t  wordAddr = (uint8_t)(fullAddr & 0xFF);
            uint16_t bytesremaining = bytestowrite(size, offset);

            ret = HAL_I2C_Mem_Read(EEPROM_I2C, devAddr, wordAddr, I2C_MEMADD_SIZE_8BIT, &data[pos], bytesremaining, 1000);

            startPage += 1;
            offset = 0;
            size -= bytesremaining;
            pos += bytesremaining;
        }
    }
    return ret;
}

/* Erase a page in the EEPROM Memory
 * @page is the number of page to erase (0..63)
 */
void EEPROM_PageErase(uint16_t page)
{
    uint16_t fullAddr = page << PAGE_SHIFT;
    uint16_t devAddr  = EEPROM_GetDevAddr(fullAddr);
    uint8_t  wordAddr = (uint8_t)(fullAddr & 0xFF);

    uint8_t data[PAGE_SIZE];
    memset(data, 0xFF, PAGE_SIZE);

    HAL_I2C_Mem_Write(EEPROM_I2C, devAddr, wordAddr, I2C_MEMADD_SIZE_8BIT, data, PAGE_SIZE, 1000);

    HAL_Delay(5);
}

