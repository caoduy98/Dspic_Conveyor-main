#include <33FJ128MC706.h>

#FUSES HS
#FUSES NOWDT                    //No Watch Dog Timer
#FUSES CKSFSM                   //Clock Switching is enabled, fail Safe clock monitor is enabled
#FUSES NOJTAG                   //JTAG disabled

#device ICSP=1
#use delay(crystal=7372800)

#use FIXED_IO( D_outputs=PIN_D11 )
#use FIXED_IO( E_outputs=PIN_E1 )

#define DTE   PIN_E1
#define B11   PIN_D11

#use rs232(UART2, baud=9600, errors, stream=UART_MODBUS)


