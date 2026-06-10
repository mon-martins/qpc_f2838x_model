#include <application_cpu1.h>
/*
 * main.c
 */

S_DEFINE_THIS_MODULE("main");

enum{
    PASSED_THROUGH_SCHEDULER =1U,
};

/**
 *  @brief main function
 *
 *  Function called for the microcontroller automatically.
 *
 */

void main(void)
{

    //
    // REQUIRE
    //

    // Not applicable: main function, no parameters

    bsp_init();

    application_init();

    // Can be moved inside application_start
    bsp_enable_interrupts();

    application_start();

    //
    // ENSURE
    //

    // Not applicable: main function, no return.

    S_ASSERT(PASSED_THROUGH_SCHEDULER,0);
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

