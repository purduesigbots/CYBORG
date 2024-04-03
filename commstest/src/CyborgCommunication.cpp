//
// Created by Rocky Chen on 2024/3/6.
//

#include "../include/CyborgCommunication.hpp"

namespace cyborg {
    Cyborg::Cyborg(int serialPort) : serial(std::make_unique<pros::Serial>(serialPort)) {

    }

    bool Cyborg::checkACK(uint8_t ack) const {
        return ack == ACK_CODE;
    }

    void Cyborg::runCommand(std::shared_ptr<Command_t> cmd) { //not async
        serial->flush();
        serial->write(&cmd->start, 1);
        serial->write(&cmd->cmd, 1);
        serial->write(&cmd->dataLen, 1);

        while (serial->get_read_avail() < 1) {
//            auto start = pros::micros();
//            while (pros::micros() - start <= 5) {} //stupid shit
            pros::delay(0);
        }

        uint8_t ACK;
        serial->read(&ACK, 1);
        if (!checkACK(ACK)) return;

        serial->write(cmd->data, cmd->dataLen);


        while (serial->get_read_avail() < cmd->returnedDataLen) {
//            auto start = pros::micros();
//            while (pros::micros() - start <= 5) {} //stupid shit
            pros::delay(0);
        }
        serial->read(cmd->returnedData, cmd->returnedDataLen);
    }

    void Cyborg::task() {
        pros::Task running_t([this] {
            while (true) {
                mutex.lock();
                if (!this->cmdQueue.empty()) {
                    auto cmd = this->cmdQueue.front();
                    this->runCommand(cmd);
                    this->cmdQueue.pop();
                }
                mutex.unlock();
            }
        }, TASK_PRIORITY_MIN + 2); // same as lvgl task
    }

    void Cyborg::addCommand(std::shared_ptr<Command_t> cmd) {
        mutex.lock();
        this->cmdQueue.push(cmd);
        mutex.unlock();
    }

} // Cyborg

