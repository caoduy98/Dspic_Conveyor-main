#include <33FJ128MC706.h>

#FUSES NOWDT                    //No Watch Dog Timer
#FUSES CKSFSM                   //Clock Switching is enabled, fail Safe clock monitor is enabled
#FUSES NOJTAG                   //JTAG disabled

#device ICSP=1
#use delay(crystal=7372800)

#use FIXED_IO( E_outputs=PIN_E1,PIN_E0 )
#use FIXED_IO( D_outputs=PIN_D11,PIN_D10,PIN_D9,PIN_D8,PIN_D7,PIN_D6,PIN_D5,PIN_D4,PIN_D3,PIN_D2,PIN_D1,PIN_D0 )
#use FIXED_IO( F_outputs=PIN_F5,PIN_F4 )

#define D12   PIN_E0
#define D13   PIN_E1
#define D0   PIN_D0
#define D1   PIN_D1
#define D2   PIN_D2
#define D3   PIN_D3
#define D4   PIN_D4
#define D5   PIN_D5
#define D6   PIN_D6
#define D7   PIN_D7
#define D8   PIN_D8
#define D9   PIN_D9
#define D10   PIN_D10
#define D11   PIN_D11
#define D15   PIN_F4
#define D14   PIN_F5


