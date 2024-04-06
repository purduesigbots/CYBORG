//
// Created by Rocky Chen on 2024/3/6.
//

#include "../include/CyborgCommunication.hpp"

namespace cyborg {
    Cyborg::Cyborg(int serialPort) : serial(std::make_unique<pros::Serial>(serialPort, 115200)) {
        this->task();
        mutex.unlock();
    }

    bool Cyborg::checkACK(uint8_t ack) const {
        printf("%x\n", ack);
        return ack == ACK_CODE;
    }

    void Cyborg::runCommand(Command_t &cmd) { //not async
//        serial->flush();
        serial->write(&cmd.start, sizeof cmd.start);
        serial->write(&cmd.cmd, 1);
        printf("sent cmd\n");
        serial->write(&cmd.dataLen, 1);
        printf("sent datalen\n");

        while (serial->get_read_avail() <= 0) {
//            auto start = pros::micros();
//            while (pros::micros() - start <= 5) {} //stupid shit
            pros::delay(0);
        }

        uint8_t ACK;
        serial->read(&ACK, sizeof ACK);
//        invertData(&ACK);
//        ACK = ~ACK;
        if (!checkACK(ACK)) {
            printf("ACK check not passed\n");
            return;
        }
        printf("ACK check passed\n");

        if (cmd.dataLen != 0) {
            printf("Sending..\n");
            serial->write(cmd.data, cmd.dataLen);
        }

        if (cmd.returnedDataLen != 0) {
            while (serial->get_read_avail() < cmd.returnedDataLen) {
                printf("%ld\n", serial->get_read_avail());
                pros::delay(1);
            }
            printf("GOT it\n");
            serial->read(cmd.returnedData, cmd.returnedDataLen);
//            printf("%s", cmd.returnedData);
//            invertData(cmd.returnedData);
            printf("%.*s\n", cmd.returnedDataLen, cmd.returnedData);
        }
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
                pros::delay(0);
            }
        }, TASK_PRIORITY_MIN + 2); // same as lvgl task
    }

    void Cyborg::addCommand(Command_t &cmd) {
        pros::Task add([this, &cmd] {
                           mutex.lock();
                           this->cmdQueue.push(cmd);
                           mutex.unlock();
                       }
        );
    }

    void Cyborg::send(uint8_t *c) {
        serial->write(c, sizeof(*c));
    }

    void Cyborg::invertData(uint8_t *data) {
        if(data == nullptr) {
            return;
        }
        for(int i = 0; i < sizeof(*data); i++) {
            data[i] = ~data[i];
        }
    }

} // Cyborg

