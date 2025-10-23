import ddf.minim.analysis.*;
import ddf.minim.*;
import ddf.minim.ugens.*;

Minim minim;
AudioInput input;
FilePlayer player;
AudioOutput out;

MoogFilter filterLP;
MoogFilter filterBP;
MoogFilter filterHP;

MyAnalyzer anLP;
MyAnalyzer anBP;
MyAnalyzer anHP;
MyAnalyzer an;

Meaner meanLP;
Meaner meanBP;
Meaner meanHP;

FFT fft;

color leds[];
int numleds = 200;

float sineTime;
float oldTime;

ArrayList<AllerSimple> effects;

void setup()
{
  size(1000, 320);
  noCursor();
  
  minim = new Minim(this);
  
  input = minim.getLineIn(Minim.MONO, 512);
  player = new FilePlayer(minim.loadFileStream("audio.mp3"));
  out = minim.getLineOut();
  Sink sink = new Sink();
  
  filterLP = new MoogFilter(150, 0.5, MoogFilter.Type.LP);
  filterBP = new MoogFilter(500, 0.5, MoogFilter.Type.BP);
  filterHP = new MoogFilter(500, 0.5, MoogFilter.Type.HP);
  anLP = new MyAnalyzer();
  anBP = new MyAnalyzer();
  anHP = new MyAnalyzer();
  an = new MyAnalyzer();
  
  fft = new FFT(out.bufferSize(), out.sampleRate());
  
  player.patch(an);
  an.patch(sink);
  
  player.patch(filterLP);
  filterLP.patch(anLP);
  anLP.patch(sink);
  
  player.patch(filterBP);
  filterBP.patch(anBP);
  anBP.patch(sink);
  
  player.patch(filterHP);
  filterHP.patch(anHP);
  anHP.patch(sink);
  
  sink.patch(out);
  
  player.patch(out);
  
  meanLP = new Meaner(2);
  meanBP = new Meaner(2);
  meanHP = new Meaner(2);
  
  player.loop();
  
  leds = new color[numleds];
  effects = new ArrayList<AllerSimple>();
  
  stroke(255);
  fill(255);
}
void draw()
{
  //background(anHP.isBeat?128:64);
  background(0);
  //print(anLP.meanEnergy);print("||");println(anLP.lastEnergy);
  fft.forward(out.mix);
  float w = width/5;
  
  rect(w, height-20, w, -meanLP.addValue(anLP.lastEnergy * 2000));
  rect(w*2, height-20, w, -meanBP.addValue(anBP.lastEnergy * 1000));
  rect(w*3, height-20, w, -meanHP.addValue(anHP.lastEnergy * 1000));
  
  textSize(50);
  
  text(anLP.bpmdetect.mean, 30, 80);
  float nowTime = millis()/1000.0;
  float deltaTime = nowTime - oldTime;
  oldTime = nowTime;
  sineTime += deltaTime*anLP.bpmdetect.mean*2*PI/(60*4);
  ellipse((width/2)*(1+sin(sineTime)),height,20,20);
  
  float time = millis() / 1000.0;
  for (int i=0; i<numleds; i++) {
    leds[i] = color(0);
  }
  for (AllerSimple effect : effects) {
    color[] effectLeds = effect.display(time);
    for (int i=0; i<numleds; i++) {
      leds[i] = addColors(leds[i],effectLeds[i]);
    }
  }
  noStroke();
  for (int i=0; i<numleds; i++) {
    fill(leds[i]);
    rect(i*width/numleds, 0, width/numleds, 20);
  }
  stroke(255);
  fill(255);
  
  if (anLP.newBeat) {
    AllerSimple newEffect = new AllerSimple(numleds, 0, 80, color(255, 0, 0));
    effects.add(newEffect);
  }
  if (anBP.newBeat) {
    AllerSimple newEffect = new AllerSimple(numleds, 0, 140, color(0, 64, 0));
    effects.add(newEffect);
  }
  if (anHP.newBeat) {
    AllerSimple newEffect = new AllerSimple(numleds, 0, 200, color(0, 0, 64));
    effects.add(newEffect);
  }
}
