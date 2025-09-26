#ifndef __MAIN_H__
#define __MAIN_H__

#include <33FJ128MC706.h>

#FUSES NOWDT                    //No Watch Dog Timer
#FUSES CKSFSM                   //Clock Switching is enabled, fail Safe clock monitor is enabled
#FUSES NOJTAG                   //JTAG disabled

#device ICSP=1
#use delay(crystal=7372800)

#use FIXED_IO( E_outputs=PIN_E1,PIN_E0 )
#use FIXED_IO( D_outputs=PIN_D8,PIN_D7 )
#use FIXED_IO( G_outputs=PIN_G9,PIN_G8,PIN_G6 )
/*
#define WAKE   PIN_E0
#define RESET   PIN_E1
#define CS   PIN_G9
*/
#define LED_1   PIN_D7
#define LED_2   PIN_D8
#define INT0   PIN_F6


#define ZIGBEE_RESET   PIN_E1
#define ZIGBEE_WAKE   PIN_E0
#define ZIGBEE_CS   PIN_G9

#define SPI_SCK   PIN_G6
#define SPI_MISO   PIN_G7
#define SPI_MOSI   PIN_G8

//#use spi(MASTER, SPI2, MODE=0, BITS=8, stream=SPI_ZIGBEE)

#endif /* __MAIN_H__ */


