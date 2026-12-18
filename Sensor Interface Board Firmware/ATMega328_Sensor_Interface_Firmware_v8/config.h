#pragma once

#include <Arduino.h>
#include <Wire.h>

// Define which sensor the unit is connected to.
// Please see https://github.com/curiouselectric/SensorInterfaceFirmware  for list of options

//#define SOIL_MOISTURE_SENSOR      // For the solar moisture sensor
//#define PAR_SENSOR                // For the PAR (Photosynthetically Active Radiation) sensor
//#define WIND_SENSOR               // For the Wind Speed and Vane sensor
#define SOLAR_IRRADIANCE_SENSOR   // For the DIY Solar Irradiance Sensor
//#define SOLAR_RS485_SENSOR        // For the RS485 Solar Pyranometer (PYR-20)
//#define PZEM_003_RS485_SENSOR     // For the Peacefair RS485 DC V/I/Power Sensor
//#define PZEM_017_RS485_SENSOR       // For the Peacefair RS485 DC V/I/Power Sensor (external Current Sensor)
//#define PZEM_014_RS485_SENSOR     // For the Peacefair RS485 AC V/I/Power Sensor
//#define PZEM_016_RS485_SENSOR     // For the Peacefair RS485 AC V/I/Power Sensor (external Current Sensor)
//#define DIY_LOGGER_SENSOR         // For an attached sensor board for the DIY logger with 4 x ADC inputs

// Hardware Definitions
#define SOFTWARE_VERSION "1.13"  // Defines which version of software - to control updates if needed

// I2C Devices:
//#define I2C_TEMP_HUMID  // set this if there is an I2C sensor attached for temperature and humidity (comment out if its not available)

// Pin Allocations:
#define LED0_PIN 7  // Indication LED
#define SWA_PIN 8   // On board user switch (can also be called by serial command)


#ifdef DIY_LOGGER_SENSOR 
#define RS485_PWR_PIN 6       // This is a power output for the RS485 port
#define RS485_TX_PIN 5        // This is a Tx (out) for the RS485 port
#define RS485_RX_PIN 4        // This is a Rx (in) for the RS485 port

#else 
#define RS485_PWR_PIN 4       // This is a power output for the RS485 port
#define RS485_TX_PIN 3        // This is a Tx (out) for the RS485 port
#define RS485_RX_PIN 2        // This is a Rx (in) for the RS485 port
#endif
// Timer functions:
#define POWER_SETTLE_TIME 50  // Time in mS to wait after power is applied before sending serial data and time to wait after data set before switching off power.
#define LED_FLASH_TIME 5000  // time in mS between LED flashes in normal operation
#define LED_ON_TIME 100      // time in mS of the flash length
#define LED_BLINK_TIME 250   // Time (in mS) between LED flashes when mode changes

// Serial Communication control:
#define MAX_BAUD_RATES 5                                                          // Serial comms baud rates available are: (0) 1200, (1) 24800, (2)(Default) 9600, (3) 57600, (4) 115200
const long int baud_rates[MAX_BAUD_RATES] = { 1200, 4800, 9600, 57600, 115200 };  // This holds the available baud rates
#define EEPROM_SERIAL_BAUD 4                                                      // EEPROM location of serial baud rate value (1 byte)

// ******** add CRC check  ***************************************************************
//#define ADD_CRC_CHECK         // Define this to add CRC check to incomming and outgoing messages

// Error flag location
#define ERROR_FLAG_LOCATION 250  // EEPROM location of this value (1 byte)

// Sending data info
#define EEPROM_SEND_DATA 120  // EEPROM location of this value (1 byte)

#define INPUT_STRING_LENGTH 25
#define RETURN_STRING_LENGTH 100
#define DELIMITER ":"
#define NO_DATA_CHAR "-"
const String FAIL_STRING = "aaFAIL";

// *******TO DO ************** Sort out Debug as a #ifdef  to save code space.
//#define DEBUG_FLAG    // Use this for debugging. Not need for roll out.

// These three digital pins are for the Device ID selection:
#define GPIO_ID0 A2  //  A0 Digital 4 on Arduino
#define GPIO_ID1 A1  //  A1 Digital 5 on Arduino
#define GPIO_ID2 A0  //  A3 Digital 6 on Arduino

// I2C Options
// I2C ADC is on standard I2C Pins: A4 (SDA) and A5 (SCL)


// Definitions for the Soil Mositure Sensor:
#ifdef SOIL_MOISTURE_SENSOR
#include "soil_moisture_rs485.h"
#define NUM_CHANNELS 2        // This will depends upon the sensor
#define SENSOR_TYPE "SM"      // Soil Mositure
#define USE_RS485_POWER true  // Use the step up converter - CHECK IT IS SET TO THE CORRECT VOLTAGE
//#define DEBUG_SOIL_MOISTURE   // Use this to set debug messages on/off
#define SENSOR_ID 1            // This is defined within the sensor itself
#define POWER_SETTLE_TIME 350  // Time in mS to wait after power is applied before sending serial data and time to wait after data set before switching off power.
#define MOISTURE_READ_S 2      // When to read the data from this sesnor (0 = 100mS, 1 = 1S, 2 = 10S, 3 = 60s, 4 = 600s, 5 = 3600s)
#define TEMPERATURE_READ_S 2   // When to read the data from this sesnor (0 = 100mS, 1 = 1S, 2 = 10S, 3 = 60s, 4 = 600s, 5 = 3600s)
#endif

// Definitions for the PAR RS485 Sensor
#ifdef PAR_SENSOR
#endif

// Definitions for the PYR20 Solar Pyrnaometer sensor RS485 Unit
#ifdef SOLAR_RS485_SENSOR
#include "solar_pyran_rs485.h"
#define NUM_CHANNELS 1        // This will depends upon the sensor
#define SENSOR_TYPE "PY"      // Pyranometer
#define USE_RS485_POWER true  // Use the step up converter - CHECK IT IS SET TO THE CORRECT VOLTAGE
#define SENSOR_ID 1            // This is defined within the sensor itself
#define POWER_SETTLE_TIME 350  // Time in mS to wait after power is applied before sending serial data and time to wait after data set before switching off power.
#define PYRAN_READ_S 1         // When to read the data from this sesnor (0 = 100mS, 1 = 1S, 2 = 10S, 3 = 60s, 4 = 600s, 5 = 3600s)

#endif

// Definitions for Wind Speed and Wind Vane Sensor version
#ifdef WIND_SENSOR
#include "pulse_counter.h"
#include "wind_vane.h"
#define NUM_CHANNELS 1         // This will depends upon the sensor - this holds the wind speed data (wind vane data is help seperately)
#define SENSOR_TYPE "WS"       // Wind SPEED sensor
#define USE_RS485_POWER false  // we dont have the step up converter on this board
#define FREQ_PIN 2
#define VANE_PIN A3
#define DEBOUNCE_DELAY 5       // debounce delay time in milli-Seconds This also gives max pulses - 5mS = 200 pulses per second
#define EEPROM_VANE_ADD 10     // Start EEPROM value for storing the vane data. This needs 8 x 2 bytes of space, so needs 16 bytes free near this. eg: set to 10 and it will take EEPROM 10 -> 26
#define EEPROM_WIND_CON_M 100  // EEPROM location of this value (2 bytes)
#define EEPROM_WIND_CON_C 110  // EEPROM location of this value (2 bytes)
#endif

#ifdef SOLAR_IRRADIANCE_SENSOR
// // Definitions for DIY Solar Irradiance Sensor version
  // **Analog Output
  // Only have 256 levels for the analog output.
  // Need to know Vcc to get absolute value
  // This gives headroom for > 1000W/m2
  // Can output up to MAX_IRRADIANCE W/m2 MAX
  // Example: So 1000 W/m2 = 256*1000/MAX_IRRADIANCE = 128 = Vcc/ 2 (for MAX_IRRADIANCE = 2000 W/m2)
  // Example: So 100 W/m2 = 256*100/MAX_IRRADIANCE = 12.8 (or 12 in discrete levels) (for MAX_IRRADIANCE = 2000 W/m2)
  // Adjust the PWM according to this.
  // solar_data.data_1s is the float value in W/m2
  // So PWM value is:
  // PWM_float = ( 256.0 * solar_data.data_1s ) / (float)MAX_IRRADIANCE;
  // Then convert to an INT
  // analogWrite(ANALOG_OUT_PIN, PWM_float);

  //  Details on the design of this device are here:
  //  https://www.re-innovation.co.uk/docs/low-cost-diy-solar-irradiance-sensor-for-pv-system-monitoring/
#define NUM_CHANNELS        2       // This will depends upon the sensor - this holds the irradiance (0) and the temperature data (1)
#define SENSOR_TYPE         "IR"    // Solar IRradiance Sensor
#define USE_RS485_POWER     false   // we dont have the step up converter on this board
#define MCP_ADDRESS         0x68    // Address of the I2C ADC connected to the PCB
#define M_CONV_INIT         10.0    // Initialisation value is EEPROM not previously set
#define C_CONV_INIT         0.0     // Initialisation value is EEPROM not previously set
#define CONV_M_EEPROM_LOC   100      // EEPROM location for  save
#define CONV_C_EEPROM_LOC   110      // EEPROM location for  save

#define TEMP_READ_S         1         // When to read the data from this sensor (0 = 100mS, 1 = 1S, 2 = 10S, 3 = 60s, 4 = 600s, 5 = 3600s)  - Note: cannot use 100mS due to data delays
#define APPLY_TEMP_COMP     true  // Do you want the irradiance compensated for temperature?
#define TEMP_COMP_VAL       0.18  // % change in short circuit current away from rated temperature
#define RATED_TEMP          25.0  // Datasheet value about temperature rating

#define ANALOG_OUT_PIN      6
#define MAX_IRRADIANCE      2000    // This is the value for the PWM output being Vcc. So 1000W/m2 is Vcc/2

//#define DEBUG_DIY_IRR              // This is for debug messages - comment out for normal use
#endif

#ifdef DIY_LOGGER_SENSOR
// This is for the sensor attached to the DIY logger board
#define NUM_CHANNELS        5       // This will depends upon the sensor - this holds the board temperature data (0) and the four ADC readings (1,2,3,4)
#define SENSOR_TYPE         "DY"    // DiY Logger unit
#define USE_RS485_POWER     false   // Not using the RS485
#define ADC_ADDRESS         0x48    // Address of the I2C ADC connected to the PCB
#define PCB_TEMP_CHANNEL    0
#define CHANNEL_OFFSET      1
// This is for the TMP102 temperature sensor
#define TMP102_ADDRESS 0x4B
#define DEBUG_DIY_SENSOR            // Turns on/off error messages

#endif




// Definitions for the DC Power Sensor (PZEM-003 and PZEM-017 both work with this code):
#if defined(PZEM_003_RS485_SENSOR) ||  defined(PZEM_017_RS485_SENSOR) ||  defined(PZEM_014_RS485_SENSOR ) ||  defined(PZEM_016_RS485_SENSOR)
#include "pzem_rs485.h"
#if defined(PZEM_003_RS485_SENSOR) ||  defined(PZEM_017_RS485_SENSOR)
#define NUM_CHANNELS      4         // This will depends upon the sensor (0 = V, 1 = I, 2 = P, 3 = E)
#define SENSOR_TYPE       "DC"      // DC Power
#elif defined(PZEM_014_RS485_SENSOR ) ||  defined(PZEM_016_RS485_SENSOR)
#define NUM_CHANNELS      6         // This will depends upon the sensor (0 = V, 1 = I, 2 = P, 3 = E, 4 = freq, 5 = PF)
#define SENSOR_TYPE       "AC"      // AC Power
#endif

#define USE_RS485_POWER   true      // Use the step up converter - CHECK IT IS SET TO THE CORRECT VOLTAGE
#define SENSOR_ID         1         // This is defined within the sensor itself
#define POWER_SETTLE_TIME 350       // Time in mS to wait after power is applied before sending serial data and time to wait after data set before switching off power.
#define DATA_READ_S       1         // When to read the data from this sensor (0 = 100mS, 1 = 1S, 2 = 10S, 3 = 60s, 4 = 600s, 5 = 3600s)  - Note: cannot use 100mS due to data delays
//#define DEBUG_PZEM               // This is for debug messages - comment out for normal use
#endif
