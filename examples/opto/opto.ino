/*
  Opto-isolated inputs, counters and encoder example for Sequent Microsystems Multi-IO HAT
    -->https://github.com/SequentMicrosystems/Sequent-multiio-Library
    Requirements: Any arduino card with I2C, Multi-IO HAT from Sequent Microsystems

    Reads the opto-isolated inputs, counts rising edges on input 1, measures the
    frequency and fill factor on input 2 and reads the quadrature encoder
    connected to inputs 3 and 4 (encoder 2).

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
  card.writeOptoEdge(1, SM_MULTIIO_EDGE_RISING); // count rising edges on input 1
  card.resetOptoCount(1);
  card.writeEncoderEnable(2, true);              // encoder on inputs 3 and 4
  card.resetEncoderCount(2);
}

void loop() {
  uint32_t count = 0;
  int32_t position = 0;

  if (!card.isAlive()) {
    return;
  }
  Serial.print("Inputs: ");
  Serial.print(card.readOpto(), BIN);
  Serial.print("  input 1: ");
  Serial.print(card.readOpto(1) ? "ON" : "OFF");
  if (card.readOptoCount(1, &count)) {
    Serial.print("  edges on 1: ");
    Serial.print(count);
  }
  Serial.print("  input 2: ");
  Serial.print(card.readOptoFrequency(2));
  Serial.print(" Hz, ");
  Serial.print(card.readOptoPwmFill(2));
  Serial.print(" %");
  if (card.readEncoderCount(2, &position)) {
    Serial.print("  encoder 2: ");
    Serial.print(position);
  }
  Serial.println();
  delay(500);
}
