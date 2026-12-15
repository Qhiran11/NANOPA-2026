void setup(){
  Serial.begin(115200);
  setupMotor();
  EncoderSet();
  resetNilaiEncoder();
}


void loop(){
  static unsigned long lastPrint = 0;
  bacaSerial();
  gerakDenganEncoder2();

  if (input == 'a')resetNilaiEncoder();

  if (millis() - lastPrint >= 100) {
    lastPrint = millis();
    printEncoderData();
  }

}