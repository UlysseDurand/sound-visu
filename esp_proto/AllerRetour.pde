class AllerRetour implements Effect {
  public AllerRetour(int nbLeds, float wid, color thecolor) {
    w = wid;
    fxcolor = thecolor;
    numLeds = nbLeds;
    oldTime = millis()/1000.0;
    born = millis()/1000.0;
  }
  
  public color[] display(float t) {
    float nowTime = t;
    float deltaTime = nowTime - oldTime;
    oldTime = nowTime;
    sineTime += deltaTime*bpm*2*PI/(60*4);
    position = (numLeds / 2) * (1 + sin(sineTime)) + (numLeds/20) * sin(sineTime*2);
    
    color[] res = new color[numLeds];    
    for (int i=0; i<numLeds; i++ ) {
      float brightness = max(0, (1 - pow(abs(this.position - (float)i) / w, 0.5)));
      res[i] = color(brightness * red(fxcolor), brightness * green(fxcolor), brightness * blue(fxcolor));
    }
    return res;
  }
  
  public boolean isDead(float t) {
    return t - born >400;
  }
  
  public void setBpm(float newbpm) {
    bpm = newbpm;
  }
  
  public float born;
  public float sineTime;
  public float oldTime;
  
  private float bpm;
  private float position;
  private float w;
  private color fxcolor;
  private int numLeds;
}
