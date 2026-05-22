#include "uart_log.h"
#include <stdint.h>
#include <string.h>

/*
 * 하드웨어가 없는 환경이므로 UART Polling 동작을 Mock 처리한다.
 * 실제 HAL/CubeMX 프로젝트에서는 HAL_UART_Transmit()으로 대체 가능하다.
 */

void UART_Process(void)
{
    const char msg[] = "System OK\r\n";

    /*
     * UART Polling 방식 로그 출력 위치
     * 현재 프로젝트는 HAL UART 핸들이 없으므로 빌드용으로 메시지를 사용 처리만 한다.
     */
    (void)msg;
}
