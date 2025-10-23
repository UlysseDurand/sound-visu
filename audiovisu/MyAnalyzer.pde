import ddf.minim.ugens.*;

int samples_per_energy = 1500;


float calculateEnergy(float[] buffer) {
  float energy = 0;
  for (int i=0;i<buffer.length; i++) {
    energy += pow(abs(buffer[i]),2);
  }
  return energy / buffer.length;
}


public class MyAnalyzer extends UGen{
  public UGenInput input = new UGenInput(InputType.AUDIO);
  private int index;
  private float[] lasts = new float[samples_per_energy];
  private Meaner meaner = new Meaner(10);
  public BPMDetect bpmdetect = new BPMDetect();
  
  public float lastEnergy;
  public float meanEnergy;
  public boolean isBeat;
  public boolean newBeat;
  
  public MyAnalyzer() {}
  
  protected void uGenerate(float[] channels) {
    float in = input.getLastValues()[0];
    index++;
    if (index == samples_per_energy) {
      index = 0;
      onFullBuffer(lasts);
    }
    lasts[index] = in;
    
    
    for (int i=0; i<channels.length; i++) {channels[i] = in;}
  }
  
  protected void onFullBuffer(float[] buffer) {
    lastEnergy = calculateEnergy(buffer);
    meanEnergy = meaner.addValue(lastEnergy);
    boolean wasBeat = isBeat;
    isBeat = lastEnergy > 1.5 * meanEnergy;
    if (isBeat && ! wasBeat) {
      newBeat = true;
      bpmdetect.newBeat(millis()/1000.0);
    }
    else {
      newBeat = false;
    }
  }
}
