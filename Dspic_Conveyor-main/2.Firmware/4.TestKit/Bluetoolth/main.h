#ifndef __MAIN_H__
#define __MAIN_H__

#include <33FJ128MC706.h>

#FUSES NOWDT                    //No Watch Dog Timer
#FUSES CKSFSM                   //Clock Switching is enabled, fail Safe clock monitor is enabled
#FUSES NOJTAG                   //JTAG disabled

#device ICSP=1
#use delay(crystal=7372800)

#use FIXED_IO( B_outputs=PIN_B15,PIN_B14 )
#use FIXED_IO( C_outputs=PIN_C13 )
#use FIXED_IO( D_outputs=PIN_D11,PIN_D10,PIN_D7,PIN_D6,PIN_D5,PIN_D4,PIN_D3,PIN_D2,PIN_D1,PIN_D0 )

#define BLUE_KEY   PIN_B14
#define BLUE_RESET   PIN_B15
#define LED_1   PIN_C13
#define BTN_1   PIN_E0
#define BTN_2   PIN_E1
#define BTN_3   PIN_E2
#define BTN_4   PIN_E3
#define LCD_LED   PIN_D0
#define LCD_D7   PIN_D1
#define LCD_D6   PIN_D2
#define LCD_D5   PIN_D3
#define LCD_D4   PIN_D4
#define LCD_EN   PIN_D5
#define LCD_RW   PIN_D6
#define LCD_RS   PIN_D7
#define LED_3   PIN_D10
#define LED_2   PIN_D11

//#use rs232(UART2, baud=9600, errors, stream=BT_SERIAL)
#use rs232(xmit=PIN_F4, rcv=PIN_F5, baud=9600, errors, stream=BT_SERIAL)
#endif /* __MAIN_H__ */


