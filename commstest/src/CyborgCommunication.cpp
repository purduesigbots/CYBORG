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

    void Cyborg::runCommand(Command_t cmd) {
        serial->flush();
        serial->write(&cmd.start, 1);
        serial->write(&cmd.cmd, 1);
        serial->write(&cmd.dataLen, 1);

        while (serial->get_read_avail() < 1) {
            usleep(5);
        }

        uint8_t ACK;
        serial->read(&ACK, 1);
        if (!checkACK(ACK)) return;

        serial->write(cmd.data, cmd.dataLen);


        while (serial->get_read_avail() < cmd.returnedDataLen) {
            usleep(5);
        }
        serial->read(cmd.returnedData, cmd.returnedDataLen);
    }

} // Cyborg

