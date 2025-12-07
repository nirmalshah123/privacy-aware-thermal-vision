#include "arduino.h"
    
void clocktest(){
    //debug test for clock
    Serial.println(F("1s Clock test"));
    clock_t start, end;
	double cpu_time_used;
	start = clock();
    delay(1000);
    end = clock();
    cpu_time_used = ((double) (end - start));
    Serial.println("Clock test: " + String(cpu_time_used) + "ms");
}