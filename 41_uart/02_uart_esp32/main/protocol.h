#pragma once

#include <stdint.h>

#define PACKET_MAGIC (0xABCD)

typedef enum __attribute__((__packed__))
{
    CMD_LED_SET_STATE = 0x01,
} command_t;

typedef enum __attribute__((__packed__))
{
    LED_ON = 0x01,
    LED_OFF = 0x02,
} led_state_t;

typedef struct
{
    uint16_t magic;
    uint8_t cmd;
    uint8_t data;
    uint16_t crc;
} packet_t;

uint16_t crc16_modbus(const uint8_t* data, size_t len);
void packet_calc_crc(packet_t* packet);
uint8_t packet_check_crc(packet_t* packet);
