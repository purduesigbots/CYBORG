#pragma once

#include <memory>
#include <unordered_map>
#include <memory>
#include "pros/serial.hpp"
#include "pros/adi.hpp"
#include "Command.h"
#include <unistd.h>
#include <queue>


namespace cyborg {
    class Cyborg {
    private:
        std::unique_ptr<pros::Serial> serial;
        std::deque<std::shared_ptr<Command_t>> cmdQueue;
        pros::Mutex mutex;

        inline bool checkACK(uint8_t ack) const;

        void addCommandToQueue(std::shared_ptr<Command_t> cmd);

        void runCommand(std::shared_ptr<Command_t> cmd);

    public:
        void send(uint8_t *c);

        explicit Cyborg(int serialPort);

        void task();

        [[nodiscard("Return buffer, shared_ptr<Command_t>")]]std::shared_ptr<Command_t>
        addCommand(commands::Command cmd);

        [[nodiscard("Return buffer, shared_ptr<Command_t>")]]std::shared_ptr<Command_t>
        addCommand(Command_t cmd);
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

