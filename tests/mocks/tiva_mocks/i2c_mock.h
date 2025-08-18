#include "fff.h"
#include "i2c_driver.h"

#define FFF_I2C_FAKES_LIST(FUNC) \
    FUNC(I2CMasterInitExpClk) \
    FUNC(I2CGenTransmit) \
    FUNC(I2CGenReceive) \
    FUNC(I2CMasterEnable) \
    FUNC(I2CMasterDisable) \
    FUNC(I2CMasterBusy) \
    FUNC(I2CMasterDataGet) \
    FUNC(I2CMasterDataPut) \
    FUNC(I2CMasterControl) \
    FUNC(I2CMasterErr)

DECLARE_FAKE_VOID_FUNC(I2CMasterInitExpClk, uint32_t, bool);
DECLARE_FAKE_VALUE_FUNC(char, I2CGenTransmit, char*, int32_t, bool, char);
DECLARE_FAKE_VALUE_FUNC(int, I2CGenReceive, char*, uint8_t, bool, uint8_t);
DECLARE_FAKE_VOID_FUNC(I2CMasterEnable, uint32_t);
DECLARE_FAKE_VOID_FUNC(I2CMasterDisable, uint32_t);
DECLARE_FAKE_VALUE_FUNC(bool, I2CMasterBusy, uint32_t);
DECLARE_FAKE_VALUE_FUNC(uint8_t, I2CMasterDataGet, uint32_t);
DECLARE_FAKE_VOID_FUNC(I2CMasterDataPut, uint32_t, uint8_t);
DECLARE_FAKE_VOID_FUNC(I2CMasterControl, uint32_t, uint32_t);
DECLARE_FAKE_VALUE_FUNC(uint32_t, I2CMasterErr, uint32_t);