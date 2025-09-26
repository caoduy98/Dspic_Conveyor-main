#ifndef __MAIN_H__
#define __MAIN_H__

#include <33FJ128MC706.h>

#FUSES NOWDT                    //No Watch Dog Timer
#FUSES CKSFSM                   //Clock Switching is enabled, fail Safe clock monitor is enabled
#FUSES NOJTAG                   //JTAG disabled

#device ICSP=1
#use delay(crystal=7372800)

#use FIXED_IO( B_outputs=PIN_B2,PIN_B3,PIN_B6,PIN_B7,PIN_B8, PIN_B9, PIN_B10/* PIN_B11*/)
#use FIXED_IO( C_outputs=PIN_C14,PIN_C13 )
#use FIXED_IO( E_outputs=PIN_E6,PIN_E7 )

#define DTE   PIN_B2

#define KEY_0 PIN_B8
#define KEY_1 PIN_B9
#define KEY_2 PIN_B10
#define KEY_3 PIN_B11

#define KEY_4 PIN_B12
#define KEY_5 PIN_B13
#define KEY_6 PIN_B14
#define KEY_7 PIN_B15

#define K0   PIN_C13
#define K1   PIN_C14
#define K2   PIN_B3
#define K3   PIN_E7

#define A2   PIN_E6
#define A1   PIN_B6
#define A0   PIN_B7

#use rs232(UART1, baud=9600, errors, stream=UART_MODBUS)



#endif /* __MAIN_H__ */

