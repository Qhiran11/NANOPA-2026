int maju(int kecepatan)
{
    analogWrite(motorKiriMaju, kecepatan);
    analogWrite(motorKiriMundur, 0);
    analogWrite(motorKananMaju, kecepatan);
    analogWrite(motorKananMundur, 0);
    return 0;
}

int mundur(int kecepatan)
{
    analogWrite(motorKiriMaju, 0);
    analogWrite(motorKiriMundur, kecepatan);
    analogWrite(motorKananMaju, 0);
    analogWrite(motorKananMundur, kecepatan);
    return 0;
}

int putarkiri(int kecepatan)
{
    analogWrite(motorKiriMaju, 0);
    analogWrite(motorKiriMundur, kecepatan);
    analogWrite(motorKananMaju, kecepatan);
    analogWrite(motorKananMundur, 0);
    return 0;
}

int putarkanan(int kecepatan)
{
    analogWrite(motorKiriMaju, kecepatan);
    analogWrite(motorKiriMundur, 0);
    analogWrite(motorKananMaju, 0);
    analogWrite(motorKananMundur, kecepatan);
    return 0;
}

int berhenti()
{
    analogWrite(motorKiriMaju, 0);
    analogWrite(motorKiriMundur, 0);
    analogWrite(motorKananMaju, 0);
    analogWrite(motorKananMundur, 0);
    return 0;
}