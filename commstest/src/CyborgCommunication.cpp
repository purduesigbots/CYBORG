//
// Created by Rocky Chen on 2024/3/6.
//

#include "../include/CyborgCommunication.hpp"

namespace cyborg {
    Cyborg::Cyborg(int serialPort) : serial(std::make_unique<pros::Serial>(serialPort, 115200)) {
        this->task();
        mutex.give();
    }

    bool Cyborg::checkACK(uint8_t ack) const {
        printf("%x\n", ack);
        return ack == ACK_CODE;
    }

    void Cyborg::runCommand(std::shared_ptr<Command_t> cmd) { //not async
//        serial->flush();
        serial->write(&cmd->start, sizeof cmd->start);
        serial->write(&cmd->cmd, 1);
        printf("sent cmd\n");
        serial->write(&cmd->dataLen, 1);
        printf("sent datalen\n");

        while (serial->get_read_avail() <= 0) {
//            auto start = pros::micros();
//            while (pros::micros() - start <= 5) {} //stupid shit
            pros::delay(0);
        }

        uint8_t ACK;
        serial->read(&ACK, sizeof ACK);
        if (!checkACK(ACK)) {
            printf("ACK check not passed\n");
            return;
        }
        printf("ACK check passed\n");

        if (cmd->dataLen != 0) {
            printf("Sending..\n");
            serial->write(cmd->data, cmd->dataLen);
        }

        if (cmd->returnedDataLen != 0) {
            while (serial->get_read_avail() < cmd->returnedDataLen) {
                pros::delay(0);
            }
            printf("GOT it\n");
            serial->read(cmd->returnedData, cmd->returnedDataLen);
//            printf("%.*s\n", cmd.returnedDataLen, cmd.returnedData);
        }
        cmd.reset();
    }

    void Cyborg::task() {
        pros::Task running_t([&] {
            while (true) {
                mutex.take();
                if (!this->cmdQueue.empty()) {
                    auto cmd = this->cmdQueue.front();
                    printf("%p\n", &cmd);
                    this->runCommand(cmd);
                    printf("%.*s\n", cmd->returnedDataLen, cmd->returnedData);
                    printf("%p\n", &cmd);
//                    commands::commandsMap.at(cmd->cmd).returnedDataLen = cmd->returnedDataLen;
                    this->cmdQueue.pop_front();
                }
                mutex.give();
                pros::delay(0);
            }
        }, TASK_PRIORITY_MIN + 2); // same as lvgl task
    }

    void Cyborg::addCommandToQueue(std::shared_ptr<Command_t> cmd) {
        pros::Task add([this, cmd] {
                           mutex.take();
                           printf("%p\n", &cmd);
                           this->cmdQueue.push_back(cmd);
                           mutex.give();
                       }
        );
    }

    std::shared_ptr<Command_t> Cyborg::addCommand(commands::Command cmd) {
        auto command = std::make_shared<Command_t>(commands::commandsMap.at(cmd));
        addCommandToQueue(command);
        return command;
    }

    void Cyborg::send(uint8_t *c) {
        serial->write(c, sizeof(*c));
    }


} // Cyborg

