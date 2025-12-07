#include <Adafruit_MLX90640.h>

#define REFRESH_RATE MLX90640_0_5_HZ
#define REFRESH_TIME_MS 500

class MLX90640
{
private:
  Adafruit_MLX90640 mlx;

public:
  float frame[32 * 24]; // buffer for full frame of temperatures
  float min = 0;
  float max = 0;

  uint8_t begin(mlx90640_refreshrate refreshrate = REFRESH_RATE)
  {
    qwiic.on();
    // try 10 times to begin MLX90640, if it fails, return the number of tries
    uint8_t tries;
    for (tries = 0; tries < 10; tries++)
    {
      if (mlx.begin(MLX90640_I2CADDR_DEFAULT, &Wire))
      {
        break;
      }
      delay(100);
    }

    if (tries == 10)
    {
      Serial.println(F("MLX90640 not found"));
      return tries;
    }

    // mlx.setMode(MLX90640_INTERLEAVED);
    mlx.setMode(MLX90640_CHESS);
    Serial.print("Current mode: ");
    if (mlx.getMode() == MLX90640_CHESS)
    {
      Serial.println("Chess");
    }
    else
    {
      Serial.println("Interleave");
    }

    mlx.setResolution(MLX90640_ADC_18BIT);
    Serial.print("Current resolution: ");
    mlx90640_resolution_t res = mlx.getResolution();
    switch (res)
    {
    case MLX90640_ADC_16BIT:
      Serial.println("16 bit");
      break;
    case MLX90640_ADC_17BIT:
      Serial.println("17 bit");
      break;
    case MLX90640_ADC_18BIT:
      Serial.println("18 bit");
      break;
    case MLX90640_ADC_19BIT:
      Serial.println("19 bit");
      break;
    }

    mlx.setRefreshRate(refreshrate);
    Serial.print("Current frame rate: ");
    mlx90640_refreshrate_t rate = mlx.getRefreshRate();
    switch (rate)
    {
    case MLX90640_0_5_HZ:
      Serial.println("0.5 Hz");
      break;
    case MLX90640_1_HZ:
      Serial.println("1 Hz");
      break;
    case MLX90640_2_HZ:
      Serial.println("2 Hz");
      break;
    case MLX90640_4_HZ:
      Serial.println("4 Hz");
      break;
    case MLX90640_8_HZ:
      Serial.println("8 Hz");
      break;
    case MLX90640_16_HZ:
      Serial.println("16 Hz");
      break;
    case MLX90640_32_HZ:
      Serial.println("32 Hz");
      break;
    case MLX90640_64_HZ:
      Serial.println("64 Hz");
      break;
    }

    return tries;
  }

  // try to get frame 10 times, if it fails, return the number of tries
  uint8_t readFrame(bool firstframe = true)
  {
    uint8_t tries;
    for (tries = 0; tries < 10; tries++)
    {
      int error = mlx.getFrame(frame);

      if (firstframe) // the first frame is often not ready. take a second one
      {
        error = mlx.getFrame(frame);
      }

      if (error == 0)
      {
        // save the min and max values of the frame
        min = frame[0];
        max = frame[0];
        for (uint16_t i = 0; i < 32 * 24; i++)
        {
          frame[i] < min ? min = frame[i] : (frame[i] > max ? max = frame[i] : 0);
        }

        // chech if the frame is valid by checking if the chess pattern of the two frames are too wide apart
        float frstsum = 0, scndsum = 0;
        for (int i = 0; i < (32 * 24); i += 2)
        {
          frstsum += frame[i];
          scndsum += frame[i + 1];
        }

        Serial.print("First sum: ");
        Serial.println(frstsum);
        Serial.print("Second sum: ");
        Serial.println(scndsum);
        Serial.print("Difference: ");
        Serial.println(String(abs(frstsum - scndsum) / (32 * 24)) + " °C");

        if (((abs(frstsum - scndsum) / (32 * 24)) > 0.5F) || isnan(frstsum) || isnan(scndsum))
        {
          Serial.println("Frame is invalid");
          error = 1;
          if (!isnan(frstsum) && !isnan(scndsum))
            printFrame();
          delay(REFRESH_TIME_MS);
          //Serial.println("REFRESH_TIME_MS: " + String(REFRESH_TIME_MS));
        }
      }
      if (error == 0)
      {
        break;
      }
      delay(100);
    }

    if (tries == 10)
    {
      Serial.println(F("failed to take frame"));
      return tries;
    }
    return tries;
  }
  void printFrame(const bool detail = true)
  {

    const uint8_t size = 12;
    const char chars[size] = " .:;!o*xX%@";
    if (detail)
    {
      // print the frame min and max values
      Serial.print(F("Min: "));
      Serial.print(min);
      Serial.print(F(" Max: "));
      Serial.println(max);

      // map the chars between min and max
      for (uint8_t i = 0; i < size - 1; i++)
      {

        Serial.print(float(map(100 * sqrt(i), 0, 100 * sqrt(size - 1), 10 * min, 10 * max)) / 10, 1);
        Serial.print("°C < ");
        Serial.print(chars[i]);
        Serial.print(" < ");
      }
      Serial.println(max, 1);
    }

    // print the frame
    for (uint8_t i = 0; i < 24; i++)
    {
      for (uint8_t j = 0; j < 32; j++)
      {
        char c = chars[map(100 * pow(frame[i * 32 + j], 2), 100 * pow(min, 2), 100 * pow(max + 1, 2), 0, size - 1)];
        Serial.print(c);
        Serial.print(c);
      }
      Serial.println();
    }
  }
};