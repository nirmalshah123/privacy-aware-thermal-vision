# Setup guide for ESP32 thermal camera module

## reset mode
At startup, the device will be in a **`reset`** state.
The device will broadcast a wifi network called "Thermal camera module".

If it is not the case, the device is probably not in reset mode. Wait a minute **without the last wifi connected on.** 

### **watch the camera** (optionnal)
Go on the browser and connect to http://192.168.1.1/camera.html
You should be able to see the camera stream.

PS1: The image is a mirror image compared to reality.

PS2: The side of the USB plug is the top of the image return.
### **configure connection**
Connect to the wifi network and enter the password written in [*credentials.h*](/src/credentials.h).

Go on the browser and connect to http://192.168.1.1

Enter the SSID and the password of the wifi network to connect. 

Set the ip adress of the gateway node, **that have to be static.**

Click the "Connect" button.

## setup mode
Then, the device will connect to the wifi network and ask for a new certificate from the gateway module. 
If one of these steps fails, and the device can't establish the connection for 1 minute, the device will go back to the **`reset`** mode.

## normal mode
If the module has been programmed in normal mode, it will send one image per minute to the gateway. If it has been programmed in continuous mode, it will send images continuously, approximately every 2 seconds.

## debug
The only way to debug the module is to use the serial port of the ESP32 with a speed of 921600 bauds.

See the process diagram to understand how it works:
![./ThCamModule_process_diagram.svg](./ThCamModule_process_diagram.svg)
