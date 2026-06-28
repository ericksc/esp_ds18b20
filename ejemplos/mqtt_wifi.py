# mqtt_wifi.py - Conectar a WiFi y enviar datos por MQTT
# Nivel: Avanzado

from machine import Pin
from onewire import OneWire
from ds18x20 import DS18X20
import network
import time
from umqtt.simple import MQTTClient

# Configuración WiFi
SSID = "TU_SSID"
PASSWORD = "TU_PASSWORD"

# Configuración MQTT
MQTT_SERVER = "192.168.1.100"  # IP del broker MQTT (ej: Mosquitto)
MQTT_PORT = 1883
MQTT_USER = "usuario"
MQTT_PASS = "password"
MQTT_TOPIC = "casa/temperatura/sala"
CLIENT_ID = "ESP32_Temp"

# Configurar sensor
pin = Pin(4, Pin.IN)
onewire = OneWire(pin)
sensor = DS18X20(onewire)
addrs = onewire.scan()

print(f"Sensores encontrados: {len(addrs)}")

# ===== FUNCIONES =====

def connect_wifi():
    """Conectar a WiFi"""
    print("\n🌐 Conectando a WiFi...")
    wlan = network.WLAN(network.STA_IF)
    wlan.active(True)
    
    if not wlan.isconnected():
        print(f"Conectando a {SSID}...")
        wlan.connect(SSID, PASSWORD)
        
        timeout = 20
        while not wlan.isconnected() and timeout > 0:
            print(".", end="")
            time.sleep(1)
            timeout -= 1
    
    if wlan.isconnected():
        print("\n✓ WiFi conectado")
        print(f"IP: {wlan.ifconfig()[0]}")
        return True
    else:
        print("\n✗ Falló conexión WiFi")
        return False

def connect_mqtt():
    """Conectar a broker MQTT"""
    print("📡 Conectando a MQTT...")
    try:
        client = MQTTClient(CLIENT_ID, MQTT_SERVER, port=MQTT_PORT, user=MQTT_USER, password=MQTT_PASS)
        client.connect()
        print("✓ MQTT conectado")
        
        # Publicar estado
        client.publish(b"casa/estado", b"Sensor de temperatura conectado")
        
        return client
    except Exception as e:
        print(f"✗ Error MQTT: {e}")
        return None

def publish_temperature(client, temp):
    """Publicar temperatura en MQTT"""
    try:
        # Convertir a string
        temp_str = f"{temp:.2f}"
        
        # Publicar
        client.publish(MQTT_TOPIC.encode(), temp_str.encode())
        print(f"📊 Publicado: {MQTT_TOPIC} = {temp_str}°C")
        
        return True
    except Exception as e:
        print(f"✗ Error al publicar: {e}")
        return False

# ===== PROGRAMA PRINCIPAL =====

print("=== MONITOR DE TEMPERATURA CON MQTT ===\n")

# Conectar WiFi
if not connect_wifi():
    print("No se pudo conectar a WiFi. Abortando.")
    import sys
    sys.exit()

# Conectar MQTT
mqtt_client = connect_mqtt()
if not mqtt_client:
    print("No se pudo conectar a MQTT. Abortando.")
    import sys
    sys.exit()

print("\n🚀 Iniciando monitoreo...\n")

last_publish = time.time()
PUBLISH_INTERVAL = 10  # Publicar cada 10 segundos

try:
    while True:
        # Leer temperatura
        sensor.convert_temp()
        time.sleep_ms(750)
        
        if len(addrs) > 0:
            temp = sensor.read_temp(addrs[0])
            
            if temp is not None:
                print(f"🌡️  Temperatura: {temp}°C")
                
                # Publicar cada PUBLISH_INTERVAL segundos
                now = time.time()
                if now - last_publish >= PUBLISH_INTERVAL:
                    if publish_temperature(mqtt_client, temp):
                        last_publish = now
                    else:
                        # Reconectar si falla
                        print("Intentando reconectar MQTT...")
                        mqtt_client = connect_mqtt()
        
        time.sleep(2)

except KeyboardInterrupt:
    print("\n\n✋ Desconectando...")
    if mqtt_client:
        mqtt_client.publish(b"casa/estado", b"Sensor desconectado")
        mqtt_client.disconnect()
    print("✓ Programa finalizado")
