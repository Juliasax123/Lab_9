#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>

// GUItool: begin automatically generated code
AudioInputI2S i2s1;                   //xy=141,323
AudioAnalyzePeak peak1;               //xy=358,284
AudioOutputI2S i2s2;                  //xy=376,404
AudioAnalyzeNoteFrequency notefreq1;  //xy=377,335
AudioConnection patchCord1(i2s1, 0, peak1, 0);
AudioConnection patchCord2(i2s1, 0, i2s2, 0);
AudioConnection patchCord3(i2s1, 0, i2s2, 1);
AudioConnection patchCord4(i2s1, 0, notefreq1, 0);
AudioControlSGTL5000 sgtl5000_1;  //xy=345,215
// GUItool: end automatically generated code

#include <Adafruit_NeoPixel.h>

int numPixels = 8;
int pixelPin = 32;

int mapNote;

Adafruit_NeoPixel neopixel = Adafruit_NeoPixel(numPixels, pixelPin, NEO_GRB);

void setup() {
  // put your setup code here, to run once:
  neopixel.begin();
  neopixel.clear();
  neopixel.show();

  AudioMemory(50);
  Serial.begin(9600);
  sgtl5000_1.enable();
  sgtl5000_1.volume(0.5);
  sgtl5000_1.inputSelect(AUDIO_INPUT_MIC);
  sgtl5000_1.micGain(30);

  notefreq1.begin(.15);  //this sets the threshold value of your frequency
}

void checkFreq() {
  if (notefreq1.available()) {
    float note = notefreq1.read();
    Serial.println(note);
    mapNote = map(note, 100, 500, 0, 255);
  }
}

void loop() {
  // put your main code here, to run repeatedly:

  checkFreq();

  if (peak1.available() == true) {
    int peak = peak1.read() * 8.0;

    for (int i = 0; i < peak; i++) {
      neopixel.setPixelColor(i, 255, 0, mapNote);
      neopixel.show();
    }
  }

  else {
    for (int i = 0; i < 8; i++) {
      neopixel.setPixelColor(i, 0, 0, 0);
      neopixel.show();
    }
  }
}