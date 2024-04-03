#define START_CHAR 'A'
#define MAX_DATA_LEN 16
#define ACK_CODE 0x01
#define NACK_INVALID_CMD 0x02
#define NACK_INVALID_DATALEN 0x03


typedef struct HandshakeCallback {
  void (*function)(char* line);
} HandshakeCallback_s_t;

typedef struct HandshakeProtocol {
  char cmd;
  HandshakeCallback_s_t callback;
  uint8_t datalen;
} HandshakeProtocol_s_t;

#define COMMANDS_LEN 1
HandshakeProtocol_s_t commands[COMMANDS_LEN] = {

};