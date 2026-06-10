#include <bsp_f2838x_cpu1.h>
#include <c2000_freertos.h>

/**
 * main.c
 */
void main(void)
{

    bsp_init();

    bsp_enable_interrupts();

    bsp_force_task_8();

    FreeRTOS_init();

}

void Blinky_Task_Routine( void * pvParameters ){
    for(;;)
    {
        //
        // Turn on LED
        //
        bsp_gpio_write(GPIO_LED1, 0);

        //
        // Delay for a bit.
        //
        vTaskDelay( 500 / portTICK_PERIOD_MS );

        //
        // Turn off LED
        //
        bsp_gpio_write(GPIO_LED1, 1);

        //
        // Delay for a bit.
        //
        vTaskDelay( 500 / portTICK_PERIOD_MS );
    }
}

#pragma WEAK( bsp_global_assert )
void _Noreturn bsp_global_assert (char const * const module, uint16_t id){

    //
    // REQUIRE
    //

    // Not applicable: if the require fails, there isn't any assert to be called
    // Just verify to log instead.

    bsp_disable_interrupts();

    taskENTER_CRITICAL();

    BSP_BKPT;
    while(1);

    //
    // ENSURE
    //

    // Not applicable: void function, and the program doesn't reach this statement
}

