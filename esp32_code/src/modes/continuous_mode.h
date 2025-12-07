#include "normal_mode.h"
#include "conf.h"

void continuous_mode()
{
    // turn the LED off
    pixels.clear();
    pixels.setBrightness(0);
    pixels.show();
    // Start the i2c bus
    qwiic.on();
    uint8_t tries = mlx.begin(MLX90640_4_HZ);

    preferences.begin("credentials", false);
    String SSID = preferences.getString("ssid", String());
    String password = preferences.getString("password", String());
    String IP = preferences.getString("ip", String());
    unsigned int reboots = preferences.getUInt("reboots", 0);
    String test_root_ca = preferences.getString("test_root_ca", INSECURE_SSL ? "no root ca" : "");
    Serial.println("test root ca length: " + String(test_root_ca.length()));
    Serial.println("test root ca: " + test_root_ca);
    Serial.println("test root ca: " + String(test_root_ca.c_str()));
    if (test_root_ca.length() != 0)
    {
        host = IP.c_str();
        streamId = String("th_module");
        httpPort = 443;
        root_ca = test_root_ca.c_str();
        /*root_ca =
            "-----BEGIN CERTIFICATE-----\n"
            "MIIFbTCCA1WgAwIBAgIUU/rp7CZESTdAIpkfkcirRH1ppGAwDQYJKoZIhvcNAQEN\n"
            "BQAwRTELMAkGA1UEBhMCQ0ExDzANBgNVBAgMBlF1ZWJlYzETMBEGA1UEBwwKU2hl\n"
            "cmJyb29rZTEQMA4GA1UECgwHQU1JLUxBQjAgFw0yMjA3MjUxNjExNDhaGA8yMTIy\n"
            "MDcwMTE2MTE0OFowRTELMAkGA1UEBhMCQ0ExDzANBgNVBAgMBlF1ZWJlYzETMBEG\n"
            "A1UEBwwKU2hlcmJyb29rZTEQMA4GA1UECgwHQU1JLUxBQjCCAiIwDQYJKoZIhvcN\n"
            "AQEBBQADggIPADCCAgoCggIBAKanQ7yePNInDYoAEaG9tOS3P4Lt6YHkJsG8BuZQ\n"
            "whTypwHV5uM3Ngc+fX+3Inre58hHYKQCp5R8wwluuOQt0UurrHCQ3biTMU+naCUs\n"
            "xIcDi59jlnfi+Xf+CBvSDt3Fh2RD1VNAtiyE995RnDBjhMYEXu+AAPvo9/8/jR4t\n"
            "lTMZn2GDmsWydRiotnjCcj2aPtnfbxZ6pmFxwsQqXGeyff8+0WvkJ6HrvmTyr4kQ\n"
            "NqykOOPOy6ie95KGB0sGuhs+blWIRr5YtjNn9qDdrAw8gB/WaoULsHoG8kq18/LI\n"
            "/ReFAWeqQVHNHAuAMh8dDPjbvDtVVmW3v8v+1Td6rDgT0VXq+YM+l2UBx+n1A+/Y\n"
            "szyyA0OMlvzCxgbnR+5cvufTwqGxSBGuQQy2XoJNFf1M6FyCwZN6khrcQYpnPC0t\n"
            "CVoZkJybJh2YS3gpgTNSzuASln9sNk7mMS+JN46FgR0gZiq0fPkT1Ka6gHxjNsr7\n"
            "5dppfOM6w4V1B5xQNilog99VOGqjB91MnN2UKofMxVXqI4L50APe/LaPUHox0EdZ\n"
            "9SLTCGQeRguosZIj2ljOEfmAOfaJuVgoD5QBLvHkSA+aQ2JIfyW2J3kLfFE0uMu/\n"
            "K84aO81y+kOKpqlOOF8eIfIlx/Q/oRKZ1JZ24cJXubgVeMXibNwAJA28WSCw3stZ\n"
            "8c27AgMBAAGjUzBRMB0GA1UdDgQWBBQwlcIu58we3qoSwXFdxybId2zALTAfBgNV\n"
            "HSMEGDAWgBQwlcIu58we3qoSwXFdxybId2zALTAPBgNVHRMBAf8EBTADAQH/MA0G\n"
            "CSqGSIb3DQEBDQUAA4ICAQBbrrTStwrIcjkXYbL/6vrkpNwYHFad/EcbhHPWz19b\n"
            "tCLPYWe9sosHEnJwltCc3t96DPkPwRDwW4prEc5LOwIsnZQ7KFMfoKpr1ZXU+Dbr\n"
            "1iMnPO3tqOLVJ24nNujSLVH7taqyQq+fOekq92n/bVSOYrx+YBCYGnivV2t1j2bi\n"
            "MNIbnUhYqtwUrhEEpG1iEVVDN+ZW2NbqP7FM3UEYk7Xc/0V8mYkECkLlXLiPvnnt\n"
            "m28A9Zd00iN6r5q0nBe7Ne/Gtvf0s43Myl/jriugIx7ESEGrfC+Nbf8rwj/werbh\n"
            "Fvnvyeo6BO8wC2DjDIM8Sn4gaocTfqKicPSkupTcH0Pcq3ecC/S7MbIoWFJAW6FN\n"
            "dWFUSl0y1M4bmBpfBubbIc6aHAR7+3839ZRtxklo8cyaFoCkwK0vzfB/xSJml8Ay\n"
            "eAOqo6/NE+disOX1K1JqqGw2exIMKCUrlUIaIdk4arrbRIJFjxq/3t8Ab9C3FHfz\n"
            "S7zOj11gvTBR3GSNVV3gkKNkanOB9e9W7shdGUP91jrG/TkaOvRNC3QMWVqstcm2\n"
            "xVJdo/up5kszBJlhQ0iWphI7vtXnSMGEcSCSV2BQJr7Juy5+aQBs/CRrjovknwZg\n"
            "cfXxT1pnyk6Jho9F/qAOsaMA/dk2kzP9pNxedMg++kIFEuk0F2GSEk2AQWSfCpNw\n"
            "Tw==\n"
            "-----END CERTIFICATE-----\n";*/

    }
    else
    {
        Serial.println("no root ca, using dev root ca");
        host = "webhook.site";
        streamId = String("d1290324-5989-406c-b6cf-8e15f858a685");
        httpPort = 443;
        root_ca =
            "-----BEGIN CERTIFICATE-----\n"
            "MIIFYDCCBEigAwIBAgIQQAF3ITfU6UK47naqPGQKtzANBgkqhkiG9w0BAQsFADA/\n"
            "MSQwIgYDVQQKExtEaWdpdGFsIFNpZ25hdHVyZSBUcnVzdCBDby4xFzAVBgNVBAMT\n"
            "DkRTVCBSb290IENBIFgzMB4XDTIxMDEyMDE5MTQwM1oXDTI0MDkzMDE4MTQwM1ow\n"
            "TzELMAkGA1UEBhMCVVMxKTAnBgNVBAoTIEludGVybmV0IFNlY3VyaXR5IFJlc2Vh\n"
            "cmNoIEdyb3VwMRUwEwYDVQQDEwxJU1JHIFJvb3QgWDEwggIiMA0GCSqGSIb3DQEB\n"
            "AQUAA4ICDwAwggIKAoICAQCt6CRz9BQ385ueK1coHIe+3LffOJCMbjzmV6B493XC\n"
            "ov71am72AE8o295ohmxEk7axY/0UEmu/H9LqMZshftEzPLpI9d1537O4/xLxIZpL\n"
            "wYqGcWlKZmZsj348cL+tKSIG8+TA5oCu4kuPt5l+lAOf00eXfJlII1PoOK5PCm+D\n"
            "LtFJV4yAdLbaL9A4jXsDcCEbdfIwPPqPrt3aY6vrFk/CjhFLfs8L6P+1dy70sntK\n"
            "4EwSJQxwjQMpoOFTJOwT2e4ZvxCzSow/iaNhUd6shweU9GNx7C7ib1uYgeGJXDR5\n"
            "bHbvO5BieebbpJovJsXQEOEO3tkQjhb7t/eo98flAgeYjzYIlefiN5YNNnWe+w5y\n"
            "sR2bvAP5SQXYgd0FtCrWQemsAXaVCg/Y39W9Eh81LygXbNKYwagJZHduRze6zqxZ\n"
            "Xmidf3LWicUGQSk+WT7dJvUkyRGnWqNMQB9GoZm1pzpRboY7nn1ypxIFeFntPlF4\n"
            "FQsDj43QLwWyPntKHEtzBRL8xurgUBN8Q5N0s8p0544fAQjQMNRbcTa0B7rBMDBc\n"
            "SLeCO5imfWCKoqMpgsy6vYMEG6KDA0Gh1gXxG8K28Kh8hjtGqEgqiNx2mna/H2ql\n"
            "PRmP6zjzZN7IKw0KKP/32+IVQtQi0Cdd4Xn+GOdwiK1O5tmLOsbdJ1Fu/7xk9TND\n"
            "TwIDAQABo4IBRjCCAUIwDwYDVR0TAQH/BAUwAwEB/zAOBgNVHQ8BAf8EBAMCAQYw\n"
            "SwYIKwYBBQUHAQEEPzA9MDsGCCsGAQUFBzAChi9odHRwOi8vYXBwcy5pZGVudHJ1\n"
            "c3QuY29tL3Jvb3RzL2RzdHJvb3RjYXgzLnA3YzAfBgNVHSMEGDAWgBTEp7Gkeyxx\n"
            "+tvhS5B1/8QVYIWJEDBUBgNVHSAETTBLMAgGBmeBDAECATA/BgsrBgEEAYLfEwEB\n"
            "ATAwMC4GCCsGAQUFBwIBFiJodHRwOi8vY3BzLnJvb3QteDEubGV0c2VuY3J5cHQu\n"
            "b3JnMDwGA1UdHwQ1MDMwMaAvoC2GK2h0dHA6Ly9jcmwuaWRlbnRydXN0LmNvbS9E\n"
            "U1RST09UQ0FYM0NSTC5jcmwwHQYDVR0OBBYEFHm0WeZ7tuXkAXOACIjIGlj26Ztu\n"
            "MA0GCSqGSIb3DQEBCwUAA4IBAQAKcwBslm7/DlLQrt2M51oGrS+o44+/yQoDFVDC\n"
            "5WxCu2+b9LRPwkSICHXM6webFGJueN7sJ7o5XPWioW5WlHAQU7G75K/QosMrAdSW\n"
            "9MUgNTP52GE24HGNtLi1qoJFlcDyqSMo59ahy2cI2qBDLKobkx/J3vWraV0T9VuG\n"
            "WCLKTVXkcGdtwlfFRjlBz4pYg1htmf5X6DYO8A4jqv2Il9DjXA6USbW1FzXSLr9O\n"
            "he8Y4IWS6wY7bCkjCWDcRQJMEhg76fsO3txE+FiYruq9RUWhiF1myv4Q6W+CyBFC\n"
            "Dfvp7OOGAN6dEOM4+qR9sdjoSYKEBpsr6GtPAQw4dy753ec5\n"
            "-----END CERTIFICATE-----\n";
    }
    preferences.end();
    Serial.println("saved ip: " + IP);
    Serial.println("Connecting to " + SSID + " ...");
    wifistartconnection(SSID, password);
    wificheckconnection();

    byte mac[6];
    WiFi.macAddress(mac);
    //String Mac = String(mac[0], HEX) + String(mac[1], HEX) + String(mac[2], HEX) + String(mac[3], HEX) + String(mac[4], HEX) + String(mac[5], HEX);
    String Mac = "";

    for (int i = 0; i < 6; i++) {
        if (mac[i] < 16) {
            Mac += "0";
        }
        Mac += String(mac[i], HEX);
    }
    Serial.println("MAC: " + Mac);

    String MLXtext;
    // allocate space for string to prevent fragmentation
    MLXtext.reserve(3000);
    const uint8_t *pixels_ptr = (const uint8_t *)mlx.frame;
    //########### loop ###########
    for(uint32_t loop = 1; loop < UINT32_MAX; loop++)
    {
        // check if wifi is still connected
        uint8_t Wstatus = WiFi.status();
        if (Wstatus != WL_CONNECTED){
            Serial.println("Wifi disconnected, rebooting...");
            ESP.restart();
        }
        
        // battery measurement before wifi for low battery consumption during measurement
        String Max17043text = "\"MAX17043\":{";

        // Set up the MAX17043 LiPo fuel gauge:
        if (lipo.begin() == false) // Connect to the MAX17043 using the default wire port
        {
            Serial.println(F("MAX17043 (fuel gauge) not detected."));
            Max17043text += "\"error\":\"MAX17043 not detected\"}";
        }
        else
        {
            // Quick start restarts the MAX17043 in hopes of getting a more accurate
            // guess for the SOC.
            lipo.quickStart();

            // We can set an interrupt to alert when the battery SoC gets too low.
            // We can alert at anywhere between 1% - 32%:
            lipo.setThreshold(20); // Set alert threshold to 20%.

            // lipo.getVoltage() returns a voltage value (e.g. 3.93)
            voltage = lipo.getVoltage();
            // lipo.getSOC() returns the estimated state of charge (e.g. 79%)
            soc = lipo.getSOC();
            // lipo.getAlert() returns a 0 or 1 (0=alert not triggered)
            alert = lipo.getAlert();

            // Print the variables:
            Serial.print("Voltage: ");
            Serial.print(voltage); // Print the battery voltage
            Serial.println(" V");

            Serial.print("Percentage: ");
            Serial.print(soc); // Print the battery state of charge
            Serial.println(" %");

            Serial.print("Alert: ");
            Serial.println(alert);
            Serial.println();

            Max17043text += "\"voltage\":" + String(voltage) + ",\"soc\":" + String(soc) + ",\"alert\":" + String(alert) + "},";
        }

        MLXtext = "\"MLX90640\":{\"startuptries\":" + String(tries);
        if (tries == 10)
        {
            MLXtext += "}";
        }
        else
        {
            // read
            uint8_t frametries = mlx.readFrame(false);
            MLXtext += ",\"frametries\":" + String(frametries);
            if (frametries == 10)
            {
                MLXtext += "}";
            }
            else
            {
                
                // encode pixels to base64
                MLXtext += ",\"frame\":\"" + base64::encode(pixels_ptr, 32 * 24 * sizeof(float)) + "\"}";
            }
        }
        mlx.printFrame();

        String payload = "{\"mac\":\"" + Mac 
    + "\",\"ip\":\"" + IP 
    + "\",\"reboots\":" + String(reboots) 
    + ",\"loop\":" + String(loop)
    + ",\"hash\":\"" + HMAC_base64(mac, reboots,loop)
    + "\"," + Max17043text 
    + MLXtext + "}";

        //Serial.println(payload);
        client_send_read(payload);
        //client_getCA();
    }
    //reboot
    ESP.restart();
}