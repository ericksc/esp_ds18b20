# Instalación del Ambiente - Guía Paso a Paso

Tienes **2 opciones** para programar el ESP32/ESP8266 con DS18B20:
- **Opción A: Thonny (Recomendado - Más fácil)** ⭐
- **Opción B: Arduino IDE (Más tradicional)**

---

## 📌 Opción A: Usando Thonny (RECOMENDADO)

Thonny es un IDE Python muy simple, perfecto para principiantes.

### 1. Descargar e Instalar Thonny

#### Windows

1. Visitar: https://thonny.org/
2. Descargar **"Windows Installer"**
3. Ejecutar el instalador `.exe`
4. Seguir asistente (Next → Next → Finish)
5. ¡Listo! Thonny está instalado

**Ubicación:** `C:\Users\[TuUsuario]\AppData\Local\Programs\Thonny`

#### macOS / Linux

```bash
# macOS con Homebrew
brew install thonny

# Linux (Ubuntu/Debian)
sudo apt-get install thonny

# O descargar desde: https://thonny.org/
```

### 2. Configurar ESP32/ESP8266 en Thonny

1. **Abrir Thonny**
2. Ir a **Tools → Options** (Ctrl+,)
3. Seleccionar pestaña **"Interpreter"**
4. En "Which kind of interpreter" elegir:
   - **MicroPython (ESP32)** o
   - **MicroPython (ESP8266)**
5. Hacer clic **"Install or update MicroPython"**

### 3. Instalar MicroPython en ESP32

1. En el diálogo de instalación:
   - Seleccionar dispositivo: **ESP32** (o ESP8266)
   - Hacer clic **"Install MicroPython"**
   - Esperar a que termine (5-10 minutos)
2. Una vez finalizado, hacer clic **"Close"**

### 4. Verificar Conexión

1. Conectar ESP32 via USB
2. En Thonny debería mostrar puerto automáticamente
3. Si no, ir a **Tools → Options → Interpreter**
4. Seleccionar puerto COM correcto

### 5. Primer Programa en Thonny

```python
# main.py - Guardarlo en ESP32

from machine import Pin
import time

# Configurar LED en GPIO2
led = Pin(2, Pin.OUT)

while True:
    led.on()
    print("LED encendido")
    time.sleep(1)
    
    led.off()
    print("LED apagado")
    time.sleep(1)
```

**Pasos:**
1. Copiar código anterior
2. En Thonny: **File → New**
3. Pegar código
4. **File → Save as...**
5. Seleccionar **"MicroPython device"**
6. Guardar como **"main.py"**
7. Hacer clic **"Run"** (o F5)

### 🎯 Ventajas de Thonny

✅ Interfaz muy simple  
✅ No requiere Arduino IDE  
✅ Instalación de MicroPython automática  
✅ Depuración visual  
✅ Repl interactivo  
✅ Perfecto para principiantes  

---

## 🔌 Para Este Proyecto: Librerías en Thonny

Las librerías **OneWire** y **DallasTemperature** ya vienen incluidas en MicroPython.

**Si necesitas instalarlas manualmente:**

```python
# En la consola de Thonny (REPL)

import mip
mip.install('onewire')
mip.install('ds18x20')
```

---

## 📌 Opción B: Usando Arduino IDE (Alternativa)

Si prefieres Arduino IDE tradicional:

### 1. Descargar e Instalar Arduino IDE

#### Windows

1. Visitar https://www.arduino.cc/en/software
2. Descargar **"Windows Installer"**
3. Ejecutar el instalador
4. Completar instalación (ubicación por defecto: `C:\Program Files\Arduino`)

### 2. Agregar Soporte para ESP32

1. Abrir **Arduino IDE**
2. Ir a **File → Preferences**
3. En "Additional Board Manager URLs" pegar:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Hacer clic OK
5. Ir a **Tools → Board → Boards Manager**
6. Buscar y instalar **ESP32** por Espressif Systems

### 3. Agregar Soporte para ESP8266

1. **File → Preferences**
2. En "Additional Board Manager URLs" pegar:
   ```
   http://arduino.esp8266.com/stable/package_esp8266com_index.json
   ```
3. **Tools → Board → Boards Manager**
4. Buscar e instalar **ESP8266** por ESP8266 Community

### 4. Instalar Librerías

**OneWire:**
1. **Sketch → Include Library → Manage Libraries**
2. Buscar: "OneWire"
3. Instalar versión de **Jim Studt**

**DallasTemperature:**
1. En **Manage Libraries**
2. Buscar: "DallasTemperature"
3. Instalar por **Miles Burton, Tim Newsome, Guido Fanin**

### 5. Configurar Puerto y Placa

**Para ESP32:**
```
Tools → Board → ESP32 Arduino → ESP32 Dev Module
Tools → Port → COM3 (o tu puerto)
Tools → Upload Speed → 115200
```

**Para ESP8266:**
```
Tools → Board → NodeMCU 1.0 (ESP-12E Module)
Tools → Port → COM3 (o tu puerto)
Tools → Upload Speed → 115200
```

### 6. Instalar Driver CH340 (Si es necesario)

Si el puerto COM no aparece:
1. Descargar: https://wiki.wch-ic.com/wiki/CH340
2. Ejecutar instalador
3. Reiniciar ordenador


## Configuración Recomendada

### Carpeta de Proyectos (Thonny)
```
C:\Users\[TuUsuario]\Documents\Thonny Projects\
├── ds18b20_basico
├── ds18b20_multiples
└── ds18b20_datalogging
```

### Carpeta de Proyectos (Arduino IDE)
```
C:\Users\[TuUsuario]\Documents\Arduino\
├── libraries\              # Librerías instaladas
├── sketches\               # Tus proyectos
│   ├── DS18B20_Basico
│   ├── DS18B20_Avanzado
│   └── DS18B20_MQTT
└── hardware\               # Drivers de placas
```

### Preferencias Thonny Útiles

**Tools → Options:**
- Font size: 12-14
- Theme: "Dark" o "Light" (preferencia)
- Autosave: ✓ (activado)
- Show line numbers: ✓

---

## Verificar Instalación

### Test Thonny

1. Conectar ESP32 via USB
2. En Thonny, ir a **Tools → Options → Interpreter**
3. Debe mostrar puerto detectado automáticamente
4. En Shell escribir:
   ```python
   print("ESP32 funcionando con MicroPython!")
   ```
5. Presionar Enter → Debe imprimir el mensaje

### Test Arduino IDE

1. Conectar ESP32 via USB
2. **Sketch → Verify** (verifica código)
3. **Sketch → Upload** (carga el código)
4. **Tools → Serial Monitor** (ver salida)
5. Debe mostrar: "ESP32 Funcionando!"

---

## Próximos Pasos

✅ Thonny instalado y configurado  
✅ MicroPython en el ESP32  
✅ Puerto COM detectado  

**Ahora estás listo para:**
1. Ver [ESQUEMA_CONEXION.md](ESQUEMA_CONEXION.md) → Hacer conexiones
2. Ver [ejemplos/basico.cpp](../ejemplos/basico.cpp) → Usar el código
3. Ver [README.md](../README.md) → Aprender más

---

## Diferencias: Thonny vs Arduino IDE

| Aspecto | Thonny | Arduino IDE |
|--------|--------|------------|
| **Dificultad** | ⭐ Muy fácil | ⭐⭐⭐ Intermedio |
| **Lenguaje** | Python (MicroPython) | C/C++ |
| **Instalación** | Automática | Manual |
| **Curva aprendizaje** | Rápida | Media |
| **Recomendado para** | Principiantes | Expertos |

---

## 🎓 Recomendación Final

**Para este proyecto:** Usa **Thonny** ⭐

Razones:
- ✅ Instalación más sencilla
- ✅ Menos configuración necesaria
- ✅ Interfaz más intuitiva
- ✅ Perfecto para sensores como DS18B20
- ✅ Muy popular en comunidades ESP32

**Si ya sabes C/C++:** Puedes usar Arduino IDE

---

**Última actualización:** 28 de Junio, 2026  
**Versión:** 2.0 (Actualizado a Thonny)

