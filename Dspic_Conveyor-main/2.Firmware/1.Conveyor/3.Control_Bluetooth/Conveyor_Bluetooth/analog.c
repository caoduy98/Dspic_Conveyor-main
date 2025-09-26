#ifndef __ANALOG_C__
#define __ANALOG_C__

#include "analog.h"

void ANALOG_Init(void)
{
    memset(analog_input_value, 0x00, sizeof(analog_input_value));
    memset(analog_output_value, 0x00, sizeof(analog_output_value));
    
   output_high(DAC_CS);
   output_high(DAC_LD);
}

void ANALOG_UpdateInputValue(void)
{

}

void ANALOG_UpdateOutputValue(void)
{

      uint16_t OutDAC = 0;
      uint8_t i = 0;
    // Init state
    output_high(DAC_LD);
    output_low(DAC_CS);
    output_low(DAC_SCK);
    delay_ms(1);

    // Output 0
    OutDAC = analog_output_value[0];
    OutDAC = OutDAC | (0x01 << 12);
    for(i = 0;i < 16; i ++)
    {
        output_bit(DAC_DI,(OutDAC >> (15 - i))&0x011);
        output_high(DAC_SCK);
        delay_us(10);
        output_low(DAC_SCK);
    }

    // Cs high
    output_high(DAC_CS);

    // LDAC
    output_low(DAC_LD);
    delay_ms(1);
    output_high(DAC_LD);

    delay_ms(10);

    // Init state
    output_high(DAC_LD);
    output_low(DAC_CS);
    output_low(DAC_SCK);
    delay_ms(1);

    // Output 1
    OutDAC = analog_output_value[1];
    OutDAC = OutDAC | (0x01 << 12);
    OutDAC = OutDAC | (0x01 << 15);
    for(i = 0;i < 16; i ++)
    {
        output_bit(DAC_DI,(OutDAC >> (15 - i))&0x01);
        output_high(DAC_SCK);
        delay_us(10);
        output_low(DAC_SCK);
    }

    // Cs high
    output_high(DAC_CS);

    // LDAC
    output_low(DAC_LD);
    delay_ms(1);
    output_high(DAC_LD);
}

uint16_t ANALOG_GetInputValue(uint8_t chanel)
{
    return analog_input_value[chanel];
}

void ANALOG_SetOutputValue(uint8_t chanel, uint16_t value)
{
    analog_output_value[chanel] = value;
}

#endif /*__ANALOG_C__ */
