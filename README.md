# Guía de Montaje: Sensor DS18B20 en ESP32/ESP8266

Una guía completa paso a paso para integrar un sensor de temperatura DS18B20 con un microcontrolador ESP.

## 📋 Tabla de Contenidos

- [Introducción](#introducción)
- [Componentes Necesarios](#componentes-necesarios)
- [Esquema de Conexión](#esquema-de-conexión)
- [Configuración del Ambiente](#configuración-del-ambiente)
- [Instalación de Librerías](#instalación-de-librerías)
- [Código de Ejemplo](#código-de-ejemplo)
- [Pruebas y Depuración](#pruebas-y-depuración)
- [Casos de Uso](#casos-de-uso)
- [Solución de Problemas](#solución-de-problemas)

---

## Introducción

El **DS18B20** es un sensor de temperatura digital de alta precisión (±0.5°C) que utiliza el protocolo **1-Wire** para comunicarse. Es ideal para proyectos de monitoreo de temperatura en:

- Sistemas de control climático
- Monitoreo ambiental IoT
- Proyectos de domótica
- Sistemas de refrigeración

Este sensor es especialmente popular porque:
- ✅ Solo requiere 3 cables (GND, VCC, DATA)
- ✅ Precisión de ±0.5°C
- ✅ Rango de -55°C a +125°C
- ✅ Comunicación por 1-Wire (muy económica)
- ✅ Bajo consumo de energía

---

## Componentes Necesarios

| Componente | Cantidad | Descripción |
|-----------|----------|-------------|
| **ESP32** o **ESP8266** | 1 | Microcontrolador principal |
| **DS18B20** | 1+ | Sensor de temperatura |
| **Resistencia 4.7kΩ** | 1 | Pull-up para línea 1-Wire |
| **Cable Dupont** | 3+ | Para conexiones |
| **Protoboard** | 1 | Para organizar conexiones |
| **USB Micro-B** | 1 | Para alimentar el ESP |
| **Batería 5V** (opcional) | 1 | Alimentación alternativa |

### Diagrama de Componentes

```mermaid
graph TB
    ESP["🔧 ESP32 / ESP8266"]
    
    subgraph Pines ["Pines del ESP"]
        GND1["GND"]
        VCC["3.3V"]
        GPIO["GPIO4"]
    end
    
    subgraph Circuito ["Circuito de Pull-up"]
        R["Resistencia 4.7kΩ"]
    end
    
    subgraph Sensor ["Sensor DS18B20"]
        GND2["Pin 1: GND"]
        DQ["Pin 2: DQ (Datos)"]
        VCC2["Pin 3: VCC"]
    end
    
    ESP --> Pines
    Pines --> Circuito
    GND1 --> GND2
    VCC --> R
    R --> DQ
    DQ --> GPIO
    VCC --> VCC2
    
    style ESP fill:#ffcccc
    style Sensor fill:#ccffcc
    style Circuito fill:#ccccff
```

---

## Esquema de Conexión

### Conexión Física

**Pines del DS18B20:**
- **GND** (Pin 1): Negro → GND del ESP
- **DQ** (Pin 2): Amarillo → GPIO4 del ESP (con resistencia 4.7kΩ pull-up)
- **VCC** (Pin 3): Rojo → 3.3V del ESP

### Tabla de Conexiones

| DS18B20 | Resistencia | ESP32 | Cable |
|---------|-------------|-------|-------|
| GND | - | GND | Negro |
| DQ | 4.7kΩ | GPIO4 | Amarillo |
| VCC | - | 3.3V | Rojo |

**Importante:** La resistencia pull-up de 4.7kΩ es **crítica** para el funcionamiento del protocolo 1-Wire.

```mermaid
graph LR
    subgraph ESP32 [" "]
        GND["GND"]
        VCC["3.3V"]
        GPIO4["GPIO4"]
    end
    
    subgraph Pullup [" "]
        R["4.7kΩ<br/>Pull-up"]
    end
    
    subgraph Sensor [" "]
        Pin1["Pin 1<br/>GND"]
        Pin2["Pin 2<br/>DQ"]
        Pin3["Pin 3<br/>VCC"]
    end
    
    GND -->|Negro| Pin1
    VCC -->|Rojo| Pin3
    GPIO4 -->|Amarillo| Pin2
    VCC -.->|Amarillo| R
    R -.-> Pin2
    
    style ESP32 fill:#e1f5ff
    style Pullup fill:#fff3e0
    style Sensor fill:#f3e5f5
```

---

## Configuración del Ambiente

### Instalar Thonny (Recomendado ⭐)

Thonny es el IDE Python más simple y perfecto para MicroPython.

**Descargar desde:** https://thonny.org/

**Instalación:**
1. Descargar e instalar (Windows Installer / macOS / Linux)
2. Abrir Thonny
3. **Tools → Options → Interpreter**
4. Seleccionar **MicroPython (ESP32)** o **MicroPython (ESP8266)**
5. Hacer clic **"Install or update MicroPython"**
6. Esperar instalación (5-10 minutos)
7. Conectar ESP32 via USB
8. ¡Listo! ✅

**Verificar:**
- Thonny debería detectar el puerto automáticamente
- En Shell escribir: `print("Hola MicroPython!")`
- Debería imprimir el mensaje

---

### Alternativa: Arduino IDE (Solo si necesitas C/C++)

Si prefers usar Arduino IDE con C/C++, ver [INSTALACION.md](INSTALACION.md#opción-b-usando-arduino-ide-alternativa)

---

## Instalación de Librerías

### ✅ Con Thonny + MicroPython (Automático)

Las librerías **OneWire** y **DS18X20** (equivalentes de MicroPython) ya vienen incluidas en MicroPython.

**Si necesitas instalarlas manualmente:**

```python
# En la consola Thonny (REPL/Shell)
import mip
mip.install('onewire')
mip.install('ds18x20')
```

**O descargar manualmente:**
- OneWire: https://github.com/micropython/micropython-lib/tree/master/micropython/drivers/onewire
- DS18X20: https://github.com/micropython/micropython-lib/tree/master/micropython/drivers/ds18x20

---

## Código de Ejemplo

### ⭐ Programa Básico (MicroPython)

```python
# main.py - Lectura simple de temperatura

from machine import Pin
from onewire import OneWire
from ds18x20 import DS18X20
import time

# Configurar GPIO4 para el sensor
pin = Pin(4, Pin.IN)
onewire = OneWire(pin)
sensor = DS18X20(onewire)

# Encontrar sensores
addrs = onewire.scan()
print(f"Sensores encontrados: {len(addrs)}")

if len(addrs) == 0:
    print("ERROR: No se detectó el sensor DS18B20")
    print("Verifica las conexiones y la resistencia pull-up de 4.7kΩ")

while True:
    # Solicitar conversión de temperatura
    sensor.convert_temp()
    time.sleep_ms(750)  # Esperar conversión
    
    # Leer temperatura
    if len(addrs) > 0:
        temp = sensor.read_temp(addrs[0])
        if temp is not None:
            print(f"Temperatura: {temp}°C")
    
    time.sleep(2)
```

**Para usar en Thonny:**
1. Copiar código
2. **File → New**
3. Pegar código
4. **File → Save as → MicroPython device → main.py**
5. Presionar **Run** (F5)

---

### Programa Avanzado: Múltiples Sensores

```python
# multiples_sensores.py - Leer varios sensores

from machine import Pin
from onewire import OneWire
from ds18x20 import DS18X20
import time

pin = Pin(4, Pin.IN)
onewire = OneWire(pin)
sensor = DS18X20(onewire)

# Encontrar todos los sensores
addrs = onewire.scan()
print(f"Sensores detectados: {len(addrs)}")

for i, addr in enumerate(addrs):
    addr_str = ':'.join(f'{b:02x}' for b in addr)
    print(f"Sensor {i}: {addr_str}")

while True:
    sensor.convert_temp()
    time.sleep_ms(750)
    
    print(f"Timestamp: {time.ticks_ms()} ms")
    
    for i, addr in enumerate(addrs):
        temp = sensor.read_temp(addr)
        if temp is not None:
            temp_f = (temp * 9/5) + 32
            print(f"Sensor {i}: {temp}°C ({temp_f:.1f}°F)")
        else:
            print(f"Sensor {i}: ERROR")
    
    print("---")
    time.sleep(3)
```

---

### Guardar Datos en Archivo (Data Logging)

```python
# datalogging.py - Guardar temperatura en CSV

from machine import Pin
from onewire import OneWire
from ds18x20 import DS18X20
import time

pin = Pin(4, Pin.IN)
onewire = OneWire(pin)
sensor = DS18X20(onewire)
addrs = onewire.scan()

DATA_FILE = "temperatura.csv"
SAVE_INTERVAL = 60000  # Guardar cada 60 segundos

# Crear archivo
try:
    with open(DATA_FILE, 'w') as f:
        f.write("Timestamp_ms,Temperatura_C,Temperatura_F\n")
except:
    pass

last_save = time.ticks_ms()

while True:
    sensor.convert_temp()
    time.sleep_ms(750)
    
    if len(addrs) > 0:
        temp = sensor.read_temp(addrs[0])
        
        if temp is not None:
            now = time.ticks_ms()
            
            # Guardar cada SAVE_INTERVAL
            if now - last_save >= SAVE_INTERVAL:
                temp_f = (temp * 9/5) + 32
                
                with open(DATA_FILE, 'a') as f:
                    f.write(f"{now},{temp},{temp_f:.1f}\n")
                
                print(f"💾 Guardado: {temp}°C")
                last_save = now
    
    time.sleep(2)
```

---

### Integración WiFi + MQTT

```python
# mqtt_wifi.py - Enviar datos a servidor MQTT

from machine import Pin
from onewire import OneWire
from ds18x20 import DS18X20
import network
import time
from umqtt.simple import MQTTClient

# Configuración
SSID = "TU_SSID"
PASSWORD = "TU_PASSWORD"
MQTT_SERVER = "192.168.1.100"
MQTT_TOPIC = "casa/temperatura/sala"

# Conectar WiFi
print("Conectando WiFi...")
wlan = network.WLAN(network.STA_IF)
wlan.active(True)
wlan.connect(SSID, PASSWORD)

while not wlan.isconnected():
    time.sleep(1)
print("WiFi conectado:", wlan.ifconfig()[0])

# Conectar MQTT
client = MQTTClient("ESP32_Temp", MQTT_SERVER)
client.connect()
print("MQTT conectado")

# Configurar sensor
pin = Pin(4, Pin.IN)
onewire = OneWire(pin)
sensor = DS18X20(onewire)
addrs = onewire.scan()

# Loop principal
while True:
    sensor.convert_temp()
    time.sleep_ms(750)
    
    if len(addrs) > 0:
        temp = sensor.read_temp(addrs[0])
        
        if temp is not None:
            # Publicar en MQTT
            temp_str = f"{temp:.2f}"
            client.publish(MQTT_TOPIC.encode(), temp_str.encode())
            print(f"📊 {MQTT_TOPIC} = {temp_str}°C")
    
    time.sleep(10)
```

---

## Archivos de Ejemplo

Todos los ejemplos anteriores están disponibles en la carpeta `ejemplos/`:

| Archivo | Descripción | Nivel |
|---------|------------|-------|
| **basico.py** | Lectura simple de temperatura | 👶 Principiante |
| **multiples_sensores.py** | Leer varios sensores | 👨‍💼 Intermedio |
| **datalogging.py** | Guardar datos en archivo | 👨‍💼 Intermedio |
| **mqtt_wifi.py** | Integración WiFi y MQTT | 🚀 Avanzado |

---

## Pruebas y Depuración

### 1. Verificar Conexión física

- ✅ Revisar que la resistencia 4.7kΩ esté bien conectada
- ✅ Verificar cables sin soltar en protoboard
- ✅ Revisar polaridad de GND y VCC

### 2. Verificar en Thonny (REPL/Shell)

```python
# Probar conexión en la consola de Thonny:
from machine import Pin
from onewire import OneWire

pin = Pin(4, Pin.IN)
onewire = OneWire(pin)
addrs = onewire.scan()

print(f"Sensores: {len(addrs)}")
for addr in addrs:
    print(':'.join(f'{b:02x}' for b in addr))
```

### 3. Esperado en Serial Monitor

```
Iniciando lectura de DS18B20...
Sensores encontrados: 1
Temperatura: 22.50 °C
Temperatura: 22.50 °C
Temperatura: 22.62 °C
```

### 4. Verificar Resolución del Sensor

```cpp
// El DS18B20 tiene 4 resoluciones disponibles:
sensors.setResolution(sensorAddress, 9);   // 0.5°C, 93.75ms
sensors.setResolution(sensorAddress, 10);  // 0.25°C, 187.5ms
sensors.setResolution(sensorAddress, 11);  // 0.125°C, 375ms
sensors.setResolution(sensorAddress, 12);  // 0.0625°C, 750ms (default)
```

---

## Casos de Uso

### 1. **Sistema de Monitoreo Ambiental**
Mide temperatura ambiente y envía datos a la nube vía WiFi.

```cpp
// Combinar con envío a servidor HTTP
String url = "http://api.ejemplo.com/temperatura?valor=" + String(temperature);
httpClient.begin(url);
```

### 2. **Control de Temperatura en Invernadero**
Activa/desactiva calefactores según temperatura.

```cpp
if (temperature < 20) {
  digitalWrite(HEATER_PIN, HIGH);  // Encender calefactor
} else if (temperature > 25) {
  digitalWrite(HEATER_PIN, LOW);   // Apagar calefactor
}
```

### 3. **Data Logger Histórico**
Guarda temperaturas en SPIFFS/SD.

```cpp
// Guardar en archivo
File dataFile = SPIFFS.open("/temperatura.csv", "a");
dataFile.println(String(millis()) + "," + String(temperature));
dataFile.close();
```

---

## Solución de Problemas

### ❌ "Sensores encontrados: 0"

**Causas:**
1. Resistencia pull-up faltante o incorrecta (debe ser 4.7kΩ)
2. Cable de datos mal conectado
3. Pin GPIO incorrecto

**Solución:**
```cpp
// Probar con diferentes pines:
#define ONE_WIRE_BUS 2   // Probar GPIO2
// o
#define ONE_WIRE_BUS 5   // Probar GPIO5
```

### ❌ Lecturas Inconsistentes o "85°C"

**Causas:**
- Conexión suelta
- Interferencia electromagnética
- Sensor defectuoso

**Solución:**
```cpp
// Agregar validación
if (temperature > 125 || temperature < -55) {
  Serial.println("Lectura fuera de rango - verificar conexión");
}
```

### ❌ Latencia Alta entre Lecturas

**Causa:** Resolución muy alta

**Solución:**
```cpp
// Reducir resolución (más rápido)
sensors.setResolution(sensorAddress, 9);
```

### ❌ Voltaje Incorrecto

Usar 3.3V (no 5V) con ESP. Algunos sensores requieren circuitería adicional para 5V.

---

## Optimizaciones y Tips

### 1. **Lectura Asíncrona (No bloqueante)**

```cpp
void loop() {
  static unsigned long lastRead = 0;
  
  if (millis() - lastRead >= 2000) {
    sensors.requestTemperatures();
    lastRead = millis();
  }
  
  float temp = sensors.getTempCByIndex(0);
  // Continuar con otras tareas...
}
```

### 2. **Almacenar en Memoria SPIFFS**

```cpp
#include <SPIFFS.h>

void saveTemperature(float temp) {
  File file = SPIFFS.open("/temps.txt", "a");
  file.println(temp);
  file.close();
}
```

### 3. **Envío por MQTT**

```cpp
#include <PubSubClient.h>

void publishTemperature(float temp) {
  char payload[10];
  dtostrf(temp, 5, 2, payload);
  client.publish("home/temperature", payload);
}
```

---

## Referencias Útiles

- **Datasheet DS18B20:** https://www.maxim-integrated.com/en/products/sensors/DS18B20
- **Librería DallasTemperature:** https://github.com/milesburton/Arduino-Temperature-Control-Library
- **Protocolo 1-Wire:** https://www.maximintegrated.com/en/design/technical-documents/tutorials/1/1wire-tutorial

## Licencia

Este proyecto es de código abierto. Siéntete libre de adaptarlo a tus necesidades.

---

**Última actualización:** 28 de Junio, 2026
