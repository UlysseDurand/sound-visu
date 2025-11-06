import processing.serial.*;  // Import the Serial library

Serial myPort;
String receivedData = "";

color leds[];
int numleds = 200;

ArrayList<Effect> effects;
ArrayList<Effect> newEffects;
AllerRetour allerretour;

float bpm;
float genEnergy;
float lpEnergy;
float bpEnergy;
float hpEnergy;

void setup()
{
  size(1000, 20);
  noCursor();
  
  println(Serial.list());
  myPort = new Serial(this, Serial.list()[5], 9600);
  myPort.bufferUntil('\n');
  
  leds = new color[numleds];
  effects = new ArrayList<Effect>();
  newEffects = new ArrayList<Effect>();
  allerretour = new AllerRetour(200, 50, color(255));
  
  stroke(255);
  fill(255);
}
void draw()
{
  effects.addAll(newEffects);
  newEffects.clear();
  background(0);
  
  textSize(50);
  
  float time = millis() / 1000.0;
  color[] allerretourleds = allerretour.display(time);
  for (int i=0; i<numleds; i++) {
    leds[i] = color(50*genEnergy);
    leds[i] = addColors(leds[i], allerretourleds[i]);
  }
  for (Effect effect : effects) {
    color[] effectLeds = effect.display(time);
    for (int i=0; i<numleds; i++) {
      leds[i] = addColors(leds[i],effectLeds[i]);
    }
  }
  effects.removeIf(effect -> effect.isDead(millis()/1000.0));
  noStroke();
  for (int i=0; i<numleds; i++) {
    fill(leds[i]);
    rect(i*width/numleds, 0, width/numleds, 20);
  }
  stroke(255);
  fill(255);
}

void serialEvent(Serial p) {
  receivedData = p.readStringUntil('\n');
  if (receivedData != null) {
    receivedData = trim(receivedData);
    if (receivedData.charAt(0) == 'E') {
      receivedData = receivedData.substring(6);
      String[] parts = split(receivedData, ',');
      if (float(parts[0]) == 0.00) {
        newEffects.add(new AllerSimple(numleds, 6, 0, 60, color(200,0,0)));
      }
      if (float(parts[0]) == 1.00) {
        newEffects.add(new AllerSimple(numleds, 14, 0, 140, color(0,200,0)));
      }
      if (float(parts[0]) == 2.00) {
        newEffects.add(new AllerSimple(numleds, 20, numleds, -200, color(0,0,200)));
      }
    }
    else{
      String[] parts = split(receivedData, ',');
      bpm = float(parts[0]) * 100.0;
      genEnergy = float(parts[2]);
      lpEnergy = float(parts[3]);
      bpEnergy = float(parts[4]);
      hpEnergy = float(parts[5]);
      allerretour.setBpm(bpm);
    }
  }
}
