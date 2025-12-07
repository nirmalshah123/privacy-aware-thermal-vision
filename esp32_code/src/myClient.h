#pragma once
#include "WifiClientSecure.h"
#include "conf.h"

/*

to get certificate :
openssl s_client -showcerts -connect webhook.site:443
get the last one

*/



const static char *root_ca;
const static char *host;
String streamId;
static int httpPort;
WiFiClientSecure client;

typedef enum methods
{
    GET,
    POST
} method;

void client_read();
void client_send(const String payload, const String StreamId = streamId, const method method = POST, bool secure = true)
{
    if (!secure || INSECURE_SSL)
    {
        client.setInsecure(); // NOT RECOMMENDED
        Serial.println("WARNING: INSECURE Mode is ON");
    }
    else{
        client.setCACert(root_ca);

        // print the size of the certificate
        Serial.println("Root CA Certificate size: " + String(strlen(root_ca)));
    }

    if (!client.connect(host, httpPort))
    {
        Serial.println("connection failed");
        return;
    }

    // We now create a URI for the request
    String url = "/";
    url += StreamId;

    Serial.print("Requesting URL: ");
    Serial.println(url);

    if (method == POST)
    {
        // This will send the request to the server
        client.print(String("POST ") + url + " HTTP/1.0\r\n" +
                     "Host: " + host + "\r\n" +
                     "Connection: close\r\n");
        client.println(F("Content-Type: application/json"));
        client.print(F("Content-Length: "));
        Serial.print(F("Content-Length: "));
        client.println(payload.length());
        Serial.println(payload.length());
        client.println();
        client.println(payload);
    }
    else
    {
        client.print(String("GET /") + StreamId + " HTTP/1.1\r\n" +
                     "Host: " + host + "\r\n" +
                     "Connection: close\r\n\r\n");
    }
    // Serial.println(payload);
    Serial.println(F("Data were sent if no timeout"));
    unsigned long timeout = millis();
    while (client.available() == 0)
    {
        if (millis() - timeout > 5000)
        {
            Serial.println(">>> Client Timeout !");
            client.stop();
            return;
        }
    }
}
void client_send_read(const String payload)
{
    Serial.print("connecting to ");
    Serial.println(host);
    // Use WiFiClient class to create TCP connections
    WiFiClientSecure client;

    client_send(payload);
    client_read();
}

void client_read()
{
    // Read all the lines of the reply from server and print them to Serial
    while (client.available())
    {
        String line = client.readStringUntil('\r');
        Serial.print(line);
    }

    Serial.println();
    Serial.println("closing connection");
}

String client_getCA()
{
    Serial.print("connecting to ");
    Serial.println(host);
    
    client_send("", "getCA", GET, false); // not secured because no rootCA !


    // the server returns a text file with the certificate
    // print the certificate to the serial monitor
    String cert = "";
    while (client.available())
    {
        cert += client.readString();
    }
    // trim between "-----BEGIN CERTIFICATE-----" and "-----END CERTIFICATE-----" inclusive
    int begin = cert.indexOf("-----BEGIN CERTIFICATE-----");
    int end = cert.indexOf("-----END CERTIFICATE-----");
    // if begin and end are not -1, then we have a certificate
    if (begin == -1 || end == -1)
    {
        if (begin == -1 && end == -1)
            Serial.println("no certificate found");
        else if (begin == -1)
            Serial.println("no begin found in certificate");
        else
            Serial.println("no end found in certificate");
        return "";
    }
    cert = cert.substring(begin, end +25);
    Serial.println(cert);

    return cert;
}