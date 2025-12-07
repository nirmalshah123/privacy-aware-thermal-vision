
# **Details in this file are deprecated.**
---
---
---
---

# Todo list ESP32 code

## check mode

-read the first byte of the eeprom to check if the device is in **`normal`**, **`reset`** or **`setup`** mode

## reset mode : 
- broadcast wifi network : XXXXXXXX, no password
- web server :
  - 3 inputs : 
    - SSID,   
    - password,   
    - ip address for the gateway module (or local name)
  - connect button
- Once the **`connect`** button is pressed, the data have to be saved in the eeprom,  and the device will be in **`normal`** mode

## Setup mode :
This mode is normally called only one time, except if the device does not find the wifi network, or the gateway module.

- Read the data in the eeprom to connect to the wifi network.

- Send an http request to the gateway module to get SSL certificates.  
    A specific password is written in the code to ask for a new certificate.

    The raspberry pi creates a new pair of keys for each device for security reasons. (else if someone steals the keys on the gateway and do IP spoofing, he can be connected to by the device)

- Save the SSL key in the eeprom.

- Set an interrupt at the beginning of the code to start the **`reset`** mode if no wifi network is found, or if the gateway module is not found. This interrupt is called **1 minute after the start of the code.**  
This acts as a watchdog.


## normal mode :
when data have to be send :
- read the data in the eeprom to connect to the wifi network.
- send data to the gateway module using https with the the SSL key.