// #define PIN_CLK PA0
// #define PIN_DT  PA1

// #define R_PWM PB13
// #define L_PWM PB14
// #define R_EN  PB11
// #define L_EN  PB12

// volatile long encoderValue = 0;
// volatile int lastEncoded = 0;

// // ================= PID =================
// int baseSpeed = 50;

// float Kp = 2.0;
// float Ki = 0.2;
// float Kd = 0.1;

// float error = 0, lastError = 0;
// float integral = 0;
// float pidOutput = 0;

// // ================= SETUP =================
// void setup() {
//   Serial.begin(115200);
//   while (!Serial) { delay(10); }

//   pinMode(R_EN, OUTPUT);
//   pinMode(L_EN, OUTPUT);
//   pinMode(R_PWM, OUTPUT);
//   pinMode(L_PWM, OUTPUT);

//   digitalWrite(R_EN, HIGH);
//   digitalWrite(L_EN, HIGH);

//   pinMode(PIN_CLK, INPUT_PULLUP);
//   pinMode(PIN_DT, INPUT_PULLUP);

//   attachInterrupt(digitalPinToInterrupt(PIN_CLK), updateEncoder, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(PIN_DT), updateEncoder, CHANGE);

//   Serial.println("STM32 Encoder + PID READY");
// }

// // ================= LOOP =================
// int angle;
// void loop() {
//   if (Serial.available() > 0) {
//     String input = Serial.readStringUntil('\n'); // Baca hingga karakter '\n' (newline)
//     input.trim(); // Hapus spasi kosong atau karakter '\r'

//     if (input.length() == 0) {
//       return; // Abaikan jika input kosong
//     }
//     angle = input.toInt(); // Konversi string ke integer
//   }

//   PID_Control(angle);  // contoh target encoder
//   delay(10);          // loop PID 100 Hz
// }

// // ================= PID FUNCTION =================
// void PID_Control(long target) {
//   long currentPos = encoderValue;

//   error = target - currentPos;
//   integral += error;
//   integral = constrain(integral, -5000, 5000);
//   float derivative = error - lastError;

//   pidOutput = (Kp * error) + (Ki * integral) + (Kd * derivative);
//   lastError = error;

//   int speed = baseSpeed + pidOutput;
//   speed = constrain(speed, -255, 255);

//   if (speed > 0) {
//     analogWrite(R_PWM, speed);
//     analogWrite(L_PWM, 0);
//   } else {
//     analogWrite(R_PWM, 0);
//     analogWrite(L_PWM, -speed);
//   }

//   Serial.print(currentPos);
//   Serial.print('\t');
//   Serial.print(error);
//   Serial.print('\t');
//   Serial.print(pidOutput);
//   Serial.print('\t');
//   Serial.println(speed);

// }

// // ================= ENCODER ISR =================
// void updateEncoder() {
//   int MSB = digitalRead(PIN_CLK);
//   int LSB = digitalRead(PIN_DT);

//   int encoded = (MSB << 1) | LSB;
//   int sum = (lastEncoded << 2) | encoded;

//   if (sum == 0b1101 || sum == 0b0100 || sum == 0b0010 || sum == 0b1011)
//     encoderValue++;
//   if (sum == 0b1110 || sum == 0b0111 || sum == 0b0001 || sum == 0b1000)
//     encoderValue--;

//   lastEncoded = encoded;
// }
