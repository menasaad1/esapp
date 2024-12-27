class TDSReader {
private:
    uint8_t tdsPin;      // Analog pin for the TDS sensor
    uint8_t tempPin;     // Analog pin for the temperature sensor
    float vref;          // Voltage reference (3.3V for ESP32)
    int adcResolution;   // ADC resolution (4096 for ESP32)
    int sampleCount;     // Number of samples for averaging

    // Read average analog value from a pin
    float readAnalogAverage(uint8_t pin) {
        long sum = 0;
        for (int i = 0; i < sampleCount; i++) {
            sum += analogRead(pin);
        }
        return sum / sampleCount;
    }

    // Calculate TDS value from voltage and temperature
    float calculateTDS(float voltage, float temp) {
        float compensationCoefficient = 1.0 + 0.02 * (temp - 25.0); // Temp compensation
        float compensatedVoltage = voltage / compensationCoefficient;
        return (133.42 * compensatedVoltage * compensatedVoltage * compensatedVoltage - 
                255.86 * compensatedVoltage * compensatedVoltage + 
                857.39 * compensatedVoltage) * 0.5; // From datasheet
    }

public:
    // Constructor
    TDSReader(float vref = 3.3, int adcResolution = 4096, int sampleCount = 30)
        : vref(vref), adcResolution(adcResolution), sampleCount(sampleCount) {}

    // Read TDS and temperature from specified pins
    void readSensors(uint8_t tdsPin, uint8_t tempPin, float &tdsValue, float &temperature) {
        // Read and calculate voltage for TDS
        float rawTDS = readAnalogAverage(tdsPin);
        float tdsVoltage = (rawTDS / adcResolution) * vref;

        // Read and calculate temperature
        float rawTemp = readAnalogAverage(tempPin);
        temperature = (rawTemp / adcResolution) * 100.0; // Assuming LM35 (10mV per degree C)

        // Calculate TDS value with temperature compensation
        tdsValue = calculateTDS(tdsVoltage, temperature);
    }
};
