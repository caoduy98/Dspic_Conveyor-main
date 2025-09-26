#ifndef __DIGITAL_H__
#define __DIGITAL_H__

#include <stdint.h>
#include <stdbool.h>

#define PIN_HC595_CLK           DO_CLK
#define PIN_HC595_DATA          DO_DATA
#define PIN_HC595_STB           DO_STB

#define PIN_HC165_DATA          DI_DATA
#define PIN_HC165_CLK           DI_CLK
#define PIN_HC165_SHLD          DI_SHLD

uint8_t digital_input_state[3] = {0};
uint8_t digital_output_state[3] = {0};

enum
{
    DI27 = 0x00,
    DI26,
    DI25,
    DI24,
    DI23,
    DI22,
    DI21,
    DI20,
    DI17,
    DI16,
    DI15,
    DI14,
    DI13,
    DI12,
    DI11,
    DI10,
    DI07,
    DI06,
    DI05,
    DI04,
    DI03,
    DI02,
    DI01,
    DI00,
};

enum
{
    DO27 = 0x00,
    DO26,
    DO25,
    DO24,
    DO23,
    DO22,
    DO21,
    DO20,
    DO17,
    DO16,
    DO15,
    DO14,
    DO13,
    DO12,
    DO11,
    DO10,
    DO07,
    DO06,
    DO05,
    DO04,
    DO03,
    DO02,
};
#endif /* __DIGITAL_H__ */
