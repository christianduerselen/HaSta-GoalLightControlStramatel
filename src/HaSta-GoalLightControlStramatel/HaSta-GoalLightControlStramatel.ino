#include "SoftwareSerial.h"
#include "StramatelProtocolParser.h"

const int RxPin = 2;
const int TxPin = 3;
const int Relay1Pin = 8;
const int Relay2Pin = 12;
const unsigned long FlashDuration = 100;
const int Baudrate = 19200;

SoftwareSerial serialInput(RxPin, TxPin);
StramatelProtocolParser protocolParser;
bool hornActive;
bool stripActive;
unsigned long _lastStripChange = 0;

void setup()
{
  pinMode(Relay1Pin, OUTPUT);
  pinMode(Relay2Pin, OUTPUT);

  // Configure serial receive (through SerialInput)
  serialInput.begin(Baudrate);
  while (!serialInput){};

  // Configure serial send (through RX/TX)
  Serial.begin(Baudrate);
  while (!Serial){};

  // Activate strips for 3 seconds on start to check function
  setState(true);
  delay(3000);
  setState(false);
}

void loop()
{
  // RECEIVE
  while (serialInput.available() > 0)
  {
    // Read next byte from input
    byte value = serialInput.read();

    Serial.write(value);

    protocolParser.push(value);
  }

  // PARSE
  if (protocolParser.isValidMessage())
  {
    // Parse horn state
    hornActive = protocolParser.isHornActive();
  }

  // CONTROL
  if (!hornActive)
  {
    // Reset strip state and timestamp
    stripActive = false;
    _lastStripChange = 0;
  }
  else if (millis() - _lastStripChange > FlashDuration)
  {
    stripActive = !stripActive;
    _lastStripChange = millis();
  }

  setState(stripActive);
}

void setState(bool value)
{
  digitalWrite(Relay1Pin, value ? HIGH : LOW);
  digitalWrite(Relay2Pin, value ? HIGH : LOW);
}