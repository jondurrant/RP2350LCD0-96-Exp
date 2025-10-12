#include <stdio.h>
#include "pico/stdlib.h"

#include "hardware/clocks.h"
extern "C"{
#include "LCD_0in96.h"
#include "lv_port_disp.h"
}

#include "Widgets.h"

extern LCD_SetWindowsFunc LCD_SetWindows;
extern uint16_t DISP_HOR_RES;
extern uint16_t DISP_VER_RES;


int main()
{
    if(DEV_Module_Init()!=0){
        return -1;
    }

    /*LCD Init*/
    printf("0.96inch LCD LVGL demo...\r\n");
    LCD_0IN96_Init(HORIZONTAL);
    LCD_0IN96_Clear(WHITE);

    /*Config parameters*/
    LCD_SetWindows = LCD_0IN96_SetWindows;
    DISP_HOR_RES = LCD_0IN96_WIDTH;
    DISP_VER_RES = LCD_0IN96_HEIGHT;

    /*Init LVGL data structure*/
    lvgl_data_struct *dat = (lvgl_data_struct *)malloc(sizeof(lvgl_data_struct));
    memset(dat->scr, 0, sizeof(dat->scr));
    dat->click_num = 0;

    /*Init LVGL*/
    LVGL_Init();

    Widgets widgets;

    printf("Pre Widgets\n");
    widgets.init();
    for(;;){
    	 lv_task_handler();
    	 DEV_Delay_ms(5);
    }
}
