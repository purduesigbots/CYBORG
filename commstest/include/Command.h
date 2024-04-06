#ifndef COMMSTEST_COMMAND_H
#define COMMSTEST_COMMAND_H
#include "../include/CyborgCommunication.hpp"

static uint8_t testCommandBuffer[2] = {};
static uint8_t da[6] = "HELLO";


static cyborg::Command_t TEST_CMD = {
        .cmd = 0x22,
        .dataLen = 5,
        .data = da,
        .returnedDataLen = 2,
        .returnedData = testCommandBuffer
};




#endif //COMMSTEST_COMMAND_H
