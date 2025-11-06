# LED Strip

https://youtube.com/shorts/V7wl8Mq_v3s

## Hardware

![hardware connections](hardware.jpg)

The LED strip goes in a loop because there is a power loss, the wires of the
led strip are very thin and act as a resistance, In the end we don't have 5V
anymore. We put the 5V at the end of the led strip too.

- Teensy functions as a feature extractor, it performs music information
retrieval (MIR)
- ESP32 functions as a LED strip controller

## Serial protocol

Two types of packets (Packets separation: "\n"):
- Features (sent regularly): "$x_0$, $x_1$, $x_2$, ..., $x_k$"
- Events (sent occasionally): "Event:$id$,$e_0$,$e_1$,...,$e_l$"

## Teensy calculations

Uses Audio.h library.

![sound connections](sound_connections.jpg)

![analyzer](analyzer.jpg)

## ESP32 LED controller

Uses FastLED.h, WiFi.h and WebServer.h libraries

![class diagram](ESP32_class_diagram.png)

- Max 330 limitedEffects (FIFO)
- FxEngine adds all the effects
- FastLED library not used at its best potential