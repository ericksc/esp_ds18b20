# datalogging.py - Guardar datos de temperatura en archivo
# Nivel: Intermedio

from machine import Pin
from onewire import OneWire
from ds18x20 import DS18X20
import time
import json

# Configurar GPIO4 para el sensor
pin = Pin(4, Pin.IN)
onewire = OneWire(pin)
sensor = DS18X20(onewire)

# Configuración
DATA_FILE = "temperatura.csv"
SAVE_INTERVAL = 60000  # Guardar cada 60 segundos (ms)
READ_INTERVAL = 2000   # Leer cada 2 segundos (ms)

# Variables para estadísticas
stats = {
    'max_temp': -273,
    'min_temp': 1000,
    'sum_temp': 0,
    'count': 0,
    'last_save': 0
}

# Encontrar sensores
addrs = onewire.scan()
print(f"Sensores encontrados: {len(addrs)}")

if len(addrs) == 0:
    print("ERROR: No hay sensores")

# Crear archivo si no existe
try:
    with open(DATA_FILE, 'r') as f:
        print(f"Usando archivo existente: {DATA_FILE}")
except:
    with open(DATA_FILE, 'w') as f:
        f.write("Timestamp_ms,Temperatura_C,Temperatura_F\n")
    print(f"Archivo creado: {DATA_FILE}")

last_read = time.ticks_ms()
last_save = time.ticks_ms()

print("\nIniciando datalogging...\n")

while True:
    try:
        now = time.ticks_ms()
        
        # Leer temperatura cada READ_INTERVAL
        if now - last_read >= READ_INTERVAL:
            sensor.convert_temp()
            time.sleep_ms(750)
            
            if len(addrs) > 0:
                temp = sensor.read_temp(addrs[0])
                
                if temp is not None:
                    temp_f = (temp * 9/5) + 32
                    
                    # Actualizar estadísticas
                    stats['max_temp'] = max(stats['max_temp'], temp)
                    stats['min_temp'] = min(stats['min_temp'], temp)
                    stats['sum_temp'] += temp
                    stats['count'] += 1
                    
                    print(f"T: {temp}°C | Promedios: Max={stats['max_temp']:.1f}°C Min={stats['min_temp']:.1f}°C")
                    
                    # Guardar a archivo cada SAVE_INTERVAL
                    if now - last_save >= SAVE_INTERVAL:
                        try:
                            with open(DATA_FILE, 'a') as f:
                                f.write(f"{now},{temp},{temp_f:.1f}\n")
                            print(f"💾 Datos guardados (Total: {stats['count']} lecturas)")
                            last_save = now
                        except Exception as e:
                            print(f"Error al guardar: {e}")
            
            last_read = now
        
        time.sleep_ms(100)
        
    except KeyboardInterrupt:
        print("\n\n=== ESTADÍSTICAS ===")
        print(f"Total de lecturas: {stats['count']}")
        if stats['count'] > 0:
            print(f"Temperatura Máxima: {stats['max_temp']:.1f}°C")
            print(f"Temperatura Mínima: {stats['min_temp']:.1f}°C")
            print(f"Temperatura Promedio: {stats['sum_temp']/stats['count']:.1f}°C")
        print(f"Archivo de datos: {DATA_FILE}")
        print("Datalogging detenido")
        break
        
    except Exception as e:
        print(f"Error: {e}")
        time.sleep(1)
