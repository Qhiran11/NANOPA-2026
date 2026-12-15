currentZone = 1; // Set zona saat ini (1, 2, atau 3)


void void setup()
{
    Serial.begin(115200);
}

// ZONA_1 = zona tombak
// Zona_2 = forest
// Zona_3 = tic tac too

void loop()
{
    Switch (currentZone) {
        case 1:
            Zona_1();
            break;
        case 2:
            Zona_2();
            break;
        case 3:
            Zona_3();
            break;
    }
}