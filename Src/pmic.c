#include "pmic.h"
#include "dtc.h"

/*
 * pmic.c
 *
 * MP5475 PMIC 처리 모듈
 *
 * 현재 프로젝트는 실제 HAL/CubeMX I2C 설정이 없는 빌드 환경이므로
 * HAL_I2C_Mem_Read_DMA()를 직접 호출하지 않고 Mock 방식으로 구성하였다.
 *
 * 실제 STM32CubeMX/HAL 환경에서는 PMIC_StartI2CRead_DMA() 내부를
 * HAL_I2C_Mem_Read_DMA() 호출로 교체하면 된다.
 */

static MP5475_Reg07Data_t pmicReg07Data = {0};
static MP5475_Reg08Data_t pmicReg08Data = {0};

/* I2C DMA Interrupt 동작을 표현하기 위한 상태 변수 */
static volatile uint8_t pmicI2cBusy = 0U;
static volatile uint8_t pmicReg07ReadDone = 0U;
static volatile uint8_t pmicReg08ReadDone = 0U;
static volatile uint8_t pmicReadStep = 0U;

/* 전압 설정 요청 상태 */
static volatile uint8_t pmicVoltageSetRequest = 1U;

/* 내부 함수 선언 */
static void PMIC_StartI2CRead_DMA(uint8_t regAddr);
static void PMIC_SetBuckVoltage_Mock(uint16_t target_mV);

/*
 * PMIC_Process
 *
 * 1. PMIC 전압 레벨 설정
 * 2. Register 0x07 읽기, UV/OV 확인
 * 3. Register 0x08 읽기, OC 확인
 * 4. Fault 발생 시 DTC 생성 요청
 */
void PMIC_Process(void)
{
    /*
     * 개발 요구사항 5:
     * PMIC 전압 레벨을 I2C를 통해 변경
     *
     * 현재는 하드웨어가 없으므로 Mock 함수로 표현한다.
     * 실제 구현 시 I2C Write DMA로 VOUT Register에 값을 써야 한다.
     */
    if (pmicVoltageSetRequest == 1U)
    {
        PMIC_SetBuckVoltage_Mock(1200U);   /* Buck A 1.2V 설정 예시 */
        pmicVoltageSetRequest = 0U;
    }

    /*
     * Register 0x07 읽기 완료 처리
     * 0x07: BUCKx_UV / BUCKx_OV
     */
    if (pmicReg07ReadDone == 1U)
    {
        pmicReg07ReadDone = 0U;

        if (pmicReg07Data.bits.buckA_uv == 1U)
        {
            DTC_Create(DTC_BRAKE_UV_FAULT,
                       MP5475_REG_UV_OV_STATUS,
                       pmicReg07Data.data);
        }

        /*
         * Reg 0x07 확인 후 Reg 0x08 확인
         */
        PMIC_StartI2CRead_DMA(MP5475_REG_OC_STATUS);

        return;
    }

    /*
     * Register 0x08 읽기 완료 처리
     * 0x08: BUCKx_OC / BUCKx_OC_WARNING
     */
    if (pmicReg08ReadDone == 1U)
    {
        pmicReg08ReadDone = 0U;

        if (pmicReg08Data.bits.buckB_oc == 1U)
        {
            DTC_Create(DTC_BRAKE_OC_FAULT,
                       MP5475_REG_OC_STATUS,
                       pmicReg08Data.data);
        }

        return;
    }

    /*
     * I2C DMA Read 시작
     * 실제 환경에서는 여기서 PMIC Register 0x07을 I2C DMA로 읽는다.
     */
    if (pmicI2cBusy == 0U)
    {
        PMIC_StartI2CRead_DMA(MP5475_REG_UV_OV_STATUS);
    }
}

/*
 * PMIC_StartI2CRead_DMA
 *
 * 실제 HAL 환경에서는 아래와 같이 구현 가능:
 *
 * HAL_I2C_Mem_Read_DMA(
 *     &hi2c1,
 *     MP5475_I2C_SLAVE_ADDR,
 *     regAddr,
 *     I2C_MEMADD_SIZE_8BIT,
 *     &data,
 *     1
 * );
 *
 * 현재는 빌드용 Mock 처리.
 */
static void PMIC_StartI2CRead_DMA(uint8_t regAddr)
{
    pmicI2cBusy = 1U;

    if (regAddr == MP5475_REG_UV_OV_STATUS)
    {
        pmicReadStep = 7U;

        /*
         * Mock data
         * 0x00: Fault 없음
         * 0x80: BUCKA_UV 발생
         */
        pmicReg07Data.data = 0x00U;

        /*
         * DMA 수신 완료 Interrupt가 발생했다고 가정
         */
        pmicI2cBusy = 0U;
        pmicReg07ReadDone = 1U;
    }
    else if (regAddr == MP5475_REG_OC_STATUS)
    {
        pmicReadStep = 8U;

        /*
         * Mock data
         * 0x00: Fault 없음
         * 0x40: BUCKB_OC 발생
         */
        pmicReg08Data.data = 0x00U;

        /*
         * DMA 수신 완료 Interrupt가 발생했다고 가정
         */
        pmicI2cBusy = 0U;
        pmicReg08ReadDone = 1U;
    }
    else
    {
        pmicI2cBusy = 0U;
    }
}

/*
 * PMIC_SetBuckVoltage_Mock
 *
 * 개발 요구사항 5 반영:
 * PMIC 전압 레벨 변경 위치를 표현한다.
 *
 * 실제 구현에서는 MP5475의 VOUT Register에 I2C Write DMA로 값을 쓴다.
 */
static void PMIC_SetBuckVoltage_Mock(uint16_t target_mV)
{
    /*
     * 예시:
     * target_mV = 1200이면 Buck A 출력 전압을 1.2V로 설정하는 상황.
     *
     * 실제 HAL 구현 시:
     * - MP5475_REG_VOUTA_HIGH
     * - MP5475_REG_VOUTA_LOW
     * 에 I2C DMA Write 수행
     */
    (void)target_mV;
}
