# Sound visualizer on a RGB LED strip

From a sound input, we want to animate a LED strip in a pleasant way, matching
with the sound.

The demo-v1 video shows the prototype but the sound was not captured. 

## Principle

The audio input goes through three filters, one lowpass, one bandpass and one
highpass. After each filter we go through an "Analyzer", it takes every 1500
samples, computes the "Energy" (sum of squared samples), then averages this
energy over 10 energies (15000 samples), if the current energy is higher than
1.5 times this mean energy over the last 10 energies, then a beat is detected.

When a beat is detected after the lowpass, a slow red light goes through the
led strip
When a beat is detected after the bandpass, a green light goes through the
led strip
When a beat is detected after the highpass, a fast blue light goes through the
led strip

## File structure

- A prototype which can run on a computer is located in the audiovisu folder.
  It is a Processing sketch.

- The Arduino sketch meant to be uploaded on the teensy is in the SoundVisu
  folder. To upload, select Tools > USB Type > Audio on the Arduino IDE.

On the Processing sketch there is a BPM calculator in more.

## Ideas to implement

- Use the FFT
- Test the Arduino sketch (BUG with Teensy controlling the LED strip)
- Find a better BPM detection algorithm
- Implement more effects (like AllerRetour)
