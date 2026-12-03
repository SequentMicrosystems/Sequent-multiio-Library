/*
  RTC, watchdog and diagnostics example for Sequent Microsystems Multi-IO HAT
    -->https://github.com/SequentMicrosystems/Sequent-multiio-Library
    Requirements: Any arduino card with I2C, Multi-IO HAT from Sequent Microsystems

    The card has a watchdog timer. If it is not reloaded within the period, the card
    cuts the power it supplies to the host for the "off period", then restores it.
    This example prints the card diagnostics and the RTC time, sets the watchdog
    period and reloads it regularly.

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

static void print2(uint8_t val) {
  if (val < 10) {
    Serial.print('0');
  }
  Serial.print(val);
}

void setup() {
  uint8_t major = 0, minor = 0;

  Serial.begin(115200);
  delay(2000);

  if (!card.begin()) {
    Serial.println("Multi-IO card NOT detected!");
    return;
  }
  if (card.readFirmwareVersion(&major, &minor)) {
    Serial.print("Firmware ");
    Serial.print(major);
    Serial.print(".");
    Serial.println(minor);
  }
  Serial.print("Supply voltage: ");
  Serial.print(card.readCpuVoltage());
  Serial.print(" V, CPU temperature: ");
  Serial.print(card.readCpuTemperature());
  Serial.println(" C");

  // uncomment to set the clock to 2026-01-15 12:30:00
  // card.writeRtc(26, 1, 15, 12, 30, 0);

  card.wdtSetPeriod(30); // reload at least every 30 s
  Serial.print("Watchdog period: ");
  Serial.print(card.wdtGetPeriod());
  Serial.print(" s, resets so far: ");
  Serial.println(card.wdtGetResetCount());
}

void loop() {
  uint8_t year, month, day, hour, minute, second;

  if (!card.isAlive()) {
    return;
  }
  card.wdtReload();
  if (card.readRtc(&year, &month, &day, &hour, &minute, &second)) {
    Serial.print("RTC: 20");
    print2(year);
    Serial.print("-");
    print2(month);
    Serial.print("-");
    print2(day);
    Serial.print(" ");
    print2(hour);
    Serial.print(":");
    print2(minute);
    Serial.print(":");
    print2(second);
    Serial.println();
  }
  delay(10000);
}
