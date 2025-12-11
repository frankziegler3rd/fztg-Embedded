/*
 * Frank Ziegler, Tarosh Gurramkonda -- Assignment 6
 */

uint8_t pina = 10;
uint8_t pinb = 9;
uint8_t pinc = 8;
uint8_t pind = 7;
uint8_t pine = 6;
uint8_t pinf = 5;
uint8_t ping = 4;
uint8_t pindp = 3;
uint8_t button = 11;
uint8_t curr_dec = 0;
uint8_t prev_read = LOW;

void setup() {
  Serial.begin(9600);
  pinMode(pina, OUTPUT);
  pinMode(pinb, OUTPUT);
  pinMode(pinc, OUTPUT);
  pinMode(pind, OUTPUT);
  pinMode(pine, OUTPUT);
  pinMode(pinf, OUTPUT);
  pinMode(ping, OUTPUT);
  pinMode(pindp, OUTPUT);
  pinMode(button, INPUT_PULLUP);
  randomSeed(analogRead(0));
}

// Parts 1-4 divided up by separate functions. Un-comment the one you wish to run. 
void loop() {
  //part_one();
  //part_two();
  parts_three_and_four_combined();
}

void light_segments(int decimal) {
  digitalWrite(pindp, LOW); // Only turn this on when necessary
  
  // 1a) If the parameter is greater than 19, turn on the DOT on the 7 Segment Display, turn all other LEDs OFF.
  if (decimal > 19) {
    digitalWrite(pina, LOW);
    digitalWrite(pinb, LOW);
    digitalWrite(pinc, LOW);
    digitalWrite(pind, LOW);
    digitalWrite(pine, LOW);
    digitalWrite(pinf, LOW);
    digitalWrite(ping, LOW);
    digitalWrite(pindp, HIGH);
  }

  // 1b) If the parameter is negative, turn the display OFF.
  else if (decimal < 0) {
    digitalWrite(pina, LOW);
    digitalWrite(pinb, LOW);
    digitalWrite(pinc, LOW);
    digitalWrite(pind, LOW);
    digitalWrite(pine, LOW);
    digitalWrite(pinf, LOW);
    digitalWrite(ping, LOW);
  }

  // 1c&d) If parameter is in range [0, 19], push ones-place digit to display.
  // Note parameter % 10 is the ones place digit. Thus if parameter > 10, all we have to do is switch on the DOT. 
  // Use k-map groupings to determine segment value, write value to respective pins. 
  else {
    if (decimal > 9) {
      decimal %= 10;
      digitalWrite(pindp, HIGH);
    }
    bool W = decimal & 0x08;
    bool X = decimal & 0x04;
    bool Y = decimal & 0x02;
    bool Z = decimal & 0x01;
    bool a = W || Y || (X && Z) || (!X && !Z);
    bool b = !X || (!Y && !Z) || (Y && Z);
    bool c = !Y || Z || X;
    bool d = (!X && !Z) || (Y && !Z) || (X && !Y && Z) || (!X && Y && Z);
    bool e = (Y && !Z) || (!X && !Z);
    bool f = W || (!Y && !Z) || (X && !Y) || (X && !Z);
    bool g = W || (Y && !Z) || (X && !Y) || (!X && !W && Y);
    digitalWrite(pina, a);
    digitalWrite(pinb, b);
    digitalWrite(pinc, c);
    digitalWrite(pind, d);
    digitalWrite(pine, e);
    digitalWrite(pinf, f);
    digitalWrite(ping, g);
  }
}

// Assignment 6, Part 1
// Tests vals 0 - 23 and -1 - -5.
void part_one() {
  for (int i = 0; i < 24; i++) {
    light_segments(i);
    delay(500);
  }
  for (int i = -1; i > -6; i--) {
    light_segments(i);
    delay(500);
  }
}

// Assignment 6, Part 2
// Only lights the display upon READING /CHANGES/.
// When the reading changes from 1 to 0 (since we're using INPUT_PULLUP), only then do we switch the displayed number.
// Because the loop runs so fast, we take a reading every millisecond. Therefore, checking if the read is LOW is 
// not enough because the read is LOW for the entire duration of the button press. Only switching the number upon
// a change in read (from HIGH to LOW) is the way to combat this. A consequence of not implementing it this way
// is that the displayed number skips digits seemingly randomly. i.e. 1 press might = 0 (press) -> 01234 (release) -> 4.
void part_two() {
  uint8_t curr_read = digitalRead(button);
  delay(50);
  if (curr_read == LOW && prev_read == HIGH) {
      light_segments(curr_dec);
      curr_dec = (curr_dec + 1) % 10;
  }
  prev_read = curr_read;
}

// Assignment 6, Parts 3 & 4
// Utilizes Arduino's millis() function to perform tasks during a specified duration:
// millis() returns: Number of milliseconds passed since the program started.
// Thus, upon a LOW button reading, we set a start time at millis() [the current time that has elapsed since
// the beginning of sketch execution], and therefore the desired time frame of which we want to perform the
// repeated cycles of displaying 0-9 is millis() + 10000. 
// For the first 5000 ms, the delay is a (fixed but random) value from 50 to 150, and after the last 5000 ms 
// slows by 10ms per loop iteration. 
// After the loop is complete, display the number 5 times per instructions. 
void parts_three_and_four_combined() {
  uint8_t read = digitalRead(button);
  if (read == LOW) {
    unsigned long start = millis();
    int dec = 0;
    int ndelay = random(50, 150);
    while (millis() - start < 10000) {
      if (millis() - start > 5000) {
        ndelay += 10;
      }
      dec = (dec + 1) % 10;
      light_segments(dec);
      delay(ndelay);
    }
    for (int i = 0; i < 6; i++) {
      light_segments(dec);
      delay(500);
      light_segments(-1);
      delay(500);
    }
    light_segments(-1);
  }
  else {
    light_segments(-1);
  }
}