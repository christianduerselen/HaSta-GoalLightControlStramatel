#include "StramatelProtocolParser.h"

StramatelProtocolParser::StramatelProtocolParser()
{
};

void StramatelProtocolParser::push(byte value)
{
  // Reset pointer if overflow would happen
  if (_messagePointer >= MessageSize)
    _messagePointer = 0;

  // 0xF8 is the start code if a new message, therefore reset message pointer
  if (value == 0xF8)
    _messagePointer = 0;

  // Write value and advance pointer
  _message[_messagePointer] = value;
  _messagePointer++;
}

bool StramatelProtocolParser::isValidMessage()
{
  // A complete message must have been received
  if (_messagePointer != MessageSize)
    return false;

  // A message must start with 0xF8
  if (_message[0] != 0xF8)
    return false;

  // A message must follow with 0x35, 0x37 or 0x38
  if (_message[1] != 0x35)
    return false;

  return true;
}

bool StramatelProtocolParser::isHornActive()
{
  // Byte #20 must be 0x31
  return _message[19] == 0x31;
}