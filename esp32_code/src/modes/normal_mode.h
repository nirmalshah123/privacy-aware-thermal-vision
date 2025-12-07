#pragma once
#include "conf.h"
#include <SparkFun_MAX1704x_Fuel_Gauge_Arduino_Library.h> // Click here to get the library: http://librarymanager/All#SparkFun_MAX1704x_Fuel_Gauge_Arduino_Library
#include "base64.h"

#include "setup_mode.h"
#include "myClient.h"
#include "tracker.h"
#include "clock_test.h"
#include "secu/my_sha3_512.h"

#define MLX_HEATUP_TIME_MS 4000 + (REFRESH_TIME_MS * 2)

SFE_MAX1704X lipo(MAX1704X_MAX17043); // Defaults to the MAX17043

double voltage = 0; // Variable to keep track of LiPo voltage
double soc = 0;     // Variable to keep track of LiPo state-of-charge (SOC)
bool alert;         // Variable to keep track of whether alert has been triggered

void normal_mode()
{
    // turn the LED off
    pixels.clear();
    pixels.setBrightness(0);
    pixels.show();
    // Start the i2c bus
    qwiic.on();
    unsigned long qwiic_on = millis();
    uint8_t tries = mlx.begin();
    unsigned int esp_sleep_time = (MLX_HEATUP_TIME_MS - 1000) * 1000;
    if (esp_sleep_time > 500)
    {
        Serial.println("hybernate for " + String(esp_sleep_time / 1000) + " seconds to wait the thermal sensor to warm up since qwiic is on (0.2W)");
        // wait the serial port to send data
        Serial.flush();
        // hybernate for 7 seconds to wait the thermal sensor to warm up since qwiic is on
        esp_sleep_enable_timer_wakeup(esp_sleep_time);
        esp_light_sleep_start();
        Serial.println(F("sleep done"));
    }

    String Swakeup_reason = "\"wakeup_reason\":\"";
    switch(wakeup_reason)
    {
        case ESP_SLEEP_WAKEUP_UNDEFINED : Swakeup_reason += ("Reset was not caused by exit from deep sleep"); break;
        case ESP_SLEEP_WAKEUP_EXT0 : Swakeup_reason += ("Wakeup caused by external signal using RTC_IO"); break;
        case ESP_SLEEP_WAKEUP_EXT1 : Swakeup_reason += ("Wakeup caused by external signal using RTC_CNTL"); break;
        case ESP_SLEEP_WAKEUP_TIMER : Swakeup_reason += ("Wakeup caused by timer"); break;
        case ESP_SLEEP_WAKEUP_TOUCHPAD : Swakeup_reason += ("Wakeup caused by touchpad"); break;
        case ESP_SLEEP_WAKEUP_ULP : Swakeup_reason += ("Wakeup caused by ULP program"); break;
        default : Swakeup_reason += ("Wakeup was not caused by deep sleep: %d\n",wakeup_reason); break;
    }
    Swakeup_reason += "\"";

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

    preferences.begin("credentials", false);
    String SSID = preferences.getString("ssid", String());
    String password = preferences.getString("password", String());
    String IP = preferences.getString("ip", String());
    unsigned int reboots = preferences.getUInt("reboots", 0);
    String test_root_ca = preferences.getString("test_root_ca", INSECURE_SSL ? "no root ca" : "");
    if (test_root_ca.length() != 0)
    {
        root_ca = test_root_ca.c_str();
        host = IP.c_str();
        streamId = String("th_module");
        httpPort = 443;
    }else{
        Serial.println("no root ca, using dev root ca");
        host = "webhook.site";
        streamId = String("d1290324-5989-406c-b6cf-8e15f858a685");
        httpPort = 443;
        root_ca  = \
"-----BEGIN CERTIFICATE-----\n" \
"MIIFYDCCBEigAwIBAgIQQAF3ITfU6UK47naqPGQKtzANBgkqhkiG9w0BAQsFADA/\n" \
"MSQwIgYDVQQKExtEaWdpdGFsIFNpZ25hdHVyZSBUcnVzdCBDby4xFzAVBgNVBAMT\n" \
"DkRTVCBSb290IENBIFgzMB4XDTIxMDEyMDE5MTQwM1oXDTI0MDkzMDE4MTQwM1ow\n" \
"TzELMAkGA1UEBhMCVVMxKTAnBgNVBAoTIEludGVybmV0IFNlY3VyaXR5IFJlc2Vh\n" \
"cmNoIEdyb3VwMRUwEwYDVQQDEwxJU1JHIFJvb3QgWDEwggIiMA0GCSqGSIb3DQEB\n" \
"AQUAA4ICDwAwggIKAoICAQCt6CRz9BQ385ueK1coHIe+3LffOJCMbjzmV6B493XC\n" \
"ov71am72AE8o295ohmxEk7axY/0UEmu/H9LqMZshftEzPLpI9d1537O4/xLxIZpL\n" \
"wYqGcWlKZmZsj348cL+tKSIG8+TA5oCu4kuPt5l+lAOf00eXfJlII1PoOK5PCm+D\n" \
"LtFJV4yAdLbaL9A4jXsDcCEbdfIwPPqPrt3aY6vrFk/CjhFLfs8L6P+1dy70sntK\n" \
"4EwSJQxwjQMpoOFTJOwT2e4ZvxCzSow/iaNhUd6shweU9GNx7C7ib1uYgeGJXDR5\n" \
"bHbvO5BieebbpJovJsXQEOEO3tkQjhb7t/eo98flAgeYjzYIlefiN5YNNnWe+w5y\n" \
"sR2bvAP5SQXYgd0FtCrWQemsAXaVCg/Y39W9Eh81LygXbNKYwagJZHduRze6zqxZ\n" \
"Xmidf3LWicUGQSk+WT7dJvUkyRGnWqNMQB9GoZm1pzpRboY7nn1ypxIFeFntPlF4\n" \
"FQsDj43QLwWyPntKHEtzBRL8xurgUBN8Q5N0s8p0544fAQjQMNRbcTa0B7rBMDBc\n" \
"SLeCO5imfWCKoqMpgsy6vYMEG6KDA0Gh1gXxG8K28Kh8hjtGqEgqiNx2mna/H2ql\n" \
"PRmP6zjzZN7IKw0KKP/32+IVQtQi0Cdd4Xn+GOdwiK1O5tmLOsbdJ1Fu/7xk9TND\n" \
"TwIDAQABo4IBRjCCAUIwDwYDVR0TAQH/BAUwAwEB/zAOBgNVHQ8BAf8EBAMCAQYw\n" \
"SwYIKwYBBQUHAQEEPzA9MDsGCCsGAQUFBzAChi9odHRwOi8vYXBwcy5pZGVudHJ1\n" \
"c3QuY29tL3Jvb3RzL2RzdHJvb3RjYXgzLnA3YzAfBgNVHSMEGDAWgBTEp7Gkeyxx\n" \
"+tvhS5B1/8QVYIWJEDBUBgNVHSAETTBLMAgGBmeBDAECATA/BgsrBgEEAYLfEwEB\n" \
"ATAwMC4GCCsGAQUFBwIBFiJodHRwOi8vY3BzLnJvb3QteDEubGV0c2VuY3J5cHQu\n" \
"b3JnMDwGA1UdHwQ1MDMwMaAvoC2GK2h0dHA6Ly9jcmwuaWRlbnRydXN0LmNvbS9E\n" \
"U1RST09UQ0FYM0NSTC5jcmwwHQYDVR0OBBYEFHm0WeZ7tuXkAXOACIjIGlj26Ztu\n" \
"MA0GCSqGSIb3DQEBCwUAA4IBAQAKcwBslm7/DlLQrt2M51oGrS+o44+/yQoDFVDC\n" \
"5WxCu2+b9LRPwkSICHXM6webFGJueN7sJ7o5XPWioW5WlHAQU7G75K/QosMrAdSW\n" \
"9MUgNTP52GE24HGNtLi1qoJFlcDyqSMo59ahy2cI2qBDLKobkx/J3vWraV0T9VuG\n" \
"WCLKTVXkcGdtwlfFRjlBz4pYg1htmf5X6DYO8A4jqv2Il9DjXA6USbW1FzXSLr9O\n" \
"he8Y4IWS6wY7bCkjCWDcRQJMEhg76fsO3txE+FiYruq9RUWhiF1myv4Q6W+CyBFC\n" \
"Dfvp7OOGAN6dEOM4+qR9sdjoSYKEBpsr6GtPAQw4dy753ec5\n" \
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

    MLXtext = "\"MLX90640\":{\"startuptries\":" + String(tries);
    if (tries == 10)
    {
        MLXtext += "}";
    }
    else
    {
        int waittime = MLX_HEATUP_TIME_MS - (millis() - qwiic_on);
        if (waittime > 0)
        {
            Serial.println("Waiting for " + String(waittime) + " ms for MLX90640 to initialize...");
            delay(waittime);
        }
        // read
        uint8_t frametries = mlx.readFrame(false);
        MLXtext += ",\"frametries\":" + String(frametries);
        if (frametries == 10)
        {
            MLXtext += "}";
        }
        else
        {
            const uint8_t *pixels_ptr = (const uint8_t *)mlx.frame;
            // encode pixels to base64
            MLXtext += ",\"frame\":\"" + base64::encode(pixels_ptr, 32 * 24 * sizeof(float)) + "\"}";
        }
    }
    mlx.printFrame();

    // Disable Qwiic connector
    qwiic.off();

    String payload = "{\"mac\":\"" + Mac 
    + "\",\"ip\":\"" + IP 
    + "\",\"reboots\":" + String(reboots) 
    + ",\"hash\":\"" + HMAC_base64(mac, reboots, 1)
    + "\"," + Swakeup_reason 
    + "," + Max17043text 
    + MLXtext + "}";

    client_send_read(payload);
    // turn wifi off
    WiFi.disconnect();
    WiFi.mode(WIFI_OFF);
    /*
        // print the space free in the ram
        Serial.println("free RAM:     " + String(ESP.getFreeHeap()) + "/327680 (" + String((ESP.getFreeHeap() * 100) / 327680) + "%)");
        // print the max free space in the ram
        Serial.println("RAM maxAlloc: " + String(ESP.getMaxAllocHeap()) + "/327680 (" + String((ESP.getMaxAllocHeap() * 100) / 327680) + "%)");



        // clocktest();

        Serial.println("go on tracker test");
        tracker_test();
        Serial.println("tracker test done");
    */

    // print time since last reboot
    Serial.println("Time since last reboot: " + String(millis()) + " ms");

    Serial.println("Deep sleep (0.03W)");
    // turn off the ESP for the next 60 seconds
    ESP.deepSleep(1 * NORMAL_MODE_INTERVAL * 1000000 - micros());
}