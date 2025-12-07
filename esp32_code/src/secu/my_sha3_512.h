#pragma once
#include <Crypto.h>
#include <SHA3.h>
#include <string.h>
#include <arduino.h>
#include "credentials.h"
#include "base64.h"

SHA3_512 sha3_512;
#define HASH_SIZE 64

void HMAC(const byte mac_adress[6], const unsigned int reboots, const unsigned int loop, byte hash[HASH_SIZE])
{
    Serial.println();

    Serial.print("State Size ...");
    Serial.println(sizeof(SHA3_512));
    Serial.println();

    // set up the SHA3_512 instance
    sha3_512.resetHMAC(secretkey, KEYLEN);
    sha3_512.update(mac_adress, 6);
    sha3_512.update(&reboots, sizeof(reboots));
    sha3_512.update(&loop, sizeof(loop));
    sha3_512.finalizeHMAC(secretkey, KEYLEN, hash, HASH_SIZE);

    // print the result
    Serial.print("HMAC-SHA3-512 = ");
    for (int i = 0; i < HASH_SIZE; i++)
    {
        Serial.print(hash[i], HEX);
    }
    Serial.println();
}

String HMAC_base64(const byte mac_adress[6], const unsigned int reboots, const unsigned int loop)
{
    byte hash[HASH_SIZE];
    HMAC(mac_adress, reboots, loop, hash);
    return base64::encode(hash, HASH_SIZE);
}