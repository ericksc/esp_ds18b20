# 🖼️ Galería de Imágenes - DS18B20 en ESP

## 📌 Nota Importante

**Diagramas convertidos a Mermaid:**  
Algunos diagramas han sido convertidos a **Mermaid** (mejor visualización):
- ✅ Diagrama de componentes (README.md)
- ✅ Conexión física (README.md)  
- ✅ Diagrama físico completo (ESQUEMA_CONEXION.md)
- ✅ Pasos de conexión (ESQUEMA_CONEXION.md)
- ✅ Múltiples sensores (ESQUEMA_CONEXION.md)

Ver [CONVERSIONES_MERMAID.md](CONVERSIONES_MERMAID.md) para detalles.

---

```
esp_ds18b20/
└── images/
    ├── conexion_ds18b20.jpg              # Foto física de conexión
    ├── esquema_fritzing.png              # Diagrama Fritzing
    ├── pinout_esp32.jpg                  # Distribución de pines ESP32
    ├── pinout_esp8266.jpg                # Distribución de pines ESP8266
    ├── ds18b20_pinout.jpg                # Pines del sensor DS18B20
    ├── arduino_ide_screenshot.png        # Pantalla Arduino IDE
    ├── serial_monitor_output.png         # Salida en Serial Monitor
    ├── resistor_pullup.jpg               # Resistencia 4.7k Ω
    └── circuito_completo.jpg             # Montaje completo
```

## Dónde Descargar Imágenes de Referencia

### 1. Datasheet y Pinouts

**DS18B20 Pinout:**
- Buscar: "DS18B20 pinout" en Google Images
- Fuente oficial: https://www.maxim-integrated.com/en/products/sensors/DS18B20

**ESP32 Pinout:**
- Buscar: "ESP32 Dev Module pinout"
- Fuente: https://docs.espressif.com/projects/esp-idf/en/latest/esp32/

**ESP8266 Pinout:**
- Buscar: "ESP8266 NodeMCU pinout"
- Fuente: https://github.com/nodemcu/nodemcu-devkit

### 2. Esquemas de Conexión

**Fritzing Diagrams** (herramienta gratuita para crear esquemas):
- Descargar desde: https://fritzing.org/
- Buscar: "DS18B20 ESP32 Fritzing" en su comunidad

**Diagramas Prehechos:**
- GitHub: Buscar "DS18B20 ESP32 circuit diagram"
- Reddit: r/esp32, r/arduino

### 3. Fotos de Montaje Real

**Protoboard Setup:**
```
Componentes necesarios en foto:
- ESP32 Dev Board
- DS18B20 sensor (con encapsulado TO-92)
- Protoboard de 400 puntos
- Resistencia 4.7kΩ (bandas: amarillo-violeta-rojo)
- Cables de conexión (negro, rojo, amarillo/naranja)
- Multímetro (mostrar lecturas de voltaje)
```

### 4. Pantallazos Arduino IDE

**Pasos a capturar:**
1. Board Manager con ESP32 instalado
2. Selección de Tools (Port, Board, Speed)
3. Serial Monitor mostrando lecturas
4. Código en editor

## Crear Imágenes Propias

### Opción 1: Usar Fritzing (Gratis)

```
1. Descargar Fritzing desde https://fritzing.org/
2. New → Breadboard view
3. Agregar componentes:
   - ESP32
   - DS18B20
   - Resistencia 4.7kΩ
   - Cables
4. Conectar según esquema
5. Exportar como PNG/SVG
```

### Opción 2: Usar TinkerCAD (Gratis, Online)

```
1. Ir a https://www.tinkercad.com/
2. Crear cuenta gratis
3. Nuevo Circuits project
4. Buscar componentes (ESP32, DS18B20)
5. Hacer conexiones
6. Exportar diagrama
```

### Opción 3: Usar Canva (Gratis)

```
1. Ir a https://www.canva.com/
2. Crear diagrama
3. Usar template o blanco
4. Dibujar conexiones
5. Descargar como imagen
```

## Descripción de Imágenes Esperadas

### 1. **conexion_ds18b20.jpg** - Conexión Física
```
Contenido:
- ESP32 conectado a protoboard
- DS18B20 en protoboard
- Resistencia visible entre GPIO4 y 3.3V
- Cables de colores (Negro GND, Rojo 3.3V, Amarillo datos)
- Fondo claro, iluminación buena
```

### 2. **esquema_fritzing.png** - Diagrama Esquemático
```
Contenido:
- Representación de ESP32
- Representación de DS18B20
- Conexiones claramente etiquetadas
- Resistencia pull-up visible
- Leyenda con valores
```

### 3. **pinout_esp32.jpg** - Mapa de Pines
```
Contenido:
- Distribución de 38 pines
- GPIO4 destacado/marcado
- Pines GND y 3.3V resaltados
- Tabla lateral con funciones
```

### 4. **ds18b20_pinout.jpg** - Pines del Sensor
```
Contenido:
- Vista del sensor en encapsulado TO-92
- Pin 1: GND
- Pin 2: DQ (Data)
- Pin 3: VCC
- Voltajes indicados
```

### 5. **arduino_ide_screenshot.png** - Configuración IDE
```
Contenido:
- Arduino IDE abierto
- Code loaded
- Tools → Board → ESP32
- Tools → Port → COM3
- Upload Speed → 115200
```

### 6. **serial_monitor_output.png** - Salida Serial
```
Contenido:
- Serial Monitor abierto
- Salida mostrando:
  "Sensores encontrados: 1"
  "Temperatura: 22.50 °C"
- Velocidad: 115200 baud
```

## Cómo Agregar Imágenes al README

En Markdown:

```markdown
### Conexión Física

![Conexión DS18B20 con ESP32](./images/conexion_ds18b20.jpg)

*Figura 1: Montaje completo del sensor en protoboard*
```

## Referencias de Imágenes Externas

Si no quieres crear las tuyas, puedes linkar a:

```markdown
![DS18B20 Datasheet](https://www.maxim-integrated.com/content/dam/images/products/dsweb/DS18B20.pdf)

![ESP32 Pinout](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/_images/esp32-devkitc-v4-pinout.png)
```

## Checklist de Imágenes Importantes

- [ ] **Pinout DS18B20** - Mostrar los 3 pines
- [ ] **Circuito Completo** - Foto real de montaje
- [ ] **Esquema Fritzing** - Diagrama profesional
- [ ] **Resistencia Pull-up** - Mostrar su ubicación
- [ ] **Arduino IDE Setup** - Cómo se ve configurado
- [ ] **Serial Output** - Resultados esperados
- [ ] **Componentes** - Todos los items necesarios

## Crear Galería HTML (Opcional)

```html
<!DOCTYPE html>
<html>
<head>
    <title>DS18B20 ESP32 Galería</title>
    <style>
        body { font-family: Arial; margin: 20px; }
        .gallery { display: grid; grid-template-columns: repeat(3, 1fr); gap: 20px; }
        .gallery img { width: 100%; border: 1px solid #ddd; padding: 5px; }
        .caption { text-align: center; margin-top: 10px; font-size: 12px; }
    </style>
</head>
<body>
    <h1>Galería de Imágenes - DS18B20 en ESP32</h1>
    <div class="gallery">
        <div>
            <img src="images/conexion_ds18b20.jpg" alt="Conexión">
            <div class="caption">Conexión Física Completa</div>
        </div>
        <div>
            <img src="images/esquema_fritzing.png" alt="Esquema">
            <div class="caption">Diagrama Esquemático</div>
        </div>
        <div>
            <img src="images/pinout_esp32.jpg" alt="ESP32 Pinout">
            <div class="caption">Distribución de Pines ESP32</div>
        </div>
    </div>
</body>
</html>
```

## Licencia de Imágenes

Si usas imágenes de terceros, incluir:

```
Créditos de Imágenes:
- Pinout ESP32: © Espressif Systems
- DS18B20 Datasheet: © Maxim Integrated
- Montaje en protoboard: Creación propia
```

---

**Nota:** Para agregar imágenes al proyecto:
1. Crear carpeta `images/` en la raíz
2. Guardar imágenes en formato JPG o PNG
3. Referenciar en README.md como `./images/nombre.jpg`
