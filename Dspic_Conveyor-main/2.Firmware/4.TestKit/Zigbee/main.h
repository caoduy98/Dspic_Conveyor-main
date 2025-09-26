#include <33FJ128MC706.h>

#FUSES NOWDT                    //No Watch Dog Timer
#FUSES CKSFSM                   //Clock Switching is enabled, fail Safe clock monitor is enabled
#FUSES NOJTAG                   //JTAG disabled

#device ICSP=1
#use delay(crystal=7372800)

#use FIXED_IO( B_outputs=PIN_B5,PIN_B4,PIN_B3 )
#use FIXED_IO( C_outputs=PIN_C13 )
#use FIXED_IO( E_outputs=PIN_E7 )
#use FIXED_IO( D_outputs=PIN_D11,PIN_D10,PIN_D7,PIN_D6,PIN_D5,PIN_D4,PIN_D3,PIN_D2,PIN_D1,PIN_D0 )
#use FIXED_IO( G_outputs=PIN_G8,PIN_G6 )

#define SPI_SCK   PIN_G6
#define SPI_MISO   PIN_G7
#define SPI_MOSI   PIN_G8
#define ZIGBEE_RESET   PIN_B3
#define ZIGBEE_WAKE   PIN_B4
#define ZIGBEE_CS   PIN_B5


#define BTN_1   PIN_E0
#define BTN_2   PIN_E1
#define BTN_3   PIN_E2
#define BTN_4   PIN_E3
#define LORA_CS   PIN_E7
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
#define LED_1   PIN_C13

//#use spi(MASTER, SPI2, MODE=0, BITS=8, stream=SPI_ZIGBEE)


