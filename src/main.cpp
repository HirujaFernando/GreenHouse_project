#include <Arduino.h>
#include <lionbit.h>
#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

#define soil A3
int moisture;
int limit = 20;

void setup() {
  Serial.begin(115200);
  pinMode(soil, INPUT);
  dht.begin();
}

void loop() {
  delay(2000); // give two seconds for DHT11
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if(isnan(h) || isnan(t)){
    Serial.println(F("Falied to read from DHT11!"));
    return;
  }
  float hic = dht.computeHeatIndex(t, h, false); // Compute heat index in Celsius (isFahreheit = false)
  Serial.print(F("Humidity: "));
  Serial.print(h);
  Serial.print(F("%  Temperature: "));
  Serial.print(t);
  Serial.print(F("°C "));
  Serial.print(F("Heat index: "));
  Serial.print(hic);
  Serial.print(F("°C "));

  moisture = analogRead(soil);
  moisture = map(moisture, 0, 2580, 100, 0);
  Serial.print("Soil Moisture: ");
  Serial.println(moisture);
  
  if(moisture < limit){
    Serial.println("I'm thirsty! 😩");
  }
  else{
    Serial.println("I'm full 🙂");
  }
}