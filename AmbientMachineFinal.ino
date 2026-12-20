/* 
 *  Ambient Machine
 *  
 *  Frank Dziock DD4WH, December 2026
 *  
 *  inspired by Adafruit and the original artwork by Yuri Suzuki 
 *  
 *  https://learn.adafruit.com/ambient-machine/overview
 *  https://www.yurisuzuki.com/projects/the-ambient-machine
 *  
 *  
 *  Uses Teensy 3.6 & MAX98357 (modified I2S 3W audio power amp)
 *  
 *  ATTENTION - Modification for MAX 98357 module is mandatory
 *  * the purchased MAX98357 module has to be modified, otherwise it will produce heavily distorted sound
 *  * strangely enough: all commercially available MAX98357 modules (Aliexpress, Adafruit . . .) seem to produce this distorted audio . . .
 *  * look into the original data sheet for MAX98357 -> there is NO output filtering (because the speaker will do the PWM "filtering" with its coil)
 *  * the commercially available modules have a ferrite and a capacitor to GND -> these cause heavy distortion
 *  * SOLUTION: 
 *  * replace ferrites with zero OHM resistors
 *  * elimimate the output caps
 *  * after this mod, the audio quality is perfect for my use case: directly connected loudspeaker with short wires
 *  
 *  THIS CODE ONLY WORKS WITH THE MODIFIED AUDIO LIBRARY BY JONATHAN OAKLEY
 *  https://forum.pjrc.com/index.php?threads/yet-another-file-player-and-recorder.70963/
 *    
 *  Remarks to myself:
 *  * 20 WAV files are playing simultaneously -> changed to 10 WAV files and 10 associated volume switches
 *  * !!! sample rate of all audio files has to be resampled to 44.1 ksps
 *  * depending on the switch states, set their gain to zero or one
 *  * does it make sense to start the WAV only when you set the switch or is it good to have it running all the time and only set the gain?
 *  
 *  
 *  HARDWARE connections:
 *  
 *  Teensy 3.6
 *  
 *  MAX98357A
 *  pin 23 - LRC
 *  pin  9 - BCLK
 *  pin 22 - DIN
 *  GND    - GND 
 *  Vin    - 5V  
 *  
 *  20 old school SPST (single pole, single throw) switches connected to GND and input pins of the Teensy 3.6 
 *  (see the C code for the pins)
 *  
 *  
 *  - thanks Paul Stoffregen for the audio lib
 *  - thanks Jonathan Oakley for the modifications of the audio lib
 *  - thanks Yuri Suzuki for the idea of the Ambient Machine
 *  - thanks John Park, Adafruit, for the realization  
 *  
 *  MIT license
 */

#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>
#include <MTP_Teensy.h> // library copied to c:/users/DD4WH/Documents/Arduino/libraries from https://github.com/KurtE/MTP_Teensy/tree/main

// GUItool: begin automatically generated code
AudioPlayWAVstereo       play5; //xy=135.1999969482422,233.1999969482422
AudioPlayWAVstereo       play4; //xy=136.1999969482422,201.1999969482422
AudioPlayWAVstereo       play6; //xy=136.1999969482422,264.20001220703125
AudioPlayWAVstereo       play3; //xy=137.1999969482422,170.1999969482422
AudioPlayWAVstereo       play7; //xy=137.1999969482422,296.20001220703125
AudioPlayWAVstereo       play8; //xy=137.1999969482422,328.20001220703125
AudioPlayWAVstereo       play1; //xy=138.1999969482422,107.19999694824219
AudioPlayWAVstereo       play2; //xy=138.1999969482422,138.1999969482422
AudioPlayWAVstereo       play9; //xy=138.1999969482422,360.20001220703125
AudioPlayWAVstereo       play10; //xy=140.1999969482422,392.20001220703125
AudioPlayWAVstereo       play11; //xy=140.1999969482422,424.20001220703125
AudioPlayWAVstereo       play16; //xy=140.1999969482422,577.2000122070312
AudioPlayWAVstereo       play18; //xy=140.1999969482422,639.2000122070312
AudioPlayWAVstereo       play19; //xy=140.1999969482422,670.2000122070312
AudioPlayWAVstereo       play20; //xy=140.1999969482422,701.2000122070312
AudioPlayWAVstereo       play13; //xy=141.1999969482422,485.20001220703125
AudioPlayWAVstereo       play17; //xy=141.1999969482422,608.2000122070312
AudioPlayWAVstereo       play12; //xy=142.1999969482422,454.20001220703125
AudioPlayWAVstereo       play14; //xy=142.1999969482422,516.2000122070312
AudioPlayWAVstereo       play15; //xy=142.1999969482422,546.2000122070312
AudioMixer4              mixerL1;         //xy=379.20001220703125,120.19999694824219
AudioMixer4              mixerL2;         //xy=379.20001220703125,182.1999969482422
AudioMixer4              mixerL5;         //xy=379.20001220703125,365.4166564941406
AudioMixer4              mixerR1;         //xy=379.20001220703125,470.1999816894531
AudioMixer4              mixerL3;         //xy=380.20001220703125,244.4166717529297
AudioMixer4              mixerL4;         //xy=380.20001220703125,305.4166564941406
AudioMixer4              mixerR2;        //xy=380.20001220703125,532.4166870117188
AudioMixer4              mixerR3;        //xy=382.20001220703125,594.4166870117188
AudioMixer4              mixerR4;        //xy=382.20001220703125,655.4166870117188
AudioMixer4              mixerR5;        //xy=383.20001220703125,717.4166870117188
AudioMixer4              mixerLinter;         //xy=547.2000122070312,193.4166717529297
AudioMixer4              mixerRinter;        //xy=550.2000122070312,545.4166870117188
AudioMixer4              mixerLall;         //xy=721.2000122070312,269.41668701171875
AudioMixer4              mixerRall;         //xy=734.2000122070312,558.4166870117188
AudioOutputI2S           i2s1;           //xy=968.2000122070312,347.20001220703125

AudioConnection          patchCord1(play5, 0, mixerL2, 0);
AudioConnection          patchCord2(play5, 1, mixerR2, 0);
AudioConnection          patchCord3(play4, 0, mixerL1, 3);
AudioConnection          patchCord4(play4, 1, mixerR1, 3);
AudioConnection          patchCord5(play6, 0, mixerL2, 1);
AudioConnection          patchCord6(play6, 1, mixerR2, 1);
AudioConnection          patchCord7(play3, 0, mixerL1, 2);
AudioConnection          patchCord8(play3, 1, mixerR1, 2);
AudioConnection          patchCord9(play7, 0, mixerL2, 2);
AudioConnection          patchCord10(play7, 1, mixerR2, 2);
AudioConnection          patchCord11(play8, 0, mixerL2, 3);
AudioConnection          patchCord12(play8, 1, mixerR2, 3);
AudioConnection          patchCord13(play1, 0, mixerL1, 0);
AudioConnection          patchCord14(play1, 1, mixerR1, 0);
AudioConnection          patchCord15(play2, 0, mixerL1, 1);
AudioConnection          patchCord16(play2, 1, mixerR1, 1);
AudioConnection          patchCord17(play9, 0, mixerL3, 0);
AudioConnection          patchCord18(play9, 1, mixerR3, 0);
AudioConnection          patchCord19(play10, 0, mixerL3, 1);
AudioConnection          patchCord20(play10, 1, mixerR3, 1);
AudioConnection          patchCord21(play11, 0, mixerL3, 2);
AudioConnection          patchCord22(play11, 1, mixerR3, 2);
AudioConnection          patchCord23(play16, 0, mixerL4, 3);
AudioConnection          patchCord24(play16, 1, mixerR4, 3);
AudioConnection          patchCord25(play18, 0, mixerL5, 1);
AudioConnection          patchCord26(play18, 1, mixerR5, 1);
AudioConnection          patchCord27(play19, 0, mixerL5, 2);
AudioConnection          patchCord28(play19, 1, mixerR5, 2);
AudioConnection          patchCord29(play20, 0, mixerL5, 3);
AudioConnection          patchCord30(play20, 1, mixerR5, 3);
AudioConnection          patchCord31(play13, 0, mixerL4, 0);
AudioConnection          patchCord32(play13, 1, mixerR4, 0);
AudioConnection          patchCord33(play17, 0, mixerL5, 0);
AudioConnection          patchCord34(play17, 1, mixerR5, 0);
AudioConnection          patchCord35(play12, 0, mixerL3, 3);
AudioConnection          patchCord36(play12, 1, mixerR3, 3);
AudioConnection          patchCord37(play14, 0, mixerL4, 1);
AudioConnection          patchCord38(play14, 1, mixerR4, 1);
AudioConnection          patchCord39(play15, 0, mixerL4, 2);
AudioConnection          patchCord40(play15, 1, mixerR4, 2);
AudioConnection          patchCord41(mixerL1, 0, mixerLinter, 0);
AudioConnection          patchCord42(mixerL2, 0, mixerLinter, 1);
AudioConnection          patchCord43(mixerL5, 0, mixerLall, 1);
AudioConnection          patchCord44(mixerR1, 0, mixerRinter, 0);
AudioConnection          patchCord45(mixerL3, 0, mixerLinter, 2);
AudioConnection          patchCord46(mixerL4, 0, mixerLinter, 3);
AudioConnection          patchCord47(mixerR2, 0, mixerRinter, 1);
AudioConnection          patchCord48(mixerR3, 0, mixerRinter, 2);
AudioConnection          patchCord49(mixerR4, 0, mixerRinter, 3);
AudioConnection          patchCord50(mixerR5, 0, mixerRall, 1);
AudioConnection          patchCord51(mixerLinter, 0, mixerLall, 0);
AudioConnection          patchCord52(mixerRinter, 0, mixerRall, 0);
AudioConnection          patchCord53(mixerLall, 0, i2s1, 0);
AudioConnection          patchCord54(mixerRall, 0, i2s1, 1);

// GUItool: end automatically generated code

// Use these with the Teensy 3.5 & 3.6 & 4.1 SD card
#define SDCARD_CS_PIN    BUILTIN_SDCARD

#define HIGH_VOL  0.85
#define LOW_VOL   0.1
float vol[11]; // we start counting from 1 to 10 !!!
uint8_t sound[11]; 
#define VOLUME 0.4
#define MIXVOLUME 0.75

void wav01(float gain)
{
   mixerL1.gain(0,gain); mixerR1.gain(0,gain); // WAV 1
}

void wav02(float gain)
{
   mixerL1.gain(1,gain); mixerR1.gain(1,gain); // WAV 2
}

void wav03(float gain)
{
   mixerL1.gain(2,gain); mixerR1.gain(2,gain); 
}

void wav04(float gain)
{
   mixerL1.gain(3,gain); mixerR1.gain(3,gain); 
}

void wav05(float gain)
{
   mixerL2.gain(0,gain); mixerR2.gain(0,gain); 
}

void wav06(float gain)
{
   mixerL2.gain(1,gain); mixerR2.gain(1,gain); 
}

void wav07(float gain)
{
   mixerL2.gain(2,gain); mixerR2.gain(2,gain); 
}

void wav08(float gain)
{
   mixerL2.gain(3,gain); mixerR2.gain(3,gain); 
}

void wav09(float gain)
{
   mixerL3.gain(0,gain); mixerR3.gain(0,gain); 
}

void wav10(float gain)
{
   mixerL3.gain(1,gain); mixerR3.gain(1,gain); 
}

void set_gains(void)
{
    wav01(vol[1]);
    wav02(vol[2]);
    wav03(vol[3]);
    wav04(vol[4]);
    wav05(vol[5]);
    wav06(vol[6]);
    wav07(vol[7]);
    wav08(vol[8]);
    wav09(vol[9]);
    wav10(vol[10]);
}

void setup() {
  Serial.begin(9600);
  delay(200);

  Serial.print("BUILTIN_SDCARD pin: ");Serial.println(BUILTIN_SDCARD);
  pinMode(A0, INPUT_PULLUP); Serial.println(A0); // pin 14, column 1 - wire: blue
  pinMode(A1, INPUT_PULLUP); // pin 15, 1 - red
  pinMode(A2, INPUT_PULLUP); // pin 16, 1 - green 
  pinMode(A3, INPUT_PULLUP); // pin 17, 1 - black
  pinMode(A4, INPUT_PULLUP); // pin 18, 2 - blue
  pinMode(A5, INPUT_PULLUP); // pin 19, 2 - red
  pinMode(A6, INPUT_PULLUP); // pin 20, 2 - green
  pinMode(A7, INPUT_PULLUP); // pin 21, 2 - black
  pinMode(A12, INPUT_PULLUP); // pin 31, 3 - red
  pinMode(A13, INPUT_PULLUP); // pin 32, 3 - blue
  pinMode(A14, INPUT_PULLUP); // pin 33, 3 - green
  pinMode(A15, INPUT_PULLUP); // pin 34, 3 - black
  pinMode(A16, INPUT_PULLUP); // pin 35, 4 - blue
  pinMode(A17, INPUT_PULLUP); // pin 36, 4 - red
  pinMode(A18, INPUT_PULLUP); // pin 37, 4 - green
  pinMode(A19, INPUT_PULLUP); // pin 38, 4 - black
  pinMode(A20, INPUT_PULLUP); // pin 39, 5 - blue
  pinMode(7, INPUT_PULLUP); // pin 7, 5 - red -> A21 did not work, so I do not use it here
  pinMode(6, INPUT_PULLUP); // pin 6, 5 - green -> A22 did not work, so I do not use it here !!!
  pinMode(12, INPUT_PULLUP); // pin 12, 5 - black

  // Audio connections require memory to work.  For more
  // detailed information, see the MemoryAndCpuUsage example
  AudioMemory(50);

  Serial.println("Ambient Machine Setup");

  // Buffered playback object requires a buffer to be allocated. Pick one of these:
  // playWav1.createBuffer(8192,AudioBuffer::inHeap); // everything has heap memory
  // playWav1.createBuffer(8192,AudioBuffer::inExt); // works on a Teensy 4.1 with PSRAM fitted

  {
    static uint8_t audioBuffer01[8192];
    static uint8_t audioBuffer02[8192];
    static uint8_t audioBuffer03[8192];
    static uint8_t audioBuffer04[8192];
    static uint8_t audioBuffer05[8192];
    static uint8_t audioBuffer06[8192];
    static uint8_t audioBuffer07[8192];
    static uint8_t audioBuffer08[8192];
    static uint8_t audioBuffer09[8192];
    static uint8_t audioBuffer10[8192];
    static uint8_t audioBuffer11[8192];
    static uint8_t audioBuffer12[8192];
    static uint8_t audioBuffer13[8192];
    static uint8_t audioBuffer14[8192];
    static uint8_t audioBuffer15[8192];
    static uint8_t audioBuffer16[8192];
    static uint8_t audioBuffer17[8192];
    static uint8_t audioBuffer18[8192];
    static uint8_t audioBuffer19[8192];
    static uint8_t audioBuffer20[8192];
    play1.createBuffer(audioBuffer01, 8192); // application-managed memory    
    play2.createBuffer(audioBuffer02, 8192); // application-managed memory    
    play3.createBuffer(audioBuffer03, 8192); // application-managed memory    
    play4.createBuffer(audioBuffer04, 8192); // application-managed memory    
    play5.createBuffer(audioBuffer05, 8192); // application-managed memory    
    play6.createBuffer(audioBuffer06, 8192); // application-managed memory    
    play7.createBuffer(audioBuffer07, 8192); // application-managed memory    
    play8.createBuffer(audioBuffer08, 8192); // application-managed memory    
    play9.createBuffer(audioBuffer09, 8192); // application-managed memory    
    play10.createBuffer(audioBuffer10, 8192); // application-managed memory    
    play11.createBuffer(audioBuffer11, 8192); // application-managed memory    
    play12.createBuffer(audioBuffer12, 8192); // application-managed memory    
    play13.createBuffer(audioBuffer13, 8192); // application-managed memory    
    play14.createBuffer(audioBuffer14, 8192); // application-managed memory    
    play15.createBuffer(audioBuffer15, 8192); // application-managed memory    
    play16.createBuffer(audioBuffer16, 8192); // application-managed memory    
    play17.createBuffer(audioBuffer17, 8192); // application-managed memory    
    play18.createBuffer(audioBuffer18, 8192); // application-managed memory    
    play19.createBuffer(audioBuffer19, 8192); // application-managed memory    
    play20.createBuffer(audioBuffer20, 8192); // application-managed memory    
  }


  while (!(SD.begin(SDCARD_CS_PIN))) 
  {
    // stop here, but print a message repetitively
    Serial.println("Unable to access the SD card");
    delay(500);
  }
  Serial.println("SD card properly initiated");
  MTP.begin();
  MTP.addFilesystem(SD, "SD Teensy");  // SD-Karte für den PC freigeben

  mixerLinter.gain(0,MIXVOLUME); mixerLinter.gain(1,MIXVOLUME); mixerLinter.gain(2,MIXVOLUME); mixerLinter.gain(3,MIXVOLUME);
  mixerRinter.gain(0,MIXVOLUME); mixerRinter.gain(1,MIXVOLUME); mixerRinter.gain(2,MIXVOLUME); mixerRinter.gain(3,MIXVOLUME);

  mixerLall.gain(0,VOLUME); mixerLall.gain(1,VOLUME); 
  mixerRall.gain(0,VOLUME); mixerRall.gain(1,VOLUME);

  for(uint8_t i = 1; i < 11; i++)
  {
      vol[i]=0.0f;
      sound[i]=0;
  }
  check_switches();
  set_gains();

}

void check_switches(void)
{
    // first: check switches for WAVs ON/OFF
      if(digitalRead(A0))   sound[1]=0; 
        else                sound[1]=1;
      if(digitalRead(A4))   sound[2]=0; 
        else                sound[2]=1;
      if(digitalRead(A13))  sound[3]=0; 
        else                sound[3]=1;
      if(digitalRead(A16))  sound[4]=0; 
        else                sound[4]=1;
      if(digitalRead(39))   sound[5]=0; 
        else                sound[5]=1;
      if(digitalRead(16))   sound[6]=0; 
        else                sound[6]=1;
      if(digitalRead(20))   sound[7]=0; 
        else                sound[7]=1;
      if(digitalRead(33))   sound[8]=0; 
        else                sound[8]=1;
      if(digitalRead(37))   sound[9]=0; 
        else                sound[9]=1;
      if(digitalRead(6))    sound[10]=0; 
        else                sound[10]=1;
     
    // second: check switches for high or low volume
      if(digitalRead(15))   vol[1] = LOW_VOL; 
        else                vol[1]= HIGH_VOL;
      if(digitalRead(19))   vol[2] = LOW_VOL; 
        else                vol[2]= HIGH_VOL;
      if(digitalRead(31))   vol[3] = LOW_VOL; 
        else                vol[3]= HIGH_VOL;
      if(digitalRead(36))   vol[4] = LOW_VOL; 
        else                vol[4]= HIGH_VOL;
      if(digitalRead(7))   {vol[5] = LOW_VOL; }
        else                {vol[5]= HIGH_VOL;}
      if(digitalRead(17))   vol[6] = LOW_VOL; 
        else                vol[6]= HIGH_VOL;
      if(digitalRead(21))   vol[7] = LOW_VOL; 
        else                vol[7]= HIGH_VOL;
      if(digitalRead(34))   vol[8] = LOW_VOL; 
        else                vol[8]= HIGH_VOL;
      if(digitalRead(38))   vol[9] = LOW_VOL; 
        else                vol[9]= HIGH_VOL;
      if(digitalRead(12))   vol[10] = LOW_VOL * 2.0f; 
        else                vol[10]= HIGH_VOL * 2.0f;
        
      // set vol to zero, if WAV is switched OFF
      for(uint8_t i = 1; i < 11; i++)
      {
          if(!sound[i]) vol[i]=0.0f;
      }

}

void loop() {

  MTP.loop();  
  check_switches();

  set_gains();
 
  if (!play1.isPlaying())  play1.play("01.WAV");  // filenames are always uppercase 8.3 format
  if (!play2.isPlaying())  play2.play("02.WAV"); // play the WAV continuously forever
  if (!play3.isPlaying())  play3.play("03.WAV"); // play the WAV continuously forever
  if (!play4.isPlaying())  play4.play("04.WAV"); // play the WAV continuously forever
  if (!play5.isPlaying())  play5.play("05.WAV"); // play the WAV continuously forever
  if (!play6.isPlaying())  play6.play("06.WAV"); // play the WAV continuously forever
  if (!play7.isPlaying())  play7.play("07.WAV"); // play the WAV continuously forever
  if (!play8.isPlaying())  play8.play("08.WAV"); // play the WAV continuously forever
  if (!play9.isPlaying())  play9.play("09.WAV"); // play the WAV continuously forever
  if (!play10.isPlaying()) play10.play("10.WAV"); // play the WAV continuously forever

  delay(100);

}
