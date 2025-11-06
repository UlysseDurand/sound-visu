#include <WiFi.h>
#include <WebServer.h>

#include <FastLED.h>

#include "FxEngine.h"
#include "AllerSimple.h"
#include "Meaner.h"
#include "util.h"

#define DATA_PIN    3
#define LED_TYPE    WS2811
#define COLOR_ORDER GRB
#define NUM_LEDS    200
CRGB leds[NUM_LEDS];

#define BRIGHTNESS         255
#define FRAMES_PER_SECOND  120

// Set your AP credentials
const char* ssid = "ESP32_Hotspot";
const char* password = "12345678"; // Minimum 8 characters

WebServer server(80);

typedef std::array<CRGB, NUM_LEDS> led_strip;
typedef std::array<float, 5> event_type;

String inputString = "";      // String to hold incoming data
bool stringComplete = false;  // Whether the string is complete

CRGB thecolor;
Meaner<3> colorSmoother;

FxEngine<NUM_LEDS> fxEngine;

Meaner<220> genMeaner;

// Values that can be changed through HTTP interface
int loopsRed = 255;
int loopsGreen= 255;
int loopsBlue = 255;
float energyMultiplier = 40.0f;
float bpm = 90.0f;

void setup() {
  Serial.begin(115200);
  Serial1.begin(115200, SERIAL_8N1, 16, 17);

  FastLED.addLeds<LED_TYPE,DATA_PIN,COLOR_ORDER>(leds, NUM_LEDS).setCorrection(TypicalLEDStrip);
  FastLED.setBrightness(BRIGHTNESS);

  fxEngine.setLoopsColor(CRGB(loopsRed, loopsGreen, loopsBlue));

  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();

  Serial.print("Hotspot IP: ");
  Serial.println(IP);

  server.on("/", handleRoot);
  server.on("/set", handleSet);

  server.begin();
  Serial.println("HTTP server started on hotspot");
}

void loop() {
  // Handle Serial input
  while (Serial1.available()) {
    char inChar = (char)Serial1.read();
    inputString += inChar;
    if (inChar == '\n') {
      stringComplete = true;
    }
  }

  if (stringComplete) {
    processString(inputString);
    inputString = "";
    stringComplete = false;
  }

  // Handle wifi server
  server.handleClient();

  //EVERY_N_SECONDS(1) fxEngine.handleEvent({1.0f, 0.0f, 0.0f, 0.0f, 0.0f});

  // Displays the effects
  led_strip fxengineLeds = fxEngine.update(millis()/1000.0f);
  for (int i=0; i<NUM_LEDS; i++) {
    leds[i] = thecolor;
    leds[i] += fxengineLeds[i];
  }

  FastLED.show();  
  FastLED.delay(1000/FRAMES_PER_SECOND); 
}

void processString(String input) {
  if (input.charAt(0) == 'E') {
    input = input.substring(6);
    float id = getValue(input, ',', 0);
    float val1;
    float val2;
    float val3;
    float val4;
    event_type the_event = {id, val1, val2, val3, val4};
    fxEngine.handleEvent(the_event);
  }
  else {
    float bpmLP = getValue(input, ',', 0) * 100.0f; 
    float bpmGen = getValue(input, ',', 1) * 100.0f; 
    float genEnergy = getValue(input, ',', 2);
    float brightness = colorSmoother.addValue(genEnergy);
    float energyMean = genMeaner.addValue(genEnergy);
    float intensity = brightness*energyMultiplier;
    thecolor = CRGB(intensity,intensity,intensity);
    fxEngine.setBpm(bpmGen);
    fxEngine.setLoopsBrightness(energyMean * energyMultiplier / 128.0f);
    bpm = bpmGen;
  }
}

// Handle /set page
void handleSet() {
  if (server.hasArg("loopsRed")) {
    loopsRed = server.arg("loopsRed").toInt();
  }
  if (server.hasArg("loopsGreen")) {
    loopsGreen = server.arg("loopsGreen").toInt();
  }
  if (server.hasArg("loopsBlue")) {
    loopsBlue = server.arg("loopsBlue").toInt();
  }
  if (server.hasArg("energyMultiplier")) {
    energyMultiplier = server.arg("energyMultiplier").toFloat();
  }
  String response = "Values updated!<br>";
  fxEngine.setLoopsColor(CRGB(loopsRed, loopsGreen, loopsBlue));
  server.send(200, "text/html", response);
  Serial.println(response);
}

// Handle root page
void handleRoot() {
  String html = R"(
<!DOCTYPE html>
<html>
<body>)";

  html += "Loops Red: <input type='range' id='lr' min='0' max='255' step='1' value='" + String(loopsRed);
  html += "'><span id='lrv'>" + String(loopsRed) + "</span><br>";
  html += "Loops Green: <input type='range' id='lg' min='0' max='255' step='1' value='" + String(loopsGreen);
  html += "'><span id='lgv'>" + String(loopsGreen) + "</span><br>";
  html += "Loops Blue: <input type='range' id='lb' min='0' max='255' step='1' value='" + String(loopsBlue);
  html += "'><span id='lbv'>" + String(loopsBlue) + "</span><br>";

  html += "EnergyMultiplier: <input type='range' id='e' min='0' max='300' step='1' value='";
  html += String(energyMultiplier) + "'><span id='ev'>" + String(energyMultiplier) + "</span><br>";
  html += "BPM: " + String(bpm);

  html += R"(
<script>
let lr=document.getElementById('lr'), lrv=document.getElementById('lrv');
let lg=document.getElementById('lg'), lgv=document.getElementById('lgv');
let lb=document.getElementById('lb'), lbv=document.getElementById('lbv');
let e=document.getElementById('e'), ev=document.getElementById('ev');
function send(){
  lrv.textContent=lr.value;
  lgv.textContent=lg.value;
  lbv.textContent=lb.value;
  ev.textContent=e.value;
  fetch(`/set?loopsRed=${lr.value}&loopsGreen=${lg.value}&loopsBlue=${lb.value}&energyMultiplier=${e.value}`);
}
lr.oninput=send; 
lg.oninput=send; 
lb.oninput=send; 
e.oninput=send;
</script>
</body>
</html>)";
  server.send(200, "text/html", html);
}