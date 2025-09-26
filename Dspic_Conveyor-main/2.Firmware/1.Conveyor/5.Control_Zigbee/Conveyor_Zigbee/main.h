#include <33FJ128MC706.h>
#device ADC=8

#FUSES NOWDT                    //No Watch Dog Timer
#FUSES CKSFSM                   //Clock Switching is enabled, fail Safe clock monitor is enabled
#FUSES NOJTAG                   //JTAG disabled

#device ICSP=1
#use delay(crystal=7372800)

#use FIXED_IO( B_outputs=PIN_B15,PIN_B14,PIN_B12,PIN_B3,PIN_B2 )
#use FIXED_IO( E_outputs=PIN_E7,PIN_E6,PIN_E5,PIN_E4,PIN_E3,PIN_E2, PIN_E1 )
#use FIXED_IO( D_outputs=PIN_D11,PIN_D10,PIN_D8,PIN_D7,PIN_D6,PIN_D5,PIN_D4,PIN_D3,PIN_D2,PIN_D1,PIN_D0 )
#use FIXED_IO( F_outputs=PIN_F6 )
#use FIXED_IO( G_outputs=PIN_G9,PIN_G8,PIN_G6,PIN_G3,PIN_G2 )

#define DI_SHLD   PIN_B2
#define ZIGBEE_RESET   PIN_B3
#define DI_CLK   PIN_B12
#define DI_DATA   PIN_B13
#define BLUE_KEY   PIN_B14
#define BLUE_RESET   PIN_B15
#define DAC_SDI   PIN_E2
#define DAC_SCK   PIN_E3
#define DAC_CS   PIN_E4
#define DAC_LDAC   PIN_E5
#define LORA_RESET   PIN_E6
#define LORA_CS   PIN_E7
#define LCD_LED   PIN_D0
#define LCD_D7   PIN_D1
#define LCD_D6   PIN_D2
#define LCD_D5   PIN_D3
#define LCD_D4   PIN_D4
#define LCD_EN   PIN_D5
#define LCD_RW   PIN_D6
#define LCD_RS   PIN_D7
#define LORA_DIO0   PIN_D8
#define ZIGBEE_INT   PIN_D9
#define ZIGBEE_CS   PIN_D10
#define ZIGBEE_WAKE   PIN_D11
#define DTE   PIN_F6
#define DO_DATA   PIN_G2
#define DO_CLK   PIN_G3
#define DO_STB   PIN_G9

#define SPI_SCK   PIN_G6
#define SPI_MISO   PIN_G7
#define SPI_MOSI   PIN_G8

#use rs232(UART1, baud=9600, errors, stream=UART_1)// profibus
#use rs232(UART2, baud=9600, errors, stream=UART_2)// bluetooth
#use rs232(xmit=PIN_B0, rcv=PIN_B1, baud=9600, errors, stream=RS232_PORT1) //debug
#use rs232(xmit=PIN_C13, rcv=PIN_C14, baud=9600, errors, stream=RS232_PORT2)//modbus

//#use spi(MASTER, SPI2, MODE=0, BITS=8, stream=SPI_PORT1)


