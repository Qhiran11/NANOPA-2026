// /***************************************************
//  * MECANUM + ENCODER SPEED SYNC (ABS)
//  * Joystick PWM BASED
//  * NO SMOOTHING, NO RPM, NO PID SPEED
//  * Riset KRAI 2026
//  ***************************************************/

// #define CONTROL_INTERVAL 50
// #define DEAD_BAND 3

// float Kp_sync = 1.5;   // NAIK, cocok untuk free-spin

// // ================= MOTOR PIN =================
// #define R1_PWM PB14
// #define L1_PWM PB13
// #define R1_EN  PB11
// #define L1_EN  PB12

// #define R2_PWM PE13
// #define L2_PWM PE14
// #define R2_EN  PE11
// #define L2_EN  PE12

// #define R3_PWM PB6
// #define L3_PWM PB7
// #define R3_EN  PD4
// #define L3_EN  PD5

// #define R4_PWM PB8
// #define L4_PWM PB9
// #define R4_EN  PE7
// #define L4_EN  PE8

// // ================= ENCODER PIN =================
// #define ENC1_A PA2
// #define ENC1_B PA1
// #define ENC2_A PA4
// #define ENC2_B PA3
// #define ENC3_A PA5
// #define ENC3_B PA6
// #define ENC4_A PA0
// #define ENC4_B PA7

// // ================= GLOBAL =================
// int joyY, joyX, joyR;

// volatile long enc[4] = {0};
// volatile int lastEncState[4] = {0};

// long lastEncCount[4] = {0};
// float encSpeed[4];        // delta tick
// float encSpeedAbs[4];    // abs(delta tick)

// // ===== PID SYNC (ONLY P) =====
// // float Kp_sync = 0.5;     // MULAI DARI KECIL
// float errSync[4];

// // ================= TIME =================
// unsigned long lastCtrl = 0;

// // ================= SETUP =================
// void setup() {
//   Serial.begin(115200);
//   Serial1.begin(9600);

//   int pwmR[] = {R1_PWM,R2_PWM,R3_PWM,R4_PWM};
//   int pwmL[] = {L1_PWM,L2_PWM,L3_PWM,L4_PWM};
//   int enR[]  = {R1_EN,R2_EN,R3_EN,R4_EN};
//   int enL[]  = {L1_EN,L2_EN,L3_EN,L4_EN};

//   for(int i=0;i<4;i++){
//     pinMode(pwmR[i],OUTPUT);
//     pinMode(pwmL[i],OUTPUT);
//     pinMode(enR[i],OUTPUT);
//     pinMode(enL[i],OUTPUT);
//     digitalWrite(enR[i],HIGH);
//     digitalWrite(enL[i],HIGH);
//   }

//   pinMode(ENC1_A,INPUT_PULLUP); pinMode(ENC1_B,INPUT_PULLUP);
//   pinMode(ENC2_A,INPUT_PULLUP); pinMode(ENC2_B,INPUT_PULLUP);
//   pinMode(ENC3_A,INPUT_PULLUP); pinMode(ENC3_B,INPUT_PULLUP);
//   pinMode(ENC4_A,INPUT_PULLUP); pinMode(ENC4_B,INPUT_PULLUP);

//   attachInterrupt(digitalPinToInterrupt(ENC1_A), isr1, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC1_B), isr1, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC2_A), isr2, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC2_B), isr2, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC3_A), isr3, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC3_B), isr3, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC4_A), isr4, CHANGE);
//   attachInterrupt(digitalPinToInterrupt(ENC4_B), isr4, CHANGE);

//   Serial.println("MECANUM + ENCODER SYNC READY");
// }

// // ================= LOOP =================
// void loop() {
//   readJoystick();

//   if(millis() - lastCtrl >= CONTROL_INTERVAL){
//     lastCtrl = millis();
//     updateEncoderSpeed();
//   }
// }

// // ================= JOYSTICK =================
// void readJoystick(){
//   static String s="";
//   while(Serial1.available()){
//     char c = Serial1.read();
//     if(c=='<') s="";
//     else if(c=='>'){
//       sscanf(s.c_str(),"%d,%d,%d",&joyY,&joyX,&joyR);
//       mecanumMove(joyY,joyX,joyR);
//     } else s+=c;
//   }
// }

// // ================= MECANUM + SYNC =================


// void mecanumMove(int y,int x,int r){
//   int Y = map(y,-126,126,-255,255);
//   int X = map(x,-126,126,-255,255);
//   int R = map(r,-126,126,-255,255);

//   int pwmBase[4];
//   pwmBase[0] = Y + X;
//   pwmBase[1] = Y - X;
//   pwmBase[2] = Y - X;
//   pwmBase[3] = Y + X;

//   for(int i=0;i<4;i++)pwmBase[i] = constrain(pwmBase[i], -255, 255);

//   // ===== hitung target speed (AVERAGE) =====
//   float sum = 0;
//   for(int i=0;i<4;i++) sum += encSpeedAbs[i];
//   float target = sum / 4.0;

//   for(int i=0;i<4;i++){
//     float err = target - encSpeedAbs[i];

//     if(abs(err) < DEAD_BAND) err = 0;

//     int corr = Kp_sync * err;

//     int pwmFinal = pwmBase[i] + corr;
//     pwmFinal = constrain(pwmFinal, -255, 255);

//     setMotor(i, pwmFinal);
//   }

//   Serial.print("SPD(abs): ");
//   for(int i=0;i<4;i++){
//     Serial.print(encSpeedAbs[i]); Serial.print("\t");
//   }
//   Serial.print("| tgt: ");
//   Serial.println(target);
// }

// // ================= ENCODER SPEED =================
// void updateEncoderSpeed(){
//   for(int i=0;i<4;i++){
//     encSpeed[i] = enc[i] - lastEncCount[i];
//     encSpeedAbs[i] = abs(encSpeed[i]);
//     lastEncCount[i] = enc[i];
//   }
// }

// // ================= MOTOR =================
// void setMotor(int m,int pwm){
//   int pwmR[]={R1_PWM,R2_PWM,R3_PWM,R4_PWM};
//   int pwmL[]={L1_PWM,L2_PWM,L3_PWM,L4_PWM};

//   if(pwm>0){
//     analogWrite(pwmR[m],pwm);
//     analogWrite(pwmL[m],0);
//   } else if(pwm<0){
//     analogWrite(pwmR[m],0);
//     analogWrite(pwmL[m],-pwm);
//   } else{
//     analogWrite(pwmR[m],0);
//     analogWrite(pwmL[m],0);
//   }
// }

// // ================= ENCODER ISR =================
// void handleEnc(int i,int A,int B){
//   int a = digitalRead(A);
//   int b = digitalRead(B);
//   int now = (a<<1)|b;
//   int sum = (lastEncState[i]<<2)|now;

//   if(sum==0b1101||sum==0b0100||sum==0b0010||sum==0b1011) enc[i]++;
//   if(sum==0b1110||sum==0b0111||sum==0b0001||sum==0b1000) enc[i]--;

//   lastEncState[i] = now;
// }

// void isr1(){handleEnc(0,ENC1_A,ENC1_B);}
// void isr2(){handleEnc(1,ENC2_A,ENC2_B);}
// void isr3(){handleEnc(2,ENC3_A,ENC3_B);}
// void isr4(){handleEnc(3,ENC4_A,ENC4_B);}
