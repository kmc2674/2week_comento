#ifndef PMIC_H
#define PMIC_H

#include <stdint.h>

#define MP5475_I2C_SLAVE_ADDR   (0x60U << 1)

typedef enum
{
    MP5475_REG_UV_OV_STATUS  = 0x07U,
    MP5475_REG_OC_STATUS     = 0x08U,
    MP5475_REG_SYSTEM_STATUS = 0x09U,

    MP5475_REG_VOUTA_HIGH    = 0x13U,
    MP5475_REG_VOUTA_LOW     = 0x14U
} MP5475_Reg_t;

typedef union
{
    uint8_t data;

    struct
    {
        uint8_t buckD_ov : 1;
        uint8_t buckC_ov : 1;
        uint8_t buckB_ov : 1;
        uint8_t buckA_ov : 1;

        uint8_t buckD_uv : 1;
        uint8_t buckC_uv : 1;
        uint8_t buckB_uv : 1;
        uint8_t buckA_uv : 1;
    } bits;
} MP5475_Reg07Data_t;

typedef union
{
    uint8_t data;

    struct
    {
        uint8_t buckD_oc_warning : 1;
        uint8_t buckC_oc_warning : 1;
        uint8_t buckB_oc_warning : 1;
        uint8_t buckA_oc_warning : 1;

        uint8_t buckD_oc : 1;
        uint8_t buckC_oc : 1;
        uint8_t buckB_oc : 1;
        uint8_t buckA_oc : 1;
    } bits;
} MP5475_Reg08Data_t;

extern void PMIC_Process(void);

#endif
