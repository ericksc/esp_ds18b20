#include <OneWire.h>
#include <DallasTemperature.h>
#include <SPIFFS.h>

#define ONE_WIRE_BUS 4
#define TRIGGER_PIN 5  // GPIO para botón

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// Variables para almacenamiento
const char* dataFile = "/temperatura.csv";
unsigned long lastSaveTime = 0;
const unsigned long SAVE_INTERVAL = 60000;  // Guardar cada 60 segundos

// Variables para estadísticas
float maxTemp = -100;
float minTemp = 100;
float sumTemp = 0;
int readingCount = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n\n=== DATALOGGING CON DS18B20 ===\n");
  
  // Inicializar SPIFFS
  if (!SPIFFS.begin(true)) {
    Serial.println("Error al inicializar SPIFFS");
    return;
  }
  
  // Inicializar sensor
  sensors.begin();
  int deviceCount = sensors.getDeviceCount();
  Serial.print("Sensores encontrados: ");
  Serial.println(deviceCount);
  
  // Crear archivo si no existe
  if (!SPIFFS.exists(dataFile)) {
    File file = SPIFFS.open(dataFile, "w");
    file.println("Timestamp_ms,Temperatura_C,Temperatura_F");
    file.close();
    Serial.println("Archivo de datos creado");
  } else {
    Serial.println("Usando archivo de datos existente");
  }
  
  // Configurar botón
  pinMode(TRIGGER_PIN, INPUT_PULLUP);
  
  Serial.println("\nPulsa el botón en GPIO5 para ver estadísticas");
}

void loop() {
  // Leer temperatura
  sensors.requestTemperatures();
  float tempC = sensors.getTempCByIndex(0);
  
  if (tempC != DEVICE_DISCONNECTED_C) {
    float tempF = (tempC * 9.0 / 5.0) + 32;
    
    // Mostrar lectura actual
    Serial.print("T: ");
    Serial.print(tempC);
    Serial.print("°C | ");
    
    // Actualizar estadísticas
    maxTemp = max(maxTemp, tempC);
    minTemp = min(minTemp, tempC);
    sumTemp += tempC;
    readingCount++;
    
    // Guardar datos periódicamente
    if (millis() - lastSaveTime >= SAVE_INTERVAL) {
      saveTemperatureData(tempC, tempF);
      lastSaveTime = millis();
      Serial.println("(GUARDADO)");
    } else {
      Serial.println("(sin guardar)");
    }
  } else {
    Serial.println("Error: Sensor desconectado");
  }
  
  // Verificar botón para mostrar estadísticas
  if (digitalRead(TRIGGER_PIN) == LOW) {
    delay(50);  // Debounce
    if (digitalRead(TRIGGER_PIN) == LOW) {
      printStatistics();
      delay(2000);  // Anti-rebote
    }
  }
  
  delay(1000);
}

void saveTemperatureData(float tempC, float tempF) {
  File file = SPIFFS.open(dataFile, "a");
  
  if (file) {
    // Formato: timestamp, tempC, tempF
    file.print(millis());
    file.print(",");
    file.print(tempC);
    file.print(",");
    file.println(tempF);
    
    file.close();
    Serial.println("Datos guardados en SPIFFS");
  } else {
    Serial.println("Error al abrir archivo");
  }
}

void printStatistics() {
  Serial.println("\n\n=== ESTADÍSTICAS ===");
  Serial.print("Lecturas: ");
  Serial.println(readingCount);
  Serial.print("Temperatura Máxima: ");
  Serial.print(maxTemp);
  Serial.println("°C");
  Serial.print("Temperatura Mínima: ");
  Serial.print(minTemp);
  Serial.println("°C");
  
  if (readingCount > 0) {
    Serial.print("Temperatura Promedio: ");
    Serial.print(sumTemp / readingCount);
    Serial.println("°C");
  }
  
  // Mostrar información del archivo
  File file = SPIFFS.open(dataFile, "r");
  if (file) {
    Serial.print("Tamaño del archivo: ");
    Serial.print(file.size());
    Serial.println(" bytes");
    file.close();
  }
  
  Serial.println("===================\n");
}
