class BPMDetect {
  private float lastTimeBeat;
  public float mean;
  Meaner meanBPM = new Meaner(10); // averages over roughly ~30 beats
  
  public BPMDetect() {
    meanBPM.allValue(60.0/90.0);
    lastTimeBeat = millis()/1000.0;
  }
  
  public void newBeat(float time) {
    float delta = time - lastTimeBeat;
    lastTimeBeat = time;
    float deltaBPM = 60 / delta;
    mean = meanBPM.addValue(deltaBPM);
  }
}
