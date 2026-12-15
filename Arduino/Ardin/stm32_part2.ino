// // ================= SERIAL =================
// #define ESP_SERIAL Serial1

// // ================= MOTOR PIN =================
// // Motor 1 (Front Left)
// #define M1_RPWM PB14
// #define M1_LPWM PB13
// #define M1_REN  PB11
// #define M1_LEN  PB12
// #define M1_ENCA PA2
// #define M1_ENCB PA1

// // Motor 2 (Front Right)
// #define M2_RPWM PE13
// #define M2_LPWM PE14
// #define M2_REN  PE11
// #define M2_LEN  PE12
// #define M2_ENCA PA4
// #define M2_ENCB PA3

// // Motor 3 (Rear Left)
// #define M3_RPWM PB6
// #define M3_LPWM PB7
// #define M3_REN  PD4
// #define M3_LEN  PD5
// #define M3_ENCA PA5
// #define M3_ENCB PA6

// // Motor 4 (Rear Right)
// #define M4_RPWM PB8
// #define M4_LPWM PB9
// #define M4_REN  PE7
// #define M4_LEN  PE8
// #define M4_ENCA PA0
// #define M4_ENCB PA7

// // ================= ENCODER =================
// volatile long enc1=0, enc2=0, enc3=0, enc4=0;

// // ================= PID =================
// float Kp=0.0003, Ki=2.0, Kd=0.001;
// #define MAX_RPM 100.0
// float targetRPM=0, setRPM=0, rampRPM=4.0;

// float rpm1=0,err1=0,prevErr1=0,int1=0;
// float rpm2=0,err2=0,prevErr2=0,int2=0;
// float rpm3=0,err3=0,prevErr3=0,int3=0;
// float rpm4=0,err4=0,prevErr4=0,int4=0;

// const int PPR=600;
// const unsigned long interval=100;
// unsigned long lastTime=0;
// int pwmMin=15;

// String rxData="";
// bool dataReady=false;

// float joyY=0, joyX=0, joyR=0;

// // ================= SETUP =================
// void setup(){
//   Serial.begin(115200);
//   ESP_SERIAL.begin(9600);

//   int rpwm[] = {M1_RPWM,M2_RPWM,M3_RPWM,M4_RPWM};
//   int lpwm[] = {M1_LPWM,M2_LPWM,M3_LPWM,M4_LPWM};
//   int ren[]  = {M1_REN ,M2_REN ,M3_REN ,M4_REN };
//   int len[]  = {M1_LEN ,M2_LEN ,M3_LEN ,M4_LEN };

//   for(int i=0;i<4;i++){
//     pinMode(rpwm[i],OUTPUT);
//     pinMode(lpwm[i],OUTPUT);
//     pinMode(ren[i],OUTPUT);
//     pinMode(len[i],OUTPUT);
//     digitalWrite(ren[i],HIGH);
//     digitalWrite(len[i],HIGH);
//   }

//   pinMode(M1_ENCA,INPUT_PULLUP); pinMode(M1_ENCB,INPUT_PULLUP);
//   pinMode(M2_ENCA,INPUT_PULLUP); pinMode(M2_ENCB,INPUT_PULLUP);
//   pinMode(M3_ENCA,INPUT_PULLUP); pinMode(M3_ENCB,INPUT_PULLUP);
//   pinMode(M4_ENCA,INPUT_PULLUP); pinMode(M4_ENCB,INPUT_PULLUP);

//   attachInterrupt(digitalPinToInterrupt(M1_ENCA), isrEnc1, RISING);
//   attachInterrupt(digitalPinToInterrupt(M2_ENCA), isrEnc2, RISING);
//   attachInterrupt(digitalPinToInterrupt(M3_ENCA), isrEnc3, RISING);
//   attachInterrupt(digitalPinToInterrupt(M4_ENCA), isrEnc4, RISING);

//   lastTime=millis();
// }

// // ================= LOOP =================
// void loop(){
//   // ==== RX dari ESP32 ====
//   while(ESP_SERIAL.available()){
//     char c=ESP_SERIAL.read();
//     if(c=='<') rxData="";
//     else if(c=='>') dataReady=true;
//     else rxData+=c;
//   }

//   if(dataReady){
//     int c1=rxData.indexOf(',');
//     int c2=rxData.lastIndexOf(',');
//     joyY=rxData.substring(0,c1).toFloat();
//     joyX=rxData.substring(c1+1,c2).toFloat();
//     joyR=rxData.substring(c2+1).toFloat();
//     dataReady=false;
//   }

//   // ==== Mecanum kinematics ====
//   float vFL = joyY + joyX + joyR;
//   float vFR = joyY - joyX - joyR;
//   float vRL = joyY - joyX + joyR;
//   float vRR = joyY + joyX - joyR;

//   targetRPM = map(constrain(vFL,-128,128),-128,128,-MAX_RPM,MAX_RPM);

//   // Soft ramp
//   if(setRPM<targetRPM) setRPM+=rampRPM;
//   else if(setRPM>targetRPM) setRPM-=rampRPM;

//   if(millis()-lastTime>=interval){
//     long c1,c2,c3,c4;
//     noInterrupts();
//     c1=enc1; enc1=0;
//     c2=enc2; enc2=0;
//     c3=enc3; enc3=0;
//     c4=enc4; enc4=0;
//     interrupts();

//     rpm1=(c1*60000.0)/(PPR*interval);
//     rpm2=(c2*60000.0)/(PPR*interval);
//     rpm3=(c3*60000.0)/(PPR*interval);
//     rpm4=(c4*60000.0)/(PPR*interval);

//     motorPID(M1_RPWM,M1_LPWM,M1_REN,M1_LEN,rpm1,setRPM*vFL/128.0,err1,prevErr1,int1);
//     motorPID(M2_RPWM,M2_LPWM,M2_REN,M2_LEN,rpm2,setRPM*vFR/128.0,err2,prevErr2,int2);
//     motorPID(M3_RPWM,M3_LPWM,M3_REN,M3_LEN,rpm3,setRPM*vRL/128.0,err3,prevErr3,int3);
//     motorPID(M4_RPWM,M4_LPWM,M4_REN,M4_LEN,rpm4,setRPM*vRR/128.0,err4,prevErr4,int4);

//     lastTime=millis();
//   }
// }

// // PID sama seperti sebelumnya
// void motorPID(int RPWM,int LPWM,int REN,int LEN,float rpm,float setRPM,float &err,float &prevErr,float &integ){
//   if(abs(setRPM)<5){
//     analogWrite(RPWM,0);
//     analogWrite(LPWM,0);
//     digitalWrite(REN,LOW);
//     digitalWrite(LEN,LOW);
//     integ*=0.8;
//     prevErr=0;
//     return;
//   }

//   digitalWrite(REN,HIGH);
//   digitalWrite(LEN,HIGH);

//   err=setRPM-rpm;
//   integ+=err*(interval/1000.0);
//   integ=constrain(integ,-80,80);

//   float out=Kp*err+Ki*integ+Kd*(err-prevErr);
//   prevErr=err;

//   if(out>0&&out<pwmMin) out=pwmMin;
//   if(out<0&&out>-pwmMin) out=-pwmMin;
//   out=constrain(out,-255,255);

//   if(out>=0){
//     analogWrite(RPWM,out);
//     analogWrite(LPWM,0);
//   }else{
//     analogWrite(RPWM,0);
//     analogWrite(LPWM,-out);
//   }
// }

// void isrEnc1(){ if(digitalRead(M1_ENCB)) enc1++; else enc1--; }
// void isrEnc2(){ if(digitalRead(M2_ENCB)) enc2++; else enc2--; }
// void isrEnc3(){ if(digitalRead(M3_ENCB)) enc3++; else enc3--; }
// void isrEnc4(){ if(digitalRead(M4_ENCB)) enc4++; else enc4--; }
