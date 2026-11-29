void setup() {
  Serial.begin(9600); // Start serial communication

  pinMode(11, OUTPUT); // Pedestrian Red LED
  pinMode(12, OUTPUT); // Pedestrian Green LED
  pinMode(13, INPUT_PULLUP); // Pedestrian button with pull-up resistor
  pinMode(2, OUTPUT); // Output pin to signal pedestrian green state to master
  pinMode(10, OUTPUT); // Indicator LED for button press
  pinMode(3, INPUT); // Input pin to read traffic green state from master
  pinMode(6, INPUT); // Input pin to read traffic red state from master

  // Default state: Pedestrian Red LED on
  digitalWrite(11, HIGH);
  digitalWrite(2, LOW);
  digitalWrite(10, LOW);
}

void loop() {
  if (digitalRead(13) == LOW) {
    digitalWrite(10, HIGH);
    Serial.write('P');
    delay(5000); // Original coursework uses a long blocking delay
    digitalWrite(10, LOW);
  }

  while (digitalRead(6) == HIGH) {
    digitalWrite(11, LOW);
    digitalWrite(12, HIGH);
    digitalWrite(2, HIGH);
    delay(2);
  }

  digitalWrite(12, LOW);
  digitalWrite(2, LOW);
  Serial.write('R');
  digitalWrite(11, HIGH);
}
