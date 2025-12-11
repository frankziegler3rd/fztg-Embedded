/*
 * Frank Ziegler, Tarosh Gurramkonda -- Assignment 8, parts 1 - 4
 */
#include <dht_nonblocking.h>
#include <RTClib.h>

#define DHT_SENSOR_TYPE DHT_TYPE_11
#define DHT_SENSOR_PIN 2

DHT_nonblocking dht_sensor(DHT_SENSOR_PIN, DHT_SENSOR_TYPE);
RTC_DS1307 rtc;
float temperature = 0.0;
float humidity = 0.0;
const int button_pin = 4;

void setup() {
  pinMode(button_pin, INPUT_PULLUP);
  Serial.begin(9600);
  if (!rtc.begin()) {
    Serial.println("No RTC component detected");
    while(1);
  }
  else {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
}

void loop() {
  //part_one();
  //part_two();
  //part_three();
  //part_four();
}

/*
 * Function from slides
 */
bool reading_available(float *temperature, float *humidity) {
  static unsigned long timestamp = millis( );
  if(millis() - timestamp > 3000ul) {
    if(dht_sensor.measure(temperature, humidity)) {
        timestamp = millis();
        return true;
    }
  }
  return false;
}

/*
 * Helper function to print temperature for parts 1, 2, and 4.
 */
void print_temperature(bool celsius) { 
  if (celsius) {
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println("℃");
    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println("%");
  }
  else {
    Serial.print("Temperature: ");
    Serial.print(temperature * (9.0/5.0) + 32);
    Serial.println("℉");
    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println("%");
  }  
}

/*
 * Helper function to print timestamp for parts 3 and 4.
 */
void print_timestamp(DateTime time) {
  Serial.print(time.month());
  Serial.print("/");
  Serial.print(time.day());
  Serial.print("/");
  Serial.print(time.year());
  Serial.print(" -- ");
  int hour = time.hour() % 12;
  Serial.print(hour % 12 == 0 ? 12 : hour);
  Serial.print(":");
  Serial.print(time.minute());
  Serial.print(":");
  Serial.println(time.second());
}

/*
 * 1) Connect the DHT11 sensor to your device and make sure that it is receiving adequate readings. Display those readings to the console.
 */
void part_one() {
  if (reading_available(&temperature, &humidity)) {
    print_temperature(true);
  }
}

/*
 * 2) The DHT11 sensor gives readings in Celsius. Connect a button that will allow you to toggle between printing Celsius and Fahrenheit.
 */
void part_two() {
  static int debounce_delay = 300;
  static unsigned long last_press = millis();
  static bool celsius = true;
  if (!digitalRead(button_pin) && (millis() - last_press) > debounce_delay) {
    last_press = millis();
    celsius = !celsius;
    if (celsius) {Serial.println("Celsius");} else {Serial.println("Fahrenheit");}
  }
  if (reading_available(&temperature, &humidity)) {
    print_temperature(celsius);
  }
}

/*
 * 3) Connect the RTC component and make sure you are getting accurate time readings. In your video show the code that is producing the 
 * time readings and then show your serial console printing out a well parsed output message that tells the full time information using 
 * year, month, day, hour, minute and second.
 */
void part_three() {
  DateTime right_now = rtc.now();
  int second = right_now.second();
  static int prev_second = second;
  if (second != prev_second) { // suppresses prints in between so that it prints only once a second
    prev_second = second;
    print_timestamp(right_now);
  }
}

/*
 * 4) Connect the two devices to your microcontroller so that the temperature and humidity values are printed to the console with the full 
 * time stamp that the reading was taken.
 */
 void part_four() {
  if (reading_available(&temperature, &humidity)) {
    DateTime right_now = rtc.now();
    print_temperature(true);
    print_timestamp(right_now);
  }
 }