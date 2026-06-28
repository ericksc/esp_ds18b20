#include <OneWire.h>
#include <DallasTemperature.h>
#include <WiFi.h>
#include <PubSubClient.h>

// Configuración WiFi
const char* ssid = "TU_SSID";
const char* password = "TU_PASSWORD";

// Configuración MQTT
const char* mqtt_server = "192.168.1.100";  // IP de tu servidor MQTT
const int mqtt_port = 1883;
const char* mqtt_user = "usuario";
const char* mqtt_password = "password";
const char* mqtt_topic = "casa/temperatura/sala";

// Configuración Sensor
#define ONE_WIRE_BUS 4

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long lastMsg = 0;
#define MSG_BUFFER_SIZE (50)
char msg[MSG_BUFFER_SIZE];

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Conectando a WiFi: ");
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    Serial.println("WiFi conectado");
    Serial.print("Dirección IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println();
    Serial.println("Fallo en la conexión WiFi");
  }
}

void reconnect() {
  // Bucle hasta que estemos reconectados
  while (!client.connected()) {
    Serial.print("Intentando conexión MQTT...");
    
    // Crear ID único
    String clientId = "ESP32_Temp_";
    clientId += String(random(0xffff), HEX);
    
    // Intentar conexión
    if (client.connect(clientId.c_str(), mqtt_user, mqtt_password)) {
      Serial.println("conectado");
      
      // Publicar mensaje de conexión
      client.publish("casa/estado", "Sensor de temperatura conectado");
      
      // Suscribirse a temas si es necesario
      client.subscribe("casa/temperatura/comando");
    } else {
      Serial.print("falló, rc=");
      Serial.print(client.state());
      Serial.println(" esperando 5 segundos...");
      delay(5000);
    }
  }
}

void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Mensaje recibido en: ");
  Serial.println(topic);
  
  // Procesar mensaje
  Serial.print("Payload: ");
  for (unsigned int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println();
  Serial.println("Sistema de Monitoreo de Temperatura con MQTT");
  
  // Inicializar sensor
  sensors.begin();
  int deviceCount = sensors.getDeviceCount();
  Serial.print("Sensores encontrados: ");
  Serial.println(deviceCount);
  
  // Conectar a WiFi
  setup_wifi();
  
  // Configurar MQTT
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
  
  delay(2000);
}

void loop() {
  // Reconectar WiFi si es necesario
  if (WiFi.status() != WL_CONNECTED) {
    setup_wifi();
  }

  // Reconectar MQTT si es necesario
  if (!client.connected()) {
    reconnect();
  }

  client.loop();

  // Publicar temperatura cada 10 segundos
  unsigned long now = millis();
  if (now - lastMsg > 10000) {
    lastMsg = now;

    // Leer temperatura
    sensors.requestTemperatures();
    float temp = sensors.getTempCByIndex(0);

    if (temp != DEVICE_DISCONNECTED_C) {
      // Convertir a string con 2 decimales
      dtostrf(temp, 6, 2, msg);
      
      Serial.print("Publicando temperatura: ");
      Serial.print(msg);
      Serial.println("°C");
      
      // Publicar en MQTT
      client.publish(mqtt_topic, msg);
      
      // También publicar en temas adicionales
      char topic_min[100];
      char topic_max[100];
      sprintf(topic_min, "%s/min", mqtt_topic);
      sprintf(topic_max, "%s/max", mqtt_topic);
      
      // Estos serían valores persistentes
      client.publish(topic_min, "-999");
      client.publish(topic_max, "999");
    } else {
      Serial.println("Error al leer temperatura");
      client.publish(mqtt_topic, "ERROR");
    }
  }
}
