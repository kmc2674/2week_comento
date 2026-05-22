#include <stdint.h>

#include "pmic.h"
#include "eeprom.h"
#include "can_app.h"
#include "uart_log.h"
#include "testcase.h"

#define TESTCASE 1

void delay(volatile uint32_t time)
{
    while (time--)
    {
    }
}

int main(void)
{
#if TESTCASE
    Run_TestCases();
#endif

    while (1)
    {
        PMIC_Process();       // I2C DMA Interrupt
        EEPROM_Process();     // SPI DMA Interrupt
        CAN_Process();        // CAN Interrupt
        UART_Process();       // UART Polling

        delay(1000);
    }
}
