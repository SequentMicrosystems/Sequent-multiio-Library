/*
  Analog inputs, outputs and RTD example for Sequent Microsystems Multi-IO HAT
    -->https://github.com/SequentMicrosystems/Sequent-multiio-Library
    Requirements: Any arduino card with I2C, Multi-IO HAT from Sequent Microsystems

    Sets the 0-10V and 4-20mA outputs, then reads the 0-10V and 4-20mA inputs
    and the two RTD channels every second.

    Method 1:
      Connect I2C bus, 5V and GND from Arduino card to the Multi-IO HAT, pin map below
     SIGNAL  CONNECTOR    SIGNAL
      ---------------------------
           -- 1|O O| 2--  +5V
   I2C SDA -- 3|O O| 4--  +5V
   I2C SCL -- 5|O O| 6--  GND
           -- 7|O O| 8--
       GND -- 9|O O|10--
           --11|O O|12--
           --13|O O|14--  GND
           --15|O O|16--
           --17|O O|18--
           --19|O O|20--  GND
           --21|O O|22--
           --23|O O|24--
       GND --25|O O|26--
           --27|O O|28--
           --29|O O|30--  GND
           --31|O O|32--
           --33|O O|34--  GND
           --35|O O|36--
           --37|O O|38--
       GND --39|O O|40--

    Method 2:
    Use Sequent Microsystems Uno, Nano, Teensy, Feather, ESP32 Raspberry Pi Replacement Kit with your preferred arduino processor
    -->https://sequentmicrosystems.com/products/raspberry-pi-replacement-card

    Method 3:
     Use the Sequent Microsystems ESP32-Pi Raspberry Pi replacement connected directly to the Multi-IO card.
     Set the board type to DOIT ESP32 DEVKIT V1: Tool >> Board >> ESP32 Arduino >> DOIT ESP32 DEVKIT V1
     -->https://sequentmicrosystems.com/products/esp32-pi-low-cost-replacement-for-raspberry-pi
*/
#include <SM_MULTIIO.h>

SM_MULTIIO card(0); // stack level 0 (all DIP switches off)

void setup() {
  Serial.begin(115200);
  delay(2000);

  if (!card.begin()) {
    Serial.println("Multi-IO card NOT detected!");
    return;
  }
  Serial.println("Multi-IO card detected");
  card.writeU10Out(1, 2.5);  // 2.5 V on 0-10V output 1
  card.writeU10Out(2, 7.5);  // 7.5 V on 0-10V output 2
  card.writeI20Out(1, 4);    // 4 mA on 4-20mA output 1
  card.writeI20Out(2, 12.5); // 12.5 mA on 4-20mA output 2
}

void loop() {
  if (!card.isAlive()) {
    return;
  }
  for (uint8_t ch = 1; ch <= SM_MULTIIO_U_IN_CH_NO; ch++) {
    Serial.print("0-10V in ");
    Serial.print(ch);
    Serial.print(": ");
    Serial.print(card.readU10In(ch), 3);
    Serial.print(" V  ");
  }
  for (uint8_t ch = 1; ch <= SM_MULTIIO_I_IN_CH_NO; ch++) {
    Serial.print("4-20mA in ");
    Serial.print(ch);
    Serial.print(": ");
    Serial.print(card.readI20In(ch), 3);
    Serial.print(" mA  ");
  }
  Serial.println();
  for (uint8_t ch = 1; ch <= SM_MULTIIO_RTD_CH_NO; ch++) {
    Serial.print("RTD ");
    Serial.print(ch);
    Serial.print(": ");
    Serial.print(card.readRtdTemp(ch), 2);
    Serial.print(" C (");
    Serial.print(card.readRtdRes(ch), 2);
    Serial.print(" ohm)  ");
  }
  Serial.println();
  delay(1000);
}
