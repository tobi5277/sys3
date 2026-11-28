#include <cstdint>
#include <cstring>
#include <thread>
#include <iostream>
#include <algorithm>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include "broker.hpp"
#include "accelerometer.hpp"

// Initialize SPI bus
void Accelerometer::initSPI(std::string path_name) {
    /*
     * TODO: See exercise text
     */
    fd = open(path_name.c_str(), O_RDONLY);
    if (fd == -1){
        perror("open() failed");
        return;
    }
}

// Read from register
int Accelerometer::readReg(uint8_t reg, uint8_t nbytes) {
    /*
     * TODO: See exercise text
     */
    if (nbytes > MAXBUFSIZE){
        return -1;
    }

    uint8_t buf[nbytes+1] = {0}; 
    buf[0] = reg | (1<<7); //address of the BMI160 register to read from with the READ bit set to 1.

    //initialize SPI
    tx[0].tx_buf = (__u64)buf;
    tx[0].rx_buf = (__u64)buf;
    tx[0].len = (__u32)nbytes + 1;
    tx[0].cs_change = 0;
    tx[0].delay_usecs = 0;
    tx[0].speed_hz = SPI_SPEED;
    tx[0].bits_per_word = SPI_BITS_PER_WORD;

    //start SPI data transfer
    if (ioctl(fd, SPI_IOC_MESSAGE(1), &tx[0]) < 0){
        perror("ioctl() failed");
        close(fd);
        return -1;
    }

    for (int i = 0; i < nbytes; ++i){
        buffer[i] = buf[i+1];
    }

    return 0; // Update this line also!!
}

// Write to register
int Accelerometer::writeReg(uint8_t reg, uint8_t data) {
    /*
     * TODO: See exercise text
     */
    uint8_t buf[2] = {0};
    buf[0] = reg & ~(1<<7); //address of the BMI160 register to write from with the READ bit set to 0.
    buf[1] = data; //the data byte to write to BMI160 register

    //initialize SPI
    tx[0].tx_buf = (__u64)buf;
    tx[0].rx_buf = (__u64)buf;
    tx[0].len = (__u32)sizeof(buf);
    tx[0].cs_change = 0;
    tx[0].delay_usecs = 0;
    tx[0].speed_hz = SPI_SPEED;
    tx[0].bits_per_word = SPI_BITS_PER_WORD;

     //start SPI data transfer
    if (ioctl(fd, SPI_IOC_MESSAGE(1), &tx[0]) < 0){
        perror("ioctl() failed");
        close(fd);
        return -1;
    }

    return 0; // Update this line also!!
}

//Turn on accelerometer
void Accelerometer::startAccel(void) {
    /*
     * TODO: See exercise text
     */
    memset(&tx,0,sizeof(tx));
    memset(&buffer,0,sizeof(buffer));

    if (writeReg(BMI160_CMD_REG, 0x11) < 0){
        perror("writeReg() failed");
        return;
    }

    usleep(10000);

}

// Check if accelerometer data is available
bool Accelerometer::isAccelDataAvailable(void) {
    /*
     * TODO: See exercise text
     */
    memset(&tx,0,sizeof(tx));
    memset(&buffer,0,sizeof(buffer));

    if (readReg(BMI160_STATUS_REG, 1) < 0){
        perror("readReg() failed");
        return false;
    }

    if (buffer[0] & 0x80){
        return true;
    }
    
    return false; // Update this line also!!
}

// Read accelerometer data (6 bytes)
void Accelerometer::readAccel(void) {
    /*
     * TODO: See exercise text
     */

    memset(&tx,0,sizeof(tx));
    memset(&buffer,0,sizeof(buffer));

    if (readReg(BMI160_ACCEL_REG, 6) < 0){
        perror("readReg() failed");
    }
    
    return;
}

Accelerometer::Accelerometer(std::string path_name)
{
    /* 
     * TODO:
     * `initSPI` and `startAccel`
     */
    initSPI(path_name);
    startAccel();
    
    isActive = true;
}

Accelerometer::~Accelerometer()
{
    isActive = false;
    /*
     * TODO:
     * Close File descriptors
     */
    //check for valid fd before closing
    if (fd >= 0){
    close(fd);
    }
}

void Accelerometer::accelerometerThread()
{
    char buf[16];
    while (isActive)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        // Check if Accelerometer data is available
        // in while loop. Sleep for 100 
        // microseconds, if not
        while ( !isAccelDataAvailable() ) 
        {
        std::this_thread::sleep_for(std::chrono::microseconds(100));
        }
       
        // Read acceleration
        readAccel();

        // Convert to doubles (x,y,z)
        double ax = (double)(((int16_t)(buffer[1] << 8 | buffer[0])) / BMI160_ACCEL_SENS);
        double ay = (double)(((int16_t)(buffer[3] << 8 | buffer[2])) / BMI160_ACCEL_SENS);
        double az = (double)(((int16_t)(buffer[5] << 8 | buffer[4])) / BMI160_ACCEL_SENS);
                
        // Encode data and create message
        auto msg = std::make_unique<Message>("accl", Message::encodeAccelerometerData(ax, ay, az));

        //publish messeage by using getInstance of the broker object and calling publish() on that object
        Broker::getInstance().publish(std::move(msg));
    }
}
