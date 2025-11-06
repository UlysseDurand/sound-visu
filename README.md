# Sound visualizer on a RGB LED strip

From a sound input, we want to animate a LED strip in a pleasant way, matching
with the sound.

The demo-v1 video shows the prototype but the sound was not captured.

There is a youtube short presenting the project: 
https://youtube.com/shorts/V7wl8Mq_v3s

## Principle

The audio input goes through three filters, one lowpass, one bandpass and one
highpass. After each filter we go through an "Analyzer", it takes every 1024 
samples, computes the "Energy" (sum of squared samples), then averages this
energy over 40, if the current energy is higher than 1.7 times this mean energy
over the last 40 energies, then a beat is detected.

When a beat is detected after the lowpass, a slow red light goes through the
led strip
When a beat is detected after the bandpass, a green light goes through the
led strip
When a beat is detected after the highpass, a fast blue light goes through the
led strip

It is controllable through wifi, connect to "ESP32 Hotspot" with "12345678" as
password, and access the control panel at 192.168.4.1.

## File structure

- A prototype which can run on a computer is located in the audiovisu folder.
  It is a Processing sketch.

- The Arduino sketch meant to be uploaded on the teensy is in the SoundVisu
folder. Select Tools > USB Type > Audio on the Arduino IDE.

- The Arduino sketch meant to be uploaded on the teensy is in the espguirlande
folder


## Wiring

- Power the Teensy, ESP32 and LED strip with 5V alimentation
- Connect Serial 1 of Teensy and ESP32 together
- Connect the data pin of the LED strip to the pin 3 of the ESP32