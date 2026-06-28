# Solución de Problemas - DS18B20 en ESP

## Diagnóstico Rápido

### 1. En Thonny: "0 sensores detectados"

**Causas Comunes:**
- ❌ Resistencia pull-up de 4.7kΩ faltante o incorrecta
- ❌ Cable GPIO desconectado
- ❌ GPIO incorrecto (debería ser GPIO4)
- ❌ Sensor defectuoso

**Solución en REPL (Thonny Shell):**

```python
# Paso 1: Verificar resistencia entre GPIO4 y 3.3V
# Paso 2: Ejecutar en la consola de Thonny:

from machine import Pin
from onewire import OneWire

pin = Pin(4, Pin.IN)
onewire = OneWire(pin)

print("Buscando sensores...")
addrs = onewire.scan()
print(f"Sensores: {len(addrs)}")

if len(addrs) == 0:
    print("PROBLEMA: No hay dispositivos en el bus 1-Wire")
    print("Verificar:")
    print("1. Resistencia 4.7kΩ entre GPIO4 y 3.3V")
    print("2. Cable de datos conectado")
    print("3. GPIO4 especificado correctamente")
else:
    for i, addr in enumerate(addrs):
        addr_str = ':'.join(f'{b:02x}' for b in addr)
        print(f"Sensor {i} encontrado: {addr_str}")
```

**Checklist:**
- [ ] Multímetro mide ~2.5-3.0V entre GPIO4 y GND (con pull-up)
- [ ] Resistencia es exactamente 4.7kΩ
- [ ] Cable conectado a GPIO4 del ESP
- [ ] Voltaje en VCC del sensor es 3.3V (no 5V)

---

### 2. Muestra "85°C" Constantemente

**Causa:** El sensor envía valor por defecto (no responde correctamente)

```python
# Solución: Aumentar tiempo de espera

from machine import Pin
from onewire import OneWire
from ds18x20 import DS18X20
import time

pin = Pin(4, Pin.IN)
onewire = OneWire(pin)
sensor = DS18X20(onewire)
addrs = onewire.scan()

while True:
    # Solicitar conversión
    sensor.convert_temp()
    
    # Esperar más tiempo para conversión
    time.sleep(1)  # 1 segundo en lugar de 750ms
    
    if len(addrs) > 0:
        temp = sensor.read_temp(addrs[0])
        print(f"Temperatura: {temp}°C")
    
    time.sleep(2)
```

---

### 3. Lecturas Inconsistentes

**Síntomas:**
- Temperatura salta entre 20°C y 85°C
- Lecturas correctas pero con mucho ruido
- Funciona a veces, a veces no

**Soluciones:**

```python
# Opción 1: Validar lectura

def read_temp_safe():
    try:
        temp = sensor.read_temp(addrs[0])
        
        # Verificar rango válido
        if temp is None or temp < -50 or temp > 125:
            return None
        
        return temp
    except:
        return None

# Opción 2: Promediar múltiples lecturas

def get_average_temp(num_readings=5):
    temps = []
    
    for _ in range(num_readings):
        sensor.convert_temp()
        time.sleep_ms(750)
        
        temp = sensor.read_temp(addrs[0])
        if temp is not None:
            temps.append(temp)
        
        time.sleep(500)
    
    if len(temps) == 0:
        return None
    
    return sum(temps) / len(temps)

# Opción 3: Usar cable apantallado
# - Alejar del cable de alimentación
# - Alejarse de fuentes de interferencia (WiFi, motores)
```
---

### 4. Latencia: Cada lectura tarda 750ms

**Explicación:** Es normal, es el tiempo de conversión de temperatura

```python
# Tiempo de conversión según resolución del DS18B20:
# 9 bits:   93.75 ms
# 10 bits: 187.5 ms
# 11 bits: 375 ms
# 12 bits: 750 ms (default)

# Con MicroPython:
from machine import Pin
from onewire import OneWire
from ds18x20 import DS18X20
import time

pin = Pin(4, Pin.IN)
onewire = OneWire(pin)
sensor = DS18X20(onewire)
addrs = onewire.scan()

# Para reducir latencia, esperar menos:
while True:
    sensor.convert_temp()
    time.sleep_ms(100)  # Tiempo mínimo, puede no ser suficiente
    
    # Mejor: esperar el tiempo necesario
    if len(addrs) > 0:
        temp = sensor.read_temp(addrs[0])
        print(f"Temperatura: {temp}°C")
    
    time.sleep(1)
```

---

### 5. Conexión WiFi/MQTT No Funciona

**Problema:** No se conecta a WiFi o MQTT falla

```python
# Verificar WiFi en REPL:
import network

wlan = network.WLAN(network.STA_IF)
wlan.active(True)
wlan.connect("SSID", "PASSWORD")

# Esperar conexión
import time
timeout = 20
while not wlan.isconnected() and timeout > 0:
    print("Conectando...", wlan.status())
    time.sleep(1)
    timeout -= 1

print(f"Conectado: {wlan.isconnected()}")
print(f"IP: {wlan.ifconfig()[0]}")
```

**Soluciones:**
1. Verificar credenciales WiFi (SSID y PASSWORD)
2. Verificar que broker MQTT está corriendo
3. Instalar librería MQTT: `import mip; mip.install('umqtt.simple')`
4. Verificar dirección IP del broker

---
---

### 6. GPIO Ocupado / "Pin Already in Use"

**Causa:** Otro componente usa el mismo GPIO

```python
# Solución: Cambiar a un GPIO diferente en MicroPython

# ESP32 pines seguros para 1-Wire:
pin = Pin(4, Pin.IN)   # GPIO4 (recomendado)
# pin = Pin(5, Pin.IN)   # GPIO5
# pin = Pin(12, Pin.IN)  # GPIO12
# pin = Pin(14, Pin.IN)  # GPIO14
# pin = Pin(21, Pin.IN)  # GPIO21
# pin = Pin(22, Pin.IN)  # GPIO22

# ESP8266 pines seguros:
# pin = Pin(4, Pin.IN)   # D2
# pin = Pin(5, Pin.IN)   # D1
# pin = Pin(0, Pin.IN)   # D3
```

---

### 7. Sensor Defectuoso

**Señales de Alarma:**
- Temperatura siempre igual (ej: 85°C o 0°C)
- No responde a cambios de temperatura
- Error de CRC constante

**Test en REPL:**

```python
# Test 1: ¿El bus tiene poder?
print("Test 1: Voltaje en el sensor")
print("Medir 3.3V entre VCC y GND con multímetro")

# Test 2: ¿Responde el sensor?
print("\nTest 2: Escanear bus")
from machine import Pin
from onewire import OneWire

pin = Pin(4, Pin.IN)
onewire = OneWire(pin)
addrs = onewire.scan()

print(f"Sensores encontrados: {len(addrs)}")
for addr in addrs:
    print(f"  Dirección: {':'.join(f'{b:02x}' for b in addr)}")

# Test 3: ¿Cambia la temperatura?
print("\nTest 3: Aplicar calor al sensor...")
from ds18x20 import DS18X20
import time

sensor = DS18X20(onewire)

for i in range(10):
    sensor.convert_temp()
    time.sleep(1)
    
    if len(addrs) > 0:
        temp = sensor.read_temp(addrs[0])
        print(f"  {i}: {temp}°C")
```

**Resultado esperado:** La temperatura debe cambiar cuando apliques calor.  
**Si no cambia:** Posiblemente el sensor esté defectuoso → Reemplazar

---
---

## Checklist de Depuración Completo (Thonny)

```
ANTES DE CARGAR CÓDIGO:
[ ] Revisar conexiones físicas
[ ] Multímetro: GND entre ESP y DS18B20
[ ] Multímetro: 3.3V en VCC del sensor
[ ] Resistencia 4.7kΩ presente entre GPIO4 y 3.3V

CONFIGURAR THONNY:
[ ] MicroPython instalado (Tools → Options → Interpreter)
[ ] Puerto COM detectado automáticamente
[ ] ESP32 conectado via USB

CARGAR CÓDIGO:
[ ] Crear archivo main.py con código
[ ] File → Save as → MicroPython device → main.py
[ ] Ver mensaje "File saved to MicroPython device"

DESPUÉS DE CARGAR:
[ ] Ver consola (Shell) en Thonny
[ ] Ver "Sensores encontrados: 1"

PRUEBA DE FUNCIONAMIENTO:
[ ] Lectura cambia cada 2-3 segundos
[ ] Valores entre -10°C y 40°C (ambiente)
[ ] Aplicar calor: temperatura sube
[ ] Aplicar hielo: temperatura baja
```

---

## Recursos y Documentación

### Documentación Oficial
- [Datasheet DS18B20](https://www.maxim-integrated.com/en/products/sensors/DS18B20)
- [MicroPython Documentación](https://docs.micropython.org/)
- [Protocolo 1-Wire](https://www.maximintegrated.com/en/design/technical-documents/tutorials/1/1wire-tutorial)
- [Thonny IDE](https://thonny.org/)

### Librerías MicroPython
- [OneWire Library](https://github.com/micropython/micropython-lib/tree/master/micropython/drivers/onewire)
- [DS18X20 Library](https://github.com/micropython/micropython-lib/tree/master/micropython/drivers/ds18x20)
- [MQTT Library](https://github.com/micropython/micropython-lib/tree/master/umqtt.simple)

### Comunidades
- [MicroPython Forum](https://forum.micropython.org/)
- [ESP32 Community](https://esp32.com/)
- [Thonny GitHub Discussions](https://github.com/thonny/thonny/discussions)

### Herramientas Útiles
- [Thonny IDE](https://thonny.org/)
- [Multímetro digital](https://www.amazon.com/s?k=digital+multimeter)
- [Mosquitto MQTT Broker](https://mosquitto.org/)

