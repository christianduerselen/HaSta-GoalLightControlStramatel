#ifndef StramatelProtocolParser_h
#define StramatelProtocolParser_h

#include <Arduino.h>

const int MessageSize = 54;

class StramatelProtocolParser
{
  public:
    StramatelProtocolParser();
    void push(byte value);
	  bool isValidMessage();
	  bool isHornActive();
  private:
    byte _message[MessageSize];
    int _messagePointer = 0;
};

#endif