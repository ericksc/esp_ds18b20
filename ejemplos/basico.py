# main.py - Lectura básica de temperatura con DS18B20
# Nivel: Principiante

from machine import Pin
from onewire import OneWire
from ds18x20 import DS18X20
import time

# Configurar GPIO4 para el sensor
pin = Pin(4, Pin.IN)
onewire = OneWire(pin)

# Crear instancia del sensor
sensor = DS18X20(onewire)

# Encontrar direcciones de sensores conectados
addrs = onewire.scan()
print(f"\nSensores encontrados: {len(addrs)}")

if len(addrs) == 0:
    print("ERROR: No se detectó el sensor DS18B20")
    print("Verifica las conexiones y la resistencia pull-up de 4.7kΩ")

while True:
    try:
        # Solicitar lectura de temperatura
        sensor.convert_temp()
        time.sleep_ms(750)  # Esperar conversión
        
        # Leer temperatura del primer sensor
        if len(addrs) > 0:
            temp = sensor.read_temp(addrs[0])
            
            if temp != -999:  # Verificar lectura válida
                print(f"Temperatura: {temp}°C")
            else:
                print("Error: Sensor desconectado")
        
        time.sleep(2)  # Esperar antes de siguiente lectura
        
    except Exception as e:
        print(f"Error: {e}")
        time.sleep(1)
