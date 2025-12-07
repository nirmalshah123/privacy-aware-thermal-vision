#pragma once

#include <stdint.h>

#define Rx3 + 4.09921E-27F
#define Rx2 - 5.32678E-17F
#define Rx1 + 2.21968E-07F
#define Rx0 - 4.39440E+01F

#define Gx3 - 8.21793E-27F
#define Gx2 + 6.89379E-17F
#define Gx1 - 8.83234E-08F
#define Gx0 + 2.06606E+01F
#define G_min 966367641

#define Bx3 + 4.01429E-26F
#define Bx2 - 2.39866E-16F
#define Bx1 + 3.46915E-07F
#define Bx0 + 1.68579E+01F

class Ironbow {
	private:
	float t_min = -40;
	float t_max = 120;
	public:

	inline void setminmax(const float min, const float max){
		t_min = min;
		t_max = max;
	}
	inline unsigned int getColorScaled(const uint32_t x, const bool reversed = false)
	{
		float f_r = (Rx0 + x * (Rx1 + x * (Rx2 + x * Rx3)));
		float f_g = (Gx0 + x * (Gx1 + x * (Gx2 + x * Gx3)));
		float f_b = (Bx0 + x * (Bx1 + x * (Bx2 + x * Bx3)));
		uint8_t r = uint8_t((f_r<=0.0F) ? 0 : ( (f_r<255.0F) ? f_r : 255.0F ));
		uint8_t g = uint8_t((f_g<=0.0F ||( x < G_min)) ? 0 : ( (f_g<255.0F) ? f_g : 255.0F ));
		uint8_t b = uint8_t((f_b<=0.0F) ? 0 : ( (f_b<255.0F) ? f_b : 255.0F ));
		return  reversed ? b | (g << 8) | (r << 16) : r | (g << 8) | (b << 16);
	}
	inline unsigned int getColor(const float temperature, const bool reversed = false)
	{
		float t = (temperature - t_min) / (t_max - t_min);
		return getColorScaled( uint32_t(t * (float)UINT32_MAX), reversed);
	}
	const inline unsigned int Scale(const float temperature){
		return uint32_t(((temperature - t_min) / (t_max - t_min)) * (float)UINT32_MAX);
	}
	inline unsigned char getRScaled(const uint32_t x)
	{
		float f_r = (Rx0 + x * (Rx1 + x * (Rx2 + x * Rx3)));
		uint8_t r = uint8_t((f_r<=0.0F) ? 0 : ( (f_r<255.0F) ? f_r : 255.0F ));
		return  r;
	}
	inline unsigned char getGScaled(const uint32_t x)
	{
		float f_g = (Gx0 + x * (Gx1 + x * (Gx2 + x * Gx3)));
		uint8_t g = uint8_t((f_g<=0.0F ||( x < G_min)) ? 0 : ( (f_g<255.0F) ? f_g : 255.0F ));
		return  g;
	}
	inline unsigned char getBScaled(const uint32_t x)
	{
		float f_b = (Bx0 + x * (Bx1 + x * (Bx2 + x * Bx3)));
		uint8_t b = uint8_t((f_b<=0.0F) ? 0 : ( (f_b<255.0F) ? f_b : 255.0F ));
		return  b;
	}
};