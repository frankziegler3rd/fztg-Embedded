/*
 * Frank Ziegler, Tarosh Gurramkonda -- Asignment 7, parts 1 - 4
 */ 

const int pind1 = 2;
const int pind2 = 6;
const int pind3 = 5;
const int pind4 = A7;
int rand_num = 0;
int pindp = 10;

class SevenSegmentDisplay {

  private:
    // 4 variables hold current state, can be used to consistently refresh.
    int seg1Value;  // d1 value
    int seg2Value;  // d2 value
    int seg3Value;  // d3 value
    int seg4Value;  // d4 value

    // change these to match your pins
    int pina = 3;
    int pinf = 4;
    int pinb = 7;
    int pine = 8;
    int pind = 9;
    int pinc = 11;
    int ping = 12;
    
    // state variables for mode sets. Could use a single byte instead of two booleans to reduce fields
    bool incrementMode = false;
    bool segmentMode = false;

    // The current segment that writes will write to.
    int segmentValue = pind1;

    void clearLED();
    void write(int num);
    void setMode(int dpin);
    void updateState(int seg, int value);
    int getNextSegmentMode();

  public:
    SevenSegmentDisplay();
    void writeNumber(int segment, int number);
    void setIncrementMode(bool setValue);
    int getSegmentValue(int segment);
    void setSegmentValue(int segment, int value);
    void increment(int segment);
    void changeSegmentMode();
    void setSegmentMode(bool segmentModeSet);
    int getCurrentSegment();
    void turnOff();
};

//Turns off all segments on all pins
void SevenSegmentDisplay::turnOff() {
  int currentSeg = segmentValue;
  segmentValue = pind1;
  clearLED();
  segmentValue = pind2;
  clearLED();
  segmentValue = pind3;
  clearLED();
  segmentValue = pind4;
  clearLED();
  segmentValue = currentSeg;
}

// Accessor method to retrieve the current set segment.
int SevenSegmentDisplay::getCurrentSegment() {
  return segmentValue;
}

// Used to rotate through the segments with button presses. D1 returns D2, D2 returns D3, etc.
int SevenSegmentDisplay::getNextSegmentMode() {
  switch(segmentValue){
    case pind1:
    return pind2;
    case pind2:
    return pind3;
    case pind3:
    return pind4;
    case pind4:
    return pind1;
  }
}

// Used with button presses to switch the segment you want to change.
void SevenSegmentDisplay::changeSegmentMode() {
  if (!segmentMode) {
    setSegmentMode(true);
    segmentValue = getNextSegmentMode();
  }
}

// Used to turn off segment mode when your button presses are not being ready anymore.
void SevenSegmentDisplay::setSegmentMode(bool segmentModeSet) {
  segmentMode = segmentModeSet;
}

// Given a segment, return the value contained within
int SevenSegmentDisplay::getSegmentValue(int segment) {
	switch(segment) {
		case pind1:
		return seg1Value;
    case pind2:
		return seg2Value;
    case pind3:
		return seg3Value;
    case pind4:
		return seg4Value;
  }
  return -1;
}

// Given a segment, set a given value to that segment.
// I only added this for part 3. When incrementing the hour from 12 to 1, I was initially performing display.writeNumber(pind1, 0),
// because digitalWrite(pind1, HIGH) would never change the actual segment value stored in seg1. 
// This resulted in 0 being VERY briefly written and displayed in pind1, which is undesirable.
// Having this function helps write the value 0 to the segment, but not actually display it. 
void SevenSegmentDisplay::setSegmentValue(int segment, int value) {
  switch(segment) {
    case pind1:
		seg1Value = value;
    case pind2:
		seg2Value = value;
    case pind3:
		seg3Value = value;
    case pind4:
		seg4Value = value;
  }
}

// Identify individual increment requests.
void SevenSegmentDisplay::increment(int segment) {

  if (!incrementMode) {
    setIncrementMode(true);
    int segmentValue = getSegmentValue(segment);
    writeNumber(segment, ++segmentValue%10);
  }
}

// Change the internal state by taking the segment given by seg and setting it to value.
void SevenSegmentDisplay::updateState(int seg, int value) {
  switch (seg) {
    case pind1:
      seg1Value = value;
      break;
    case pind2:
      seg2Value = value;
      break;
    case pind3:
      seg3Value = value;
      break;
    case pind4:
      seg4Value = value;
      break;
  }
}

// Turning increment mode off and on to identify button presses.
void SevenSegmentDisplay::setIncrementMode(bool setValue) {
	incrementMode = setValue;
}

// Turn all segments off except for the one given by the parameter.
void SevenSegmentDisplay::setMode(int dpin) {
  digitalWrite(pind1, HIGH);
  digitalWrite(pind2, HIGH);
  digitalWrite(pind3, HIGH);
  digitalWrite(pind4, HIGH);
  digitalWrite(dpin, LOW);
}

// Push the number to the given segment.
void SevenSegmentDisplay::writeNumber(int segment, int number) {
  updateState(segment, number);
  setMode(segment);
  clearLED();
  write(number);
  delay(5);
}

// Constructor default state turns all D pins off.
SevenSegmentDisplay::SevenSegmentDisplay() {
  pinMode(pind1, OUTPUT);
  pinMode(pind2, OUTPUT);
  pinMode(pind3, OUTPUT);
  pinMode(pind4, OUTPUT);
  pinMode(pina, OUTPUT);
  pinMode(pinb, OUTPUT);
  pinMode(pinc, OUTPUT);
  pinMode(pind, OUTPUT);
  pinMode(pine, OUTPUT);
  pinMode(pinf, OUTPUT);
  pinMode(ping, OUTPUT);
  pinMode(pindp, OUTPUT);
  digitalWrite(pind1, HIGH);
  digitalWrite(pind2, HIGH);
  digitalWrite(pind3, HIGH);
  digitalWrite(pind4, HIGH);
}

// Turn all segments off
void SevenSegmentDisplay::clearLED() {
  digitalWrite(pina, LOW);
  digitalWrite(pinb, LOW);
  digitalWrite(pinc, LOW);
  digitalWrite(pind, LOW);
  digitalWrite(pine, LOW);
  digitalWrite(pinf, LOW);
  digitalWrite(ping, LOW);
}

// Write num out to the a-g lines
void SevenSegmentDisplay::write(int num) {
    bool W,X,Y,Z;
    bool a,b,c,d,e,f,g;
    Z = num & 1; 
    num = num >> 1;
    Y = num & 1;
    num = num >> 1;
    X = num & 1;
    num = num >> 1;
    W = num & 1;
    
    a = W+Y+X*Z+!X*!Z;
    b = !X+!Y*!Z+Y*Z;
    c = X+!Y+Z;
    d = W+!X*!Z+!X*Y+Y*!Z+X*!Y*Z;
    e = !X*!Z+Y*!Z;
    f = W+X*!Y+X*!Z+!Y*!Z;
    g = W+X*!Y+!X*Y+Y*!Z;

    digitalWrite(pina, a);
    digitalWrite(pinb, b);
    digitalWrite(pinc, c);
    digitalWrite(pind, d);
    digitalWrite(pine, e);
    digitalWrite(pinf, f);
    digitalWrite(ping, g);
}

SevenSegmentDisplay display;

void setup() {
  Serial.begin(9600);
  pinMode(A0, INPUT_PULLUP);
  pinMode(A4, INPUT_PULLUP);
  randomSeed(analogRead(A2));
}

// All four parts of assignment 7 assigned their own function. Uncomment the one you wish to test, and comment out the rest.
void loop() {
  // part_one();
  // part_two();
  // part_three();
   part_four();
}

/* 1) Install the extended 7 segment display. Connect a button to the micro controller. When the button is pressed the display should 
 * show a random number between 0 and 9999, inclusive. Numbers such as 127 should not display anything in the first display digit. The 
 * numbers should switch once per button press.
 */ 
void part_one() {
  // variables to handle debounce
  static unsigned long lastPressTimeA4 = 0;
  const unsigned long debounceDelay = 200;
  unsigned long currentTime = millis();
  if (!digitalRead(A4) && (currentTime - lastPressTimeA4) > debounceDelay) {
    rand_num = random(0, 10000);
    lastPressTimeA4 = currentTime;
  }
    int d4val = rand_num % 10;
    int d3val = (rand_num % 100) / 10;
    int d2val = (rand_num % 1000) / 100;
    int d1val = (rand_num % 10000) / 1000;
    if (d1val == 0) {
      digitalWrite(pind1, HIGH);
    } else {
      display.writeNumber(pind1, d1val);
    }
    if (d1val == 0 && d2val == 0) {
      digitalWrite(pind2, HIGH);

    } else {
      display.writeNumber(pind2, d2val);
    }
    if (d1val == 0 && d2val == 0 && d3val == 0) {
      digitalWrite(pind3, HIGH);

    } else {
      display.writeNumber(pind3, d3val);
    }
    display.writeNumber(pind4, d4val);
}

/* 2) Install a second button. The first button will be used to cycle through the numbers 0-9 and also off. The second button will be 
 * used to change the display digit position. For example, you will start with all digits off. The digit position will default to the 
 * leftmost digit. When you press the first button, the numbers will cycle through the possible values. If you press the second button, 
 * the previous digit will persist, and you will be able to change the second digit. If you press the position button enough times, it 
 * should cycle back to the beginning. Make sure to show that you can cycle through 0-9 as well as off.
 */
void part_two() {
  static int segments[] = {pind1, pind2, pind3, pind4};
  static int segmentToIncrement = 0; // default leftmost digit
  // variables to handle debounce
  static unsigned long lastPressTimeA0 = 0;
  static unsigned long lastPressTimeA4 = 0;
  const unsigned long debounceDelay = 200;
  unsigned long currentTime = millis();

  display.writeNumber(pind1, display.getSegmentValue(pind1));
  display.writeNumber(pind2, display.getSegmentValue(pind2));
  display.writeNumber(pind3, display.getSegmentValue(pind3));
  display.writeNumber(pind4, display.getSegmentValue(pind4));
  
  // increment the current segment
  if (!digitalRead(A0) && (currentTime - lastPressTimeA0 > debounceDelay)) {
    lastPressTimeA0 = currentTime;
    segmentToIncrement = (segmentToIncrement + 1) % 4;
  }

  // move the digit position right one
  if (!digitalRead(A4) && (currentTime - lastPressTimeA4 > debounceDelay)) {
    lastPressTimeA4 = currentTime;
    display.increment(segments[segmentToIncrement]);
  } else {
    display.setIncrementMode(false);
  }
}

/* 3) Extended 7 segment displays are used frequently in automobiles to show the dashboard clock. One of the important things we want to
 * do is to be able to set the clock on our dashboard. Use the display to implement this feature with two buttons.  Button 1 should shift 
 * the current segment focus to either MINUTE MODE or HOUR MODE. When in MINUTE MODE you can change the minute display to numbers 0-59.  
 * Nothing higher should be available.  When you are in HOUR MODE you should be able to change the hour from 1-12. Note there is no hour 0. 
 * You should only be able to end up with REAL times. The DOT will tell us whether or not the time is in PM.  To set the dot, you have to 
 * go to hour 12.  If the DP is off, and you increment to 12, the DP should go on.  If you are at 11 and increment to 12 and the DP is on, 
 * it should go off.
 */
void part_three() {
  static int clockMode = 0; // 0 for HOUR mode, 1 for MINUTE mode
  static uint8_t modeButton = A0; // button to switch modes
  static uint8_t incrementButton = A4;
  static bool pm = false;
  // variables to handle debounce
  static unsigned long lastPressTimeModeButton = 0;
  static unsigned long lastPressTimeIncrementButton = 0;
  const unsigned long debounceDelay = 200;
  unsigned long currentTime = millis();

  int d1val = display.getSegmentValue(pind1);
  int d2val = display.getSegmentValue(pind2);
  int d3val = display.getSegmentValue(pind3);
  int d4val = display.getSegmentValue(pind4);

  if (d1val + d2val + d3val + d4val == 0) { // this is only true on start for this function. 
    display.writeNumber(pind1, 1);
    display.writeNumber(pind2, 0);
    display.writeNumber(pind3, 0);
    display.writeNumber(pind4, 0);
  }

  if (d1val == 0) {
    digitalWrite(pind1, HIGH);
  } else {
    display.writeNumber(pind1, d1val);
  }
  display.writeNumber(pind2, d2val);
  display.writeNumber(pind3, d3val);
  display.writeNumber(pind4, d4val);
  
  // if the mode button is pressed,
  if (!digitalRead(modeButton) && currentTime - lastPressTimeModeButton > debounceDelay) {
    clockMode = 1 - clockMode; // flip the mode
    lastPressTimeModeButton = currentTime;
  }

  // if the increment button is pressed, check the mode (hour or minute)
  // increment the appropriate digits
  if (!digitalRead(incrementButton) && currentTime - lastPressTimeIncrementButton > debounceDelay) {
    lastPressTimeIncrementButton = currentTime;
    switch (clockMode) {
      case 0: { // HOUR MODE
        // grab the next hour and increment it by 1 unless the current hour is 12, in which case make it 1
        int nextHour = d1val * 10 + d2val;
        nextHour = (nextHour == 12) ? 1 : nextHour + 1;
        // flip the dot on if the hour reaches 12
        if (nextHour == 12) {
          pm = !pm;
          digitalWrite(pindp, pm);
        }
        // OK, this part, idk why this works -- but if this isn't here, the hours loop between 11 and 12
        // my initial thought was that this wasn't needed, and the following 'if' statement 4 lines below this one
        // should work. But d1val is never 0 if pind1 is written HIGH. 
        if (nextHour == 1) {
          display.setSegmentValue(pind1, 0);
        }
        // write the appropriate number to each segment (nothing to d1 if hour < 10)
        if (nextHour < 10) {
          digitalWrite(pind1, HIGH);
        } 
        else {
          display.writeNumber(pind1, nextHour / 10);
        }
        display.writeNumber(pind2, nextHour % 10);
        break;
      }
      case 1: { // MINUTE MODE
        int nextMinute = d3val * 10 + d4val;
        // get the next minute, if it's 59 the next minute should be 0
        nextMinute = (nextMinute == 59) ? 0 : nextMinute + 1;
        // write the appropriate number to each segment
        display.writeNumber(pind3, nextMinute / 10);
        display.writeNumber(pind4, nextMinute % 10);
        break;
      }
    }
  }
}

// cutie little helper for part_four function
int checkScore(int die1, int die2, int die3) {
  if (die1 == die2) return die3;
  else if (die1 == die3) return die2;
  else if (die2 == die3) return die1;
  else return -1;
}

/* 4) Cee-lo is a dice game that is played with 3 dice. The goal is to get 2 like dice, and your score is the third die.  If you do not get
 * 2 like dice, you get to roll again until you do. Between two players, the higher dice total wins. Assume you are rolling three standard 
 * six sided die.  Develop a system where pushing button A "rolls the dice" which randomly changes the numbers on three of your panels at 
 * the same time and assesses whether there are 2 like numbers.  If there are it places the third number into the fourth digit display. That 
 * is the players score.  The other player can then roll their dice by pressing the button. The score from the first roll should maintain 
 * its presence so we know what number to beat. If no score occurs, we should be able to hit the button to roll again. The button should not 
 * work in the middle of the game. It should only work when it is time to roll. Once the winning number has been determined turn off all the 
 * other segments except for the score segment, which will contain the correct high score.
 * 
 * Game starts [ 0 0 0 null ]
 * Player 1 rolls (presses button) until 2 of the three left most digits match, i.e.
 * [ X Y X Y ] -- where Y is player one's score. 
 * Player 2 rolls i.e. [ P Q R Y ] where Y is player one's score. 
 * Player 2 gets a match, i.e. [ P Q P Q ] -- where Q is player two's score.
 * Player presses button --> [ null null null max(Y, Q) ]
 * Player presses button again --> game resets, player one's round restarts. 
 */
void part_four() {
  // variables to track debounce
  static unsigned long lastPressTimeA0 = 0;
  const unsigned long debounceDelay = 200;  
  unsigned long currentTime = millis();

  static int die1 = 0, die2 = 0, die3 = 0;
  static int p1Score = -1, p2Score = -1;
  static int winningScore = -1;
  static int turn = 1;
  // game logic
  if (!digitalRead(A0) && currentTime - lastPressTimeA0 > debounceDelay) {
    lastPressTimeA0 = currentTime;
    die1 = random(1, 7);
    die2 = random(1, 7);
    die3 = random(1, 7);
    // player one's turn, 
    // move onto turn 2 when player one gets a score
    // display player one's score to the right, button press from here starts player two's turn
    if (turn == 1) {
      p1Score = checkScore(die1, die2, die3);
      if (p1Score > -1) {
        turn = 2;
      }
    } 
    // player two's turn
    // move onto turn 3 when player two gets a score
    // display player two's score to the right, button press from here displays the winning score
    else if (turn == 2) {
      p2Score = checkScore(die1, die2, die3);
      if (p2Score > -1) {
        turn = 3;
      }
    }
    // winning turn, display winning score
    // button press from here resets the game and starts player one's round again
    else if (turn == 3) {
      winningScore = max(p1Score, p2Score);
      turn = 4;
      Serial.print("Winning score: ");
      Serial.println(winningScore);
    }
    // reset the game
    // displays [ 0 0 0 null ] like the first round
    else if (turn == 4) {
      turn = 1;
      p1Score = -1, p2Score = -1, winningScore = -1;
      die1 = 0, die2 = 0, die3 = 0;
    }
  }
  // display logic
  if (p1Score == -1 && p2Score == -1) {
    display.writeNumber(pind1, die1);
    display.writeNumber(pind2, die2);
    display.writeNumber(pind3, die3);
    digitalWrite(pind4, HIGH);
  }
  else if (p1Score > -1 && p2Score == -1) {
    display.writeNumber(pind1, die1);
    display.writeNumber(pind2, die2);
    display.writeNumber(pind3, die3);
    display.writeNumber(pind4, p1Score);
  }
  else if (p1Score > -1 && p2Score > -1 && winningScore == -1) {
    display.writeNumber(pind1, die1);
    display.writeNumber(pind2, die2);
    display.writeNumber(pind3, die3);
    display.writeNumber(pind4, p2Score);
  }
  else if (winningScore > -1) {
    display.turnOff();
    display.writeNumber(pind4, winningScore);
  }
}
