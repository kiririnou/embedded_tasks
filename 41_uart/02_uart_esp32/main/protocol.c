#include "protocol.h"

uint16_t crc16_modbus(const uint8_t* data, size_t len)
{
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < len; ++i)
    {
        crc ^= data[i];
        for (size_t bit = 0; bit < 8; ++bit)
        {
            if (crc & 1)
                crc = (uint16_t)((crc >> 1) ^ 0xA001);
            else
                crc >>= 1;
        }
    }

    return crc;
}

void packet_calc_crc(packet_t* packet)
{
    packet->crc = crc16_modbus((const uint8_t*)packet, offsetof(packet_t, crc));
}

uint8_t packet_check_crc(packet_t* packet)
{
    uint16_t crc = crc16_modbus((uint8_t*)packet, offsetof(packet_t, crc));
    return packet->crc == crc;
}
