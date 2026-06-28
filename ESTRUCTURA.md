# 📂 Estructura del Proyecto

## Vista General

```
esp_ds18b20/
│
├── 📄 README.md                      ⭐ LEER PRIMERO - Guía completa
├── ⚡ INICIO_RAPIDO.md               5 minutos para empezar
├── 🔧 INSTALACION.md                 Instalar software y librerías
├── 🔗 ESQUEMA_CONEXION.md            Diagramas y conexiones
├── 🐛 TROUBLESHOOTING.md             Solucionar problemas
├── 🖼️ IMAGENES.md                    Guía de imágenes del proyecto
│
├── ejemplos/
│   ├── basico.cpp                   👶 Nivel principiante
│   ├── multiples_sensores.cpp       👨‍💼 Nivel intermedio
│   ├── datalogging.cpp              📊 Guardar datos en memoria
│   └── mqtt_wifi.cpp                🚀 Nivel avanzado (WiFi/MQTT)
│
└── images/                           (Crear esta carpeta con tus imágenes)
    ├── conexion_ds18b20.jpg
    ├── esquema_fritzing.png
    └── ...
```

## Guía de Lectura por Experiencia

### 🟢 Principiante (Sin experiencia con Arduino)

```
Semana 1: Instalación
├─ INSTALACION.md          → Instalar Arduino IDE
├─ ESQUEMA_CONEXION.md     → Entender las conexiones
└─ Hacer conexiones físicas

Semana 2: Primeras lecturas
├─ INICIO_RAPIDO.md        → Visión general
├─ ejemplos/basico.cpp     → Cargar código
├─ README.md (secciones 1-6) → Leer sobre el sensor
└─ Serial Monitor          → Ver temperaturas

Semana 3: Experimentar
├─ README.md (secciones 7-8) → Casos de uso
├─ ejemplos/multiples_sensores.cpp
└─ README.md (sección 13)  → Solución de problemas
```

### 🟡 Intermedio (Ya conoces Arduino)

```
Día 1: Setup rápido
├─ INICIO_RAPIDO.md        → 5 minutos de contexto
├─ ejemplos/basico.cpp     → Verificar que funciona
└─ README.md (referencias)

Día 2-3: Avanzar
├─ ejemplos/multiples_sensores.cpp
├─ ejemplos/datalogging.cpp
└─ README.md (Casos de Uso)
```

### 🔴 Avanzado (IoT / WiFi / Cloud)

```
Inicio directo:
├─ ESQUEMA_CONEXION.md     → Revisar conexiones
├─ ejemplos/mqtt_wifi.cpp  → Punto de partida
└─ Integrar con sistema existente
```

---

## Archivos por Propósito

### 📚 Documentación

| Archivo | Propósito | Tiempo |
|---------|-----------|--------|
| **README.md** | Referencia completa, teoría y ejemplos | 45-60 min |
| **INICIO_RAPIDO.md** | Get started en 5 minutos | 5 min |
| **INSTALACION.md** | Instalar todas las herramientas | 15-30 min |
| **ESQUEMA_CONEXION.md** | Entender cómo conectar | 10-15 min |
| **TROUBLESHOOTING.md** | Resolver problemas comunes | var. |
| **IMAGENES.md** | Guía de imágenes y referencias | 10 min |

### 💻 Código de Ejemplo

| Archivo | Nivel | Función | Librerías |
|---------|-------|---------|-----------|
| **basico.cpp** | 👶 Principiante | Leer 1 sensor | OneWire + DallasTemp |
| **multiples_sensores.cpp** | 👨‍💼 Intermedio | Leer N sensores | OneWire + DallasTemp |
| **datalogging.cpp** | 👨‍💼 Intermedio | Guardar histórico | + SPIFFS |
| **mqtt_wifi.cpp** | 🚀 Avanzado | WiFi + Cloud | + WiFi + PubSubClient |

---

## Flujo de Trabajo Típico

```
┌─────────────────────────────────────────────┐
│         EMPEZAR AQUÍ                        │
│    1. Leer INICIO_RAPIDO.md                 │
└────────────┬────────────────────────────────┘
             ↓
┌─────────────────────────────────────────────┐
│  2. ¿Tienes Arduino IDE?                    │
│     NO → INSTALACION.md                     │
│     SÍ → siguiente                          │
└────────────┬────────────────────────────────┘
             ↓
┌─────────────────────────────────────────────┐
│  3. Hacer conexiones físicas                │
│     Usar: ESQUEMA_CONEXION.md               │
└────────────┬────────────────────────────────┘
             ↓
┌─────────────────────────────────────────────┐
│  4. Cargar ejemplos/basico.cpp              │
└────────────┬────────────────────────────────┘
             ↓
┌─────────────────────────────────────────────┐
│  5. ¿Funciona?                              │
│     NO → TROUBLESHOOTING.md                 │
│     SÍ → siguiente                          │
└────────────┬────────────────────────────────┘
             ↓
┌─────────────────────────────────────────────┐
│  6. Leer README.md completo                 │
└────────────┬────────────────────────────────┘
             ↓
┌─────────────────────────────────────────────┐
│  7. Elegir proyecto                         │
│     • Múltiples sensores                    │
│     • Guardar datos                         │
│     • WiFi + MQTT                           │
└────────────┬────────────────────────────────┘
             ↓
┌─────────────────────────────────────────────┐
│  8. Cargar ejemplo correspondiente          │
│     Adaptar para tus necesidades            │
└─────────────────────────────────────────────┘
```

---

## Búsqueda Rápida

### "No funciona nada"
1. TROUBLESHOOTING.md → "0 sensores detectados"
2. ESQUEMA_CONEXION.md → Verificar conexiones
3. INSTALACION.md → Verificar software

### "Quiero WiFi"
1. INSTALACION.md → Verificar librerías
2. ejemplos/mqtt_wifi.cpp
3. README.md → Sección "Integración"

### "¿Cómo se conecta?"
1. ESQUEMA_CONEXION.md (completo)
2. IMAGENES.md → Ver imágenes de referencia
3. README.md → Sección "Esquema de Conexión"

### "Duda técnica"
1. README.md → Ver tabla de contenidos
2. grep o Ctrl+F en el archivo
3. TROUBLESHOOTING.md

### "Quiero múltiples sensores"
1. README.md → Sección "Programa Avanzado"
2. ejemplos/multiples_sensores.cpp
3. ESQUEMA_CONEXION.md → "Múltiples Sensores (Daisy Chain)"

---

## Tiempo Estimado

### Instalación Completa
- Arduino IDE: 10 min
- Soporte ESP32: 5 min
- Librerías: 5 min
- **Total: ~20 minutos**

### Montaje Hardware
- Lecturas esquema: 10 min
- Hacer conexiones: 5-10 min
- Verificar voltaje: 2 min
- **Total: ~20-25 minutos**

### Primera lectura exitosa
- Cargar código: 2 min
- Upload: 1 min
- Ver resultados: 1 min
- **Total: ~5 minutos**

### **TIEMPO TOTAL: ~45-50 minutos**

---

## Checklist de Progreso

- [ ] **Instalación**
  - [ ] Arduino IDE instalado
  - [ ] Soporte ESP32 agregado
  - [ ] Librerías instaladas
  
- [ ] **Hardware**
  - [ ] Conexiones hechas
  - [ ] Voltaje verificado
  - [ ] Resistencia pull-up presente

- [ ] **Software**
  - [ ] Código basico.cpp cargado
  - [ ] Serial Monitor abierto
  - [ ] Temperatura se ve

- [ ] **Validación**
  - [ ] Lectura cambia con temperatura
  - [ ] Múltiples sensores funcionan
  - [ ] Datos se guardan

- [ ] **Avanzado (opcional)**
  - [ ] WiFi conectado
  - [ ] MQTT funcionando
  - [ ] Datos en la nube

---

## Consejos Finales

✅ **DO's:**
- Empezar con lo más simple
- Seguir el orden sugerido
- Usar cable USB de buena calidad
- Documentar tus cambios

❌ **DON'Ts:**
- No usar 5V en ESP
- No saltarse INSTALACION.md
- No descartar TROUBLESHOOTING.md
- No cambiar múltiples cosas a la vez

---

## ¿Necesitas Ayuda?

| Pregunta | Respuesta |
|----------|-----------|
| ¿Por dónde empiezo? | INICIO_RAPIDO.md |
| ¿Cómo instalo? | INSTALACION.md |
| ¿Cómo conecto? | ESQUEMA_CONEXION.md |
| ¿No funciona? | TROUBLESHOOTING.md |
| ¿Quiero aprender? | README.md |
| ¿Imágenes? | IMAGENES.md |

---

**Última actualización:** 28 de Junio, 2026  
**Versión:** 1.0  
**Estado:** Completo ✅
