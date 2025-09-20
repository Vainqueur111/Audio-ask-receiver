// ask_receiver.pde
// -*- mode: C++ -*-
// Simple example of how to use RadioHead to receive messages
// with a simple ASK transmitter in a very simple way.
// Implements a simplex (one-way) receiver with an Rx-B1 module
// Tested on Arduino Mega, Duemilanova, Uno, Due, Teensy, ESP-12

#include <RH_ASK.h>
#ifdef RH_HAVE_HARDWARE_SPI
#include <SPI.h> // Not actually used but needed to compile
#endif
#define SPEAKER_PIN 3  // Speaker connected to digital pin 9
//RH_ASK driver;
RH_ASK driver(2000, 4, 5, 0); // ESP8266 or ESP32: do not use pin 11 or 2
// RH_ASK driver(2000, 3, 4, 0); // ATTiny, RX on D3 (pin 2 on attiny85) TX on D4 (pin 3 on attiny85), 
// RH_ASK driver(2000, PD14, PD13, 0); STM32F4 Discovery: see tx and rx on Orange and Red LEDS

void setup()
{
    Serial.begin(9600);	  // Debugging only
    if (!driver.init()){
         Serial.println("init failed");
         while(1);
    }
          pinMode(SPEAKER_PIN, OUTPUT);
}
void loop()
{
    uint8_t buf[1];
    uint8_t buflen = sizeof(buf);

    if (driver.recv(buf, &buflen)) // // If a message is received
    {
       int audio_signal = buf[0];  // Convert received byte to signal
      Serial.print("Received: ");
      Serial.println();
  analogWrite(SPEAKER_PIN, audio_signal);  // Output PWM signal to speaker
    }
}
