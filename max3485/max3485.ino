#define RETRIES 3
#define RESENDS 2

#define RX_TOO_SHORT 1
#define RX_TOO_LONG 2
#define RX_INVALID_DATALEN 4
#define RX_INVALID_CMD 5

#define START_CHAR 'A'
#define STARTUP_CMD 0x01
#define MAX_DATA_LEN 16
#define MAX_PARITY_BYTES 2 // equal to MAX_DATA_LEN / 8 rounded up

#define ACK_CODE 0x01
#define NACK_CODE 0x02

uint8_t errno = 0;
uint8_t datalen_verification = 1;
bool waiting_for_startup = true;


typedef struct HandshakeCallback {
  void (*function)(char* line);
} HandshakeCallback_s_t;

typedef struct HandshakeProtocol {
  char cmd;
  HandshakeCallback_s_t callback;
  uint8_t datalen;
} HandshakeProtocol_s_t;



typedef struct OdomPose {
  double x;
  double y;
  double h;
} OdomPose_s_t;

OdomPose_s_t globalpose = {
  .x = 0,
  .y = 0,
  .h = 0
};



void writeOutStr(String msg) {
  digitalWrite(2, LOW); // transmit mode
  Serial3.print(msg);
  digitalWrite(2, HIGH); // receive mode
}

void writeOutChar(uint8_t* msg, int len) {
  digitalWrite(2, LOW); // transmit mode
  for (int i = 0; i < len; i++) {
    Serial3.write(msg[i]);
  }
  digitalWrite(2, HIGH); // receive mode
}

void ackornack(uint8_t code) {
  digitalWrite(2, LOW); // transmit mode
  Serial3.write(code);
  digitalWrite(2, HIGH); // receive mode
}


/*

Command: Startup
Description: This command is sent by the brain to the teensy 4.0 to tell it to reset the global odom variables. 
  This must be the first command sent to the teensy 4.0, as it signifies that we are in user code and have the
  port claimed as a communication port. If the teensy 4.0 receives any other command before this one, it will
  ignore it and wait for the startup command.

Code: 0x01
Data: 0 bytes

Example Packet:
[   start  ][ cmd][len ]{data}
[START_CHAR][0x01][0x00]  // resets the global odom variables

*/

int startup_cb(char* line) {
  // reset the global odom variables
  globalpose.x = 0;
  globalpose.y = 0;
  globalpose.h = 0;

  waiting_for_startup = false;
}

HandshakeProtocol_s_t startuphandshake = {
  .cmd = STARTUP_CMD,
  .callback = {
    .function = startup_cb
  },
  .datalen = 0 // we expect 2 bytes of data (endchar and endchar)
};



/*

Command: Set Datalen verification
Description: This command determines whether or not datalen verification is enabled. 
  If it is enabled, the datalen will be read from the packet and compared to the expected datalen. 
  If not, datalen is set to the expected datalen (the brain does not need to send the datalen)

Code: 0x02
Data: 1 byte
  0: datalen verification is disabled
  other value: datalen verification is enabled

Example Packet:
[   start  ][ cmd][len ]{data}

[START_CHAR][0x02][0x01][0x99]  // enables datalen verification

[START_CHAR][0x02][0x01][0x00]  // disables datalen verification
*/
int set_datalen_verification(char* line) {
  datalen_verification = line[0];
}

HandshakeProtocol_s_t set_datalen_verification_handshake = {
  .cmd = 0x02,
  .callback = {
    .function = set_datalen_verification
  },
  .datalen = 1
}


/* 

Store all of the handshakes in an array

*/
HandshakeProtocol_s_t handshakes[] = {
  startuphandshake
};

int handshake_count = 0;
void setup() {
  // put your setup code here, to run once:

  Serial.begin(9600);
  // setup pins for MAX3485. we need UART as well as a pin to select between sending and receiving, as RS485 is half duplex

  // make a new Serial 3
  Serial3.begin(9600);

  // make a select pin
  pinMode(2, OUTPUT); // low is transmit mode, high is receive mode
  digitalWrite(2, HIGH); // start in receive mode

  handshake_count = sizeof(handshakes)/sizeof(handshakes[0]);
}

/*
function: waitReadChar
description: waits for a character to be available on the serial port, and then reads it
arguments:
  int timeout: the maximum time to wait for a character to be available (in milliseconds)
  float interval: the time to wait between checking if a character is available (in milliseconds)
returns: the character that was read

*/
char waitReadChar(int timeout=0, float interval=0.002) {
  double tm = 0;
  while(Serial3.available() == 0 && timeout && (interval)*(tm++) < timeout) delay(interval);    // delay 2 micros
  return Serial3.read();
}



char DATABUFFER[MAX_DATA_LEN];
char PARITYBUFFER[MAX_PARITY_BYTES];
void loop() {
  /*
  
  Currently if there is a bad byte, we just call 'return',
  which restarts the loop from looking for the start char.

  This is not ideal, as the brain will still be sending the
  rest of the packet, and a start char + cmd + datalen (however unlikely)
  could be parsed during the data section of the packet and read as a command. 
  This would throw stuff off for at least one packet, could change settings, etc.

  In an ideal world, we would be able to notify the brain when there is an error, 
  and it would stop sending the packet, then both sides would restart the handshake together.

  However, in our case, the brain uses RS485 which is half duplex. While the brain is
  sending the packet, it cannot receive any data, meaning it cannot hear the notification.

  There are 2 options for how to approach this:
  1. We use an adi port to send a bit to the brain's adi port telling it that there was an error. 
  the brain will stop sending once it reads this.
  Benefits: It is electrically safe, we can make sure no signals interfere with each other.
  Problem: The brain can only read adi ports every 10ms, so it would take time before the brain stops sending.
  The protocol would then be, in the event that a bad byte is received:
    Teensy 4.0 side:
    1) send a bit to the brain's adi port
    2) wait 10ms
    3) restart loop and wait for start character
    Brain side:
    1) check for the bit every 10ms
    2) if the bit is received, stop sending the packet
    3) wait 10ms
    4) send the packet again
  At best case, this results in a 10ms delay. at worst case, 19.9999ms delay. that is 115 bytes or 230 bytes of information
  that could be sent in that time. This is not ideal.

  2. If a bad byte is received, teensy will switch the communicator to transmit mode (even while the brain is sending)
  and spam the brain and pray.

  The protocol would then be, in the event that a bad byte is received:
    Teensy 4.0 side:
    1) switch to transmit mode
    2) send NACK byte for ((max message bytes)*(seconds per byte)) seconds
    3) switch to receive mode
    4) restart loop and wait for start character

    Brain side:
    1) finish sending packet (idk what will happen if both sides are driving the comms line)
    2) it reads that there was a NACK
    3) it delays for ((max message bytes)*(seconds per byte)) seconds 
       (at 11.5 bytes per ms, max message of 15 bytes, it will only be 1.3ms)
    4) it then tries to resend the packet 

  Also, we need to add something where the brain needs to know if it was data loss or if the packet it has is bad
  Something along the lines of if a packet is denied 3 times, try a new packet.
  
  */


  
  // packet structure:
  // [name: length in bytes]
  // [start:1] [cmd:1] [datalen:1] [data:datalen]

  /*
  GET THE START CHARACTER
  */
  char start = waitReadChar();
  if(start != START_CHAR) return; // if the startchar is not the same as the one we expect, return (so we can wait for the real startchar)

  
  /*
  FIND THE HANDSHAKE FOR THE COMMAND IF IT EXISTS
  */
  //bool run_cmd = true;
  char cmd = waitReadChar();
  if(waiting_for_startup && cmd != STARTUP_CMD) return; // if we are waiting for the startup command, and we get a different command, return
  HandshakeProtocol_s_t* handshake = NULL;
  for(int i = 0; i < handshake_count; i++) {
    if(handshakes[i].cmd == cmd) {
      handshake = &handshakes[i];
      break;
    }
  }
  if(handshake == NULL) {
    // send the NACK byte
    writeOutChar(NACK_CODE, 1);
    return; // if we dont have a handshake for this command, return
  } else {
    // send the ACK byte
    writeOutChar(ACK_CODE, 1);
  }


  /*
  GET THE LENGTH OF DATA IN THIS COMMAND
  */
  uint8_t datalen = datalen_verification ? waitReadChar() : handshake->datalen;
  // validate that the received datalen is the same as the expected datalen
  if(datalen == handshake->datalen) {
    // no error
    // send the ACK byte
    writeOutChar(ACK_CODE, 1);
  } else {
    // send the NACK byte
    writeOutChar(NACK_CODE, 1);
    return;
  }


  /*
  READ THE DATA
  */
  for(int i = 0; i < datalen; i++) {
    DATABUFFER[i] = waitReadChar();
  }

  /*
   Add something for reading n partity bits. the number of bits is equal to the number of data bytes
   therefore, n_parity_bytes = n_data_bytes / 8 rounded up.
  */
  uint8_t n_parity_bytes = (datalen+7)/8;
  for(int i = 0; i < n_parity_bytes; i++) {
    PARITYBUFFER[i] = waitReadChar();
  }

  // perform the parity check. for example, bit 1 of the parity byte is the parity bit for byte 1 of the data
  for (int i=0; i<datalen; i++) {
    uint8_t parity = PARITYBUFFER[i/8] << i%8 & 0b10000000;
    uint8_t data = DATABUFFER[i];
    uint8_t parity_check = 0;
    // xor the bits of the data and the parity
    for(int j=0; j<8; j++) {
      parity_check ^= data << j & 0b10000000;
    }
    parity_check = parity_check ^ parity;
    if(parity_check != 0) {
      // send the NACK byte
      writeOutChar(NACK_CODE, 1);
      return;
    }
  }

  /*
  CALL THE CALLBACK
  */
  handshake[0].callback.function(DATABUFFER);
  
  
}
