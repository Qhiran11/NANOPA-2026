// /***************************************************
//  *  Single Motor Speed PID
//  *  Target: 2000 RPM
//  *  Encoder: 514 PPR
//  ***************************************************/

// // #define R_PWM PE10
// // #define L_PWM PE9
// // #define R_EN  PE7
// // #define L_EN  PE8

// // #define ENC_A PA4
// // #define ENC_B PA5


// #define R_PWM PB13
// #define L_PWM PB14
// #define R_EN  PB11
// #define L_EN  PB12

// #define ENC_A PA0
// #define ENC_B PA1

// // ================= ENCODER =================
// volatile long encoderCount = 0;
// volatile int lastEncoded = 0;
// long lastEncoder = 0;

// // ================= TARGET =================
// const int PPR = 514;
// const int targetRPM = 200;
// const unsigned long interval = 10; // ms

// // tick per interval
// const float targetTick =
//   (targetRPM / 60.0) * PPR * (interval / 1000.0);  // ≈ 171

// // ================= PID =================
// float Kp = 0.8;
// float Ki = 0.2;
// float Kd = 0.05;

// float error = 0, lastError = 0;
// float integral = 0;
// float pidOutput = 0;

// // ================= TIMER =================
// unsigned long lastTime = 0;

// void setup() {
//   Serial.begin(115200);
//   while (!Serial) { delay(10); }

//   pinMode(R_PWM, OUTPUT);
//   pinMode(L_PWM, OUTPUT);
//   pinMode(R_EN, OUTPUT);
//   pinMode(L_EN, OUTPUT);

//   digitalWrite(R_EN, HIGH);
//   digitalWrite(L_EN, HIGH);

//   pinMode(ENC_A, INPUT_PULLUP);
//   pinMode(ENC_B, INPUT_PULLUP);

//   attachInterrupt(digitalPinToInterrupt(ENC_A), encoderISR, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC_B), encoderISR, CHANGE);

//   Serial.println("Single Motor PID READY");
//   Serial.print("Target Tick: ");
//   Serial.println(targetTick);
// }

// void loop() {
//   if (millis() - lastTime >= interval) {
//     lastTime = millis();

//     // ===== Hitung kecepatan encoder =====
//     long deltaTick = encoderCount - lastEncoder;
//     lastEncoder = encoderCount;

//     // ===== PID =====
//     error = targetTick - deltaTick;
//     integral += error;
//     integral = constrain(integral, -500, 500);
//     float derivative = error - lastError;

//     pidOutput = Kp * error + Ki * integral + Kd * derivative;
//     lastError = error;

//     int pwm = constrain(120 + pidOutput, -255, 255);

//     if (pwm > 0) {
//       analogWrite(R_PWM, pwm);
//       analogWrite(L_PWM, 0);
//     } else {
//       analogWrite(R_PWM, 0);
//       analogWrite(L_PWM, -pwm);
//     }

//     // ===== SERIAL PLOTTER =====
//     Serial.print(deltaTick); Serial.print('\t');   // actual tick
//     Serial.print(targetTick); Serial.print('\t');  // target
//     Serial.println(pwm);
//   }
// }

// // ================= ENCODER ISR =================
// void encoderISR() {
//   int MSB = digitalRead(ENC_A);
//   int LSB = digitalRead(ENC_B);
//   int encoded = (MSB << 1) | LSB;
//   int sum = (lastEncoded << 2) | encoded;

//   if (sum == 0b1101 || sum == 0b0100 || sum == 0b0010 || sum == 0b1011)
//     encoderCount++;
//   if (sum == 0b1110 || sum == 0b0111 || sum == 0b0001 || sum == 0b1000)
//     encoderCount--;

//   lastEncoded = encoded;
// }
