# ⚡ Inicio Rápido - DS18B20 en ESP32

## 🚀 En 5 Minutos

### 1. Hardware Necesario
- ✅ ESP32 o ESP8266
- ✅ Sensor DS18B20
- ✅ Resistencia 4.7kΩ
- ✅ Cable USB

### 2. Software Necesario
**Opción A (Recomendada):** Descargar **Thonny** → https://thonny.org/  
**Opción B (Alternativa):** Usar Arduino IDE

### 3. Conexiones
```
DS18B20 Pin 1 (GND) ───── GND del ESP
DS18B20 Pin 2 (DQ)  ───── GPIO4 del ESP (+ resistencia pull-up)
DS18B20 Pin 3 (VCC) ───── 3.3V del ESP
```

### 4. Cargar Código

#### Con Thonny (Más fácil ⭐):
1. Conectar ESP32 via USB
2. En Thonny: **Tools → Options → Interpreter → MicroPython (ESP32)**
3. Clic **"Install or update MicroPython"** (esperar 5-10 min)
4. **File → New**
5. Copiar código de [README.md](README.md#código-de-ejemplo)
6. **File → Save as → MicroPython device → main.py**
7. Presionar **Run** (F5)

#### Con Arduino IDE:
1. Copiar código de `ejemplos/basico.cpp`
2. Abrirlo en Arduino IDE
3. Conectar ESP via USB
4. Tools → Port → Seleccionar puerto
5. Sketch → Upload

### 5. Ver Resultados

Con **Thonny:** Resultados en la **consola inferior**  
Con **Arduino IDE:** **Tools → Serial Monitor** (velocidad: 115200)

Deberías ver:
```
Sensores encontrados: 1
Temperatura: 22.50 °C
```

---

## 📚 Documentación Completa

| Archivo | Descripción | Para Quién |
|---------|-------------|-----------|
| **README.md** | Guía completa y detallada | Todos (LEER PRIMERO) |
| **INSTALACION.md** | Instalar Thonny o Arduino IDE | Principiantes |
| **ESQUEMA_CONEXION.md** | Diagramas y esquemas de conexión | Todos |
| **TROUBLESHOOTING.md** | Solución de problemas | Si algo no funciona |
| **ejemplos/basico.cpp** | Código Arduino más simple | Para Arduino IDE |
| **ejemplos/multiples_sensores.cpp** | Leer varios sensores | Arduino IDE |
| **ejemplos/datalogging.cpp** | Guardar datos en memoria | Arduino IDE |
| **ejemplos/mqtt_wifi.cpp** | Conectar a WiFi y MQTT | Arduino IDE |

---

## 🎯 Guía de Uso por Nivel

### Principiante (Nunca programé microcontroladores)

```
1. INICIO_RAPIDO.md ← Este archivo (5 min)
   ↓
2. INSTALACION.md → Instalar Thonny (15 min)
   ↓
3. ESQUEMA_CONEXION.md ← Hacer conexiones (10 min)
   ↓
4. README.md → Cargar código en Thonny (5 min)
   ↓
5. ¡Funcionando! 🎉
```

### Intermedio (Ya conoces Python o Arduino)

```
1. INSTALACION.md → Elegir Thonny o Arduino IDE
   ↓
2. ESQUEMA_CONEXION.md ← Conexiones
   ↓
3. README.md → Ejemplos
   ↓
4. Cargar y experimentar
```

### Avanzado (Proyecto WiFi/Cloud/MQTT)

```
1. INSTALACION.md → Arduino IDE (necesario para WiFi)
   ↓
2. README.md → Casos de Uso
   ↓
3. ejemplos/mqtt_wifi.cpp
   ↓
4. Integración con tu sistema
```

---

## ⚠️ Checklist Antes de Empezar

- [ ] Arduino IDE instalado
- [ ] Soporte ESP32 agregado
- [ ] Librerías OneWire y DallasTemperature instaladas
- [ ] Cable USB conectado
- [ ] Resistencia 4.7kΩ a mano
- [ ] Sensor DS18B20 funcionando

**¿No lo has hecho?** → Ve a [INSTALACION.md](INSTALACION.md)

---

## 🐛 Algo No Funciona

| Síntoma | Solución |
|---------|----------|
| "0 sensores detectados" | [TROUBLESHOOTING.md](TROUBLESHOOTING.md#1-el-serial-monitor-muestra-0-sensores-detectados) |
| Muestra "85°C" | [TROUBLESHOOTING.md](TROUBLESHOOTING.md#2-el-serial-muestra-85c-constantemente) |
| Lecturas erráticas | [TROUBLESHOOTING.md](TROUBLESHOOTING.md#3-lecturas-inconsistentes-o-variaciones-grandes) |
| Puerto COM no aparece | [TROUBLESHOOTING.md](TROUBLESHOOTING.md#6-gpio-ocupado--pin-is-already-in-use) |

---

## 📋 Estructura del Proyecto

```
esp_ds18b20/
│
├── README.md                    # 📘 Guía completa (LEER PRIMERO)
├── INICIO_RAPIDO.md             # ⚡ Este archivo
├── INSTALACION.md               # 🔧 Instalación del software
├── ESQUEMA_CONEXION.md          # 🔗 Diagramas de conexión
├── TROUBLESHOOTING.md           # 🐛 Solución de problemas
│
└── ejemplos/
    ├── basico.cpp               # 👶 Nivel principiante
    ├── multiples_sensores.cpp   # 👨‍💼 Nivel intermedio
    ├── datalogging.cpp          # 👨‍💻 Guardar datos
    └── mqtt_wifi.cpp            # 🚀 Nivel avanzado (WiFi)
```

---

## 💡 Ejemplos Rápidos

### Leer Temperatura (3 líneas)

```cpp
sensors.requestTemperatures();
float temp = sensors.getTempCByIndex(0);
Serial.println(temp);
```

### Validar Lectura

```cpp
if (temp != DEVICE_DISCONNECTED_C && temp > -50 && temp < 125) {
  Serial.println("✓ Lectura válida");
}
```

### Usar Múltiples Sensores

```cpp
for (int i = 0; i < sensors.getDeviceCount(); i++) {
  float temp = sensors.getTempCByIndex(i);
  Serial.print("Sensor ");
  Serial.print(i);
  Serial.print(": ");
  Serial.println(temp);
}
```

---

## 🔗 Enlaces Útiles

- **Arduino IDE:** https://www.arduino.cc/en/software
- **DS18B20 Datasheet:** https://www.maxim-integrated.com/en/products/sensors/DS18B20
- **Librería DallasTemperature:** https://github.com/milesburton/Arduino-Temperature-Control-Library
- **ESP32 Docs:** https://docs.espressif.com/projects/esp-idf/en/latest/esp32/

---

## ❓ Preguntas Frecuentes

**P: ¿Qué ESP debo usar?**  
R: ESP32 es más potente. ESP8266 es más barato. Ambos funcionan con DS18B20.

**P: ¿Puedo usar 5V en lugar de 3.3V?**  
R: No, dañarás el ESP. Usa siempre 3.3V.

**P: ¿Necesito la resistencia pull-up?**  
R: Sí, es crítica. Sin ella, el protocolo 1-Wire no funciona.

**P: ¿Cuántos sensores puedo conectar?**  
R: Teóricamente ilimitados en el mismo GPIO (daisy chain).

**P: ¿Qué tan rápido puedo leer?**  
R: Mínimo 750ms (depende de resolución del sensor).

---

## 🎓 Próximos Pasos

Después de que todo funcione:

1. **Conectar a WiFi** → `ejemplos/mqtt_wifi.cpp`
2. **Guardar histórico** → `ejemplos/datalogging.cpp`
3. **Dashboard web** → Integrar con Home Assistant o similar
4. **Alertas** → Notificaciones cuando T < X o T > Y

---

## 📞 Soporte

- Primero: [TROUBLESHOOTING.md](TROUBLESHOOTING.md)
- Luego: [Arduino Forum](https://forum.arduino.cc/)
- Comunidad: [GitHub Discussions](https://github.com/esp8266/Arduino/discussions)

---

**¡Listo para empezar? → Lee [README.md](README.md) ahora** 🚀
