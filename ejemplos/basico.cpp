#include <OneWire.h>
#include <DallasTemperature.h>

// Definir pin GPIO donde está conectado el sensor
// ESP32: GPIO4, GPIO2, GPIO5, etc.
// ESP8266: D1 (GPIO5), D2 (GPIO4), D3 (GPIO0), etc.
#define ONE_WIRE_BUS 4

// Crear instancia de OneWire
OneWire oneWire(ONE_WIRE_BUS);

// Crear instancia de DallasTemperature
DallasTemperature sensors(&oneWire);

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n\nIniciando lectura de DS18B20...");
  
  // Inicializar sensores
  sensors.begin();
  
  // Mostrar número de sensores encontrados
  int deviceCount = sensors.getDeviceCount();
  Serial.print("Sensores encontrados: ");
  Serial.println(deviceCount);
  
  if (deviceCount == 0) {
    Serial.println("ERROR: No se detectó el sensor DS18B20");
    Serial.println("Verifica las conexiones y la resistencia pull-up de 4.7kΩ");
  }
}

void loop() {
  // Solicitar lectura de temperatura
  sensors.requestTemperatures();
  
  // Obtener temperatura del primer sensor (índice 0)
  float temperature = sensors.getTempCByIndex(0);
  
  // Verificar si la lectura es válida
  if (temperature != DEVICE_DISCONNECTED_C) {
    Serial.print("Temperatura: ");
    Serial.print(temperature);
    Serial.println(" °C");
  } else {
    Serial.println("Error: Sensor desconectado");
  }
  
  // Esperar 2 segundos antes de la próxima lectura
  delay(2000);
}
