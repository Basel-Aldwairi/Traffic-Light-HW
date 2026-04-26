#include <Arduino.h>

const int RED = 0;
const int YELLOW = 1;
const int GREEN = 2;
const int PEDESTRIAN_RED = 3;

const int RED_LED = 25;
const int YELLOW_LED = 26;
const int GREEN_LED = 27;

int pins[] = {RED_LED, YELLOW_LED, GREEN_LED, RED_LED};

const int BUTTON = 33;
volatile int count = 0;
long debounceTime;
const int DEBOUNCE = 200;

const int seconds = 300;
int timings[] = {10 * seconds, 3 * seconds, 10 * seconds, 8 * seconds};
volatile long stateChangeTime;

volatile int currentState = GREEN;
volatile int newInfo = 0;

String stateString[] = {
    "Red Light",
    "Yellow Light",
    "Green Light",
    "Pedestrian Red Light",
};

void IRAM_ATTR pressCounter();
void goNext();
void printInfo();

void setup()
{
  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  pinMode(BUTTON, INPUT);
  attachInterrupt(digitalPinToInterrupt(BUTTON), pressCounter, RISING);

  // stateChangeTime = millis() + timings[currentState];
  Serial.begin(115200);
}

void loop()
{
  if (newInfo)
  {
    printInfo();
    newInfo = 0;
  }

  if (millis() >= stateChangeTime)
  {
    goNext();
  }
}

void IRAM_ATTR pressCounter()
{
  if (millis() < debounceTime)
    return;

  if (currentState == RED || currentState == PEDESTRIAN_RED)
    return;

  count++;
  debounceTime = millis() + DEBOUNCE;
  newInfo = 1;
}

void goNext()
{

  digitalWrite(pins[currentState], LOW);

  if (count >= 3)
  {
    currentState = PEDESTRIAN_RED;
  }
  else if (currentState == PEDESTRIAN_RED)
    currentState = GREEN;

  else
    currentState = (currentState + 1) % 3;

  if (currentState == RED || currentState == PEDESTRIAN_RED)
    count = 0;

  digitalWrite(pins[currentState], HIGH);
  stateChangeTime = millis() + timings[currentState];
  newInfo = 1;
}

void printInfo()
{
  Serial.println();
  Serial.print("State : ");
  Serial.println(stateString[currentState]);
  Serial.print("Count : ");
  Serial.println(count);
  Serial.println();
  // Serial.printf("State : %s\nCount : %d", stateString[currentState], count);
}