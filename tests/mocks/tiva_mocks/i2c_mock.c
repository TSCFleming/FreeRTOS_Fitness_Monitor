#include <stdint.h>
#include <stdbool.h>
#include "i2c_mock.h"


DEFINE_FAKE_VOID_FUNC(I2CMasterInitExpClk, uint32_t, bool);
DEFINE_FAKE_VALUE_FUNC(char, I2CGenTransmit, char*, int32_t, bool, char);
DEFINE_FAKE_VALUE_FUNC(int, I2CGenReceive, char*, uint8_t, bool, uint8_t);
DEFINE_FAKE_VOID_FUNC(I2CMasterEnable, uint32_t);
DEFINE_FAKE_VOID_FUNC(I2CMasterDisable, uint32_t);
DEFINE_FAKE_VALUE_FUNC(bool, I2CMasterBusy, uint32_t);
DEFINE_FAKE_VALUE_FUNC(uint8_t, I2CMasterDataGet, uint32_t);
DEFINE_FAKE_VOID_FUNC(I2CMasterDataPut, uint32_t, uint8_t);
DEFINE_FAKE_VOID_FUNC(I2CMasterControl, uint32_t, uint32_t);
DEFINE_FAKE_VALUE_FUNC(uint32_t, I2CMasterErr, uint32_t);
