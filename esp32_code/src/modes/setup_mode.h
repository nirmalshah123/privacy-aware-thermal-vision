#pragma once
#include "reset_mode.h"
#include "myClient.h"
#include "conf.h"
int wifiscan(String SSID = "")
{
    Serial.println("scan start");

    // WiFi.scanNetworks will return the number of networks found
    int n = WiFi.scanNetworks();
    Serial.println("scan done");
    int found = 0;
    if (n == 0)
    {
        Serial.println("no networks found");
    }
    else
    {
        Serial.print(n);
        Serial.println(" networks found");
        // list the networks found
        for (int i = 0; i < n; ++i)
        {
            // Print SSID and RSSI for each network found
            Serial.print(i + 1);
            Serial.print(": ");
            Serial.print(WiFi.SSID(i));
            Serial.print(" (");
            Serial.print(WiFi.RSSI(i));
            Serial.print(")");
            Serial.println((WiFi.encryptionType(i) == WIFI_AUTH_OPEN) ? " " : "*");

            // if ssid is found, found = 1
            if (WiFi.SSID(i) == SSID)
            {
                found = 1;
            }
        }
    }
    return found;
}
void wifistartconnection(String SSID, String password)
{
    WiFi.begin(SSID.c_str(), password.c_str());
}
void wificheckconnection()
{
    Serial.println("checking wifi connection");
    // start a counter for the number of attempts to connect to the WiFi network
    int attempts = 0;
    uint8_t Wstatus = WiFi.status();
    while (Wstatus != WL_CONNECTED)
    {
        delay(500);
        Wstatus = WiFi.status();
        Serial.print(WiFi.status());
        attempts++;
        // if the counter reaches the maximum number of attempts, go to the reset mode
        if (attempts == 40)
        {
            Serial.println("\n\
Possible wifi status :\n\
WL_NO_SHIELD        = 255,\n\
WL_IDLE_STATUS      = 0,\n\
WL_NO_SSID_AVAIL    = 1,\n\
WL_SCAN_COMPLETED   = 2,\n\
WL_CONNECTED        = 3,\n\
WL_CONNECT_FAILED   = 4,\n\
WL_CONNECTION_LOST  = 5,\n\
WL_DISCONNECTED     = 6\n");

            // sometimes, the wifi connection can't be established, but without issue with configuration.
            // so we need to restart the ESP32 to fix the problem.
            // this only occurs with code 0 or 6 (WL_IDLE_STATUS)
            // We do this 10 times before considering resetting the ESP32.
            preferences.begin("credentials", false);
            unsigned int Wififailures = preferences.getUInt("Wififailures", 0);

            if ((Wstatus == 0) || (Wstatus == 6))
            {
                Serial.println("WiFi connection failed (idle)");
                if (Wififailures < 10)
                {
                    Serial.println("Restarting...");
                    Wififailures++;
                    preferences.putUInt("Wififailures", Wififailures);
                    preferences.end();
                    ESP.restart();
                }
            }
            if (Wififailures)
            {
                Serial.println("Resetting the Wififailures counter");
                preferences.putUInt("Wififailures", 0);
            }
            preferences.end();
            Serial.println("Too many attempts, resetting...");
            reset_mode();
        }
    }
    /*  Possible WiFi.status :
        WL_NO_SHIELD        = 255,   // for compatibility with WiFi Shield library
        WL_IDLE_STATUS      = 0,
        WL_NO_SSID_AVAIL    = 1,
        WL_SCAN_COMPLETED   = 2,
        WL_CONNECTED        = 3,
        WL_CONNECT_FAILED   = 4,
        WL_CONNECTION_LOST  = 5,
        WL_DISCONNECTED     = 6
*/
    Serial.println("\nWiFi connected");
    Serial.println("IP address: ");
    Serial.println(WiFi.localIP());
}

void wificonnect(String SSID, String password)
{
    wifistartconnection(SSID, password);
    wificheckconnection();
}

void setup_mode()
{
    pixels.clear();
    pixels.setBrightness(255);
    pixels.setPixelColor(0, pixels.Color(255, 100, 0));
    pixels.show();
    String ssid,ip,passwd;
    ssid = "nil";
    password = "12345678";
    ip = "192.168.137.44";

    preferences.begin("credentials", false);
    preferences.putString("ssid", ssid);
    preferences.putString("password", password);
    preferences.putString("ip", ip);
    String SSID = preferences.getString("ssid", String());
    String password = preferences.getString("password", String());
    String IP = preferences.getString("ip", String());
    preferences.end();
    Serial.println("SSID:     " + String(SSID));
    Serial.println("password: " + String(password));
    Serial.println("IP:       " + String(IP));

    unsigned int mode = 2;

    if (SSID == 0)
    {
        Serial.println(F("No SSID set, resetting up"));
        mode = 1;
    }
    else
    {
        if (password == 0)
        {
            Serial.println(F("No password set, resetting up"));
            mode = 1;
        }
        else if (IP == 0)
        {
            Serial.println(F("No IP set, resetting up"));
            mode = 1;
        }
        mode = 2;
    }

    if (mode == 1)
    {
        reset_mode();
    }

    // connect to wifi
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();

    wificonnect(SSID, password);
    // will reset if fails

    #if !INSECURE_SSL
        host = IP.c_str();
        httpPort = 443;
        String certCA = client_getCA();
    #endif

    Serial.println("Saving mode");
    preferences.begin("credentials", false);
    #if !INSECURE_SSL
        int length = preferences.putString("test_root_ca", certCA);
        if (length < 1)
        {
            Serial.println("Error saving test_root_ca !");
            delay(10000);
            reset_mode();
        }
    #endif
    preferences.putUInt("mode", 3);
    preferences.end();
    Serial.println("Restarting ESP");
    ESP.restart();
}