#ifndef __MAIN_H__
#define __MAIN_H__

#include <33FJ128MC706.h>

#FUSES NOWDT                    //No Watch Dog Timer
#FUSES CKSFSM                   //Clock Switching is enabled, fail Safe clock monitor is enabled
#FUSES NOJTAG                   //JTAG disabled

#device ICSP=1
#use delay(crystal=7372800)

#use FIXED_IO( E_outputs=PIN_E0 )
#use FIXED_IO( G_outputs=PIN_G6,PIN_G8,PIN_G9 )
#use FIXED_IO( F_outputs=PIN_F5,PIN_F4 ) 

#define LORA_DIO0    PIN_F6
#define LORA_RESET   PIN_E0
#define LORA_CS      PIN_G9

#define D15   PIN_F4
#define D14   PIN_F5

#define SPI_SCK   PIN_G6
#define SPI_MISO   PIN_G7
#define SPI_MOSI   PIN_G8

//#use spi(MASTER, SPI2, BAUD=5000, MODE=0, BITS=8, stream=SPI_LORA)

#endif /* __MAIN_H__ */

