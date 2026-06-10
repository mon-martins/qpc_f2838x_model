#include "driverlib.h"
#include "device.h"
#include "board.h"
#include "c2000ware_libraries.h"
#include "c2000_freertos.h"

/**
 * main.c
 */
void main(void)
{
    Device_init();
    Device_initGPIO();
    Interrupt_initModule();
    Interrupt_initVectorTable();
    Board_init();
    C2000Ware_libraries_init();

    EINT;
    ERTM;

    FreeRTOS_init();

}

void Blinky_Task_Routine( void * pvParameters ){
    for(;;)
    {
        //
        // Turn on LED
        //
        GPIO_writePin(GPIO_LED1, 0);

        //
        // Delay for a bit.
        //
        vTaskDelay( 500 / portTICK_PERIOD_MS );

        //
        // Turn off LED
        //
        GPIO_writePin(GPIO_LED1, 1);

        //
        // Delay for a bit.
        //
        vTaskDelay( 500 / portTICK_PERIOD_MS );
    }
}
