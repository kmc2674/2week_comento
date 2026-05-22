#include "eeprom.h"
#include "dtc.h"
#include <stdint.h>
#include <string.h>

/*
 * eeprom.c
 *
 * 25LC256 EEPROM 처리 모듈
 *
 * 현재 프로젝트는 실제 HAL/CubeMX SPI 설정이 없는 빌드 환경이므로
 * HAL_SPI_Transmit_DMA()를 직접 호출하지 않고 Mock 방식으로 구성하였다.
 *
 * 실제 STM32CubeMX/HAL 환경에서는 EEPROM_StartWriteDTC_DMA() 내부를
 * HAL_SPI_Transmit_DMA() 기반으로 교체하면 된다.
 */

static volatile uint8_t eepromWriteRequest = 0U;
static volatile uint8_t eepromReadRequest = 0U;
static volatile uint8_t eepromSpiBusy = 0U;

/* EEPROM에 저장되었다고 가정하는 Mock 메모리 */
static DTC_Record_t eepromMockMemory = {0};

/* 내부 함수 선언 */
static void EEPROM_StartWriteDTC_DMA(void);
static void EEPROM_StartReadDTC_DMA(void);

void EEPROM_RequestWrite(void)
{
    eepromWriteRequest = 1U;
}

void EEPROM_Process(void)
{
    if ((eepromWriteRequest == 1U) && (eepromSpiBusy == 0U))
    {
        eepromWriteRequest = 0U;
        EEPROM_StartWriteDTC_DMA();
    }

    if ((eepromReadRequest == 1U) && (eepromSpiBusy == 0U))
    {
        eepromReadRequest = 0U;
        EEPROM_StartReadDTC_DMA();
    }
}

/*
 * EEPROM_StartWriteDTC_DMA
 *
 * 개발 요구사항:
 * DTC를 EEPROM에 SPI DMA 방식으로 저장
 *
 * 현재는 실제 SPI DMA 대신 Mock 메모리에 복사한다.
 * 실제 환경에서는 아래 순서로 구현한다.
 *
 * 1. WREN 명령 전송
 * 2. WRITE 명령 + EEPROM 주소 전송
 * 3. DTC_Record_t 데이터 SPI DMA 전송
 * 4. SPI Tx Complete Callback에서 완료 처리
 */
static void EEPROM_StartWriteDTC_DMA(void)
{
    DTC_Record_t *dtc = DTC_GetRecord();

    eepromSpiBusy = 1U;

    memcpy(&eepromMockMemory, dtc, sizeof(DTC_Record_t));

    /*
     * SPI DMA Write 완료 Interrupt가 발생했다고 가정한다.
     */
    eepromSpiBusy = 0U;
    eepromReadRequest = 1U;
}

/*
 * EEPROM_StartReadDTC_DMA
 *
 * 개발 요구사항:
 * EEPROM에 저장된 DTC 정보를 다시 읽기
 *
 * 현재는 Mock 메모리에 저장된 값을 ReadBack Record로 복사한다.
 * 실제 환경에서는 HAL_SPI_TransmitReceive_DMA()로 구현 가능하다.
 */
static void EEPROM_StartReadDTC_DMA(void)
{
    DTC_Record_t *readBackDtc = DTC_GetReadBackRecord();

    eepromSpiBusy = 1U;

    memcpy(readBackDtc, &eepromMockMemory, sizeof(DTC_Record_t));

    /*
     * SPI DMA Read 완료 Interrupt가 발생했다고 가정한다.
     */
    eepromSpiBusy = 0U;
}
