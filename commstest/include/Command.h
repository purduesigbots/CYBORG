#ifndef COMMSTEST_COMMAND_H
#define COMMSTEST_COMMAND_H

#include "../include/CyborgCommunication.hpp"
#include "../include/pros/rtos.hpp"
#include <shared_mutex>

#define MAKE_CMD(x) (static_cast<uint8_t>(x))
#define START_CHAR 0x41
#define STARTUP_CMD 0x01
#define MAX_DATA_LEN 16
#define MAX_PARITY_BYTES 2 // equal to MAX_DATA_LEN / 8 rounded up

#define ACK_CODE 0x01
#define NACK_CODE 0x02

typedef struct Command_t {
    bool processed = false;
    uint8_t start = START_CHAR;
    uint8_t cmd;
    uint8_t dataLen;
    uint8_t *data;
    uint8_t returnedDataLen;
    uint8_t *returnedData;

    void waitUntilProcessed() {
        while (!processed) {
            pros::delay(1);
        }
        return;
    }
} Command_t;


namespace commands {
    enum class Command {
        TEST = 0x99,
        ODOM_CALIBRATE = 0x01,
        SET_X = 0x11,
        SET_Y = 0x12,
        SET_HEADING = 0x13,
        GET_POSE = 0x14,
        GET_RAW = 0x15,
        IMU_CALIBRATE = 0x31,
    };


    static uint8_t testCommandBuffer[2] = {};
    static uint8_t testData[6] = "HELLO";
    static auto TEST_CMD = Command_t{
            .cmd = MAKE_CMD(Command::TEST),
            .dataLen = 5,
            .data = testData,
            .returnedDataLen = 2,
            .returnedData = testCommandBuffer
    };


    static std::unordered_map<Command, Command_t> commandsMap = {
            {Command::TEST, TEST_CMD},
    };
};


#endif //COMMSTEST_COMMAND_H
