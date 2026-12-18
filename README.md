# Sensor Interface Firmware

A repository to hold firmware to interface various sensors (digital/analog/RS485) with a simple serial interface via an ATMega328-based circuit. The firmware can be used on various PCBs (supplied by the Curious Electric Company) to provide averaged data, controlled stepped-up supply voltage and a field-adjustable ID.

"Why do you need that?", you ask.... 

I had been wanting to use an industrial soil mositure sensor for a simple project. This device was only available as an RS485 device. So I ordered that - it then took days of head scratching to sort basic communication with the device. This unit is meant to simplify reading of avaeraged data from RS485 sensors and make it easy to get that data into your project via a simple serial request/reply set of commands.

The other issue with a lot of the RS485 sensor is that they need higher voltages supplied (such as 12V or even 24V DC). So on this interface board I added a DC-DC step up converter to power the sensor. 

I was also concerned with energy consumption (my project was battery based). If I was to leave the DC-DC converter running all the time then my battery would run down very quickly. So I added control of the power to the sensor, so that I can power up, take the readings then power down. This saves a huge ammount of energy (well, proportional to my battery size).

## Overview

The problem with measuring sensors with values that change relatively quickly is that they constantly need to be checked. This requires a bit of microcontroller time and processing. This unit is designed to solve that.

Wire up your sensor. Power the unit up. Then it will save the averaged data for you. You can then get hold of the data through serial requests and process as you need.

![Overview](https://github.com/curiouselectric/SensorInterfaceFirmware/blob/main/Sensor%20Interface%20Board%20Images/Sensor%20Interface%20overview.png)

I wrote this firmware to interface to an ESP32 data logger, which sleeps most of the time. It wakes up, talks to the sensor, gets the data it needs, then goes back to sleep, knowing the sensor is always monitoring.

It was designed as firmware to remove the need for monitoring pulses/dealing with RS485 requests/getting sensor data and averaging the sensor data.

The brilliant [ESPHome project](https://esphome.io/components/#environmental) has loads of sensor types you can interafce easily with a low cost ESP microcontrollers. For systems that have WiFi and good power connections then that project is a good resource to use. This project is designed for very low power systems (battery based datalogging) and for situations where easy access to Wi-Fi is not available.

There are two mode of operation, depending upon your use case:

## Response Mode

In this mode then the unit responds to serial requests made. You ask the sensor for data and this is returned. It never sends anything unless asked.

![Response](https://github.com/curiouselectric/SensorInterfaceFirmware/blob/main/Sensor%20Interface%20Board%20Images/Sensor%20Interface%20response.png)

## Broadcast Mode

In this mode then the unit regularly sends data via the serial connunication. It will send the averaged data for (0) 1 second, (1) 10 second, (2) 1 min, (3) 10 min and (4) 1 hour averaged data. If this is set to (5) then the unit does not send any data. The send mode is stored in EEPROM, so it will start sending data again even if power is lost.

![Broadcast](https://github.com/curiouselectric/SensorInterfaceFirmware/blob/main/Sensor%20Interface%20Board%20Images/Sensor%20Interface%20%20broadcast.png)

Boradcast mode works well if the logger is always listening and you only have one sensor in range. If more than one sensor is in range then the data will clash and potentially cause issues, in which case use Response mode.

The two modes work together - you can have the unit sending regular data and also responding to requests.

It runs on an ATMega328 running at 16MHz with selectable baud serial (up to 57600). It comes pre-programmed, but new code can be uploaded via the Arduino IDE, with the Uno bootloader. See firmware for more details.


## Sensor Types

There are a huge range of RS485 sensors for many different variables. I'd like this unit to be adaptable to work with a variety of sensors with minimal code changes.

This code base also works with other, non-RS485 sensors, such as wind speed sensors, wind vanes and solar irradiance sensors.

## Sensors Implemented:

This is a list of the sensor types which have been implemented with this software, Along with the version number they were added.

Sensor Name                        |  Ref    |  Version | Device Type  |   ID                   | Link                                                 | Notes  |
-----------------------------------|---------|----------|--------------|------------------------|------------------------------------------------------|--------|
Soil Temperature & Humidity        |ZTS-3000 |1.0       | SM           |ZTS-3000-TR-WS-N01     |[https://www.curiouselectric.co.uk/products/soil-moisture-sensor](https://www.curiouselectric.co.uk/products/soil-moisture-sensor) |     |
Wind Sensor (speed & direction)    |         |1.3       | WS           |                         |[https://www.curiouselectric.co.uk/collections/monitoring/products/wind-sensor-interface](https://www.curiouselectric.co.uk/collections/monitoring/products/wind-sensor-interface)  | Works with Anemometer and Wind Vane | 
RS485 Pyranometer Irradiance Sensor| PYR20    |1.4         | PY           |PYR20              |[https://www.aliexpress.com/item/1005002999915991.html](https://www.aliexpress.com/item/1005002999915991.html) |              |
DIY Irradiance Sensor              |         |          | IR           |                |     |     |
PAR Sensor                         |         |          | PR           |                |     |     |
Air Temperature/ Humidity/ Pressure  |         |1.3       | not needed    |AHT20 / BMP280 | [https://www.aliexpress.com/item/1005004460907148.html](https://www.aliexpress.com/item/1005004460907148.html) | This is an I2C add-on|
DC Power Sensor             |PZEM-003 and PZEM-017        |1.5       | DC           |PZEM-003 and PZEM-017       |[https://www.aliexpress.com/store/1773456/pages/all-items.html](https://www.aliexpress.com/store/1773456/pages/all-items.html)     |     |


# Hardware

A number of PCBs have been designed in KiCAD. This repository just holds the firmware.

Please see these other repositories for PCB designs:

### RS485 sensor interface

[https://github.com/curiouselectric/RS485InterfaceBoard](https://github.com/curiouselectric/RS485InterfaceBoard)

### Wind measurement sensor interface (speed and direction)

[https://github.com/curiouselectric/WindSensor](https://github.com/curiouselectric/WindSensor)

### Irradiance (solar) sensor (DIY version)

[https://github.com/curiouselectric/SolarSensor](https://github.com/curiouselectric/SolarSensor)


## Board ID Number

Each unit can have a unique ID (using a push link 6 pin pad for 0-7 values), so multiple units can be added to a serial bus, if needed. The defalt is 0 (no links used).

## PCB User Switch, Reset Switch and User LED

There is one user switch (SWA), one reset switch (RST) and one user LED (LED0) on the unit.

### The reset switch

The reset switch will do a full reset of the microcontroller. Any wind data (the 1s, 10s, 60s, 10min and 60min data) recorded will be lost. (Note: Any calibration or conversion data is stored in EEPROM and will not be lost).

### The user LED

The LED will show a regular flash every 5 seconds. This will briefly flash once every 5 seconds if the unit is in 'Response' mode. The LED will briefyl flash twice every 5 seconds if the unit is in 'Broadcast' mode. Data will be sent at the broadcast rate.

The LED will also flash whenever data is sent of the serial port. The LED will go on before data sent and then off after data is sent.

### The user switch

Pressing the user switch for >0.5 seconds and then releasing will result in a switch press. 

A switch press will increment the mode from 0-1-2-3-4-5 then back to 0. 

The unit will flash after a button press to indicate the broadcast mode (so 0 flashes if the value is 0, 1 flash if the value is 1 etc). 

If this is set to 5 then the unit works in 'Response' mode. 

If this is set to 0-4 then the unit is in broadcast mode and will send the data at the relevant interval (0 = 1s, 1 = 10s, 2 = 1 min, 3 = 10 min and 4 = 1 hour). 

The mode can also be set with a serial request, using the "Set the unit to broadcast:" method (see below).

# Firmware

This uses an ATMega328 with the MiniCore Bootloader. This uses an oscillator running at 16MHz for 5V supply or 8MHz for 3.3V supply. Check the correct oscillator is chosen when uploading.

## Initial bootloader installation:

You should not need to do this, as the unit should come with this already installed. This is just for information.

To upload a bootloader it then MiniCore is used:

Install MiniCore from here: https://github.com/MCUdude/MiniCore

Install the bootloader using an Arduino as an ISP. https://www.arduino.cc/en/Tutorial/BuiltInExamples/ArduinoISP

Wire up your arduino and an ISP 3x2 header pin onto the wind sensor PCB.

Choose the "ATMega328" option with the "External 8MHz Oscillator" set for the 3.3V version or "External 16MHz Oscillator" set for the 5V version, depending upon the crystal supplied.

The ATmega328 datasheet says that an 8MHz crystal should be used at 3.3V for reliable serial comms. YMMV. 

You can then use the 'Burn Bootloader' option within 'Tools' in the Arduino IDE. This will install the Minicore bootloader.


## Program via Arduino IDE

You can only do this when the bootloader is programmed (this will be programmed for versions supplied by me).

To program it then MiniCore is used:

Install MiniCore from here: https://github.com/MCUdude/MiniCore

Add to preferences and then board manager.

Choose the "ATMega328" option with the "External 8MHz Oscillator" set for the 3.3V version or "External 16MHz Oscillator" set for the 5V version, depending upon the crystal supplied.

The ATmega328 datasheet says that an 8MHz crystal should be used at 3.3V for reliable serial comms. YMMV. 

You can then upload code using the 6pin serial/FTDI interface on the board.

# Serial Data and Commands

This firmware returns the average sensor values and information when requested on serial port as per the request below.

The requests are designed to be sent with just a new line at the end of a request, but either 'new line' or 'new line and carriage return' will both work (the carriage return will be ignored). So on the Arduino serial monitor you can choose 'New Line' or 'Both NL & CR' as the line ending.

If the 8-bit CRC (Cyclic Redundancy Check) is used then each request must have a 2 char CRC added between the ? and # within these commands (labelled ^^ here).
For the responses, if no CRC enabled then the ?^^ within these commands is NOT returned. You must use the ? for a command, but the response will not contain it.

At all other times then the unit is asleep.

## Set the unit to broadcast:

Request: "aaI0SEND*?^^#" where * is an int (0)= 1s data, (1)= 10s data, (2)= 60s/1 min data, (3)= 600s/10 min data, (4)= 3600s/1hr data, (5)= NO data

Returns: "aaI0SEND*?^^#" + CRC if requested where * is an int (0)= 1s data, (1)= 10s data, (2)= 60s/1 min data, (3)= 600s/10 min data, (4)= 3600s/1hr data, (5)= NO data

You can also set the unit to broadcast using the user switch. Press the button for around 0.5s or more then release. This will go through the boradcast modes from 0-1-2-3-4-5 then back round to 0. The LED will flash the number of times for the setting (so send = 0 the unit will not flash, but data will appear within 1 second!).

If the unit is in broadcast mode then the minimum and maximum wind speeds and the wind vane data are all reset each time period.

## What is baud rate?:

Request: "aaI0BD?#" ("aaI0BD?dc#" with CRC)

Returns: "aI0BD9600?^^#"  // Where 9600 is the baud rate 

## Set Baud Rate:

Request: "aaI0STBD\*?^^#"  Where \* is (0)1200, (1)2400, (2)9600, (3)57600, (4)115200

Returns: "aaI0BD9600?^^#"   // Where 9600 is the baud rate + CRC if requested

## What is ID?:

Mentioned at start up of unit - it is hardware set... and cannot be changed in code.

ID selection is by using a shorting link on the pads labelled 1, 2 and 4. The default is for no pads to be connected and the ID is 0. This means the unit will respond to "I0" as the ID.

To change the ID to another number from 0-7 then use a shorting link on the pins to create a binay number. The connections are:

1    |2    |4     | ID
-------|-------|-------|----
NC     |NC     |NC     | 0
CONN |NC     |NC     | 1
NC     |CONN |NC     | 2
CONN |CONN |NC     | 3
NC     |NC     |CONN | 4
CONN |NC     |CONN | 5
NC     |CONN |CONN | 6
CONN |CONN |CONN | 7

You can request the ID:

Request: "aaI*ID?^^#"  The * value can be anything.

Returns: "aaIXID:X?^^#"   // Where X is the device ID + CRC if requested

## Switch on/off error messaging

This command switches on or off the any failure messages from the device. This is needed if there is more than one interface on the serial lines, as a fail request will happen when the wrong ID is sent and this will confuse the messaging back from any other devices. By default the error message should be OFF.

Request: "aaI*ERRON?^^#"  The * value is the device ID.

Returns: "aaI*ERRON#"   // Where * is the device ID 

Request: "aaI*ERROFF?^^#"  The * value is the device ID.

Returns: "aaI*ERROFF#"   // Where * is the device ID 

If you have more than one serial device on the serial line there are a few things you need to do. The Rx line from the controlling microcontroller must have a pull up resistor of value between 2.2K ohms and 4.7K ohms. Then to each of the Tx lines of the downstream interface boards you need a Schottky diode with the from the Rx of the controlling microcontroller (anode side) towards the Tx line of the downstream (cathode side). Like this:

Rx of controller ->|- Tx of each interface board

This allows the Tx to pull down the line, but does not block any other interface from doing the same.

## Request Data from ONE sensor parameter (including max and min):

This firmware has been designed to read different sensors, including some sensors which have two or more different parameters (such as temperature, humidity and pressure). To do this each parameter is stored on a 'channel'. The number of channels and data returned will depend upon the sensor type. For example the soil moisture and temperature sensor will use channel 00 for the moisture reading and channel 01 for the temperature.

(Note: For the wind interface sensor is a special case the the wind speed and wind direction will both be returned, along with the maximum and minimum wind speeds).

You can either read from one sensor parameter, as shown here, or get all sensor parameters returned in one call (as pre the request below 'Request Data from ALL sensor parameters').

Request: “aaI0R00A*?^^#” where 00 is the sensor parameter (00, 01 etc) and * is the averaging period (* = 0 for 1 sec data, 1 for 10 sec data, 2 for 60 sec (1 min) data, 3 for 600 sec (10 min) data and 4 for 3600 sec (1 hr) data 

Returns:  "aaI0R00A*:123.40:123.40:123.40?^^#"  // This wil return the average data then : then the minimum value then : then the maxximum value.

## Request Data from ALL sensor parameters (NOT including max and min):

This will return all the sensor parameter data for the averaging period requested. 

(Note: For the wind interface sensor is a special case the the wind speed and wind direction will both be returned, WITHOUT the maximum and minimum wind speeds).

Request: “aaI0RAAA3?^^#”

Returns: "aaI0RAAA1:123.40:567.80?^^#" where the first item of data is sensor parameter 00, the next is sensor parameter 01 etc. This will depend upon the number of sensor parameters.

## Request ALL Minimum data:

Request: “aaI0RMNA4?^^#”  - does not matter what averaging period. min/max are just the min/max seen at max data rate.

Returns: "aaI0RMN:123.40:567.80?^^#"  where the first item of data is sensor parameter 00, the next is sensor parameter 01. This will depend upon the number of sensor parameters.

## Request ALL Maximum data:

Request: “aaI0RMXA0?^^#”  - does not matter what averaging period. min/max are just the min/max seen at max data rate.

Returns: "aaI0RMX:123.40:567.80?^^#"  where the first item of data is sensor parameter 00, the next is sensor parameter 01. This will depend upon the number of sensor parameters.

## Reset the Min and Max value:

The min and max of each channel are logged. These are reset if the data is sent in broadcast mode. If the unit is in Response mode then you need to reset the min/max when you have taken the data.

Request: "aaI0RESET?#" ("aaI0RESET?d9#" with CRC)

Returns: "aaI0RSTOK#"

## Request Temperature, Humidity and Pressure Data:

This command can only be used if the I2C AHT20/BMP280 sensor is attached and has been defined in the code. Otherwise it will return an error.

You can call this at any time and the unit will request from the sensor. It is NOT averaged or requested at any other point.

The Temp and Humidity board is an AHT20 (with device ID 0x38) and a BMP280 is used to measure the air pressure (with device ID 0x77).

Request: "aaI0TEMP?^^#"  (^^ for the CRC)

Returns: "aaI0T$$.$$H$$.$P$$$$$$?^^#" (^^ for the CRC) and $$$ are the values (floats) for Temeprature in C and Reltive Humidity in % and Air Pressure in Pa.
Returns: "aaI0T-H-P-#" if the board is not connected or there is an issue wth one of the sensors.

## Serial 'Button' press:

You can simulate a button press with a serial command. This might be useful for some logging applications

The command "aaI0SWA?^^#"  (Where ^^ is the CRC of the data before the ?) will act just like a button press. This is for control via a data logger serial port without access to the physical switch.

Request: "aaI0SWA?^^#" 

Returns: "aaSEND*?^^#", where * is the time interval to send data (0->1->2->3->4->5->0 etc, with 5 never sending)

## What is the software version?:

Request: "aaI0SWV?^^#"

Returns: "aaI0SWV:1.0?^^#" (where 1.0 is the software version)

## What is the device type?:

Request: "aaI0DT?^^#""

Returns: "aaI0DT:SM?^^#" where SM is the device type (SM = Soil Moisture) - check the sensor list for these 2 char codes.

## Add CRC check:

Within the config of the firmware a CRC (Cyclic Redundancy Check) can be added to the data (or not!).

Set this true using the flag in the config.h file:

  #define ADD\_CRC\_CHECK     true    // Use this to add CRC check to incomming and outgoing messages
  
This uses the CRC routines from Rob Tillaart, available here: https://github.com/RobTillaart/CRC

A 'CRC-8/SMBUS' is perfromed on the data and a 2 byte CRC code is added to all replys (and expected on all enquiries). This is added between a ? and # symbol.

If no CRC then the end char is a #.

For example: aaI0RESET?d9# has the CRC check d9 added to the reset request.

Remember: Capitalisation will affect the results: D is not the same as d!

You can use this online calculator to check your CRC: https://crccalc.com/ The type of CRC is CRC-8/SMBUS.

## Failure codes:

If data is not the correct length, does not have a new line (NL) on the end or does not have 'aa' and '#' at start/end then return with send "aaFAIL\*\*#" error code. All will have CRC on these codes, if requested.

+  "aaFAILCRC?^^#": CRC check fail
+  "aaFAILTL?^^#": String too long
+  "aaFAILID?^^#": Problem with ID
+  "aaFAILIDX?^^#": ID not correct to device
+  "aaFAILPE?^^#": No aa and # on the string
+  "aaFAILBD?^^#": Baud rate change fail
+  "aaFAILCN?^^#": Channel number requested is greater than channels existing
+  "aaFAILCMD?^^#": Command not recognised 


# Sensor Specific Commands
For each sensor type there are additional commands. These are only available for the relative sensor option has been defined in the config.h file of the firmwre. For example if the "#define WIND_SENSOR" has been set then this is for the Wind Speed and Vane sensor.
They are listed here.

## 'SM' RS485 Soil Mositure Sensor

There are no extra commands.

## 'PY' RS485 Pyranometer Irradiance Sensor

There are no extra commands.

## 'WS' Wind Speed Sensor (Vane and Anemometer)

### Wind Speed data:

Request: “aaI0WSA4?#”  ("aaI0WSA4?19#" with CRC)  Where 0 is an ID from 0-7 set by solder on PCB. 4 is the averaging period (0=1s, 1=10s, 2 = 60s, 3 = 600s, 4=3600s)

Returns: "aaI0WSA4:3.00:5.67:1.23#"  // Where 4 is the averaging period, 3.00 is the data within the averaging period, 5.67 is the maximum and 1.23 is the minimum.

### Wind Speed data minimum:

Request: “aaI0RMN?#” ("aaI0RMN?^^#" with CRC) - does not matter what averaging period. min/max are just the min/max seen.

Returns: "aaI0RMN:3.00#"  // Where 3.00 is the data + CRC if requested

### Wind Speed data maximum:

Request: “aaI0RMX?#”  ("aaI0RMX?^^#" with CRC) - does not matter what averaging period. min/max are just the min/max seen.

Returns: "aaI0RMX:3.00#"  // Where 3.00 is the data + CRC if requested

### What is Anemometer conversion?:

Request: "aaI0WSCON?#" ("aaI0WSCON?41#" with CRC)

Returns: "aaI0STWSCONm123.4c567.89#" (from stored values) + CRC if requested

### Set the Anemometer conversion:

Request: "aaI0WSSETm123.4c567.89?#"  ("aaI0WSSETm123.4c567.89?38#" with CRC) Where 123.4 is the gradient and 567.89 is the constant (y=mx+c)

Returns: "aaI0STWSSETm123.4c567.89#" (set to the new values) + CRC if requested

Request: "aaI0WSSETm1c0?#" or "aaI0WSSETm1c0?da#" with CRC to set m= 1 and c=0. This is useful for initial testing.

### Wind Vane data:

Request: “aaI0WV?#”  ("aaI0WV?b4#" with CRC) Where 0 is an ID from 0-7 set by solder on PCB.

Returns:    The instantaneuous direction AND the direction array data

Returns:    "aaI0WV=W:0.00:0.00:0.00:0.00:0.00:0.00:62.00:0.00#" + CRC if requested

### Reset the max, min and wind vane array:

Request: "aaI0RESET?#" ("aaI0RESET?d9#" with CRC)

Returns: "aaRESET#"

### Enter vane training mode:

Request: "aaI0VT?#" ("aaI0VT?af#" with CRC) OR long press of the user button (SWA) ( > 1 second) will enter this mode.

Returns: Enter the vane training routine - use button to go through the different directions and set the values.

When first entered the board will say "VTENTER", showing we have entered wind vane training mode. Press user switch (SWA) once more for a short press (around 0.5 seconds).

There will be no other data shown on the serial port, as this is stopped for the duration of the training.

The serial port will then show which direction the vane should be pointing at (it will say "aaI0SET:N#").

Move the vane to this position. Hold it there and press the user switch (SWA) for a short press (around 0.5 seconds).

The serial port will show "aaI0SET:*#" to report the next direction, where * is the direction to point the wind vane and will go through: N, NE, E, SE, S, SW, W, NW and then end.

When it ends the unit will broadcast "VTLEAVE" the vane conversion data is stored within the unit (in EEPROM) and the direction 'bands' are re-calculated.

The wind direction given on the data returned should now align with the wind vane/correct compass directions. Double check this with all positions for the wind vane.

## 'DC' RS485 DC Power Sensor

There are no extra commands.

Voltage, Current, Power and cumulative Energy are monitored.

## 'IR' DIY Solar Irradiance Sensor

### What is Irradiance conversion?:

Request: "aaI0IRCON?#" ("aaI0WSCON?41#" with CRC)

Returns: "aaI0STIRCONm123.4c567.89#" (from stored values) + CRC if requested

### Set the Irradiance conversion:

Note: The conversion here is y = (x/m)+c, as the value from the ADC is large.

Request: "aaI0IRSETm123.4c567.89?#"  ("aaI0IRSETm123.4c567.89?38#" with CRC) Where 123.4 is the gradient divisor and 567.89 is the constant (y=(x/m)+c)

Returns: "aaI0STIRSETm123.4c567.89#" (set to the new values) + CRC if requested

Request: "aaI0IRSETm1c0?#" or "aaI0IRSETm1c0?da#" with CRC to set m= 1 and c=0. This is useful for initial testing.

### Switch On/Off Temperature Compensation:

The temperature conversion parameters are hard programmed along with the firmware. Temperature is read by an on-board [LM75B temperature sensor](https://www.nxp.com/docs/en/data-sheet/LM75B.pdf). This only reads in steps of 0.5C, but that is enough to provide simple temperature compensation for the readings. If you want to switch the temperature conversion on or off then you need to change the parameters in the config.h file:

```
#define APPLY_TEMP_COMP     true  // Do you want the irradiance compensated for temperature?
#define TEMP_COMP_VAL       0.18  // % change in short circuit current away from rated temperature
#define RATED_TEMP          25.0  // Datasheet value about temperature rating
```
### Irradiance Proportional Analogue Output:

The DIY Irradiance sensor has an analogue output that is proportional to the irradiance. This is broken out to a screw terminal block from pin 6.

The analogue value uses the PWM output with analogWrite() command. This only gives 256 levels between 0 and Vcc. In the config.h file the maximum irradiance (which gives and analogue output of Vcc) is set. For standard set up this is set to 2000 w/m2, so Vcc/2 = 1000W/m2 which is a typical bright sunny day output and leaves a bit of headroom. There is a 10k resistor and 100nF capacitor on the pin output to create a low pass filter with a cut-off frequency of 150Hz. This smooths the PWM to give a better analogue voltage level.
```
#define MAX_IRRADIANCE      2000    // This is the value for the PWM output being Vcc. So 1000W/m2 is Vcc/2
```
You can alter this, but you would need to adjust the config.h file and the recompile and upload the new firmware.


# Release Notes

Version   |Date    |Main Changes     | Notes
-------|-------|-------|----
1.9    |4/11/2026     | Updated code for wind interface sensor.     | Added LF/CR ability. Sorted issue with min/max values. Sorted issue with vane training mode crashing
1.10    |27/11/2026     | Updated code for DIY irradiance sensor.     | Combined code from prototype. Added DIY IRR functions.
1.11    |2/12/2026     | Added error messaging on/off     | So units do not return code if multiple unit on same serial lines 
1.12    |17/12/2026     | Sorted m/c conversion problem     | End character is a ? (previous looked for #)
1.13    |18/12/2026     | Added ADC board as option     | For the DIY datalogger
