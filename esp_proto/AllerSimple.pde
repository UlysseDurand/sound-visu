class AllerSimple implements Effect {
  public AllerSimple(int nbLeds, float wid, float pos, float sp, color thecolor) {
    position = pos;
    speed = sp;
    w = wid;
    fxcolor = thecolor;
    numLeds = nbLeds;
    oldTime = millis()/1000.0;
    born = millis()/1000.0;
  }
  
  public color[] display(float t) {
    float dt = t - oldTime;
    oldTime = t;

    this.position += speed * dt;
    
    color[] res = new color[numLeds];    
    for (int i=0; i<numLeds; i++ ) {
      float brightness = max(0, (1 - pow(abs(this.position - (float)i) / w, 1)));
      res[i] = color(brightness * red(fxcolor), brightness * green(fxcolor), brightness * blue(fxcolor));
    }
    return res;
  }
  
  public boolean isDead(float t) {
    return t - born >4;
  }
  
  public float born;
  private float position;
  private float w;
  private float speed;
  private color fxcolor;
  private int numLeds;
  private float oldTime;
}
