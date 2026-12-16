#ifndef TCP_CLIENT_H
#define TCP_CLIENT_H

#include <stdbool.h>

// Structure for passing received data from the TCP thread to the App thread
typedef struct {
    char data[256];
} RxMessage;

void tcpInit();
bool tcpGetMsg(RxMessage& msg);

#endif
