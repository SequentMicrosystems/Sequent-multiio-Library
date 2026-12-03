/*!
 * @file SM_MULTIIO.h
 *
 * Designed specifically to work with the Sequent Microsystems
 * Multi-IO 8-Layer Stackable HAT for Raspberry Pi
 *
 * ----> https://sequentmicrosystems.com/products/multi-io-hat-8-layer-stackable-hat-for-raspberry-pi
 *
 *   This card uses I2C to communicate.
 *   Register map and behaviour ported from the multiio-rpi driver:
 *   https://github.com/SequentMicrosystems/multiio-rpi
 *
 *   Written for Sequent Microsystems
 *
 *   Software License Agreement (MIT License)
 *
 *  Copyright (c) 2026, Sequent Microsystems
 *
 */
#ifndef __SM_MULTIIO__
#define __SM_MULTIIO__

#include <Arduino.h>
#include <Wire.h>

#define SM_MULTIIO_HW_I2C_BASE_ADD 0x06

#define SM_MULTIIO_OPTO_CH_NO 4
#define SM_MULTIIO_OPTO_ENC_CH_NO (SM_MULTIIO_OPTO_CH_NO / 2)
#define SM_MULTIIO_COUNTER_SIZE 4
#define SM_MULTIIO_ADC_RAW_CH_NO 4
#define SM_MULTIIO_ADC_RAW_VAL_SIZE 2
#define SM_MULTIIO_ANALOG_VAL_SIZE 2
#define SM_MULTIIO_SERVO_VAL_SIZE 2
#define SM_MULTIIO_SERVO_CH_NO 2
#define SM_MULTIIO_I_IN_CH_NO 2
#define SM_MULTIIO_U_IN_CH_NO 2
#define SM_MULTIIO_I_OUT_CH_NO 2
#define SM_MULTIIO_U_OUT_CH_NO 2
#define SM_MULTIIO_RTD_CH_NO 2
#define SM_MULTIIO_RTD_TEMP_DATA_SIZE 4
#define SM_MULTIIO_RTD_RES_DATA_SIZE 4
#define SM_MULTIIO_LED_CH_NO 6
#define SM_MULTIIO_RELAY_CH_NO 2
#define SM_MULTIIO_OPTO_FREQUENCY_DATA_SIZE 2
#define SM_MULTIIO_OPTO_FILL_FACTOR_SCALE 100
#define SM_MULTIIO_OPTO_MAX_FILT_INT_MS 10000

#define SM_MULTIIO_CALIBRATION_KEY 0xaa
#define SM_MULTIIO_RESET_CALIBRATION_KEY 0x55
#define SM_MULTIIO_WDT_RESET_SIGNATURE 0xca
#define SM_MULTIIO_WDT_RESET_COUNT_SIGNATURE 0xbe
#define SM_MULTIIO_WDT_MAX_OFF_INTERVAL_S (1UL << 20)

#define SM_MULTIIO_VOLT_TO_MILIVOLT 1000
#define SM_MULTIIO_MILIAMPER_TO_MICROAMPER 1000

// Error value returned by the float getters of signed analog quantities
// (voltages, currents, motor and servo), outside every valid reading
#define SM_MULTIIO_READ_ERROR -1000.0

// Opto input counting edges, see writeOptoEdge()
#define SM_MULTIIO_EDGE_NONE 0
#define SM_MULTIIO_EDGE_RISING 1
#define SM_MULTIIO_EDGE_FALLING 2
#define SM_MULTIIO_EDGE_BOTH 3

// Calibration status, see readCalibrationStatus()
enum
{
	SM_MULTIIO_CALIB_IN_PROGRESS = 0,
	SM_MULTIIO_CALIB_DONE,
	SM_MULTIIO_CALIB_ERROR,
};

// Calibration channels
enum
{
	SM_MULTIIO_CALIB_NOTHING = 0,
	SM_MULTIIO_CALIB_RTD_CH1,
	SM_MULTIIO_CALIB_U_IN_CH1 = SM_MULTIIO_CALIB_RTD_CH1 + SM_MULTIIO_RTD_CH_NO,
	SM_MULTIIO_CALIB_I_IN_CH1 = SM_MULTIIO_CALIB_U_IN_CH1 + SM_MULTIIO_U_IN_CH_NO,
	SM_MULTIIO_CALIB_U_OUT_CH1 = SM_MULTIIO_CALIB_I_IN_CH1 + SM_MULTIIO_I_IN_CH_NO,
	SM_MULTIIO_CALIB_I_OUT_CH1 = SM_MULTIIO_CALIB_U_OUT_CH1 + SM_MULTIIO_U_OUT_CH_NO,
	SM_MULTIIO_CALIB_LAST_CH = 10,
};

enum
{
	SM_MULTIIO_MEM_RELAYS,
	SM_MULTIIO_MEM_RELAY_SET,
	SM_MULTIIO_MEM_RELAY_CLR,
	SM_MULTIIO_MEM_LEDS,
	SM_MULTIIO_MEM_LED_SET,
	SM_MULTIIO_MEM_LED_CLR,
	SM_MULTIIO_MEM_OPTO,
	SM_MULTIIO_MEM_ANALOG_TYPE,
	SM_MULTIIO_MEM_U_IN,
	SM_MULTIIO_MEM_I_IN = SM_MULTIIO_MEM_U_IN
		+ SM_MULTIIO_U_IN_CH_NO * SM_MULTIIO_ANALOG_VAL_SIZE,
	SM_MULTIIO_MEM_U_OUT = SM_MULTIIO_MEM_I_IN
		+ SM_MULTIIO_I_IN_CH_NO * SM_MULTIIO_ANALOG_VAL_SIZE,
	SM_MULTIIO_MEM_I_OUT = SM_MULTIIO_MEM_U_OUT
		+ SM_MULTIIO_U_OUT_CH_NO * SM_MULTIIO_ANALOG_VAL_SIZE,
	SM_MULTIIO_MEM_MOT_VAL = SM_MULTIIO_MEM_I_OUT
		+ SM_MULTIIO_I_OUT_CH_NO * SM_MULTIIO_ANALOG_VAL_SIZE,
	SM_MULTIIO_MEM_SERVO_VAL1 = SM_MULTIIO_MEM_MOT_VAL + SM_MULTIIO_ADC_RAW_VAL_SIZE,
	SM_MULTIIO_MEM_SERVO_VAL2 = SM_MULTIIO_MEM_SERVO_VAL1 + SM_MULTIIO_SERVO_VAL_SIZE,
	SM_MULTIIO_MEM_RTD_VAL1_ADD = SM_MULTIIO_MEM_SERVO_VAL2 + SM_MULTIIO_SERVO_VAL_SIZE,
	SM_MULTIIO_MEM_RTD_RES1_ADD = SM_MULTIIO_MEM_RTD_VAL1_ADD
		+ SM_MULTIIO_RTD_CH_NO * SM_MULTIIO_RTD_TEMP_DATA_SIZE,
	SM_MULTIIO_MEM_DIAG_TEMPERATURE_ADD = SM_MULTIIO_MEM_RTD_RES1_ADD
		+ SM_MULTIIO_RTD_CH_NO * SM_MULTIIO_RTD_RES_DATA_SIZE,
	SM_MULTIIO_MEM_DIAG_3V3_MV_ADD,
	SM_MULTIIO_MEM_DIAG_3V3_MV_ADD1,
	SM_MULTIIO_MEM_OPTO_IT_RISING_ADD,
	SM_MULTIIO_MEM_OPTO_IT_FALLING_ADD,
	SM_MULTIIO_MEM_OPTO_ENC_ENABLE_ADD,
	SM_MULTIIO_MEM_OPTO_CNT_RST_ADD,
	SM_MULTIIO_MEM_OPTO_ENC_CNT_RST_ADD,
	SM_MULTIIO_MEM_OPTO_EDGE_COUNT_ADD,
	SM_MULTIIO_MEM_OPTO_ENC_COUNT_ADD = SM_MULTIIO_MEM_OPTO_EDGE_COUNT_ADD
		+ SM_MULTIIO_OPTO_CH_NO * SM_MULTIIO_COUNTER_SIZE,
	SM_MULTIIO_MEM_CALIB_VALUE = SM_MULTIIO_MEM_OPTO_ENC_COUNT_ADD
		+ SM_MULTIIO_OPTO_CH_NO * SM_MULTIIO_COUNTER_SIZE / 2,
	SM_MULTIIO_MEM_CALIB_CHANNEL = SM_MULTIIO_MEM_CALIB_VALUE + 4, // float
	SM_MULTIIO_MEM_CALIB_KEY,
	SM_MULTIIO_MEM_CALIB_STATUS,
	SM_MULTIIO_RTC_YEAR_ADD,
	SM_MULTIIO_RTC_MONTH_ADD,
	SM_MULTIIO_RTC_DAY_ADD,
	SM_MULTIIO_RTC_HOUR_ADD,
	SM_MULTIIO_RTC_MINUTE_ADD,
	SM_MULTIIO_RTC_SECOND_ADD,
	SM_MULTIIO_RTC_SET_YEAR_ADD,
	SM_MULTIIO_RTC_SET_MONTH_ADD,
	SM_MULTIIO_RTC_SET_DAY_ADD,
	SM_MULTIIO_RTC_SET_HOUR_ADD,
	SM_MULTIIO_RTC_SET_MINUTE_ADD,
	SM_MULTIIO_RTC_SET_SECOND_ADD,
	SM_MULTIIO_RTC_CMD_ADD,
	SM_MULTIIO_MEM_WDT_RESET_ADD,
	SM_MULTIIO_MEM_WDT_INTERVAL_SET_ADD,
	SM_MULTIIO_MEM_WDT_INTERVAL_GET_ADD = SM_MULTIIO_MEM_WDT_INTERVAL_SET_ADD + 2,
	SM_MULTIIO_MEM_WDT_INIT_INTERVAL_SET_ADD = SM_MULTIIO_MEM_WDT_INTERVAL_GET_ADD + 2,
	SM_MULTIIO_MEM_WDT_INIT_INTERVAL_GET_ADD = SM_MULTIIO_MEM_WDT_INIT_INTERVAL_SET_ADD + 2,
	SM_MULTIIO_MEM_WDT_RESET_COUNT_ADD = SM_MULTIIO_MEM_WDT_INIT_INTERVAL_GET_ADD + 2,
	SM_MULTIIO_MEM_WDT_CLEAR_RESET_COUNT_ADD = SM_MULTIIO_MEM_WDT_RESET_COUNT_ADD + 2,
	SM_MULTIIO_MEM_WDT_POWER_OFF_INTERVAL_SET_ADD,
	SM_MULTIIO_MEM_WDT_POWER_OFF_INTERVAL_GET_ADD = SM_MULTIIO_MEM_WDT_POWER_OFF_INTERVAL_SET_ADD + 4,
	SM_MULTIIO_MEM_BUTTON = SM_MULTIIO_MEM_WDT_POWER_OFF_INTERVAL_GET_ADD + 4,

	SM_MULTIIO_MEM_REVISION_HW_MAJOR_ADD = 0x78,
	SM_MULTIIO_MEM_REVISION_HW_MINOR_ADD,
	SM_MULTIIO_MEM_REVISION_MAJOR_ADD,
	SM_MULTIIO_MEM_REVISION_MINOR_ADD,
	SM_MULTIIO_MODBUS_SETINGS_ADD, //5 bytes

	SM_MULTIIO_MEM_CARD_TYPE = SM_MULTIIO_MODBUS_SETINGS_ADD + 5,

	SM_MULTIIO_MEM_PPS,
	SM_MULTIIO_MEM_IN_FREQENCY = SM_MULTIIO_MEM_PPS
		+ SM_MULTIIO_OPTO_CH_NO * SM_MULTIIO_OPTO_FREQUENCY_DATA_SIZE,
	SM_MULTIIO_MEM_PWM_IN_FILL = SM_MULTIIO_MEM_IN_FREQENCY
		+ SM_MULTIIO_OPTO_CH_NO * SM_MULTIIO_OPTO_FREQUENCY_DATA_SIZE,
	SM_MULTIIO_END = SM_MULTIIO_MEM_PWM_IN_FILL
		+ SM_MULTIIO_OPTO_CH_NO * SM_MULTIIO_OPTO_FREQUENCY_DATA_SIZE,
	SM_MULTIIO_MEM_ADC_RAW = SM_MULTIIO_END,
	SM_MULTIIO_MEM_ADC_RAW_END = SM_MULTIIO_MEM_ADC_RAW + 4 * SM_MULTIIO_ANALOG_VAL_SIZE,
	SM_MULTIIO_MEM_OPTO_FILTRED_IN = SM_MULTIIO_MEM_ADC_RAW_END,
	SM_MULTIIO_MEM_OPTO_FILTRED_INT_MS, //2 bytes

	SM_MULTIIO_SLAVE_BUFF_SIZE = 255,
};

/*!
 * @brief SM_MULTIIO class
 */
class SM_MULTIIO
{
public:
	/*!
	 * @brief Class constructor.
	 * @param stack - stack level set from the DIP switches on the card [0..7]
	 * @param wire - I2C bus to use (default Wire)
	 */
	SM_MULTIIO(uint8_t stack = 0, TwoWire *wire = &Wire);

	/*!
	 * @brief Check card presence (reads the firmware version register).
	 * @param initWire - call wire->begin() first; pass false if you already
	 *        started the bus yourself (e.g. Wire.begin(sda, scl) on ESP32)
	 * @return Returns true if the card is detected
	 */
	bool begin(bool initWire = true);

	/*!
	 * @brief Return card existence status
	 * @return Returns true if the card is present
	 */
	bool isAlive();

	/*!
	 * @brief Set one relay state
	 * @param relay - relay number 1..2 as printed on the card
	 * @param val - the new state of the relay, true: energised
	 * @return Returns true if successful
	 */
	bool writeRelay(uint8_t relay, bool val);

	/*!
	 * @brief Write all relays state as a bitmap (bit0 = relay 1)
	 * @param val - the bitmap of the relays states [0..3]
	 * @return Returns true if successful
	 */
	bool writeRelay(uint8_t val);

	/*!
	 * @brief Read one relay state
	 * @param relay - relay number 1..2
	 * @return true if the relay is energised, false if off or on error
	 */
	bool readRelay(uint8_t relay);

	/*!
	 * @brief Read all relays state as a bitmap (bit0 = relay 1)
	 * @return the bitmap [0..3] or -1 on error
	 */
	int readRelay();

	/*!
	 * @brief Turn one general purpose LED on or off
	 * @param led - LED number 1..6 as printed on the card
	 * @param val - true: on
	 * @return Returns true if successful
	 */
	bool writeLed(uint8_t led, bool val);

	/*!
	 * @brief Write all LEDs state as a bitmap (bit0 = LED 1)
	 * @param val - the bitmap of the LEDs states [0..63]
	 * @return Returns true if successful
	 */
	bool writeLed(uint8_t val);

	/*!
	 * @brief Read one LED state
	 * @param led - LED number 1..6
	 * @return true if the LED is on, false if off or on error
	 */
	bool readLed(uint8_t led);

	/*!
	 * @brief Read all LEDs state as a bitmap (bit0 = LED 1)
	 * @return the bitmap [0..63] or -1 on error
	 */
	int readLed();

	/*!
	 * @brief Read one opto-isolated input
	 * @param channel - input number 1..4
	 * @return true if the input is energised, false if not or on error
	 */
	bool readOpto(uint8_t channel);

	/*!
	 * @brief Read all opto-isolated inputs as a bitmap (bit0 = input 1)
	 * @return the bitmap [0..15] or -1 on error
	 */
	int readOpto();

	/*!
	 * @brief Select the edges counted on one opto-isolated input
	 * @param channel - input number 1..4
	 * @param edges - SM_MULTIIO_EDGE_NONE (counter disabled), SM_MULTIIO_EDGE_RISING,
	 *        SM_MULTIIO_EDGE_FALLING or SM_MULTIIO_EDGE_BOTH
	 * @return Returns true if successful
	 */
	bool writeOptoEdge(uint8_t channel, uint8_t edges);

	/*!
	 * @brief Read the edges counted on one opto-isolated input
	 * @param channel - input number 1..4
	 * @return 0: none, 1: rising, 2: falling, 3: both, or -1 on error
	 */
	int readOptoEdge(uint8_t channel);

	/*!
	 * @brief Read the edge counter of one opto-isolated input
	 * @param channel - input number 1..4
	 * @param count - pointer to store the counter value
	 * @return Returns true if successful
	 */
	bool readOptoCount(uint8_t channel, uint32_t *count);

	/*!
	 * @brief Reset the edge counter of one opto-isolated input
	 * @param channel - input number 1..4
	 * @return Returns true if successful
	 */
	bool resetOptoCount(uint8_t channel);

	/*!
	 * @brief Read the frequency of the signal applied to one opto-isolated input
	 * @param channel - input number 1..4
	 * @return frequency in Hz [0..65535] or -1 on error
	 */
	long readOptoFrequency(uint8_t channel);

	/*!
	 * @brief Read the PWM fill factor of the signal applied to one opto-isolated input
	 * @param channel - input number 1..4
	 * @return fill factor in percent (0.01 % resolution), negative on error
	 */
	float readOptoPwmFill(uint8_t channel);

	/*!
	 * @brief Set the filter interval applied to all opto-isolated inputs
	 * @param interval - milliseconds [0..10000], 0 disables the filter
	 * @return Returns true if successful
	 */
	bool writeOptoFilterInterval(uint16_t interval);

	/*!
	 * @brief Read the filter interval applied to all opto-isolated inputs
	 * @return interval in milliseconds or -1 on error
	 */
	long readOptoFilterInterval();

	/*!
	 * @brief Enable or disable one quadrature encoder.
	 *        Encoder 1 uses opto inputs 1 and 2, encoder 2 uses inputs 3 and 4.
	 * @param encoder - encoder number 1..2
	 * @param val - true: enabled
	 * @return Returns true if successful
	 */
	bool writeEncoderEnable(uint8_t encoder, bool val);

	/*!
	 * @brief Read if one quadrature encoder is enabled
	 * @param encoder - encoder number 1..2
	 * @return true if enabled, false if disabled or on error
	 */
	bool readEncoderEnable(uint8_t encoder);

	/*!
	 * @brief Read the counter of one quadrature encoder (signed)
	 * @param encoder - encoder number 1..2
	 * @param count - pointer to store the counter value
	 * @return Returns true if successful
	 */
	bool readEncoderCount(uint8_t encoder, int32_t *count);

	/*!
	 * @brief Reset the counter of one quadrature encoder
	 * @param encoder - encoder number 1..2
	 * @return Returns true if successful
	 */
	bool resetEncoderCount(uint8_t encoder);

	/*!
	 * @brief Read one 0-10V input
	 * @param channel - input number 1..2
	 * @return voltage in volts (1 mV resolution), SM_MULTIIO_READ_ERROR on error
	 */
	float readU10In(uint8_t channel);

	/*!
	 * @brief Read one 4-20mA input
	 * @param channel - input number 1..2
	 * @return current in milliamps (1 uA resolution), SM_MULTIIO_READ_ERROR on error
	 */
	float readI20In(uint8_t channel);

	/*!
	 * @brief Read the raw ADC value of one analog input channel
	 * @param channel - ADC channel 1..4
	 * @return raw ADC value [0..65535] or -1 on error
	 */
	long readAdcRaw(uint8_t channel);

	/*!
	 * @brief Set one 0-10V output
	 * @param channel - output number 1..2
	 * @param val - voltage in volts [0..10]
	 * @return Returns true if successful
	 */
	bool writeU10Out(uint8_t channel, float val);

	/*!
	 * @brief Read the value set on one 0-10V output
	 * @param channel - output number 1..2
	 * @return voltage in volts, SM_MULTIIO_READ_ERROR on error
	 */
	float readU10Out(uint8_t channel);

	/*!
	 * @brief Set one 4-20mA output
	 * @param channel - output number 1..2
	 * @param val - current in milliamps [4..20]
	 * @return Returns true if successful
	 */
	bool writeI20Out(uint8_t channel, float val);

	/*!
	 * @brief Read the value set on one 4-20mA output
	 * @param channel - output number 1..2
	 * @return current in milliamps, SM_MULTIIO_READ_ERROR on error
	 */
	float readI20Out(uint8_t channel);

	/*!
	 * @brief Read one RTD (PT100/PT1000) temperature
	 * @param channel - RTD channel 1..2
	 * @return temperature in degrees Celsius, -273 on error
	 */
	float readRtdTemp(uint8_t channel);

	/*!
	 * @brief Read one RTD resistance
	 * @param channel - RTD channel 1..2
	 * @return resistance in ohms, negative on error
	 */
	float readRtdRes(uint8_t channel);

	/*!
	 * @brief Set the DC motor speed and direction (PWM fill factor)
	 * @param speed - percent [-100..100], 0.1 % resolution, the sign gives the direction
	 * @return Returns true if successful
	 */
	bool writeMotor(float speed);

	/*!
	 * @brief Read the DC motor speed
	 * @return speed in percent [-100..100], SM_MULTIIO_READ_ERROR on error
	 */
	float readMotor();

	/*!
	 * @brief Set one servo position
	 * @param channel - servo number 1..2
	 * @param position - percent, 0.1 % resolution: [-100..100] for standard servos,
	 *        [-120..120] for extended range servos (the card accepts [-140..140])
	 * @return Returns true if successful
	 */
	bool writeServo(uint8_t channel, float position);

	/*!
	 * @brief Read one servo position
	 * @param channel - servo number 1..2
	 * @return position in percent, SM_MULTIIO_READ_ERROR on error
	 */
	float readServo(uint8_t channel);

	/*!
	 * @brief Read the current state of the push button on the card
	 * @return true if pushed, false if released or on error
	 */
	bool readButton();

	/*!
	 * @brief Read the push button latch and clear it
	 * @return true if the button has been pushed since the last call, false otherwise or on error
	 */
	bool readButtonLatch();

	/*!
	 * @brief Read the card real time clock
	 * @param year - pointer to store the year [0..99] (years since 2000)
	 * @param month - pointer to store the month [1..12]
	 * @param day - pointer to store the day of the month [1..31]
	 * @param hour - pointer to store the hour [0..23]
	 * @param minute - pointer to store the minute [0..59]
	 * @param second - pointer to store the second [0..59]
	 * @return Returns true if successful
	 */
	bool readRtc(uint8_t *year, uint8_t *month, uint8_t *day, uint8_t *hour,
		uint8_t *minute, uint8_t *second);

	/*!
	 * @brief Set the card real time clock
	 * @param year - [0..99] (years since 2000)
	 * @param month - [1..12]
	 * @param day - [1..31]
	 * @param hour - [0..23]
	 * @param minute - [0..59]
	 * @param second - [0..59]
	 * @return Returns true if successful
	 */
	bool writeRtc(uint8_t year, uint8_t month, uint8_t day, uint8_t hour,
		uint8_t minute, uint8_t second);

	/*!
	 * @brief Send one calibration point for a 0-10V input. Two points at least
	 *        5V apart are needed. A wrong value miscalibrates the card.
	 * @param channel - input number 1..2
	 * @param val - the real voltage present on the input, in volts
	 * @return Returns true if successful
	 */
	bool calibU10In(uint8_t channel, float val);

	/*!
	 * @brief Reset the calibration of a 0-10V input to the factory defaults
	 * @param channel - input number 1..2
	 * @return Returns true if successful
	 */
	bool calibU10InReset(uint8_t channel);

	/*!
	 * @brief Send one calibration point for a 4-20mA input. Two points at least
	 *        10mA apart are needed. A wrong value miscalibrates the card.
	 * @param channel - input number 1..2
	 * @param val - the real current flowing through the input, in milliamps
	 * @return Returns true if successful
	 */
	bool calibI20In(uint8_t channel, float val);

	/*!
	 * @brief Reset the calibration of a 4-20mA input to the factory defaults
	 * @param channel - input number 1..2
	 * @return Returns true if successful
	 */
	bool calibI20InReset(uint8_t channel);

	/*!
	 * @brief Send one calibration point for a 0-10V output. Two points at least
	 *        5V apart are needed. A wrong value miscalibrates the card.
	 * @param channel - output number 1..2
	 * @param val - the real voltage measured on the output, in volts
	 * @return Returns true if successful
	 */
	bool calibU10Out(uint8_t channel, float val);

	/*!
	 * @brief Reset the calibration of a 0-10V output to the factory defaults
	 * @param channel - output number 1..2
	 * @return Returns true if successful
	 */
	bool calibU10OutReset(uint8_t channel);

	/*!
	 * @brief Send one calibration point for a 4-20mA output. Two points at least
	 *        10mA apart are needed. A wrong value miscalibrates the card.
	 * @param channel - output number 1..2
	 * @param val - the real current measured on the output, in milliamps
	 * @return Returns true if successful
	 */
	bool calibI20Out(uint8_t channel, float val);

	/*!
	 * @brief Reset the calibration of a 4-20mA output to the factory defaults
	 * @param channel - output number 1..2
	 * @return Returns true if successful
	 */
	bool calibI20OutReset(uint8_t channel);

	/*!
	 * @brief Send one calibration point for an RTD resistance measurement.
	 *        Two points are needed. A wrong value miscalibrates the card.
	 * @param channel - RTD channel 1..2
	 * @param val - the real resistance connected to the channel, in ohms
	 * @return Returns true if successful
	 */
	bool calibRtdRes(uint8_t channel, float val);

	/*!
	 * @brief Reset the calibration of an RTD channel to the factory defaults
	 * @param channel - RTD channel 1..2
	 * @return Returns true if successful
	 */
	bool calibRtdResReset(uint8_t channel);

	/*!
	 * @brief Read the status of the last calibration operation
	 * @return SM_MULTIIO_CALIB_IN_PROGRESS, SM_MULTIIO_CALIB_DONE,
	 *         SM_MULTIIO_CALIB_ERROR, or -1 on read error
	 */
	int readCalibrationStatus();

	/*!
	 * @brief Read the card firmware version
	 * @param major - pointer to store the major version
	 * @param minor - pointer to store the minor version
	 * @return Returns true if successful
	 */
	bool readFirmwareVersion(uint8_t *major, uint8_t *minor);

	/*!
	 * @brief Read the card hardware revision
	 * @param major - pointer to store the major revision
	 * @param minor - pointer to store the minor revision
	 * @return Returns true if successful
	 */
	bool readHardwareVersion(uint8_t *major, uint8_t *minor);

	/*!
	 * @brief Read the supply voltage reported by the card
	 *        (shown as "Power source" by the Raspberry Pi tool)
	 * @return voltage in volts, SM_MULTIIO_READ_ERROR on error
	 */
	float readCpuVoltage();

	/*!
	 * @brief Read the card CPU temperature
	 * @return temperature in degrees Celsius, -273 on error
	 */
	int readCpuTemperature();

	/*!
	 * @brief Reload the card watchdog timer (must be called before the period expires).
	 *        Also enables the watchdog if it is disabled.
	 * @return Returns true if successful
	 */
	bool wdtReload();

	/*!
	 * @brief Set the watchdog period
	 * @param period - seconds [1..65535]
	 * @return Returns true if successful
	 */
	bool wdtSetPeriod(uint16_t period);

	/*!
	 * @brief Read the watchdog period
	 * @return period in seconds or -1 on error
	 */
	long wdtGetPeriod();

	/*!
	 * @brief Set the watchdog initial period, loaded after power-up to give the host time to boot
	 * @param period - seconds [1..65535]
	 * @return Returns true if successful
	 */
	bool wdtSetInitPeriod(uint16_t period);

	/*!
	 * @brief Read the watchdog initial period
	 * @return period in seconds or -1 on error
	 */
	long wdtGetInitPeriod();

	/*!
	 * @brief Set how long the power stays off when the watchdog expires
	 * @param period - seconds [1..1048576]
	 * @return Returns true if successful
	 */
	bool wdtSetOffPeriod(uint32_t period);

	/*!
	 * @brief Read the watchdog power off period
	 * @return period in seconds or -1 on error
	 */
	long wdtGetOffPeriod();

	/*!
	 * @brief Read how many times the watchdog has reset the host
	 * @return reset count or -1 on error
	 */
	long wdtGetResetCount();

	/*!
	 * @brief Clear the watchdog reset counter
	 * @return Returns true if successful
	 */
	bool wdtClearResetCount();

	/*!
	 * @brief Write the RS485 port settings (the card works as a Modbus RTU slave).
	 *        With mode 0 the port is freed for the host serial port and the other
	 *        parameters are ignored (defaults 38400 baud, 1 stop bit, no parity,
	 *        address 1 are stored, as the Raspberry Pi tool does).
	 * @param mode - 0: disabled, 1: Modbus RTU
	 * @param baud - [1200..115200]
	 * @param stopBits - 1 or 2
	 * @param parity - 0: none, 1: even, 2: odd
	 * @param address - Modbus slave address [1..254]
	 * @return Returns true if successful
	 */
	bool writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits,
		uint8_t parity, uint8_t address);

	/*!
	 * @brief Read the RS485 port settings
	 * @return Returns true if successful
	 */
	bool readRS485Config(uint8_t *mode, uint32_t *baud, uint8_t *stopBits,
		uint8_t *parity, uint8_t *address);

private:
	uint8_t _stack;
	uint8_t _hwAdd;
	bool _detected;
	TwoWire *_wire;
	bool writeChannelBit(uint8_t setAdd, uint8_t clrAdd, uint8_t maxCh,
		uint8_t ch, bool val);
	bool readChannelBit(uint8_t add, uint8_t maxCh, uint8_t ch);
	int readMap(uint8_t add);
	float readScaled16(uint8_t add, float scale);
	bool writeScaled16(uint8_t add, float val, float scale);
	bool readFloat(uint8_t add, float *value);
	bool calibSet(uint8_t channel, float value);
	bool calibReset(uint8_t channel);
	int writeBuff(uint8_t add, uint8_t *buff, uint8_t size);
	int readBuff(uint8_t add, uint8_t *buff, uint8_t size);
	int writeByte(uint8_t add, uint8_t value);
	int writeWord(uint8_t add, uint16_t value);
	int writeDWord(uint8_t add, uint32_t value);
	int readByte(uint8_t add, uint8_t *value);
	int readWord(uint8_t add, uint16_t *value);
	int readSWord(uint8_t add, int16_t *value);
	int readDWord(uint8_t add, uint32_t *value);
};

#endif //__SM_MULTIIO__
