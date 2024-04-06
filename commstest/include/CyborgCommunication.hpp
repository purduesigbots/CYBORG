#pragma once

#include <memory>
#include <unordered_map>
#include <atomic>
#include "pros/serial.hpp"
#include "pros/adi.hpp"
#include <unistd.h>
#include <queue>

#define START_CHAR 0x41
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
        uint8_t* data;
        uint8_t returnedDataLen;
        uint8_t* returnedData; //len = sizeof array / sizeof array[0]
    } Command_t;

    namespace commands {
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
            GET_POSE = 0x14,
            GET_RAW = 0x15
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
    private:
        std::unique_ptr<pros::Serial> serial;
        std::queue<Command_t> cmdQueue;
        pros::Mutex mutex;

        inline bool checkACK(uint8_t ack) const;

        void runCommand(Command_t &cmd);

    public:
        void send(uint8_t *c);

        explicit Cyborg(int serialPort);

        void task();

        void addCommand(Command_t &cmd);

        void invertData(uint8_t* data);
    };

    // make command -> add command -> run command -> user buf ptr
    // auto data = this->parseDatas(cyborg->addCommand(this->makeCommand(enum)));

    class BionicsModule { // modules interface
    public:
        static void cyborgInit(std::shared_ptr<Cyborg> cy) {
            static auto _ = [&cy]() {
                mainCyborg = std::move(cy);
                return 0;
            };
        }

    protected:

        static std::shared_ptr<Cyborg> mainCyborg;

        BionicsModule() = default;

        virtual void parseDatas(uint8_t *returnedData) = 0;

        [[nodiscard("Catch command ptr with auto.")]] virtual std::shared_ptr<Command_t> makeCommand() = 0;
    };
} // Cyborg

