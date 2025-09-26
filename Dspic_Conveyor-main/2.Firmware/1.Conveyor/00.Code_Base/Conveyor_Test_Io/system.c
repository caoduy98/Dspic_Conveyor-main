#ifndef __SYSTEM_C__
#define __SYSTEM_C__

#include "system.h"

#include "analog.c"
#include "digital.c"
#include "lcd_4bit.c"

#define BTN_START   DI00
#define BTN_STOP    DI01
#define BTN_RESET   DI02

#define SS_FIRST_CONVEYOR       DI05
#define SS_TRAY                 DI06
#define SS_MAGNETIC             DI07
#define SS_CYLINDER_MAGNETIC    DI10
#define SS_CYLINDER_NORMAL      DI11

#define OUTPUT_CTR_CYLINDER_MAGNETIC    DO02
#define OUTPUT_CTR_CYLINDER_NORMAL      DO03

#define ANALOG_CHANNEL_CTR_MOTOR        0x00

extern uint16_t speed_conveyor;
extern uint16_t all_object;
extern uint16_t magnetic_object;

uint16_t distance = 1000;
static uint16_t vtarget_magnetic[MAX_SIZE_TARGET] = {0};
static uint16_t vtarget_tray_normal[MAX_SIZE_TARGET] = {0};
static uint16_t vtarget_tray_magnetic[MAX_SIZE_TARGET] = {0};

static target_run_t target_magnetic;
static target_run_t target_tray_normal;
static target_run_t target_tray_magnetic;


void SYSTEM_Init(void)
{
    ANALOG_Init();
    DIGITAL_Init();

    target_init(&target_magnetic, vtarget_magnetic, MAX_SIZE_TARGET);
    target_init(&target_tray_normal, vtarget_tray_normal, MAX_SIZE_TARGET);
    target_init(&target_tray_magnetic, vtarget_tray_magnetic, MAX_SIZE_TARGET);

    LCD_Init();
    LCD_Clear();


    // intro
    strcpy(lcd_line1, "MO HINH BANG TAI");
    strcpy(lcd_line2, "    TEST IO     ");
    LCD_Process();
    delay_ms(1000);

/*    strcpy(lcd_line1, "STA:STO  SP:0000");
    strcpy(lcd_line2, "All:000  MAG:000");
    LCD_Process();
    delay_ms(1000);*/
    
    ANALOG_SetOutputValue(0, 4095);
    ANALOG_SetOutputValue(1, 2048);
}

void SYSTEM_Process10ms(void)
{
    target_UpdateDistance(&target_magnetic ,distance);
    target_UpdateDistance(&target_tray_normal ,distance);
    target_UpdateDistance(&target_tray_magnetic ,distance);

    if (target_CheckGoal(&target_magnetic))
    {
        // Dung dong co
        ANALOG_SetOutputValue(ANALOG_CHANNEL_CTR_MOTOR, 0);
        ANALOG_UpdateOutputValue();

        delay_ms(100);
        DIGITAL_UpdateInputState();

        if(DIGITAL_GetInputState(SS_MAGNETIC))
        {
            magnetic_object++;
            target_Add(&target_tray_magnetic, 1500);
        }
        else
        {
            target_Add(&target_tray_normal, 1500);
        }

        ANALOG_SetOutputValue(ANALOG_CHANNEL_CTR_MOTOR, speed_conveyor);
        ANALOG_UpdateOutputValue();

        target_ClearOne(&target_magnetic);
    }

    if (target_CheckGoal(&target_tray_magnetic))
    {
        // Dung dong co
        ANALOG_SetOutputValue(ANALOG_CHANNEL_CTR_MOTOR, 0),
        ANALOG_UpdateOutputValue();

        // Thuc hien day cylin
        DIGITAL_SetOutputState(OUTPUT_CTR_CYLINDER_MAGNETIC, 0x00);
        DIGITAL_UpdateOutputState();
        delay_ms(1000);
        DIGITAL_SetOutputState(OUTPUT_CTR_CYLINDER_MAGNETIC, 0x01);
        DIGITAL_UpdateOutputState();

        // Thuc thien chay lai dong co
        ANALOG_SetOutputValue(ANALOG_CHANNEL_CTR_MOTOR, speed_conveyor);
        ANALOG_UpdateOutputValue();

        target_ClearOne(&target_tray_magnetic);
    }

    if (target_CheckGoal(&target_tray_normal))
    {
        // Dung dong co
        ANALOG_SetOutputValue(ANALOG_CHANNEL_CTR_MOTOR, 0);
        ANALOG_UpdateOutputValue();

        // Thuc hien day cylin
        DIGITAL_SetOutputState(OUTPUT_CTR_CYLINDER_NORMAL, 0x00);
        DIGITAL_UpdateOutputState();
        delay_ms(1000);
        DIGITAL_SetOutputState(OUTPUT_CTR_CYLINDER_NORMAL, 0x01);
        DIGITAL_UpdateOutputState();

        // Thuc thien chay lai dong co
        ANALOG_SetOutputValue(ANALOG_CHANNEL_CTR_MOTOR, speed_conveyor);
        ANALOG_UpdateOutputValue();

        target_ClearOne(&target_tray_normal);
    }
}

extern bool run_state;
void SYSTEM_Process100ms(void)
{
    DIGITAL_UpdateInputState();
    ANALOG_UpdateInputValue();

    if(DIGITAL_GetInputState(SS_FIRST_CONVEYOR))
    {
        all_object++;
        target_Add(&target_magnetic, 1500);
    }
    else if(DIGITAL_GetInputState(SS_TRAY))
    {
        ANALOG_SetOutputValue(ANALOG_CHANNEL_CTR_MOTOR, 0);
        ANALOG_UpdateOutputValue();
    }

    // Diplay lcd
    static uint8_t countDisplayLcd = 0;
    if(countDisplayLcd++ > 3)
    {
     /*   if(run_state)
        {
            sprintf(lcd_line1, "STA:RUN  SP:%4d", speed_conveyor);
        }
        else
        {
            sprintf(lcd_line1, "STA:STO  SP:%4d", speed_conveyor);
        }
        
        sprintf(lcd_line2, "All:%3d  MAG:%3d", all_object, magnetic_object);*/
        LCD_Process();
    }
}

void SYSTEM_Process500ms(void)
{
/*    // Update Input State
    if(DIGITAL_GetInputState(BTN_START))
    {
        if(!run_state)
        {
            run_state = true;
            speed_conveyor = 500;
        }
    }

    if(DIGITAL_GetInputState(BTN_STOP))
    {
        speed_conveyor = 0;
        run_state = false;
    }

    if(DIGITAL_GetInputState(BTN_RESET))
    {
        speed_conveyor = 0;
        all_object = 0;
        magnetic_object = 0;
        run_state = false;
    }*/
    
    DIGITAL_SetOutputState(DO02, DIGITAL_GetInputState(DI02));
    DIGITAL_SetOutputState(DO03, DIGITAL_GetInputState(DI03));
    DIGITAL_SetOutputState(DO04, DIGITAL_GetInputState(DI04));
    DIGITAL_SetOutputState(DO05, DIGITAL_GetInputState(DI05));
    DIGITAL_SetOutputState(DO06, DIGITAL_GetInputState(DI06));
    DIGITAL_SetOutputState(DO07, DIGITAL_GetInputState(DI07));

    DIGITAL_SetOutputState(DO10, DIGITAL_GetInputState(DI10));
    DIGITAL_SetOutputState(DO11, DIGITAL_GetInputState(DI11));
    DIGITAL_SetOutputState(DO12, DIGITAL_GetInputState(DI12));
    DIGITAL_SetOutputState(DO13, DIGITAL_GetInputState(DI13));
    DIGITAL_SetOutputState(DO14, DIGITAL_GetInputState(DI14));
    DIGITAL_SetOutputState(DO15, DIGITAL_GetInputState(DI15));
    DIGITAL_SetOutputState(DO16, DIGITAL_GetInputState(DI16));
    DIGITAL_SetOutputState(DO17, DIGITAL_GetInputState(DI17));
    
    DIGITAL_SetOutputState(DO20, DIGITAL_GetInputState(DI20));
    DIGITAL_SetOutputState(DO21, DIGITAL_GetInputState(DI21));
    DIGITAL_SetOutputState(DO22, DIGITAL_GetInputState(DI22));
    DIGITAL_SetOutputState(DO23, DIGITAL_GetInputState(DI23));
    DIGITAL_SetOutputState(DO24, DIGITAL_GetInputState(DI24));
    DIGITAL_SetOutputState(DO25, DIGITAL_GetInputState(DI25));
    DIGITAL_SetOutputState(DO26, DIGITAL_GetInputState(DI26));
    DIGITAL_SetOutputState(DO27, DIGITAL_GetInputState(DI27));

    // Update Output State
    DIGITAL_UpdateOutputState();
    ANALOG_UpdateOutputValue();
}

void SYSTEM_Process1000ms(void)
{
   
}

#endif /* __SYSTEM_C__ */
