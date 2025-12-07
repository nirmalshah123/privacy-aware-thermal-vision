#include<iostream>
#include <cmath>
#include "Arduino.h"


#define N 15
#define s_width 32
#define s_height 24
#define human_pixels 40

// define pi if not defined
#ifndef PI
#define PI 3.14159265358979323846
#endif

# define HUMAN_RADIUS (sqrt(human_pixels / PI) + 0.5)
const uint8_t human_radius = uint8_t(HUMAN_RADIUS);
const uint8_t human_radius15 = uint8_t(HUMAN_RADIUS*1.5);

const uint8_t proximity_skip = (uint8_t)(HUMAN_RADIUS * 1.5);
//#define proximity_skip 0
const uint8_t different_persons_distance = (uint8_t)(HUMAN_RADIUS / 2);

#define TRIGGER_VALUE 160 *256

#define ALEA
//#define DEBUG
//#define MORE_GRAPHICS
//#define GRAPHICS
#define SPEEDTEST

void addnoise(uint16_t ** picture, uint16_t noise_level){
	// set the random seed to the current time
#ifdef ALEA
	srand(time(NULL));
#endif // ALEA

	// save random noise to the pointer
	for (uint8_t i = 0; i < s_width; i++)
	{
		for (uint8_t j = 0; j < s_height; j++)
		{
			picture[i][j] = rand() % noise_level;
		}
	}
}

void add_gaussian_hotspot(uint16_t ** picture, uint16_t noise_level, float sigma, float hotspot_x, float hotspot_y){
	// create a gaussian hot spot in the center with a sigma of 2 tiles and a value of 255
	for (uint8_t i = 0; i < s_width; i++)
	{
		for (uint8_t j = 0; j < s_height; j++)
		{
			// still work with uint8_t, but shouldn't (overflow)
			uint16_t color = noise_level * exp(-(((float)i - hotspot_x) * ((float)i - hotspot_x) + (j - hotspot_y) * (j - hotspot_y)) / (2 * sigma * sigma));
			picture[i][j] = color + picture[i][j] > 255*256 ? 255*256 : picture[i][j] + color;
		}
	}
}


void gravity_center(float& guessx, float& guessy, int8_t* area_tiles_x, int8_t* area_tiles_y, uint16_t** picture) {

	// get the 16 closest tiles to the guess
	// the first tile is the int of the guess
	area_tiles_x[0] = (int8_t)guessx;
	area_tiles_y[0] = (int8_t)guessy;

	// then for each neigbors of the tiles in the list, we get the closest tile from the guess
	for (uint8_t i = 1; i < human_pixels; i++)
	{
		float min_dist = 1000000;
		//for (int8_t j = area_tiles_x[0] - 3*human_radius; j < area_tiles_x[0] + 3*human_radius;j++)
		//for (int8_t j = -proximity_skip / 2; j < s_width + proximity_skip / 2; j++)
		for (int8_t j = area_tiles_x[0] - human_radius15; j < area_tiles_x[0] + human_radius15; j++)
		{
			for (int8_t k = area_tiles_y[0] - human_radius15; k < area_tiles_y[0] + human_radius15; k++)
			{
				if (j == 0 && k == 0) // skip the tile of the guess
				{
					continue;
				}
				float dist = sqrtf(powf((float)j - guessx, 2) + powf((float)k - guessy, 2));

				// check if the tile is already in the list
				bool already_in_list = false;
				for (int8_t l = 0; l < i; l++)
				{
					if (area_tiles_x[l] == j && area_tiles_y[l] == k)
					{
						already_in_list = true;
						break;
					}
				}

				// if the distance is smaller than the minimum distance, and the tile is not already in the list, we add it
				if (dist < min_dist && !already_in_list)
				{
					min_dist = dist;
					area_tiles_x[i] = j;
					area_tiles_y[i] = k;
				}
			}
		}
	}


	// compute the mean of positions of the tiles multiplied by the values of the tiles.
	int64_t mean_x = 0; // need 5 bits (32 px position) *16 bits (grayscale) * 5 bits (21 human_pixels) -> 36bits
	int64_t mean_y = 0;
	int32_t mean_value = 0; // need 16 bits (grayscale) * 5 bits (21 human_pixels) -> 21bits
	for (int8_t i = 0; i < human_pixels; i++)
	{
		int8_t x = area_tiles_x[i];
		int8_t y = area_tiles_y[i];

		// padding using the values at the border
		x = x<0 ? 0 : (x >= s_width ? s_width - 1 : x);
		y = y<0 ? 0 : (y >= s_height ? s_height - 1 : y);

		mean_x += x * picture[x][y];
		mean_y += y * picture[x][y];
		/* fewer error near the border, but bigger 3 tiles after
		mean_x += area_tiles_x[i] * picture[x][y];
		mean_y += area_tiles_y[i] * picture[x][y];
		*/
		mean_value += picture[x][y];
	}
	guessx = (float)mean_x / mean_value;
	guessy = (float)mean_y / mean_value;
	
	// border limitting (the first pixel location is 0,0 ; so it starts at -0.5,0.5 and end at 0.5 0.5)
	guessx = (guessx < -0.5F ? -0.5F : (guessx > s_width - 0.5F ? s_width - 0.5F : guessx));
	guessy = (guessy < -0.5F ? -0.5F : (guessy > s_height - 0.5F ? s_height - 0.5F : guessy));

}

void find_gravity(float& guessx, float& guessy, int8_t* area_tiles_x, int8_t* area_tiles_y, uint16_t** picture) {
	float old_guessx = -1;
	float old_guessy = -1;

	for (uint8_t i = 0; i < 20 && !((old_guessx == guessx) && (old_guessy == guessy)); i++) {
		old_guessx = guessx;
		old_guessy = guessy;
		gravity_center(guessx, guessy, area_tiles_x, area_tiles_y, picture);
		
		#ifdef DEBUG
		// wait for 1 s
		Sleep(500);
		#endif // DEBUG
	}
}

void find_all_gravity(uint16_t& gravity_tiles_count, float *gravity_tiles_x, float *gravity_tiles_y,
	uint16_t& gravity_center_count, uint8_t *triggered_tiles_x, uint8_t* triggered_tiles_y,
	int8_t* area_tiles_x, int8_t* area_tiles_y,
	uint16_t** picture) {
	
	//for each triggered tile, get the gravity center.
	for (uint16_t i = 0; i < gravity_tiles_count; i++)
	{
		// if the guess is 5 tiles near a guess in the list, pass.
		bool pass = false;
		for (uint16_t j = 0; j < i; j++)
		{
			if (abs(gravity_tiles_x[j] - triggered_tiles_x[i]) < proximity_skip && abs(gravity_tiles_y[j] - triggered_tiles_y[i]) < proximity_skip)
			{
				pass = true;
				break;
			}
		}
		if (pass)
		{
			continue;
		}
		// get the gravity center of the tile
		float guessx = (float)triggered_tiles_x[i];
		float guessy = (float)triggered_tiles_y[i];
		find_gravity(guessx, guessy, area_tiles_x, area_tiles_y, picture);
		// save the gravity center in the list
		gravity_tiles_x[gravity_center_count] = guessx;
		gravity_tiles_y[gravity_center_count] = guessy;
		gravity_center_count++;
	}
}

int tracker_test()
{
	Serial.println("human radius: " + String((int)human_radius) );
	Serial.println("proximity skip: " + String((int)proximity_skip) );
	Serial.println("different persons distance: " + String((int)different_persons_distance) );

	// make a pointer of pointer of 32x24 
	uint16_t **picture = new uint16_t *[s_width];
	for (uint8_t i = 0; i < s_width; i++)
		{
		picture[i] = new uint16_t[s_height];
		}
	
	//addnoise(picture, 100*256);
	
	add_gaussian_hotspot(picture, 255*255, 2, s_width * 4.5 / 10, s_height / 2);
	add_gaussian_hotspot(picture, 255*255, 2, s_width * 5 / 10, s_height / 4);
	add_gaussian_hotspot(picture, 255*255, 2, s_width * 7 / 10, s_height / 2);
	add_gaussian_hotspot(picture, 255*255, 2, s_width, 0);
	add_gaussian_hotspot(picture, 255*255, 2, s_width, s_height);
	add_gaussian_hotspot(picture, 255*255, 2, 1.8, 1.8);
	add_gaussian_hotspot(picture, 255*255, 2, 0, s_height);
	
	// print the theorical position of the gravity centers
	//Serial.println("theorical position of the gravity centers:" );
	//Serial.println("gravity center 0: (" + String(s_width * 4.5 / 10 + 0.5 + String(", " + String(s_height / 2 + 0.5 + String(")" );
	//Serial.println("gravity center 1: (" + String(s_width * 5 / 10 + 0.5 + String(", " + String(s_height / 4 + 0.5 + String(")" );
	//Serial.println("gravity center 2: (" + String(s_width * 7 / 10 + 0.5 + String(", " + String(s_height / 2 + 0.5 + String(")" );
	

	// get the coordinates of the tiles where value is greater than TRIGGER_VALUE in a pointer
	uint8_t*triggered_tiles_x = new uint8_t[s_width * s_height];
	uint8_t*triggered_tiles_y = new uint8_t[s_width * s_height];


	uint16_t gravity_tiles_count = 0; // 32x24 = 768 > 255
	for (uint8_t i = 0; i < s_width; i++)
		{
		for (uint8_t j = 0; j < s_height; j++)
			{
			if (picture[i][j] > TRIGGER_VALUE)
				{
				triggered_tiles_x[gravity_tiles_count] = i;
				triggered_tiles_y[gravity_tiles_count] = j;
				gravity_tiles_count++;
				}
			}
		}
	// create a list for gravity centers
	float* gravity_tiles_x = new float[gravity_tiles_count];
	float* gravity_tiles_y = new float[gravity_tiles_count];
	uint16_t gravity_center_count = 0;

	// list of tiles to compute the center of the hot spot
	int8_t* area_tiles_x = new int8_t[human_pixels];
	int8_t* area_tiles_y = new int8_t[human_pixels];

	#ifdef SPEEDTEST
	// start a timer to test how long it takes to compute the gravity center in microseconds
	clock_t start, end;
	double cpu_time_used;
	start = clock();
	#endif // SPEEDTEST

	// find the gravity center of each tile
	find_all_gravity(gravity_tiles_count, gravity_tiles_x, gravity_tiles_y,
		gravity_center_count, triggered_tiles_x, triggered_tiles_y,
		area_tiles_x, area_tiles_y, 
		picture);
	
	//check if the gravity centers are sufficiently spaced apart
	
	for (uint8_t i = 0; i < gravity_center_count; i++)
		{
		for (uint8_t j = i + 1; j < gravity_center_count; j++)
			{
			if (abs(gravity_tiles_x[i] - gravity_tiles_x[j]) < different_persons_distance && abs(gravity_tiles_y[i] - gravity_tiles_y[j]) < different_persons_distance)
				{
				// remove the second gravity center, and replace it with the last gravity center
				gravity_tiles_x[j] = gravity_tiles_x[gravity_center_count - 1];
				gravity_tiles_y[j] = gravity_tiles_y[gravity_center_count - 1];
				gravity_center_count--;
				i--;// to compute the new j, since the last gravity center has been removed
				}
			}
		}

#ifdef SPEEDTEST
	// end the timer
	end = clock();

	cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
	// print the time taken to find the gravity centers
	Serial.println("time taken: " + String((end - start) / (double)CLOCKS_PER_SEC*1000000) + " ms" );
#endif // SPEEDTEST
	
	Serial.println("gravity center count: " + String(gravity_center_count ));
	// print the gravity centers
	for (int i = 0; i < gravity_center_count; i++)
		{
		Serial.println("gravity center " + String(i) + ": (" + String(gravity_tiles_x[i]+0.5) + ", " + String(gravity_tiles_y[i]+0.5) + ")" );
		}

	// free memory
	delete[] triggered_tiles_x;				// max dimensions: 8x	32x24 =  6144
	delete[] triggered_tiles_y;				// max dimensions: 8x	32x24 =  6144
	delete[] gravity_tiles_x;				// max dimensions: 32x	32x24 = 24576
	delete[] gravity_tiles_y;				// max dimensions: 32x	32x24 = 24576
	delete[] area_tiles_x;					// max dimensions: 8x	16    =   256
	delete[] area_tiles_y;					// max dimensions: 8x	16    =   256
	
	for (uint8_t i = 0; i < s_width; i++)
		{
		delete[] picture[i];
		}
	delete[] picture;						//     dimensions: 8x	32x24 =  6144
	
	// sum of memory used by pointers : 68 096 b	  = 8 512B
	//					ram available on ESP32 :  520    KB
	// possible implementation

    return 0;
}