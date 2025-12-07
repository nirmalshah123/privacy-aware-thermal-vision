# Thermal Camera Module
Thermal camera module based on an ESP32 and the MLX90640 thermal camera.
## [documentation](./documentation/)

### Installation
Use VSCode and install platformio extension.

to upload:  
click the platformio extension and select "Upload Files Image". 
That's for the spiffs file system for files in data/  
if success, click "Upload" oe "Upload and Monitor"

### Deployment
see [documentation/Setup.md](./documentation/Setup.md)
### Process diagram
see [documentation/ThCamModule_process_diagram.svg](./documentation/ThCamModule_process_diagram.svg)

## Normal mode / continuous mode
You  can choose between **normal mode** and **continuous mode** in the configuration file [conf.h](./src/conf.h)
### normal mode interval
You can set the normal mode interval in the configuration file [conf.h](./src/conf.h)
## Security
The modules communicate with the gateway module through a SSL secured connection.

When setting up the module (setup mode), the module will ask for a certificate from the gateway module.

Therefore, since the gateway module is a local device without a domain name, the certificate must be signed by a trusted CA, and the verification can't be done. 
This creates a security risk, since anyone creating fake certificates can perform a man in the middle attack.

Nevertheless, a HMAC is performed on a shared secret between the device and the gateway, the mac adress, the nuber of reboots and the number of loops. To fake that, and send fake data, the attacker have to understand how the HMAC is generated, and have access to the shared secret. That means the attacher already have access to the gateway.

### patching the CA certificate
If you want to patch the CA certificate issue, you need a trusted root CA certificate, on a real server. This root CA must be valid for the whole time the devices are used.

On the server, you need the certificate accessible as text at `yourserver:443/getca` to be saved by the module.

Then you need to edit the [conf.h](./src/conf.h) file to enable security.
```c++
#define INSECURE_SSL false
```
## error
If you get this error:
```
[142519][E][ssl_client.cpp:36] _handle_error(): [data_to_read():355]: (-76) UNKNOWN ERROR CODE (004C)
```
Maybe everything is fine, it doesn't matter.