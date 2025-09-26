#ifndef __ANALOG_H__
#define __ANALOG_H__ 

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define DAC_LD      DAC_LDAC
//#define DAC_CS       DAC_CS
//#define DAC_SCK     DAC_SCK
#define DAC_DI      DAC_SDI

uint8_t analog_input_value[4] = {0};
uint16_t analog_output_value[2] = {0};

#endif /*__ANALOG_H__ */
