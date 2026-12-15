int baseSpeed = 120;

// PID Variables
float Kp = 6.0;
float Ki = 0.1;
float Kd = 1.0;

float error = 0, lastError = 0;
float integral = 0;
float derivative = 0;
float pidOutput = 0;
// int targetAngle = 10; // Sudut target untuk bergerak lurus


void reset_nilai_compas(){
    error = 0;
    lastError = 0;
    // integral = 0;
    // derivative = 0;
    pidOutput = 0.0;

}




void PID(int targetAngle) {
    // Hitung error dan normalisasi agar dalam rentang -180° sampai 180°
    if (bearing == targetAngle)reset_nilai_compas();
    else{
        error = bearing - targetAngle;
        if (error > 180)  error -= 360;
        if (error < -180) error += 360;

        // Hitung PID
        integral += error;
        derivative = error - lastError;
        pidOutput = (Kp * error) + (Ki * integral) + (Kd * derivative); // <===== MAIN POINT
        lastError = error;

        // Sesuaikan kecepatan motor berdasarkan PID
        speedX = baseSpeed - pidOutput; // Motor kanan
        speedY = baseSpeed + pidOutput; // Motor kiri

        // Pastikan nilai PWM dalam rentang 0 - 255
        speedX = constrain(speedX, 0, 200);
        speedY = constrain(speedY, 0, 200);

        //
        delay(50); // Delay untuk stabilitas PID
    }
}








