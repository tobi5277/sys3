#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <thread>
#include <iostream>
#include "broker.hpp"
#include "led.hpp"

Led::Led(std::string path_name){
    fd = open(path_name.c_str(), O_WRONLY);
    if (fd == -1){
        perror("open() failed");
        return;
    }
}

Led::~Led(){
    //check for valid fd before closing
    if (fd >= 0){
    close(fd);
    }
}

void Led::handleMessage(const Message &msg) {
    if (msg.data == "1") {
        on();
    }
    else {
        off();
    }
}

void Led::onMessage(const Message &msg) {
    if (msg.topic == "boundary") {
        handleMessage(msg);
    }
}

void Led::on() {
    const char value = '1';
    if (write(fd, &value, 1) == -1) {
        perror("LED write failed");
    }
}

void Led::off() {
    const char value = '0';
    if (write(fd, &value, 1) == -1) {
        perror("LED write failed");
    }
}