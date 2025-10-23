class AllerSimple {
  public AllerSimple(int nbLeds, float pos, float sp, color thecolor) {
    position = pos;
    speed = sp;
    fxcolor = thecolor;
    numLeds = nbLeds;
    oldTime = millis()/1000.0;
  }
  
  public color[] display(float t) {
    float dt = t - oldTime;
    oldTime = t;

    this.position += speed * dt;
    
    color[] res = new color[numLeds];    
    for (int i=0; i<numLeds; i++ ) {
      float brightness = max(0, (1 - abs(this.position - (float)i) / 20)) / 2;
      res[i] = color(brightness * red(fxcolor), brightness * green(fxcolor), brightness * blue(fxcolor));
    }
    return res;
  }
  
  private float position;
  private float speed;
  private color fxcolor;
  private int numLeds;
  private float oldTime;
}
