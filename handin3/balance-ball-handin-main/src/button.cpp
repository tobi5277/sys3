#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <thread>
#include <iostream>
#include "broker.hpp"
#include "button.hpp"

Button::Button(std::string path_name, int gpio) : gpio(gpio), isActive(false), fd(-1)
{
    /*
     * TODO: 
     * Request GPIO Inputs
     * - Open gpio device
     */

    //extra init added to isActive and fd for more robust code

    fd = open(path_name.c_str(), O_RDONLY);
    if (fd == -1){
        perror("open() failed");
        return;
    }

    isActive = true;
}

Button::~Button()
{
    isActive = false;
    /*
     * Close File descriptors
     */
    //check for valid fd before closing
    if (fd >= 0){
    close(fd);
    }
}

void Button::ButtonThread()
{
    char buf[16];
    while (isActive)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));

        ssize_t bytesRead = read(fd, buf, sizeof(buf));
        if (bytesRead < 0){
            perror("read() failed");
        };

        //checks if read() got a valid value of 0 or 1 and then create and publish message
        if (bytesRead >= 1 && (buf[0] == '0' || buf[0] == '1')){

        //converts char from buffer to int by substracting the byte value of '0'. fancy c++ tricks I guess
        int value = buf[0] - '0';

        //create new message
        auto msg = std::make_unique<Message>("btn", Message::encodeButtonData(gpio, value));
        
        //publish messeage by using getInstance of the broker object and calling publish() on that object
        Broker::getInstance().publish(std::move(msg));
        
        }    

    }
}
