// Smart Agriculture: Soil Moisture + Relay + Mini Water Pump (Arduino Uno)
const int soilPin = A0;         // AO from soil moisture comparator board
const int relayPin = 7;         // IN pin on 1-channel relay module
const int dryThreshold = 600;   // Tune after checking dry vs. wet readings

// Most 1-channel 5V relay modules are Active LOW (LOW = ON, HIGH = OFF).
// If the pump turns ON when soil is wet, swap LOW and HIGH below.
const int PUMP_ON = LOW;
const int PUMP_OFF = HIGH;

void setup() {
  Serial.begin(9600);
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, PUMP_OFF);
}

void loop() {
  int rawValue = analogRead(soilPin);

  Serial.print("Soil raw: ");
  Serial.print(rawValue);

  if (rawValue >= dryThreshold) {
    Serial.println(" -> DRY | Pump ON");
    digitalWrite(relayPin, PUMP_ON);
  } else {
    Serial.println(" -> WET | Pump OFF");
    digitalWrite(relayPin, PUMP_OFF);
  }

  delay(2000);
}