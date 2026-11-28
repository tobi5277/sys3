#include <thread>
#include <iostream>
#include "display.hpp"
#include "bitmaps.hpp"
#include "message.hpp"
#include "broker.hpp"
#include "game_control.hpp"
#include "game_state.hpp"


static const int ballCenterPosX = 64;
static const int ballCenterPosY = 16;

GameControl::GameControl(Display& display) : display(&display) {
    gameState.ball_x = ballCenterPosX;
    gameState.ball_y = ballCenterPosY;
    gameState.score = 0;
    display.drawDisplay(gameState);
}

void GameControl::handleAccelerometer(const std::string& data) {
    const int speed = 2;
    double x, y, z;

    /*
     * TODO:
     * Decode the message data
     * Update gameState ball_x, ball_y according to accl values
     * Update gameState.score according to accl values
     * Draw display
     * Activity 5: publish 'boundary' messsage if ball out of screen
     */
    //decode the message
    Message::decodeAccelerometerData(data, &x, &y, &z);

    //variable used for calibrating the accel.
    static bool calibrated = false;
    static double xOffset = 0.0;
    static double yOffset = 0.0;

    //make sure to keep the sensor level!
    if (!calibrated) {
        xOffset = x;
        yOffset = y;
        calibrated = true;
        return;
    }

    x -= xOffset;
    y -= yOffset;

    //set hysteresis
    const double hys = 0.15;

    //update ball pos
    if (y > hys)  gameState.ball_x -= speed; // tilt left
    if (y < -hys) gameState.ball_x += speed; // tilt right
    if (x > hys)  gameState.ball_y -= speed; // tilt forward
    if (x < -hys) gameState.ball_y += speed; // tilt backward

    //update score
    gameState.score += (std::abs(x) + std::abs(y))*100;

    //display new pos
    display->drawDisplay(gameState);

    bool ball_inside = false;
    static bool last_ball_pos = false;

    //check if the ball is inside or outside of boundary
    if (gameState.ball_x < 0 || gameState.ball_x > 127 || gameState.ball_y < 0 || gameState.ball_y > 31){
        ball_inside = false;
    }
    else {
        ball_inside = true;
    }

    //send boundary message only if status of ball has changed
    if (last_ball_pos != ball_inside){
        if (ball_inside) {
            auto msg = std::make_unique<Message>("boundary", "0");
            Broker::getInstance().publish(std::move(msg));
        }
        else {
            auto msg = std::make_unique<Message>("boundary", "1");
            Broker::getInstance().publish(std::move(msg));
        }

        last_ball_pos = ball_inside;
    }    
        

}

void GameControl::handleButton(const std::string& data) {
    int gpio, value;

    Message::decodeButtonData(data, &gpio, &value);
    if (value == 0) 
    {
        std::cout << "RESET" << std::endl;
        /*
         * TODO:
         * Center ball
         * Reset score
         */
        gameState.ball_x = ballCenterPosX;
        gameState.ball_y = ballCenterPosY;
        gameState.score = 0;
        display->drawDisplay(gameState);
    }
}

/*
* TODO:
* Create handler for 'boundary' messages
* Subtract score by 1000 if the data value is "1"
*/
void GameControl::handleBoundary(const std::string& data){
    if (data == "1"){
        gameState.score -= 1000;
    }
}



void GameControl::onMessage(const Message& msg){

    if (msg.topic.compare("btn") == 0){
        handleButton(msg.data);
    }

    else if (msg.topic == "accl") {
        handleAccelerometer(msg.data);
    }

    else if (msg.topic == "boundary") {
        handleBoundary(msg.data);
    }
}