# HaSta-GoalLightControlStramatel

HaSta-GoalLightControlStramatel is an Arduino program used to control the red goal light LED strips from an incoming Stramatel protocol. The red strips are flashing with 10 Hz when the horn is active.

## Usage

HaSta-GoalLightControlStramatel is intended to be used on an Arduino Uno board. The Stramatel handball protocol is received through serial input e.g. via a RS485 shield. Two digital output pins control the LED state e.g. via a relays shield.

To keep the USB serial interface enabled, the protocol is received through a separate Rx-pin and the SoftwareSerial plugin.
Following is the pin usage for an Arduino Uno board:

- D2 - UART RX
- D3 - UART TX
- D8 - LED relay #1
- D12 - LED relay #2
