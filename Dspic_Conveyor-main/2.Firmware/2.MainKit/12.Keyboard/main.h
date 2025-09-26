#include <33FJ128MC706.h>

#FUSES NOWDT                    //No Watch Dog Timer
#FUSES CKSFSM                   //Clock Switching is enabled, fail Safe clock monitor is enabled
#FUSES NOJTAG                   //JTAG disabled

#device ICSP=1
#use delay(crystal=7372800)

#use FIXED_IO( B_outputs=PIN_B2, PIN_B8, PIN_B9, PIN_B10, PIN_B11 )

//#define DTE   PIN_B2

#define KEY_0 PIN_B8
#define KEY_1 PIN_B9
#define KEY_2 PIN_B10
#define KEY_3 PIN_B11

#define KEY_4 PIN_B12
#define KEY_5 PIN_B13
#define KEY_6 PIN_B14
#define KEY_7 PIN_B15

#use rs232(UART1, baud=9600, errors, stream=UART_RS232)


