#ifndef __DIGITAL_C__
#define __DIGITAL_C__

#include "digital.h"

uint8_t c = 0;
void DIGITAL_UpdateInputState(void)
{
    // SHLD low
    output_low(PIN_HC165_SHLD);

    delay_ms(1);

    // SHLD high
    output_high(PIN_HC165_SHLD);

    for(uint8_t i = 0; i < 24; i++)
    {
        if(input(PIN_HC165_DATA))
        {
            digital_input_state[i / 8] |= (0x01 << (i % 8));
        }
        else
        {
            digital_input_state[i / 8] &= ~(0x01 << (i % 8));
        }

        // CLK High
        output_high(PIN_HC165_CLK);
        delay_us(100);
        // CLK Low
        output_low(PIN_HC165_CLK);
    }
}

void DIGITAL_UpdateOutputState(void)
{
    // STB low
    output_low(PIN_HC595_STB);
    for(uint8_t i = 0; i < 24; i++)
    {
        // CLK Low
        output_low(PIN_HC595_CLK);

        // Output data
        if(((digital_output_state[i / 8]) >> (i % 8)) & 0x01) output_high(PIN_HC595_DATA);
        else output_low(PIN_HC595_DATA);
        
        // CLK High
        output_high(PIN_HC595_CLK);
    }

    // STB high
    output_high(PIN_HC595_STB);
}

uint8_t DIGITAL_GetInputState(uint8_t index)
{
    return ((digital_input_state[index / 8] >> (index % 8)) & 0x01);
}

void DIGITAL_SetOutputState(uint8_t index,  uint8_t state)
{
    if(state)
    {
        digital_output_state[index / 8] |= (0x01 << (index % 8));
    }
    else
    {
        digital_output_state[index / 8] &= ~(0x01 << (index % 8));
    }
}

void DIGITAL_Init(void)
{
    output_low(PIN_HC595_CLK);
    output_low(PIN_HC595_DATA);
    output_low(PIN_HC595_STB);

    output_low(PIN_HC165_DATA);
    output_low(PIN_HC165_CLK);
    output_low(PIN_HC165_SHLD);

    memset(digital_input_state, 0x00, sizeof(digital_input_state));
    memset(digital_output_state, 0x00, sizeof(digital_output_state));
    
    DIGITAL_UpdateInputState();
    DIGITAL_UpdateOutputState();
}
#endif /* __DIGITAL_C__ */
