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

    inline void waitUntilProcessed() const {
        while (!processed) {
            pros::delay(1);
        }
    }
} Command_t;


namespace commands {
    enum class Command {
        TEST = 0x99,
        ODOM_CALIBRATE = 0x01,
        ODOM_RESET = 0x02,

        ODOM_GET_POS = 0x10,
        ODOM_SET_X = 0x11,
        ODOM_SET_Y = 0x12,
        ODOM_SET_HEADING = 0x13
    };


    static uint8_t testCommandBuffer[2] = {};
    static uint8_t testData[6] = "HELLO";
    static Command_t TEST_CMD = {
            .cmd = MAKE_CMD(Command::TEST),
            .dataLen = 5,
            .data = testData,
            .returnedDataLen = 2,
            .returnedData = testCommandBuffer
    };

    static uint8_t odomCalibrateCommandBuffer[6] = {};
    static Command_t ODOM_CALIBRATE_CMD = {
            .cmd = MAKE_CMD(Command::ODOM_CALIBRATE),
            .returnedDataLen = 5,
            .returnedData = odomCalibrateCommandBuffer
    };

    static uint8_t odomPosBuffer[13] = {};
    static Command_t ODOM_GET_POS_CMD = {
            .cmd = MAKE_CMD(Command::ODOM_GET_POS),
            .returnedDataLen = 12,
            .returnedData = odomPosBuffer
    };

    static Command_t ODOM_RESET_CMD = {
            .cmd = MAKE_CMD(Command::ODOM_RESET),
            .dataLen = 0,
            .returnedDataLen = 0
    };

    static Command_t ODOM_SET_X_CMD = {
            .cmd = MAKE_CMD(Command::ODOM_SET_X),
            .dataLen = 4, //float
            .returnedDataLen = 0
    };

    static Command_t ODOM_SET_Y_CMD = {
            .cmd = MAKE_CMD(Command::ODOM_SET_Y),
            .dataLen = 4, //float
            .returnedDataLen = 0
    };

    static Command_t ODOM_SET_HEADING_CMD = {
            .cmd = MAKE_CMD(Command::ODOM_SET_HEADING),
            .dataLen = 4, //float
            .returnedDataLen = 0
    };


    static std::unordered_map<Command, Command_t> commandsMap = {
            {Command::TEST, TEST_CMD},
            {Command::ODOM_GET_POS, ODOM_GET_POS_CMD},
            {Command::ODOM_RESET, ODOM_RESET_CMD},
            {Command::ODOM_SET_X, ODOM_SET_X_CMD},
            {Command::ODOM_SET_Y, ODOM_SET_Y_CMD},
            {Command::ODOM_SET_HEADING, ODOM_SET_HEADING_CMD}
    };
};


#endif //COMMSTEST_COMMAND_H
