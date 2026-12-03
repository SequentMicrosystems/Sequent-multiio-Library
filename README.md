# Sequent-multiio-Library
Arduino library for Sequent Microsystems [Multi-IO 8-Layer Stackable HAT for Raspberry Pi](https://sequentmicrosystems.com/products/multi-io-hat-8-layer-stackable-hat-for-raspberry-pi)

The register map and behaviour are ported from the card's Raspberry Pi driver, [multiio-rpi](https://github.com/SequentMicrosystems/multiio-rpi).

## Install
### Library manager
Go to **Tools**>>**Manage Libraries..** menu and search for *SM_MULTIIO* and click install
### Manual install
To download click <>Code > [Download ZIP](https://github.com/SequentMicrosystems/Sequent-multiio-Library/archive/refs/heads/main.zip) button from the main [page](https://github.com/SequentMicrosystems/Sequent-multiio-Library), rename the uncompressed folder to "SM_MULTIIO"
and copy to the libraries subdirectory of your sketchbook directory ("This PC > Documents > Arduino > libraries" for a Windows PC
 or "Home > arduino > libraries" on Linux PC). Now launch the Arduino environment. If you open the Sketch > Include Library menu, you should see SM_MULTIIO inside.
 The library will be compiled with sketches that use it. Open an arduino sketch, go to File > Examples > SM_MULTIIO > and choose your example to run.

## Usage
There are three ways to control the Multi-IO HAT from the Arduino environment.

### Method 1: Using any Arduino controller
You can use this method with any Arduino card with an I2C port by connecting I2C-SDA, I2C-SCL, +5V and GND, as shown in the following table.

| SIGNAL | PIN# |CONN| PIN# | SIGNAL|
|---|---|---|---|---|
| | --1 | O - O | 2-- |  +5V |
| I2C-SDA | --3| O - O | 4-- |  +5V |
| I2C-SCL |-- 5|O - O| 6--|  GND |
|  |-- 7|O - O| 8--||
| GND |-- 9|O - O|10--||
| |--11|O - O|12--||
| |--13|O - O|14--| GND|
| |--15|O - O|16--||
||--17|O - O|18--||
||--19|O - O|20--|  GND|
||--21|O - O|22--||
||--23|O - O|24--||
|GND |--25|O - O|26--||
||--27|O - O|28--||
||--29|O - O|30--|  GND|
||--31|O - O|32--||
||--33|O - O|34--|  GND|
||--35|O - O|36--||
||--37|O - O|38--||
|GND |--39|O - O|40--||

### Method 2: Using the SM Arduino Raspberry Pi Replacement Kit
Sequent Microsystems [Arduino Uno, Nano, Teensy, Feather or ESP32 Raspberry Pi Replacement Kit](https://sequentmicrosystems.com/products/raspberry-pi-replacement-card) is an inexpensive adapter which can be used to control any of our HATs using Uno, Nano, Teensy, Feather or ESP32. Plug the Multi-IO HAT into the 40 pin connector of the adapter and write your Arduino software.

### Method 3: Using the SM ESP32-Pi Raspberry Pi Alternative Card
ESP32-Pi is a Raspberry Pi alternate solution that can directly control the Multi-IO HAT.
In your sketchbook set the board type to DOIT ESP32 DEVKIT V1: Tool >> Board >> ESP32 Arduino >> DOIT ESP32 DEVKIT V1

If you start the I2C bus yourself (for example `Wire.begin(sda, scl)` on an ESP32), call `card.begin(false)` so the library does not restart it.

## Examples
- **outputs**: relays, LEDs, DC motor, servos and the push button.
- **analog**: set the 0-10V and 4-20mA outputs, read the 0-10V and 4-20mA inputs and the RTD channels.
- **opto**: read the opto-isolated inputs, count edges, measure frequency and PWM fill, read a quadrature encoder.
- **board**: firmware version, diagnostics, real time clock and watchdog.

## Functions prototypes
Channel numbers start at 1, as printed on the card. Bitmaps use bit 0 for channel 1.
Float getters of voltages, currents, motor and servo return `SM_MULTIIO_READ_ERROR` (-1000) on error.

```C++
SM_MULTIIO(uint8_t stack = 0, TwoWire *wire = &Wire); // stack level from the DIP switches [0..7]
bool begin(bool initWire = true);  // detect the card, returns true if found
bool isAlive();                    // card detected by begin()

// Relays (1..2)
bool writeRelay(uint8_t relay, bool val);
bool writeRelay(uint8_t val);      // all relays as a bitmap [0..3]
bool readRelay(uint8_t relay);
int readRelay();                   // bitmap, -1 on error

// General purpose LEDs (1..6)
bool writeLed(uint8_t led, bool val);
bool writeLed(uint8_t val);        // all LEDs as a bitmap [0..63]
bool readLed(uint8_t led);
int readLed();                     // bitmap, -1 on error

// Opto-isolated inputs (1..4)
bool readOpto(uint8_t channel);
int readOpto();                    // bitmap, -1 on error
bool writeOptoEdge(uint8_t channel, uint8_t edges); // SM_MULTIIO_EDGE_NONE/RISING/FALLING/BOTH
int readOptoEdge(uint8_t channel); // 0..3, -1 on error
bool readOptoCount(uint8_t channel, uint32_t *count); // edge counter
bool resetOptoCount(uint8_t channel);
long readOptoFrequency(uint8_t channel); // Hz, -1 on error
float readOptoPwmFill(uint8_t channel);  // %, negative on error
bool writeOptoFilterInterval(uint16_t interval); // ms [0..10000] for all inputs, 0 = no filter
long readOptoFilterInterval();     // ms, -1 on error

// Quadrature encoders (1: inputs 1-2, 2: inputs 3-4)
bool writeEncoderEnable(uint8_t encoder, bool val);
bool readEncoderEnable(uint8_t encoder);
bool readEncoderCount(uint8_t encoder, int32_t *count); // signed
bool resetEncoderCount(uint8_t encoder);

// Analog inputs (1..2)
float readU10In(uint8_t channel);  // volts
float readI20In(uint8_t channel);  // milliamps
long readAdcRaw(uint8_t channel);  // raw ADC value, channel 1..4, -1 on error

// Analog outputs (1..2)
bool writeU10Out(uint8_t channel, float val); // volts [0..10]
float readU10Out(uint8_t channel);
bool writeI20Out(uint8_t channel, float val); // milliamps [4..20]
float readI20Out(uint8_t channel);

// RTD (1..2)
float readRtdTemp(uint8_t channel); // degrees Celsius, -273 on error
float readRtdRes(uint8_t channel);  // ohms, negative on error

// DC motor and servos
bool writeMotor(float speed);      // % [-100..100], the sign gives the direction
float readMotor();
bool writeServo(uint8_t channel, float position); // servo 1..2, % [-140..140]
float readServo(uint8_t channel);

// Push button
bool readButton();                 // current state, true = pushed
bool readButtonLatch();            // true if pushed since the last call (clears the latch)

// Real time clock (year 0..99 = 2000..2099)
bool readRtc(uint8_t *year, uint8_t *month, uint8_t *day, uint8_t *hour, uint8_t *minute, uint8_t *second);
bool writeRtc(uint8_t year, uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, uint8_t second);

// Calibration: send two points per channel; a wrong value miscalibrates the card
bool calibU10In(uint8_t channel, float val);  // volts, points at least 5V apart
bool calibU10InReset(uint8_t channel);
bool calibI20In(uint8_t channel, float val);  // milliamps, points at least 10mA apart
bool calibI20InReset(uint8_t channel);
bool calibU10Out(uint8_t channel, float val); // volts, points at least 5V apart
bool calibU10OutReset(uint8_t channel);
bool calibI20Out(uint8_t channel, float val); // milliamps, points at least 10mA apart
bool calibI20OutReset(uint8_t channel);
bool calibRtdRes(uint8_t channel, float val); // ohms
bool calibRtdResReset(uint8_t channel);
int readCalibrationStatus();       // SM_MULTIIO_CALIB_IN_PROGRESS/DONE/ERROR, -1 on error

// Board info and diagnostics
bool readFirmwareVersion(uint8_t *major, uint8_t *minor);
bool readHardwareVersion(uint8_t *major, uint8_t *minor);
float readCpuVoltage();            // volts
int readCpuTemperature();          // degrees Celsius

// Watchdog (all periods in seconds)
bool wdtReload();
bool wdtSetPeriod(uint16_t period);
long wdtGetPeriod();
bool wdtSetInitPeriod(uint16_t period);
long wdtGetInitPeriod();
bool wdtSetOffPeriod(uint32_t period);
long wdtGetOffPeriod();
long wdtGetResetCount();
bool wdtClearResetCount();

// RS485 port (Modbus RTU slave): mode 0 = disabled (port free for the host), 1 = Modbus RTU;
// baud 1200..115200; parity 0 = none, 1 = even, 2 = odd; address 1..254
bool writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits, uint8_t parity, uint8_t address);
bool readRS485Config(uint8_t *mode, uint32_t *baud, uint8_t *stopBits, uint8_t *parity, uint8_t *address);
```
