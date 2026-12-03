#include "SM_MULTIIO.h"
#include <math.h>
#include <string.h>

#define SM_MULTIIO_OK 0

SM_MULTIIO::SM_MULTIIO(uint8_t stack, TwoWire *wire)
{
	if (stack > 7)
		stack = 7;
	_stack = stack;
	_hwAdd = SM_MULTIIO_HW_I2C_BASE_ADD + stack;
	_detected = false;
	_wire = wire;
}

bool SM_MULTIIO::begin(bool initWire)
{
	uint8_t value = 0;

	if (initWire)
		_wire->begin();
	_detected = false;
	_hwAdd = SM_MULTIIO_HW_I2C_BASE_ADD + _stack;
	if (SM_MULTIIO_OK != readByte(SM_MULTIIO_MEM_REVISION_MAJOR_ADD, &value))
		return false;
	_detected = true;
	return true;
}

bool SM_MULTIIO::isAlive()
{
	return _detected;
}

/*
 * Relays and LEDs: one channel is changed by writing its number (1-based)
 * to the SET or CLR register, the whole bitmap is read/written at the base register.
 */
bool SM_MULTIIO::writeChannelBit(uint8_t setAdd, uint8_t clrAdd, uint8_t maxCh,
	uint8_t ch, bool val)
{
	if (ch == 0 || ch > maxCh)
		return false;
	return SM_MULTIIO_OK == writeByte(val ? setAdd : clrAdd, ch);
}

bool SM_MULTIIO::readChannelBit(uint8_t add, uint8_t maxCh, uint8_t ch)
{
	uint8_t val = 0;

	if (ch == 0 || ch > maxCh)
		return false;
	if (SM_MULTIIO_OK != readByte(add, &val))
		return false;
	return (val & (1 << (ch - 1))) != 0;
}

int SM_MULTIIO::readMap(uint8_t add)
{
	uint8_t val = 0;

	if (SM_MULTIIO_OK != readByte(add, &val))
		return -1;
	return val;
}

bool SM_MULTIIO::writeRelay(uint8_t relay, bool val)
{
	return writeChannelBit(SM_MULTIIO_MEM_RELAY_SET, SM_MULTIIO_MEM_RELAY_CLR,
		SM_MULTIIO_RELAY_CH_NO, relay, val);
}

bool SM_MULTIIO::writeRelay(uint8_t val)
{
	if (val > (1 << SM_MULTIIO_RELAY_CH_NO) - 1)
		return false;
	return SM_MULTIIO_OK == writeByte(SM_MULTIIO_MEM_RELAYS, val);
}

bool SM_MULTIIO::readRelay(uint8_t relay)
{
	return readChannelBit(SM_MULTIIO_MEM_RELAYS, SM_MULTIIO_RELAY_CH_NO, relay);
}

int SM_MULTIIO::readRelay()
{
	return readMap(SM_MULTIIO_MEM_RELAYS);
}

bool SM_MULTIIO::writeLed(uint8_t led, bool val)
{
	return writeChannelBit(SM_MULTIIO_MEM_LED_SET, SM_MULTIIO_MEM_LED_CLR,
		SM_MULTIIO_LED_CH_NO, led, val);
}

bool SM_MULTIIO::writeLed(uint8_t val)
{
	if (val > (1 << SM_MULTIIO_LED_CH_NO) - 1)
		return false;
	return SM_MULTIIO_OK == writeByte(SM_MULTIIO_MEM_LEDS, val);
}

bool SM_MULTIIO::readLed(uint8_t led)
{
	return readChannelBit(SM_MULTIIO_MEM_LEDS, SM_MULTIIO_LED_CH_NO, led);
}

int SM_MULTIIO::readLed()
{
	return readMap(SM_MULTIIO_MEM_LEDS);
}

/*
 ***************** Opto-isolated inputs ****************************
 */
bool SM_MULTIIO::readOpto(uint8_t channel)
{
	return readChannelBit(SM_MULTIIO_MEM_OPTO, SM_MULTIIO_OPTO_CH_NO, channel);
}

int SM_MULTIIO::readOpto()
{
	return readMap(SM_MULTIIO_MEM_OPTO);
}

bool SM_MULTIIO::writeOptoEdge(uint8_t channel, uint8_t edges)
{
	uint8_t buff[2];
	uint8_t mask;

	if (channel == 0 || channel > SM_MULTIIO_OPTO_CH_NO)
		return false;
	if (edges > SM_MULTIIO_EDGE_BOTH)
		return false;
	// rising and falling enable registers are consecutive
	if (SM_MULTIIO_OK != readBuff(SM_MULTIIO_MEM_OPTO_IT_RISING_ADD, buff, 2))
		return false;
	mask = 1 << (channel - 1);
	if (edges & SM_MULTIIO_EDGE_RISING)
		buff[0] |= mask;
	else
		buff[0] &= ~mask;
	if (edges & SM_MULTIIO_EDGE_FALLING)
		buff[1] |= mask;
	else
		buff[1] &= ~mask;
	return SM_MULTIIO_OK == writeBuff(SM_MULTIIO_MEM_OPTO_IT_RISING_ADD, buff, 2);
}

int SM_MULTIIO::readOptoEdge(uint8_t channel)
{
	uint8_t buff[2];
	uint8_t mask;
	int val = 0;

	if (channel == 0 || channel > SM_MULTIIO_OPTO_CH_NO)
		return -1;
	if (SM_MULTIIO_OK != readBuff(SM_MULTIIO_MEM_OPTO_IT_RISING_ADD, buff, 2))
		return -1;
	mask = 1 << (channel - 1);
	if (buff[0] & mask)
		val |= SM_MULTIIO_EDGE_RISING;
	if (buff[1] & mask)
		val |= SM_MULTIIO_EDGE_FALLING;
	return val;
}

bool SM_MULTIIO::readOptoCount(uint8_t channel, uint32_t *count)
{
	if (count == NULL)
		return false;
	if (channel == 0 || channel > SM_MULTIIO_OPTO_CH_NO)
		return false;
	return SM_MULTIIO_OK
		== readDWord(SM_MULTIIO_MEM_OPTO_EDGE_COUNT_ADD
			+ SM_MULTIIO_COUNTER_SIZE * (channel - 1), count);
}

bool SM_MULTIIO::resetOptoCount(uint8_t channel)
{
	if (channel == 0 || channel > SM_MULTIIO_OPTO_CH_NO)
		return false;
	return SM_MULTIIO_OK == writeByte(SM_MULTIIO_MEM_OPTO_CNT_RST_ADD, channel);
}

long SM_MULTIIO::readOptoFrequency(uint8_t channel)
{
	uint16_t val = 0;

	if (channel == 0 || channel > SM_MULTIIO_OPTO_CH_NO)
		return -1;
	if (SM_MULTIIO_OK
		!= readWord(SM_MULTIIO_MEM_IN_FREQENCY
			+ SM_MULTIIO_OPTO_FREQUENCY_DATA_SIZE * (channel - 1), &val))
		return -1;
	return val;
}

float SM_MULTIIO::readOptoPwmFill(uint8_t channel)
{
	uint16_t val = 0;

	if (channel == 0 || channel > SM_MULTIIO_OPTO_CH_NO)
		return -1;
	if (SM_MULTIIO_OK
		!= readWord(SM_MULTIIO_MEM_PWM_IN_FILL
			+ SM_MULTIIO_OPTO_FREQUENCY_DATA_SIZE * (channel - 1), &val))
		return -1;
	return (float)val / SM_MULTIIO_OPTO_FILL_FACTOR_SCALE;
}

bool SM_MULTIIO::writeOptoFilterInterval(uint16_t interval)
{
	if (interval > SM_MULTIIO_OPTO_MAX_FILT_INT_MS)
		return false;
	return SM_MULTIIO_OK == writeWord(SM_MULTIIO_MEM_OPTO_FILTRED_INT_MS, interval);
}

long SM_MULTIIO::readOptoFilterInterval()
{
	uint16_t val = 0;

	if (SM_MULTIIO_OK != readWord(SM_MULTIIO_MEM_OPTO_FILTRED_INT_MS, &val))
		return -1;
	return val;
}

bool SM_MULTIIO::writeEncoderEnable(uint8_t encoder, bool val)
{
	uint8_t rVal = 0;

	if (encoder == 0 || encoder > SM_MULTIIO_OPTO_ENC_CH_NO)
		return false;
	if (SM_MULTIIO_OK != readByte(SM_MULTIIO_MEM_OPTO_ENC_ENABLE_ADD, &rVal))
		return false;
	if (val)
		rVal |= 1 << (encoder - 1);
	else
		rVal &= ~(1 << (encoder - 1));
	return SM_MULTIIO_OK == writeByte(SM_MULTIIO_MEM_OPTO_ENC_ENABLE_ADD, rVal);
}

bool SM_MULTIIO::readEncoderEnable(uint8_t encoder)
{
	return readChannelBit(SM_MULTIIO_MEM_OPTO_ENC_ENABLE_ADD,
		SM_MULTIIO_OPTO_ENC_CH_NO, encoder);
}

bool SM_MULTIIO::readEncoderCount(uint8_t encoder, int32_t *count)
{
	uint32_t val = 0;

	if (count == NULL)
		return false;
	if (encoder == 0 || encoder > SM_MULTIIO_OPTO_ENC_CH_NO)
		return false;
	if (SM_MULTIIO_OK
		!= readDWord(SM_MULTIIO_MEM_OPTO_ENC_COUNT_ADD
			+ SM_MULTIIO_COUNTER_SIZE * (encoder - 1), &val))
		return false;
	*count = (int32_t)val;
	return true;
}

bool SM_MULTIIO::resetEncoderCount(uint8_t encoder)
{
	if (encoder == 0 || encoder > SM_MULTIIO_OPTO_ENC_CH_NO)
		return false;
	return SM_MULTIIO_OK == writeByte(SM_MULTIIO_MEM_OPTO_ENC_CNT_RST_ADD, encoder);
}

/*
 ***************** Analog inputs and outputs ****************************
 * Signed 16 bit registers: millivolts or microamps.
 */
float SM_MULTIIO::readScaled16(uint8_t add, float scale)
{
	int16_t raw = 0;

	if (SM_MULTIIO_OK != readSWord(add, &raw))
		return SM_MULTIIO_READ_ERROR;
	return (float)raw / scale;
}

bool SM_MULTIIO::writeScaled16(uint8_t add, float val, float scale)
{
	int16_t raw = (int16_t)ceil(val * scale);

	return SM_MULTIIO_OK == writeWord(add, (uint16_t)raw);
}

float SM_MULTIIO::readU10In(uint8_t channel)
{
	if (channel == 0 || channel > SM_MULTIIO_U_IN_CH_NO)
		return SM_MULTIIO_READ_ERROR;
	return readScaled16(SM_MULTIIO_MEM_U_IN
		+ SM_MULTIIO_ANALOG_VAL_SIZE * (channel - 1), SM_MULTIIO_VOLT_TO_MILIVOLT);
}

float SM_MULTIIO::readI20In(uint8_t channel)
{
	if (channel == 0 || channel > SM_MULTIIO_I_IN_CH_NO)
		return SM_MULTIIO_READ_ERROR;
	return readScaled16(SM_MULTIIO_MEM_I_IN
		+ SM_MULTIIO_ANALOG_VAL_SIZE * (channel - 1),
		SM_MULTIIO_MILIAMPER_TO_MICROAMPER);
}

long SM_MULTIIO::readAdcRaw(uint8_t channel)
{
	uint16_t val = 0;

	if (channel == 0 || channel > SM_MULTIIO_ADC_RAW_CH_NO)
		return -1;
	if (SM_MULTIIO_OK
		!= readWord(SM_MULTIIO_MEM_ADC_RAW
			+ SM_MULTIIO_ANALOG_VAL_SIZE * (channel - 1), &val))
		return -1;
	return val;
}

bool SM_MULTIIO::writeU10Out(uint8_t channel, float val)
{
	if (channel == 0 || channel > SM_MULTIIO_U_OUT_CH_NO)
		return false;
	if (!(0 <= val && val <= 10))
		return false;
	return writeScaled16(SM_MULTIIO_MEM_U_OUT
		+ SM_MULTIIO_ANALOG_VAL_SIZE * (channel - 1), val,
		SM_MULTIIO_VOLT_TO_MILIVOLT);
}

float SM_MULTIIO::readU10Out(uint8_t channel)
{
	if (channel == 0 || channel > SM_MULTIIO_U_OUT_CH_NO)
		return SM_MULTIIO_READ_ERROR;
	return readScaled16(SM_MULTIIO_MEM_U_OUT
		+ SM_MULTIIO_ANALOG_VAL_SIZE * (channel - 1), SM_MULTIIO_VOLT_TO_MILIVOLT);
}

bool SM_MULTIIO::writeI20Out(uint8_t channel, float val)
{
	if (channel == 0 || channel > SM_MULTIIO_I_OUT_CH_NO)
		return false;
	if (!(4 <= val && val <= 20))
		return false;
	return writeScaled16(SM_MULTIIO_MEM_I_OUT
		+ SM_MULTIIO_ANALOG_VAL_SIZE * (channel - 1), val,
		SM_MULTIIO_MILIAMPER_TO_MICROAMPER);
}

float SM_MULTIIO::readI20Out(uint8_t channel)
{
	if (channel == 0 || channel > SM_MULTIIO_I_OUT_CH_NO)
		return SM_MULTIIO_READ_ERROR;
	return readScaled16(SM_MULTIIO_MEM_I_OUT
		+ SM_MULTIIO_ANALOG_VAL_SIZE * (channel - 1),
		SM_MULTIIO_MILIAMPER_TO_MICROAMPER);
}

/*
 ***************** RTD ****************************
 * Temperature and resistance are 32 bit floats.
 */
float SM_MULTIIO::readRtdTemp(uint8_t channel)
{
	float val = 0;

	if (channel == 0 || channel > SM_MULTIIO_RTD_CH_NO)
		return -273;
	if (!readFloat(SM_MULTIIO_MEM_RTD_VAL1_ADD
		+ SM_MULTIIO_RTD_TEMP_DATA_SIZE * (channel - 1), &val))
		return -273;
	return val;
}

float SM_MULTIIO::readRtdRes(uint8_t channel)
{
	float val = 0;

	if (channel == 0 || channel > SM_MULTIIO_RTD_CH_NO)
		return -1;
	if (!readFloat(SM_MULTIIO_MEM_RTD_RES1_ADD
		+ SM_MULTIIO_RTD_RES_DATA_SIZE * (channel - 1), &val))
		return -1;
	return val;
}

/*
 ***************** Motor and servos ****************************
 * Signed 16 bit registers in 0.1 % units.
 */
static int16_t percentToRaw(float val)
{
	float x = val * 10;

	// round half away from zero, as round() in the RPi driver
	return (int16_t)(x >= 0 ? (long)(x + 0.5) : (long)(x - 0.5));
}

bool SM_MULTIIO::writeMotor(float speed)
{
	if (!(-100 <= speed && speed <= 100))
		return false;
	return SM_MULTIIO_OK
		== writeWord(SM_MULTIIO_MEM_MOT_VAL, (uint16_t)percentToRaw(speed));
}

float SM_MULTIIO::readMotor()
{
	return readScaled16(SM_MULTIIO_MEM_MOT_VAL, 10);
}

bool SM_MULTIIO::writeServo(uint8_t channel, float position)
{
	if (channel == 0 || channel > SM_MULTIIO_SERVO_CH_NO)
		return false;
	if (position > 140 || position < -140)
		return false;
	return SM_MULTIIO_OK
		== writeWord(SM_MULTIIO_MEM_SERVO_VAL1
			+ SM_MULTIIO_SERVO_VAL_SIZE * (channel - 1),
			(uint16_t)percentToRaw(position));
}

float SM_MULTIIO::readServo(uint8_t channel)
{
	if (channel == 0 || channel > SM_MULTIIO_SERVO_CH_NO)
		return SM_MULTIIO_READ_ERROR;
	return readScaled16(SM_MULTIIO_MEM_SERVO_VAL1
		+ SM_MULTIIO_SERVO_VAL_SIZE * (channel - 1), 10);
}

/*
 ***************** Button ****************************
 * bit0: current state, bit1: latch (set when pushed, cleared by writing 0)
 */
bool SM_MULTIIO::readButton()
{
	uint8_t val = 0;

	if (SM_MULTIIO_OK != readByte(SM_MULTIIO_MEM_BUTTON, &val))
		return false;
	return (val & 0x01) != 0;
}

bool SM_MULTIIO::readButtonLatch()
{
	uint8_t val = 0;

	if (SM_MULTIIO_OK != readByte(SM_MULTIIO_MEM_BUTTON, &val))
		return false;
	if ((val & 0x02) == 0)
		return false;
	// clear the latch
	if (SM_MULTIIO_OK != writeByte(SM_MULTIIO_MEM_BUTTON, 0))
		return false;
	return true;
}

/*
 ***************** RTC ****************************
 */
bool SM_MULTIIO::readRtc(uint8_t *year, uint8_t *month, uint8_t *day,
	uint8_t *hour, uint8_t *minute, uint8_t *second)
{
	uint8_t buff[6];

	if (year == NULL || month == NULL || day == NULL || hour == NULL
		|| minute == NULL || second == NULL)
		return false;
	if (SM_MULTIIO_OK != readBuff(SM_MULTIIO_RTC_YEAR_ADD, buff, 6))
		return false;
	*year = buff[0];
	*month = buff[1];
	*day = buff[2];
	*hour = buff[3];
	*minute = buff[4];
	*second = buff[5];
	return true;
}

bool SM_MULTIIO::writeRtc(uint8_t year, uint8_t month, uint8_t day,
	uint8_t hour, uint8_t minute, uint8_t second)
{
	uint8_t buff[7];

	if (month < 1 || month > 12)
		return false;
	if (day < 1 || day > 31)
		return false;
	if (year > 99)
		return false;
	if (hour > 23)
		return false;
	if (minute > 59)
		return false;
	if (second > 59)
		return false;
	buff[0] = year;
	buff[1] = month;
	buff[2] = day;
	buff[3] = hour;
	buff[4] = minute;
	buff[5] = second;
	buff[6] = SM_MULTIIO_CALIBRATION_KEY;
	return SM_MULTIIO_OK == writeBuff(SM_MULTIIO_RTC_SET_YEAR_ADD, buff, 7);
}

/*
 ***************** Calibration ****************************
 * calibSet: float value, channel, key at CALIB_VALUE (6 bytes)
 * calibReset: channel, reset key at CALIB_CHANNEL (2 bytes)
 */
bool SM_MULTIIO::calibSet(uint8_t channel, float value)
{
	uint8_t buff[6];
	uint32_t raw = 0;

	memcpy(&raw, &value, 4);
	for (uint8_t i = 0; i < 4; i++)
		buff[i] = (uint8_t)((raw >> (8 * i)) & 0xff);
	buff[4] = channel;
	buff[5] = SM_MULTIIO_CALIBRATION_KEY;
	return SM_MULTIIO_OK == writeBuff(SM_MULTIIO_MEM_CALIB_VALUE, buff, 6);
}

bool SM_MULTIIO::calibReset(uint8_t channel)
{
	uint8_t buff[2];

	buff[0] = channel;
	buff[1] = SM_MULTIIO_RESET_CALIBRATION_KEY;
	return SM_MULTIIO_OK == writeBuff(SM_MULTIIO_MEM_CALIB_CHANNEL, buff, 2);
}

bool SM_MULTIIO::calibU10In(uint8_t channel, float val)
{
	if (channel == 0 || channel > SM_MULTIIO_U_IN_CH_NO)
		return false;
	return calibSet(SM_MULTIIO_CALIB_U_IN_CH1 + (channel - 1), val);
}

bool SM_MULTIIO::calibU10InReset(uint8_t channel)
{
	if (channel == 0 || channel > SM_MULTIIO_U_IN_CH_NO)
		return false;
	return calibReset(SM_MULTIIO_CALIB_U_IN_CH1 + (channel - 1));
}

bool SM_MULTIIO::calibI20In(uint8_t channel, float val)
{
	if (channel == 0 || channel > SM_MULTIIO_I_IN_CH_NO)
		return false;
	return calibSet(SM_MULTIIO_CALIB_I_IN_CH1 + (channel - 1), val);
}

bool SM_MULTIIO::calibI20InReset(uint8_t channel)
{
	if (channel == 0 || channel > SM_MULTIIO_I_IN_CH_NO)
		return false;
	return calibReset(SM_MULTIIO_CALIB_I_IN_CH1 + (channel - 1));
}

bool SM_MULTIIO::calibU10Out(uint8_t channel, float val)
{
	if (channel == 0 || channel > SM_MULTIIO_U_OUT_CH_NO)
		return false;
	return calibSet(SM_MULTIIO_CALIB_U_OUT_CH1 + (channel - 1), val);
}

bool SM_MULTIIO::calibU10OutReset(uint8_t channel)
{
	if (channel == 0 || channel > SM_MULTIIO_U_OUT_CH_NO)
		return false;
	return calibReset(SM_MULTIIO_CALIB_U_OUT_CH1 + (channel - 1));
}

bool SM_MULTIIO::calibI20Out(uint8_t channel, float val)
{
	if (channel == 0 || channel > SM_MULTIIO_I_OUT_CH_NO)
		return false;
	return calibSet(SM_MULTIIO_CALIB_I_OUT_CH1 + (channel - 1), val);
}

bool SM_MULTIIO::calibI20OutReset(uint8_t channel)
{
	if (channel == 0 || channel > SM_MULTIIO_I_OUT_CH_NO)
		return false;
	return calibReset(SM_MULTIIO_CALIB_I_OUT_CH1 + (channel - 1));
}

bool SM_MULTIIO::calibRtdRes(uint8_t channel, float val)
{
	if (channel == 0 || channel > SM_MULTIIO_RTD_CH_NO)
		return false;
	return calibSet(SM_MULTIIO_CALIB_RTD_CH1 + (channel - 1), val);
}

bool SM_MULTIIO::calibRtdResReset(uint8_t channel)
{
	if (channel == 0 || channel > SM_MULTIIO_RTD_CH_NO)
		return false;
	return calibReset(SM_MULTIIO_CALIB_RTD_CH1 + (channel - 1));
}

int SM_MULTIIO::readCalibrationStatus()
{
	return readMap(SM_MULTIIO_MEM_CALIB_STATUS);
}

/*
 ***************** Board info and diagnostics ****************************
 */
bool SM_MULTIIO::readFirmwareVersion(uint8_t *major, uint8_t *minor)
{
	uint8_t buff[2];

	if (major == NULL || minor == NULL)
		return false;
	if (SM_MULTIIO_OK != readBuff(SM_MULTIIO_MEM_REVISION_MAJOR_ADD, buff, 2))
		return false;
	*major = buff[0];
	*minor = buff[1];
	return true;
}

bool SM_MULTIIO::readHardwareVersion(uint8_t *major, uint8_t *minor)
{
	uint8_t buff[2];

	if (major == NULL || minor == NULL)
		return false;
	if (SM_MULTIIO_OK != readBuff(SM_MULTIIO_MEM_REVISION_HW_MAJOR_ADD, buff, 2))
		return false;
	*major = buff[0];
	*minor = buff[1];
	return true;
}

float SM_MULTIIO::readCpuVoltage()
{
	return readScaled16(SM_MULTIIO_MEM_DIAG_3V3_MV_ADD, SM_MULTIIO_VOLT_TO_MILIVOLT);
}

int SM_MULTIIO::readCpuTemperature()
{
	uint8_t val = 0;

	if (SM_MULTIIO_OK != readByte(SM_MULTIIO_MEM_DIAG_TEMPERATURE_ADD, &val))
		return -273;
	return val;
}

/*
 ***************** Watchdog ****************************
 */
bool SM_MULTIIO::wdtReload()
{
	return SM_MULTIIO_OK
		== writeByte(SM_MULTIIO_MEM_WDT_RESET_ADD, SM_MULTIIO_WDT_RESET_SIGNATURE);
}

bool SM_MULTIIO::wdtSetPeriod(uint16_t period)
{
	if (period == 0)
		return false;
	return SM_MULTIIO_OK == writeWord(SM_MULTIIO_MEM_WDT_INTERVAL_SET_ADD, period);
}

long SM_MULTIIO::wdtGetPeriod()
{
	uint16_t val = 0;

	if (SM_MULTIIO_OK != readWord(SM_MULTIIO_MEM_WDT_INTERVAL_GET_ADD, &val))
		return -1;
	return val;
}

bool SM_MULTIIO::wdtSetInitPeriod(uint16_t period)
{
	if (period == 0)
		return false;
	return SM_MULTIIO_OK
		== writeWord(SM_MULTIIO_MEM_WDT_INIT_INTERVAL_SET_ADD, period);
}

long SM_MULTIIO::wdtGetInitPeriod()
{
	uint16_t val = 0;

	if (SM_MULTIIO_OK != readWord(SM_MULTIIO_MEM_WDT_INIT_INTERVAL_GET_ADD, &val))
		return -1;
	return val;
}

bool SM_MULTIIO::wdtSetOffPeriod(uint32_t period)
{
	if (period == 0 || period > SM_MULTIIO_WDT_MAX_OFF_INTERVAL_S)
		return false;
	return SM_MULTIIO_OK
		== writeDWord(SM_MULTIIO_MEM_WDT_POWER_OFF_INTERVAL_SET_ADD, period);
}

long SM_MULTIIO::wdtGetOffPeriod()
{
	uint32_t val = 0;

	if (SM_MULTIIO_OK
		!= readDWord(SM_MULTIIO_MEM_WDT_POWER_OFF_INTERVAL_GET_ADD, &val))
		return -1;
	return (long)val;
}

long SM_MULTIIO::wdtGetResetCount()
{
	uint16_t val = 0;

	if (SM_MULTIIO_OK != readWord(SM_MULTIIO_MEM_WDT_RESET_COUNT_ADD, &val))
		return -1;
	return val;
}

bool SM_MULTIIO::wdtClearResetCount()
{
	return SM_MULTIIO_OK
		== writeByte(SM_MULTIIO_MEM_WDT_CLEAR_RESET_COUNT_ADD,
			SM_MULTIIO_WDT_RESET_COUNT_SIGNATURE);
}

/*
 * The card stores the settings as a packed 5 byte bit-field structure:
 * baud:24, mode:4, parity:2, stopBits:2, address:8 (LSB first).
 * It is packed by hand so it does not depend on the compiler bit-field layout.
 */
bool SM_MULTIIO::writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits,
	uint8_t parity, uint8_t address)
{
	uint8_t buff[5];

	if (mode > 1)
		return false;
	if (mode == 0)
	{
		// disable Modbus and free the RS485 port, defaults as in multiio-rpi
		baud = 38400;
		parity = 0;
		stopBits = 1;
		address = 1;
	}
	else
	{
		if (address < 1 || address > 254)
			return false;
		if (baud > 115200 || baud < 1200)
			return false;
		if (stopBits < 1 || stopBits > 2)
			return false;
		if (parity > 2)
			return false;
	}
	buff[0] = (uint8_t)(baud & 0xff);
	buff[1] = (uint8_t)((baud >> 8) & 0xff);
	buff[2] = (uint8_t)((baud >> 16) & 0xff);
	buff[3] = (mode & 0x0f) | ((parity & 0x03) << 4) | ((stopBits & 0x03) << 6);
	buff[4] = address;
	return SM_MULTIIO_OK == writeBuff(SM_MULTIIO_MODBUS_SETINGS_ADD, buff, 5);
}

bool SM_MULTIIO::readRS485Config(uint8_t *mode, uint32_t *baud,
	uint8_t *stopBits, uint8_t *parity, uint8_t *address)
{
	uint8_t buff[5];

	if (mode == NULL || baud == NULL || stopBits == NULL || parity == NULL
		|| address == NULL)
		return false;
	if (SM_MULTIIO_OK != readBuff(SM_MULTIIO_MODBUS_SETINGS_ADD, buff, 5))
		return false;
	*baud = (uint32_t)buff[0] | ((uint32_t)buff[1] << 8)
		| ((uint32_t)buff[2] << 16);
	*mode = buff[3] & 0x0f;
	*parity = (buff[3] >> 4) & 0x03;
	*stopBits = (buff[3] >> 6) & 0x03;
	*address = buff[4];
	return true;
}

/*
 ***************** I2C access functions ****************************
 * Multi-byte values are little endian, as on the card.
 * The longest transfer of this card is 7 data bytes, well inside the
 * 32 byte AVR Wire buffer.
 */
bool SM_MULTIIO::readFloat(uint8_t add, float *value)
{
	uint32_t raw = 0;

	if (value == NULL)
		return false;
	if (SM_MULTIIO_OK != readDWord(add, &raw))
		return false;
	memcpy(value, &raw, 4);
	return true;
}

int SM_MULTIIO::writeBuff(uint8_t add, uint8_t *buff, uint8_t size)
{
	_wire->beginTransmission(_hwAdd);
	_wire->write(add);
	for (uint8_t i = 0; i < size; i++)
		_wire->write(buff[i]);
	return _wire->endTransmission();
}

int SM_MULTIIO::readBuff(uint8_t add, uint8_t *buff, uint8_t size)
{
	if (buff == NULL)
		return -1;
	_wire->beginTransmission(_hwAdd);
	_wire->write(add);
	if (_wire->endTransmission() != 0)
		return -1;
	_wire->requestFrom(_hwAdd, size);
	if (_wire->available() < size)
		return -1;
	for (uint8_t i = 0; i < size; i++)
		buff[i] = _wire->read();
	return 0;
}

int SM_MULTIIO::writeByte(uint8_t add, uint8_t value)
{
	return writeBuff(add, &value, 1);
}

int SM_MULTIIO::writeWord(uint8_t add, uint16_t value)
{
	uint8_t buff[2];

	buff[0] = (uint8_t)(value & 0xff);
	buff[1] = (uint8_t)(value >> 8);
	return writeBuff(add, buff, 2);
}

int SM_MULTIIO::writeDWord(uint8_t add, uint32_t value)
{
	uint8_t buff[4];

	for (uint8_t i = 0; i < 4; i++)
		buff[i] = (uint8_t)((value >> (8 * i)) & 0xff);
	return writeBuff(add, buff, 4);
}

int SM_MULTIIO::readByte(uint8_t add, uint8_t *value)
{
	return readBuff(add, value, 1);
}

int SM_MULTIIO::readWord(uint8_t add, uint16_t *value)
{
	uint8_t buff[2];

	if (value == NULL)
		return -1;
	if (0 != readBuff(add, buff, 2))
		return -1;
	*value = (uint16_t)buff[0] | ((uint16_t)buff[1] << 8);
	return 0;
}

int SM_MULTIIO::readSWord(uint8_t add, int16_t *value)
{
	uint16_t val = 0;

	if (value == NULL)
		return -1;
	if (0 != readWord(add, &val))
		return -1;
	*value = (int16_t)val;
	return 0;
}

int SM_MULTIIO::readDWord(uint8_t add, uint32_t *value)
{
	uint8_t buff[4];

	if (value == NULL)
		return -1;
	if (0 != readBuff(add, buff, 4))
		return -1;
	*value = (uint32_t)buff[0] | ((uint32_t)buff[1] << 8)
		| ((uint32_t)buff[2] << 16) | ((uint32_t)buff[3] << 24);
	return 0;
}
