# AmbientMachine
I love these old-school-style toggle switches. The Ambient Machine enables you to use 20 of those toggle switches to create a custom soundscape based on up to 10 simultaneously playing WAV files. Choose between low and high volume for each of the playing files to adjust the soundscape to your personal preference.

**1st row:** WAV files #1 to #5 ON/OFF

**2nd row:** Volume control LOW/HIGH for WAV files #1 to #5

**3rd row:** WAV files #6 to #10 ON/OFF

**4th row:** Volume control LOW/HIGH for WAV files #6 to #10

Based on the original artwork by Yuri Suzuki and inspired by Adafruits´ instructable  

 *  https://learn.adafruit.com/ambient-machine/overview
 *  https://www.yurisuzuki.com/projects/the-ambient-machine

<img width="1008" height="756" alt="AmbientMachine_front" src="https://github.com/user-attachments/assets/6b64c438-9918-4738-b6e3-6260074d4d4b" />

<img width="1008" height="756" alt="Ambient_Machine_back" src="https://github.com/user-attachments/assets/1f6e42bb-48f3-4466-ad68-22ca3da8bbbc" />

## Technical details

* Teensy 3.6
* MAX 98357 I2S 3W audio power amp -> modified breakout board (see below)
* Visaton FRS 7 broadband speaker 8W 200-20000Hz
* Wooden case based on IKEA drawers
* ugly-style wiring

### Audio library internal connections to enable 20 WAV files to play simultaneously

<img width="605" height="428" alt="AmbientMachine_Audio_lib_connections" src="https://github.com/user-attachments/assets/64c528e3-7a2b-41c1-afc0-13515962f7ff" />


### HARDWARE connections:
 
 *  Teensy 3.6
 
MAX98357A
 *  pin 23 - LRC
 *  pin  9 - BCLK
 *  pin 22 - DIN
 *  GND    - GND 
 *  Vin    - 5V  

The MAX98357A breakout board as sold by chinese vendors (and probably also the Adafruit module) distorts the audio! 
Those commercially available modules have a ferrite and a capacitor to GND -> these cause heavy distortion and are not part of the standard wiring according to the MAX 98357A datasheet.

 **SOLUTION:** 
* use the MAX 98357A as recommended in the datasheet:
* replace ferrites with zero OHM resistors
* elimimate the output caps
* after this mod, the audio quality is perfect for my use case: directly connected loudspeaker with short wires

<img width="3024" height="4032" alt="MAX98357_modified" src="https://github.com/user-attachments/assets/90c97d39-a705-493a-9825-af45f41dd97b" />

 
**20 old school SPST (single pole, single throw) switches connected to GND and input pins of the Teensy 3.6** 

<img width="3024" height="4032" alt="AmbientMachine_toggle_switches_inside_box" src="https://github.com/user-attachments/assets/b52a5453-d840-45a5-8fdc-5ed7fbf23008" />


The Teensy 3.6 connects via I2S to the modified MAX 98357 breakout board (isolated with tape, thus not visible here) and this drives the Visaton speaker.

<img width="3024" height="4032" alt="AmbientMachine_Teensy_and_speaker" src="https://github.com/user-attachments/assets/b9436651-60c6-4c59-bd72-f22d0195d832" />


I added a little foam, so the sound is more balanced.

<img width="3024" height="4032" alt="AmbientMachine_Teensy_36" src="https://github.com/user-attachments/assets/7a7da829-8b01-4841-8811-71f9bc4c34d1" />


## How to set up the software:

* Install Arduino IDE, then install Teensyduino
* search for the Teensyduino Audio library in your Arduino setup
* replace the original Audio lib by the Audio lib by Jonathan Oakley (https://forum.pjrc.com/index.php?threads/yet-another-file-player-and-recorder.70963/)
* Copy 10 WAV files (44.1 ksps sample rate, 16 bit WAV) to an SD card
* Names of the WAV files have to be "01.WAV" "02.WAV" etc.
* Compile using Teensyduino


## Acknowledgements

 *  thanks Paul Stoffregen for the audio lib
 *  thanks Jonathan Oakley for the modifications of the audio lib
 *  thanks Yuri Suzuki for the idea of the Ambient Machine
 *  thanks John Park, Adafruit, for the instructable on the Adafruit website  
