// Define a TrafficLight class
class TrafficLight {
private:
    int redPin;
    int yellowPin;
    int greenPin;

public:
    TrafficLight(int red, int yellow, int green) {
        redPin = red;
        yellowPin = yellow;
        greenPin = green;
        pinMode(redPin, OUTPUT);
        pinMode(yellowPin, OUTPUT);
        pinMode(greenPin, OUTPUT);
    }
    void turnOff() {
        digitalWrite(redPin, LOW);
        digitalWrite(yellowPin, LOW);
        digitalWrite(greenPin, LOW);
    }
    void redLight() { turnOff(); digitalWrite(redPin, HIGH); }
    void yellowLight() { turnOff(); digitalWrite(yellowPin, HIGH); }
    void greenLight() { turnOff(); digitalWrite(greenPin, HIGH); }
};

TrafficLight trafficLight1(2, 3, 4);
TrafficLight trafficLight2(5, 6, 7);
TrafficLight trafficLight3(8, 9, 10);

void setup() {
    // Setup is done in the TrafficLight constructor
}

void loop() {
    trafficLight1.redLight();
    delay(3000);
    trafficLight1.yellowLight();
    delay(1000);
    trafficLight1.greenLight();
    delay(3000);

    trafficLight2.redLight();
    delay(3000);
    trafficLight2.yellowLight();
    delay(1000);
    trafficLight2.greenLight();
    delay(3000);

    trafficLight3.redLight();
    delay(3000);
    trafficLight3.yellowLight();
    delay(1000);
    trafficLight3.greenLight();
    delay(3000);
}
