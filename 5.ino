#define pinPIR      2                    // Pin pour le capteur PIR
#define pinRelais   5                    // Pin pour le relais
#define pinPhotoresistance   0           // Pin pour la photoresistance. The cell and 10K pulldown are connected to a0

void setup()
{
	Serial.println(F("************"));
	Serial.println(F("Arduino Nano"));
	Serial.println(F("************"));
	Serial.println(F(""));

	Serial.println(F("\nInitialisation..."));
	Serial.println(F(""));

	Serial.println(F("Connection du capteur PIR"));
	Serial.println(F(""));

	Serial.println(F("************************"));
	Serial.println(F("          3.3v  5v     *"));
	Serial.println(F("*     GND DATA  VCC    *"));
	Serial.println(F("*      .    .    .     *"));
	Serial.println(F("*                      *"));
	Serial.println(F("*                      *"));
	Serial.println(F("*      O         O     *"));
	Serial.println(F("*    Timer     Sensi   *"));
	Serial.println(F("************************"));
	Serial.println(F(""));

	Serial.print(F("On calibre le capteur PIR (7s)"));

	for(int i = 0; i < 7; i++)
	{
		Serial.print(F("."));
		delay(1000);
	}

	Serial.println(F(""));

	pinMode(pinRelais, OUTPUT);
	digitalWrite(pinRelais, LOW);

	pinMode(pinPIR, INPUT_PULLUP);  
}

//*****************************************************************************************//
//                                      MAIN LOOP
//*****************************************************************************************//
void loop()
{
	int val = digitalRead(pinPIR);
	
	// Mouvement detecte
	if (val == HIGH) 
	{
		// Lecture de la photo-resistance
		int ii_photocellReading = ReadLuminosity();
		if (ii_photocellReading < 200) 
		{
		  Serial.println(F("On doit allumer la lumiere\r\n"));
		  digitalWrite(pinRelais, HIGH);
		}
		else
		{
		  Serial.println(F("On ne doit pas allumer la lumiere\r\n"));
		  digitalWrite(pinRelais, LOW);
		}
	}
	else
		digitalWrite(pinRelais, LOW);
}

int ReadLuminosity()
{
    int ii_photocellReading = analogRead(pinPhotoresistance);
    Serial.print("Analog reading = ");
    Serial.print(ii_photocellReading);
  
    if (ii_photocellReading < 10) {
      Serial.println(" - Noir");
    } else if (ii_photocellReading < 100) {
      Serial.println(" - Pénombre");
    } else if (ii_photocellReading < 200) {
      Serial.println(" - Sombre");
    } else if (ii_photocellReading < 500) {
      Serial.println(" - Lumiere");
    } else if (ii_photocellReading < 800) {
      Serial.println(" - Lumineux");
    } else {
      Serial.println(" - Tres lumineux");
    }
}
