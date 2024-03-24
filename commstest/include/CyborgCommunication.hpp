#pragma once

#include <memory>
#include <unordered_map>
#include <atomic>
#include "pros/serial.hpp"
#include "pros/adi.hpp"
#include <unistd.h>

#define START_CHAR 'A'
#define STARTUP_CMD 0x01
#define MAX_DATA_LEN 16
#define MAX_PARITY_BYTES 2 // equal to MAX_DATA_LEN / 8 rounded up

#define ACK_CODE 0x01
#define NACK_CODE 0x02


namespace cyborg {
    typedef struct Command_t {
        uint8_t start = START_CHAR;
        uint8_t cmd;
        uint8_t dataLen;
        uint8_t *data;
        uint8_t returnedDataLen;
        uint8_t *returnedData; //len = sizeof array / sizeof array[0]
    } Command_t;

    namespace Commands {
        /**
         * 0: Calibrate or init, ex: calibrate odom
         * 1: Set, ex: SET_X, SET_Y...
         * 2: Get, ex: GET_X
         */
        enum class ODOM_MODULE {
            CALIBRATE = 0x01,
            SET_X = 0x11,
            SET_Y = 0x12,
            SET_HEADING = 0x13,
            GET_
        };
        /**
        * : Calibrate or init, ex: calibrate odom
        * 4: Set, ex: SET_X, SET_Y...
        * 5: Get, ex: GET_X
        */
        enum class IMU {
            CALIBRATE = 0x31,
        };


    };

    class Cyborg {
    public:

//        std::unordered_map<Commands, uint8_t> CmdMap = {
//                {Commands::CALIBRATE, 0x01},
//                {Commands::SET_X, 0x11},
//                {Commands::SET_Y, 0x12}.
//                { Commands:: }
//        };


    private:
        std::unique_ptr<pros::Serial> serial;
        inline bool checkACK(uint8_t ack) const;
    public:
        Cyborg(int serialPort);

        void runCommand(Command_t cmd);
    };
} // Cyborg

