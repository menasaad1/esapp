void pH(){

  static unsigned long timepoint = millis();
    if (millis() - timepoint > 5000U) // Read sensors every 5 second
    {
        timepoint = millis();
        readAllSensors();
        printAllSensors();
    }

}



void readAllSensors()
{
    for (int i = 0; i < NUM_SENSORS; i++)
    {
        // Read the voltage for the current sensor
        voltage[i] = analogRead(PH_PINS[i]) / ESPADC * ESPVOLTAGE;

        // Optionally, update temperature for the sensor if you have multiple temperature sensors
        // temperature[i] = readTemperature(i);

        // Calculate pH value with temperature compensation
        phValue[i] = ph[i].readPH(voltage[i], temperatures[i]);
        if(phValue[i]<=0){
          phValue[i]=-1.0;
        }
    }
}

void printAllSensors()
{
    for (int i = 0; i < NUM_SENSORS; i++)
    {
        Serial.print("Sensor ");
        Serial.print(i + 1);
        Serial.print(" - Voltage: ");
        Serial.print(voltage[i], 4);
        Serial.print(" mV, Temperature: ");
        Serial.print(temperatures[i], 1);
        Serial.print(" °C, pH: ");
        if (phValue[i]>0) {
        Serial.println(phValue[i], 4);
        }else{
             Serial.println("__");
        }
       
    }
}