#include <OneWire.h>
#include <DallasTemperature.h>

#define ONE_WIRE_BUS 4
#define NUM_SENSORS 3

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

DeviceAddress sensorAddresses[NUM_SENSORS];
int sensorCount = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n\n=== CONFIGURACIÓN DE MÚLTIPLES SENSORES DS18B20 ===\n");
  
  sensors.begin();
  
  sensorCount = sensors.getDeviceCount();
  Serial.print("Sensores detectados: ");
  Serial.println(sensorCount);
  
  if (sensorCount == 0) {
    Serial.println("ERROR: No hay sensores detectados");
    return;
  }
  
  // Obtener direcciones de todos los sensores
  for (int i = 0; i < sensorCount && i < NUM_SENSORS; i++) {
    if (sensors.getAddress(sensorAddresses[i], i)) {
      Serial.print("\nSensor ");
      Serial.print(i);
      Serial.print(" - Dirección: ");
      printAddress(sensorAddresses[i]);
      
      // Mostrar resolución
      Serial.print("Resolución: ");
      Serial.print(sensors.getResolution(sensorAddresses[i]));
      Serial.println(" bits");
    } else {
      Serial.println("Error al obtener dirección del sensor");
    }
  }
  
  Serial.println("\n=== INICIANDO LECTURAS ===\n");
}

void loop() {
  // Solicitar temperaturas de todos los sensores (no bloqueante)
  sensors.requestTemperatures();
  
  Serial.print("Timestamp: ");
  Serial.println(millis());
  
  // Leer y mostrar cada sensor
  for (int i = 0; i < sensorCount && i < NUM_SENSORS; i++) {
    float tempC = sensors.getTempC(sensorAddresses[i]);
    float tempF = sensors.getTempF(sensorAddresses[i]);
    
    Serial.print("Sensor ");
    Serial.print(i);
    Serial.print(": ");
    
    if (tempC != DEVICE_DISCONNECTED_C) {
      Serial.print(tempC);
      Serial.print("°C (");
      Serial.print(tempF);
      Serial.println("°F)");
    } else {
      Serial.println("ERROR - Desconectado");
    }
  }
  
  Serial.println("---");
  delay(3000);
}

// Función auxiliar para mostrar dirección del sensor en formato hexadecimal
void printAddress(DeviceAddress deviceAddress) {
  for (uint8_t i = 0; i < 8; i++) {
    if (deviceAddress[i] < 16) Serial.print("0");
    Serial.print(deviceAddress[i], HEX);
    if (i < 7) Serial.print(":");
  }
  Serial.println();
}
