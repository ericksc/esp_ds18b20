# multiples_sensores.py - Leer múltiples sensores DS18B20
# Nivel: Intermedio

from machine import Pin
from onewire import OneWire
from ds18x20 import DS18X20
import time

# Configurar GPIO4 para el sensor
pin = Pin(4, Pin.IN)
onewire = OneWire(pin)

# Crear instancia del sensor
sensor = DS18X20(onewire)

# Encontrar todos los sensores
addrs = onewire.scan()
print(f"\n=== LECTURA DE MÚLTIPLES SENSORES DS18B20 ===\n")
print(f"Sensores detectados: {len(addrs)}")

if len(addrs) == 0:
    print("ERROR: No hay sensores detectados")
else:
    # Mostrar direcciones de sensores
    for i, addr in enumerate(addrs):
        addr_str = ':'.join(f'{b:02x}' for b in addr)
        print(f"Sensor {i}: {addr_str}")

print("\n=== INICIANDO LECTURAS ===\n")

while True:
    try:
        # Solicitar conversión de temperatura
        sensor.convert_temp()
        time.sleep_ms(750)  # Esperar conversión
        
        # Mostrar timestamp
        print(f"Timestamp: {time.ticks_ms()} ms")
        
        # Leer cada sensor
        for i, addr in enumerate(addrs):
            temp = sensor.read_temp(addr)
            
            if temp is not None:
                # Convertir de Celsius a Fahrenheit
                temp_f = (temp * 9/5) + 32
                print(f"Sensor {i}: {temp}°C ({temp_f:.1f}°F)")
            else:
                print(f"Sensor {i}: ERROR - No responde")
        
        print("---")
        time.sleep(3)
        
    except Exception as e:
        print(f"Error: {e}")
        time.sleep(1)
