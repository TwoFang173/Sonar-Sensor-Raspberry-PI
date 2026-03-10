/**************************************************************
* Class:: CSC-615-01 Spring 2026
* Name:: Nicholas Blackson
* Student ID:: 923752775
* Github-Name:: TwoFang173
* Project:: Assignment 2 - Tapeless Ruler
*
* File:: assignment2.c
*
* Description:: tapeless ruler simulation using PiGPIO library. Features
* a sonar sensor that measures distance and displays it on the console
* 
**************************************************************/

#include <stdio.h>
#include <pigpio.h>
#include <unistd.h>

// GPIO pin assignments (BCM numbering)
#define TRIGGER 17  // physical pin 11
#define ECHO 27     // physical pin 13
#define RUNTIME 30 // Run the simulation for ~16 seconds

// main
int main(void) {
    // sanity check imports for GPIO
    if (gpioInitialise() < 0) {
        fprintf(stderr, "Failed to initialize PiGPIO library\n");
        return 1;
    }

    // Set TRIGGER and ECHO pins as output and input respectively
    gpioSetMode(TRIGGER, PI_OUTPUT);
    gpioSetMode(ECHO, PI_INPUT);
    // Ensure TRIGGER is low
    gpioWrite(TRIGGER, 0);

    int tracker = 0;

    printf("Starting Tapeless Ruler Simulation (PiGPIO)...\n");

    while(tracker < RUNTIME) { 
        // Send a 10 microsecond pulse to the TRIGGER pin
        gpioWrite(TRIGGER, 1);
        gpioDelay(10); // 10 microseconds
        gpioWrite(TRIGGER, 0);

        // Wait for ECHO pin to go high and record the time
        uint32_t timeout_start = gpioTick();
        while (gpioRead(ECHO) == 0) {
            if (gpioTick() - timeout_start > 1000000) { // 1 second timeout
                printf("Timeout: ECHO pin never went high\n");
                break;
            }
        }
        uint32_t startTime = gpioTick();

        // Wait for ECHO pin to go low and record the time
        timeout_start = gpioTick();
        while (gpioRead(ECHO) == 1) {
            if (gpioTick() - timeout_start > 1000000) { // 1 second timeout
                printf("Timeout: ECHO pin never went low\n");
                break;
            }
        }
        uint32_t endTime = gpioTick();

        // Calculate the duration of the echo pulse in microseconds
        uint32_t duration = endTime - startTime;

        // Calculate distance in centimeters (speed of sound is ~34300 cm/s)
        float distance = (duration / 2.0) * 0.0343;

        // Display the distance on the console
        printf("Distance: %.2f cm\n", distance);

        // Sleep for a short period before the next measurement
        usleep(500000); // .5 seconds

        tracker++;
    }

    // Cleanup
    gpioWrite(TRIGGER, 0);
    gpioWrite(ECHO, 0);

    gpioTerminate();
    printf("Tapeless Ruler Simulation Completed.\n");
    return 0;
}