//
// Created by Yulia Mala on 15.04.2026.
//

#ifndef TAG_H
#define TAG_H
#include <cstdint>

enum Tag: uint8_t {
    MY_VARIANT = 0x18,
    SEND_VARIANT = 0x0C,
    PING = 0xFF,
    REGIS = 0x01,
    NAME = 0x0A,
    SURNAME = 0x0B,
    START = 0x02

};

#endif //TAG_H
