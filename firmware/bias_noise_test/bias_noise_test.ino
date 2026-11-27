// bias_noise_test.ino
// Power Quality Analyzer — Session 1 bench test
// Board: Arduino UNO R4 Minima
//
// Purpose: verify the 2.5 V mid-supply bias point and measure the ADC noise floor
// BEFORE any CT or AC adapter signal is connected.
//
// Circuit (breadboard):
//   5V  --[10k]--+--[10k]-- GND
//                |
//                +--[10uF]-- GND   (electrolytic: + side to the midpoint)
//                |
//                +--[1k]--> A0
//
// Expected: about 8192 counts at 14-bit (half of 16383), i.e. ~2.5 V.
// The standard deviation of the readings is your ADC noise floor, in counts.

const int   PIN         = A0;
const int   N_SAMPLES   = 2000;
const float VREF        = 5.00;   // replace with your multimeter reading of the 5V pin
const int   FULL_SCALE  = 16383;  // 14-bit

void setup() {
  Serial.begin(115200);
  while (!Serial) { }
  analogReadResolution(14);
  Serial.println("mean_counts,std_counts,mean_volts,min,max,samples_per_sec");
}

void loop() {
  double sum = 0, sumSq = 0;
  int minV = FULL_SCALE, maxV = 0;

  unsigned long t0 = micros();
  for (int i = 0; i < N_SAMPLES; i++) {
    int v = analogRead(PIN);
    sum   += v;
    sumSq += (double)v * v;
    if (v < minV) minV = v;
    if (v > maxV) maxV = v;
  }
  unsigned long dt = micros() - t0;

  double mean = sum / N_SAMPLES;
  double var  = sumSq / N_SAMPLES - mean * mean;
  double sd   = var > 0 ? sqrt(var) : 0;
  double volts = mean * VREF / FULL_SCALE;
  double sps   = N_SAMPLES * 1e6 / dt;

  Serial.print(mean, 1);   Serial.print(',');
  Serial.print(sd, 2);     Serial.print(',');
  Serial.print(volts, 4);  Serial.print(',');
  Serial.print(minV);      Serial.print(',');
  Serial.print(maxV);      Serial.print(',');
  Serial.println(sps, 0);

  delay(1000);
}
