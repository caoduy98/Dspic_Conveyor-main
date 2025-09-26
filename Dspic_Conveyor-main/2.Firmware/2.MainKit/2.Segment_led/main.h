#include <33FJ128MC706.h>

#FUSES HS
#FUSES NOWDT                    //No Watch Dog Timer
#FUSES CKSFSM                   //Clock Switching is enabled, fail Safe clock monitor is enabled
#FUSES NOJTAG                   //JTAG disabled

#device ICSP=1
#use delay(crystal=7372800)

#use FIXED_IO( B_outputs=PIN_B7,PIN_B6,PIN_B3 )
#use FIXED_IO( C_outputs=PIN_C14,PIN_C13 )
#use FIXED_IO( E_outputs=PIN_E6,PIN_E7 )

#define K0   PIN_C13
#define K1   PIN_C14
#define K2   PIN_B3
#define K3   PIN_E7

#define A2   PIN_E6
#define A1   PIN_B6
#define A0   PIN_B7


