class Meaner {
  private float[] lasts;
  private int index = 0;
  private float res;
  
  public Meaner(int size) {
    lasts = new float[size];
  }
  public float addValue(float newVal) {
    index ++;
    res -= lasts[index%lasts.length];
    res += newVal;
    lasts[index%lasts.length] = newVal;
    return res / lasts.length;
  }
  public void allValue(float newVal) {
    for (int i=0; i<lasts.length; i++) {
      lasts[i] = newVal;
    }
  }
};
