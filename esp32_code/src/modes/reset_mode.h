#pragma once

#include "conf.h"
#include "credentials.h"
#include "SPIFFS.h"
#include "ESPAsyncWebServer.h"
#include "ArduinoJSON.h"
#include "arduino.h"
#include <esp_task_wdt.h>

#include "myMLX90640.h"
#include "qwiic.h"
MLX90640 mlx;

#include "ironbow.h"
Ironbow ironbow;

bool busy = false;
bool filling = false;
float frame[32 * 24]; // buffer for full frame of temperatures
float mlxmin = 0, mlxmax = 0;
uint8_t framebuffer[(2*4) + (32 * 24*3)];
const char *framebuffer_ptr = (const char *)framebuffer;
uint32_t newpicture = 0;

// 120 seconds WDT
#define WDT_TIMEOUT 120

bool IsCameraSetUp = false;

AsyncWebServer server(80);
void notFound(AsyncWebServerRequest *request)
{
  request->send(404, "text/plain", "Not found");
  pixels.clear();
  pixels.setPixelColor(0, pixels.Color(255, 255, 255));
  pixels.show();
}
void reset_mode()
{
  // Initialize SPIFFS
  if (!SPIFFS.begin(true))
  {
    Serial.println("An Error has occurred while mounting SPIFFS");
    return;
  }
  // set watchdog
  esp_task_wdt_init(WDT_TIMEOUT, true); // enable panic so ESP32 restarts
  esp_task_wdt_add(NULL);               // add current thread to WDT watch

  // print ssid and password
  Serial.println("SSID:     " + String(ssid));
  #if !HIDE_AP_PASSWORD
  Serial.println("password: " + String(password));
  #endif

  Serial.print("Setting soft-AP configuration ... ");
  Serial.println(WiFi.softAPConfig(local_IP, gateway, subnet) ? "Ready" : "Failed!");

  Serial.print("Setting soft-AP               ... ");
  Serial.println(WiFi.softAP(ssid, password) ? "Ready" : "Failed!");
  // WiFi.softAP(ssid);
  // WiFi.softAP(ssid, password, channel, ssdi_hidden, mlxmax_connection)

  Serial.print("Soft-AP IP address = ");
  Serial.println(WiFi.softAPIP());

  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request)
            {
              // reset watchdog
              esp_task_wdt_reset();
              request->send(SPIFFS, "/index.html", String(), false);
              Serial.println("/ HTTP_GET /index.html");
              pixels.clear();
              pixels.setPixelColor(0, pixels.Color(255, 0, 0));
              pixels.show(); });

  server.on("/camera.html", HTTP_GET, [](AsyncWebServerRequest *request)
            {
              // reset watchdog
              esp_task_wdt_reset();
              request->send(SPIFFS, "/camera.html", String(), false);
              Serial.println("/ HTTP_GET /camera.html");
              pixels.clear();
              pixels.setPixelColor(0, pixels.Color(255, 0, 0));
              pixels.show(); });
  server.on("/camera.js", HTTP_GET, [](AsyncWebServerRequest *request)
            {
              // reset watchdog
              esp_task_wdt_reset();
              request->send(SPIFFS, "/camera.js", String(), false);
              Serial.println("/ HTTP_GET /camera.js");
              pixels.clear();
              pixels.setPixelColor(0, pixels.Color(255, 0, 0));
              pixels.show(); });
  server.on("/pic", HTTP_GET, [](AsyncWebServerRequest *request)
            {
            // reset watchdog
            esp_task_wdt_reset();
            if(busy)
            {
              request->send(500, "text/plain", "Busy");
              Serial.println("/ HTTP_GET /pic Busy");
              return;
            }
            busy = true;
            Serial.println("/ HTTP_GET /pic");
            newpicture = 3;
            while(filling){
              delay(50);
            }
            
            //mlxmin
            float *framebuffer_f = (float *)framebuffer;
            framebuffer_f[0] = mlxmin;
            //mlxmax
            framebuffer_f[1] = mlxmax;
            ironbow.setminmax(mlxmin, mlxmax);

            /*// print the 8 first bit of framebuffer in hex
            for (int i = 0; i < 8; i++)
            {
              Serial.print(framebuffer[i], HEX);
              Serial.print(" ");
            }
            Serial.println();
            // print the 8 first bits of framebuffer as 2 uint32_t in dec
            Serial.println(framebuffer[0]<<24 + framebuffer[1]<<16 + framebuffer[2]<<8 + framebuffer[3]);
            Serial.println(framebuffer[4]<<24 + framebuffer[5]<<16 + framebuffer[6]<<8 + framebuffer[7]);
            */
            for (uint16_t i = 0; i < 32 * 24; i++)
            {
              uint32_t pixel = ironbow.Scale(frame[i]);
              framebuffer[3*i+8] = ironbow.getRScaled(pixel);
              framebuffer[3*i+8+1] = ironbow.getGScaled(pixel);
              framebuffer[3*i+8+2] = ironbow.getBScaled(pixel);
            }
            
            request->send(200, "arraybuffer", String(framebuffer_ptr,8 + (32*24)*3));
            Serial.println("/ HTTP_GET /pic sent");
            pixels.clear();
            pixels.setPixelColor(0, pixels.Color(255, 0, 255));
            pixels.show();
            /*
            // print the space free in the ram
            Serial.println("free RAM:     " + String(ESP.getFreeHeap()) + "/327680 (" + String((ESP.getFreeHeap() * 100) / 327680) + "%)");
            // print the mlxmax free space in the ram
            Serial.println("RAM mlxmaxAlloc: " + String(ESP.getMaxAllocHeap()) + "/327680 (" + String((ESP.getMaxAllocHeap() * 100) / 327680) + "%)"); 
            */
            busy = false;
            });

  server.on("/gradient", HTTP_GET, [](AsyncWebServerRequest *request)
            {
            // reset watchdog
            esp_task_wdt_reset();
            Serial.println("/ HTTP_GET /gradient");
            
            const uint8_t size PROGMEM = 16;

            uint32_t scalebuffer[size];

            for (uint16_t i = 0; i < size; i++)
            {
              scalebuffer[i] = ironbow.getColorScaled((i*(255/(size-1))) << 24, true);
              //Serial.println((i*(255/(size-1))));
            }
            
            const char *pixels_ptr = (const char *)scalebuffer;
            
            request->send(200, "arraybuffer", String(pixels_ptr, size*4));

            Serial.println("/ HTTP_GET /scale sent");
            pixels.clear();
            pixels.setPixelColor(0, pixels.Color(255, 0, 255));
            pixels.show(); });

  server.on("/list", HTTP_GET, [](AsyncWebServerRequest *request)
            {
    // reset watchdog
    esp_task_wdt_reset();
    Serial.println("/ HTTP_GET /list");
    pixels.clear();
    pixels.setPixelColor(0, pixels.Color(255, 0, 255));
    pixels.show();

    WiFi.mode(WIFI_AP_STA);
    String text = "";
    text.reserve(1024); // Reserve some space to prevent ram fragmentation
    int n = WiFi.scanNetworks();
    if (n == 0)
    {
      text += "no networks found";
    }
    else
    {
      text += String(n);
      text += " networks found\n";
      // list the networks found
      for (int i = 0; i < n; ++i)
      {
        // Print SSID and RSSI for each network found
        text += "\n";
        text += String(i + 1);
        text += ": ";
        text += WiFi.SSID(i);
        text += " (";
        text += WiFi.RSSI(i);
        text += ")";
        text += (WiFi.encryptionType(i) == WIFI_AUTH_OPEN) ? " " : "*";
      }
    }
    Serial.println(text);
    request->send(200, "text/plain", text); });

  server.on("/post", HTTP_POST, [](AsyncWebServerRequest *request)
            {
    // reset watchdog
    esp_task_wdt_reset();

    int paramsNr = request->params(); // number of params (e.g., 1)
    Serial.println(paramsNr);
    Serial.println();

    String ssid = request->getParam(0)->value();
    String password = request->getParam(1)->value();
    String ip = request->getParam(2)->value();
    Serial.println("ssid:     " + ssid);
    Serial.println("password: " + password);
    Serial.println("IP:       " + ip);

    // check if ssid and password are valid
    if (ssid.length() < 1 || password.length() < 8)
    {
      request->send(400, "text/plain", "Invalid ssid or password");
      return;
    }
    // check if ip is valid
    // parse ip with "." as delimiter and check if values are in range 0-255
    String ip_parts[4];
    int ip_parts_int[4];
    int i = 0;
    String iptemp = ip;
    for (int i = 0; i < 4; i++)
    {
      ip_parts[i] = iptemp.substring(0, iptemp.indexOf("."));
      ip_parts_int[i] = ip_parts[i].toInt();
      iptemp = iptemp.substring(iptemp.indexOf(".") + 1);
      if (ip_parts_int[i] < 0 || ip_parts_int[i] > 255)
      {
        request->send(400, "text/plain", "Invalid IP : out of range 0-255");
        return;
      }
    }
    ssid = "nil";
    password = "12345678";
    ip = "192.168.137.44";
    preferences.begin("credentials", false);
    unsigned int reboots = preferences.getUInt("reboots", 0);
    preferences.putUInt("RebAtReset", reboots);
    preferences.putString("ssid", ssid);
    preferences.putString("password", password);
    preferences.putString("ip", ip);
    preferences.putUInt("mode", 2);
    preferences.end();

    request->send(200, "text/plain", "Saved, restarting...");

    pixels.clear();
    pixels.setPixelColor(0, pixels.Color(255, 0, 255));
    pixels.show();

    delay(1000);
    // reset ESP32
    ESP.restart(); });
  server.on("/reset", HTTP_ANY, [](AsyncWebServerRequest *request)
            {
    // reset watchdog
    esp_task_wdt_reset();
    preferences.begin("credentials", false);
    unsigned int reboots = preferences.getUInt("reboots", 0);
    preferences.putUInt("RebAtReset", reboots);
    preferences.remove("ssid");
    preferences.remove("password");
    preferences.remove("ip");
    preferences.putUInt("mode", 1);
    preferences.end();

    request->send(200, "text/plain", "Reset");
    Serial.println("Reset");

    pixels.clear();
    pixels.setPixelColor(0, pixels.Color(255, 0, 255));
    pixels.show(); });
  server.on("/reboot", HTTP_ANY, [](AsyncWebServerRequest *request)
            {
    // reset watchdog
    esp_task_wdt_reset();
    request->send(200, "text/plain", "Restarting ...");

    pixels.clear();
    pixels.setPixelColor(0, pixels.Color(255, 0, 255));
    pixels.show();

    delay(1000);
    // reset ESP32
    ESP.restart(); });
  server.onNotFound(notFound);
  server.begin();

  esp_task_wdt_reset();

  pixels.clear();
  pixels.setBrightness(255);
  pixels.setPixelColor(0, pixels.Color(255, 0, 0));

  uint clients = 0;
  bool pixel = false;
  while (true)
  {
    pixels.clear();
    pixels.setPixelColor(0, pixels.Color((pixel = !pixel) * 255, 0, 0));
    pixels.show();

    if (newpicture)
    {
      if (!IsCameraSetUp)
      {
        qwiic.on();
        mlx.begin(MLX90640_4_HZ);
        IsCameraSetUp = true;
      }
      mlx.readFrame(false);
      // fill buffer with mlx data
      filling = true;
      for (int i = 0; i < 32*24; i++)
      {
        frame[i] = mlx.frame[i];
      }
      mlxmin = mlx.min;
      mlxmax = mlx.max;
      filling = false;
      newpicture--;
      mlx.printFrame();
    }
    else
    {
      delay(200);
    }
    // if clients are connected, reset watchdog
    if (WiFi.softAPgetStationNum())
      esp_task_wdt_reset();
    if (clients != WiFi.softAPgetStationNum())
    {
      clients = WiFi.softAPgetStationNum();
      Serial.println("Clients: " + String(clients));
    }
  }
}