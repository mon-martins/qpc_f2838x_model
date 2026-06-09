#include "driverlib.h"
#include "device.h"
#include "board.h"
#include "c2000ware_libraries.h"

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

    for(;;)
    {
        //
        // Turn on LED
        //
        GPIO_writePin(GPIO_LED1, 0);

        //
        // Delay for a bit.
        //
        DEVICE_DELAY_US(500000);

        //
        // Turn off LED
        //
        GPIO_writePin(GPIO_LED1, 1);

        //
        // Delay for a bit.
        //
        DEVICE_DELAY_US(500000);
    }
}
