#ifndef __MAIN_H__
#define __MAIN_H__

#include <33FJ128MC706.h>

#FUSES NOWDT                    //No Watch Dog Timer
#FUSES CKSFSM                   //Clock Switching is enabled, fail Safe clock monitor is enabled
#FUSES NOJTAG                   //JTAG disabled

#device ICSP=1
#use delay(crystal=7372800)

#use FIXED_IO( E_outputs=PIN_E1,PIN_E0 )

#define D12   PIN_E0
#define D13   PIN_E1

#use rs232(UART2, baud=9600, errors, stream=BT_SERIAL)


#endif /* __MAIN_H__ */

