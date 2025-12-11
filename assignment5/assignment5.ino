/*
 * Frank Ziegler, Tarosh Gurramkonda Assignment 5, parts 1-3
 */

#include "music_notes.h"

uint8_t buzzer = 7;

// Pokemon theme, measure-by-measure, with lyrics
uint8_t song[] = { 
  NOTE_D3, NOTE_D3, NOTE_D3, NOTE_D3, NOTE_D3,                // I WA-NNA BE THE 
  NOTE_C3, NOTE_A2, NOTE_F2, NOTE_G3,                         // VE-RY BEST LIKE
  NOTE_D3, NOTE_D3, NOTE_C3, NOTE_AS2, NOTE_C3,               // NO ONE EV-ER WAS
  0,
  0, NOTE_C3, NOTE_DS3, NOTE_DS3, NOTE_DS3, NOTE_D3,          // TO CATCH THEM IS MY-
  NOTE_D3, NOTE_C3, NOTE_AS2, NOTE_C3,                        // - REAL TEST, TO
  NOTE_D3, NOTE_D3, NOTE_C3, NOTE_AS2, NOTE_D3,               // TRAIN THEM IS MY CAUSE-
  NOTE_D3, 0,                                                 // -
  0, NOTE_D3, NOTE_D3, NOTE_D3, NOTE_D3, 0, NOTE_D3,          // I WILL TRA-VEL A-
  NOTE_C3, NOTE_A2, NOTE_F2, 0,                               // -CROSS THE LAND
  NOTE_D3, NOTE_D3, NOTE_C3, NOTE_AS2, NOTE_C3,               // SEAR-CHING FAR AND WIDE-
  NOTE_C3, 0, 0,                                              // -
  0, NOTE_DS3, NOTE_DS3, NOTE_DS3, NOTE_DS3, NOTE_DS3,        // TEACH PO-KE-MON TO
  NOTE_D3, NOTE_C3, NOTE_AS2, NOTE_C3,                        // UN-DER-STAND THE
  NOTE_D3, NOTE_D3, NOTE_C3, NOTE_AS2, NOTE_D3,               // POW-ER THAT'S IN-SIDE
  0, 0, NOTE_D3, NOTE_F3, NOTE_G3,                            // PO-KE-MON-
  0, NOTE_D3, NOTE_D3, NOTE_F3, NOTE_G3, NOTE_G3,             // GOT-TA CATCH EM ALL-
  NOTE_G3, NOTE_F3, NOTE_F3, 0,                               // -
  0, 0, NOTE_G3, NOTE_G3, NOTE_A3, NOTE_AS3, NOTE_A3,         // I KNOW IT'S MY DE-
  NOTE_A3, NOTE_G3, NOTE_F3, NOTE_D3, NOTE_F3, NOTE_G3,       // EH-STI-NY, PO-KE-MON,
  0, NOTE_G3, 0, NOTE_G3,                                     // OH YOU'RE
  NOTE_F3, NOTE_D3, NOTE_C3, NOTE_AS2, NOTE_C3,               // MY BEST FRIEND, IN A
  NOTE_D3, NOTE_D3, NOTE_C3, NOTE_AS2, NOTE_D3,               // WORLD WE MUST DE-FEND
  0, 0, NOTE_D3, NOTE_F3, NOTE_G3,                            // PO-KE-MON-
  0, NOTE_D3, NOTE_D3, NOTE_F3, NOTE_G3, NOTE_G3,             // GOT-TA CATCH EM ALL-
  NOTE_G3, NOTE_F3, NOTE_F3, 0,                               // -
  0, 0, NOTE_G3, NOTE_G3, NOTE_A3, NOTE_AS3, NOTE_A3,         // OUR COU-RAGE WILL PULL-
  NOTE_A3, NOTE_G3, NOTE_F3, 0, 0,                            // - US THROUGH
  NOTE_DS3, NOTE_AS3, NOTE_AS3, NOTE_AS3, NOTE_G3,            // YOU TEACH ME AND I
  0, NOTE_AS3, NOTE_AS3, 0,                                   // TEACH YOU...
  NOTE_AS3, NOTE_AS3, NOTE_AS3, NOTE_A3                       // PO-KE-MON!
};

// Note durations, measure-by-measure
uint8_t durations[] = { 
  8, 8, 8, 3, 8, 
  4, 8, 2, 8,
  4, 4, 8, 8, 4,
  1,
  8, 8, 4, 4, 8, 8,
  8, 4, 2, 8,
  4, 8, 4, 8, 4,
  2, 2,
  4, 8, 8, 8, 8, 8, 8,
  4, 8, 8, 2,
  8, 3, 4, 8, 8,
  4, 4, 2,
  8, 8, 8, 8, 3, 8,
  4, 8, 2, 8,
  4, 8, 4, 8, 4,
  2, 8, 8, 8, 8,
  4, 8, 8, 8, 4, 8,
  8, 8, 2, 4,
  4, 8, 8, 8, 8, 8, 8,
  8, 4, 4, 8, 8, 8,
  4, 2, 8, 8,
  8, 4, 3, 8, 8,
  4, 8, 4, 8, 4,
  2, 8, 8, 8, 8, 
  4, 8, 8, 8, 4, 8,
  8, 8, 2, 4,
  4, 8, 8, 8, 8, 8, 8,
  8, 4, 4, 8, 4,
  8, 4, 4, 4, 8,
  8, 4, 2, 8,
  3, 3, 8, 1
};

// LED pins
uint8_t red = 2;
uint8_t green = 3;
uint8_t blue = 4;
uint8_t yellow = 5;
uint8_t white = 6;

// LED array
// Idea here is that (note % 5) maps to an LED in this array
uint8_t lights[] = { red, green, blue, yellow, white };

void setup() {
  pinMode(buzzer, OUTPUT);
  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(blue, OUTPUT);
  pinMode(yellow, OUTPUT);
  pinMode(white, OUTPUT);
  
  // Number of notes in array
  int song_length = sizeof(song) / sizeof(song[0]);

  for (int note = 0; note < song_length; note++) {
    
    // 1750 just fits the song tempo. Don't ask me why. Something to do with BPM.
    int duration = 1750 / durations[note];
    
    if (song[note] != 0) { // If not rest
      
      // Scaled the frequency by 4 to get the note 2 octaves higher.
      // Don't ask me why using the higher octaves (i.e. NOTE_D5) didn't work. Came out distorted on the buzzer.
      tone(buzzer, 4 * song[note], duration);
    
      // note mod. 5 maps to some LED in the lights array
      digitalWrite(lights[note % 5], HIGH);
    }
    else { // Frequency is 0, equivalent to a "rest" in music -- play nothing
      noTone(buzzer);
    }
    delay(duration); // Wait for note to finish playing for its duration.
    digitalWrite(lights[note % 5], LOW); // Turn off the LED once note finishes playing
  }
}

void loop() {
  // No loop, plays once and upon reset button
}
