# 📑 Índice Completo del Proyecto DS18B20

## 🚀 Comienza Aquí

```
¿PRIMERA VEZ CON ESTE PROYECTO?
│
├─ Lee esto primero (5 min): INICIO_RAPIDO.md
├─ Instala software: INSTALACION.md
├─ Haz las conexiones: ESQUEMA_CONEXION.md
├─ Carga el código: ejemplos/basico.cpp
└─ ¡Listo! 🎉
```

---

## 📚 Todos los Documentos

### Documentación Principal

| 📄 | Archivo | Descripción | Tiempo | Nivel |
|:--:|---------|-------------|--------|-------|
| ⭐ | [README.md](README.md) | Guía completa con todo lo necesario | 45 min | Todos |
| ⚡ | [INICIO_RAPIDO.md](INICIO_RAPIDO.md) | Empezar en 5 minutos | 5 min | Principiantes |
| 🔧 | [INSTALACION.md](INSTALACION.md) | Instalar Arduino IDE y librerías | 30 min | Principiantes |
| 🔗 | [ESQUEMA_CONEXION.md](ESQUEMA_CONEXION.md) | Diagramas y esquemas | 15 min | Todos |
| 🐛 | [TROUBLESHOOTING.md](TROUBLESHOOTING.md) | Solucionar problemas | var. | Todos |
| 📂 | [ESTRUCTURA.md](ESTRUCTURA.md) | Cómo navegar el proyecto | 10 min | Todos |
| 🖼️ | [IMAGENES.md](IMAGENES.md) | Galería de imágenes y referencias | 10 min | Todos |
| 📊 | [CONVERSIONES_MERMAID.md](CONVERSIONES_MERMAID.md) | Diagramas convertidos a Mermaid | 5 min | Referencia |

---

## 💻 Código de Ejemplo

### Ejemplos Progresivos

| 👶 | Nivel | Archivo | Función | Complejidad |
|:--:|-------|---------|---------|-------------|
| 👶 | Básico | [basico.cpp](ejemplos/basico.cpp) | Leer 1 temperatura | 20 líneas |
| 👨‍💼 | Intermedio | [multiples_sensores.cpp](ejemplos/multiples_sensores.cpp) | Leer múltiples sensores | 60 líneas |
| 👨‍💼 | Intermedio | [datalogging.cpp](ejemplos/datalogging.cpp) | Guardar en memoria | 100 líneas |
| 🚀 | Avanzado | [mqtt_wifi.cpp](ejemplos/mqtt_wifi.cpp) | WiFi + MQTT | 120 líneas |

---

## 🎯 Encuentra lo que Necesitas

### Por Tema

#### Hardware
- [Conexión física](ESQUEMA_CONEXION.md#esquema-de-conexión-ds18b20---esp32)
- [Pines ESP32](ESQUEMA_CONEXION.md#tabla-de-pines-cable-a-cable)
- [Pines DS18B20](ESQUEMA_CONEXION.md#conexión-step-by-step)
- [Resistencia pull-up](ESQUEMA_CONEXION.md#paso-1-preparar-la-resistencia-pull-up)
- [Múltiples sensores](ESQUEMA_CONEXION.md#múltiples-sensores-daisy-chain)

#### Software
- [Instalar Arduino IDE](INSTALACION.md#1-descargar-e-instalar-arduino-ide)
- [Agregar ESP32](INSTALACION.md#2-agregar-soporte-para-esp32)
- [Instalar librerías](INSTALACION.md#4-instalar-librerías-requeridas)
- [Configurar puerto](INSTALACION.md#5-seleccionar-placa-y-puerto)

#### Código
- [Código más simple](ejemplos/basico.cpp)
- [Múltiples sensores](ejemplos/multiples_sensores.cpp)
- [Guardar datos](ejemplos/datalogging.cpp)
- [WiFi + MQTT](ejemplos/mqtt_wifi.cpp)

#### Problemas
- [0 sensores](TROUBLESHOOTING.md#1-el-serial-monitor-muestra-0-sensores-detectados)
- [85°C constante](TROUBLESHOOTING.md#2-el-serial-muestra-85c-constantemente)
- [Lecturas erráticas](TROUBLESHOOTING.md#3-lecturas-inconsistentes-o-variaciones-grandes)
- [Más problemas](TROUBLESHOOTING.md)

### Por Experiencia

#### 👶 Principiante
1. [INICIO_RAPIDO.md](INICIO_RAPIDO.md) ← Comienza aquí
2. [INSTALACION.md](INSTALACION.md) ← Instala software
3. [ESQUEMA_CONEXION.md](ESQUEMA_CONEXION.md) ← Haz conexiones
4. [ejemplos/basico.cpp](ejemplos/basico.cpp) ← Carga código
5. [README.md](README.md) ← Aprende más

#### 👨‍💼 Intermedio
1. [INICIO_RAPIDO.md](INICIO_RAPIDO.md) ← Contexto rápido
2. [ejemplos/basico.cpp](ejemplos/basico.cpp) ← Verifica setup
3. [ejemplos/multiples_sensores.cpp](ejemplos/multiples_sensores.cpp) ← Expande
4. [README.md](README.md#código-de-ejemplo) ← Referencias

#### 🚀 Avanzado
1. [ESQUEMA_CONEXION.md](ESQUEMA_CONEXION.md) ← Revisa hardware
2. [ejemplos/mqtt_wifi.cpp](ejemplos/mqtt_wifi.cpp) ← Punto de partida
3. [README.md](README.md#casos-de-uso) ← Casos de uso

---

## 🔍 Busca Rápido

### Preguntas Comunes

**"¿Por dónde empiezo?"**  
→ [INICIO_RAPIDO.md](INICIO_RAPIDO.md)

**"¿Cómo instalo?"**  
→ [INSTALACION.md](INSTALACION.md)

**"¿Cómo conecto los cables?"**  
→ [ESQUEMA_CONEXION.md](ESQUEMA_CONEXION.md)

**"No funciona..."**  
→ [TROUBLESHOOTING.md](TROUBLESHOOTING.md)

**"¿Cuál es el código?"**  
→ [ejemplos/basico.cpp](ejemplos/basico.cpp)

**"¿Múltiples sensores?"**  
→ [ejemplos/multiples_sensores.cpp](ejemplos/multiples_sensores.cpp)

**"¿WiFi?"**  
→ [ejemplos/mqtt_wifi.cpp](ejemplos/mqtt_wifi.cpp)

**"¿Quiero guardar datos?"**  
→ [ejemplos/datalogging.cpp](ejemplos/datalogging.cpp)

**"¿Imágenes?"**  
→ [IMAGENES.md](IMAGENES.md)

**"¿Estructura del proyecto?"**  
→ [ESTRUCTURA.md](ESTRUCTURA.md)

---

## 📊 Tabla Resumen

```
ARCHIVO                      TIPO        TAMAÑO    LECTURA
────────────────────────────────────────────────────────
README.md                    Guía        ~15 KB    45 min
INICIO_RAPIDO.md            Guía        ~3 KB     5 min
INSTALACION.md              Guía        ~8 KB     30 min
ESQUEMA_CONEXION.md         Guía        ~6 KB     15 min
TROUBLESHOOTING.md          Guía        ~8 KB     var.
ESTRUCTURA.md               Guía        ~5 KB     10 min
IMAGENES.md                 Guía        ~3 KB     10 min
INDICE.md                   Índice      ~2 KB     5 min
────────────────────────────────────────────────────────
basico.cpp                  Código      ~1 KB     -
multiples_sensores.cpp      Código      ~2 KB     -
datalogging.cpp             Código      ~3 KB     -
mqtt_wifi.cpp               Código      ~3 KB     -
────────────────────────────────────────────────────────
TOTAL                                   ~70 KB
```

---

## ✅ Checklist de Lectura

### Material Esencial
- [ ] INICIO_RAPIDO.md
- [ ] INSTALACION.md
- [ ] ESQUEMA_CONEXION.md
- [ ] ejemplos/basico.cpp

### Recomendado
- [ ] README.md (completo)
- [ ] TROUBLESHOOTING.md

### Opcional (pero útil)
- [ ] ejemplos/multiples_sensores.cpp
- [ ] ejemplos/datalogging.cpp
- [ ] ejemplos/mqtt_wifi.cpp
- [ ] IMAGENES.md

---

## 🎓 Ruta de Aprendizaje

```
Semana 1: FUNDAMENTOS
├─ Lunes: INICIO_RAPIDO.md + INSTALACION.md
├─ Martes: ESQUEMA_CONEXION.md + hacer conexiones
├─ Miércoles: ejemplos/basico.cpp + primeras lecturas
├─ Jueves: README.md (secciones 1-8)
└─ Viernes: TROUBLESHOOTING.md si hay problemas

Semana 2: EXPANSIÓN
├─ Lunes: ejemplos/multiples_sensores.cpp
├─ Martes: README.md (sección 8+)
├─ Miércoles: ejemplos/datalogging.cpp
├─ Jueves: Experimentar con casos propios
└─ Viernes: Revisar y optimizar

Semana 3: INTEGRACIÓN
├─ Lunes: ejemplos/mqtt_wifi.cpp
├─ Martes: Configurar MQTT broker
├─ Miércoles: Integrar con sistema
├─ Jueves: Testing y refinamiento
└─ Viernes: Deployment final
```

---

## 📞 Navegación Cruzada

### Desde README.md
- Instalación → [INSTALACION.md](INSTALACION.md)
- Conexión → [ESQUEMA_CONEXION.md](ESQUEMA_CONEXION.md)
- Problemas → [TROUBLESHOOTING.md](TROUBLESHOOTING.md)
- Estructura → [ESTRUCTURA.md](ESTRUCTURA.md)

### Desde INICIO_RAPIDO.md
- Instalación → [INSTALACION.md](INSTALACION.md)
- Hardware → [ESQUEMA_CONEXION.md](ESQUEMA_CONEXION.md)
- Código → [ejemplos/basico.cpp](ejemplos/basico.cpp)
- Ayuda → [TROUBLESHOOTING.md](TROUBLESHOOTING.md)

### Desde TROUBLESHOOTING.md
- Documentación → [README.md](README.md)
- Conexiones → [ESQUEMA_CONEXION.md](ESQUEMA_CONEXION.md)
- Setup → [INSTALACION.md](INSTALACION.md)

---

## 🎯 Casos de Uso Típicos

### "Hola, es mi primer Arduino"
```
1. INICIO_RAPIDO.md
2. INSTALACION.md
3. ESQUEMA_CONEXION.md
4. ejemplos/basico.cpp
5. README.md
✓ ¡Ahora sé cómo funciona!
```

### "Necesito leer varios sensores"
```
1. ejemplos/basico.cpp
2. README.md → "Programa Avanzado"
3. ejemplos/multiples_sensores.cpp
✓ ¡Múltiples sensores funcionando!
```

### "Quiero guardar datos"
```
1. ejemplos/basico.cpp
2. ejemplos/datalogging.cpp
3. README.md → "Almacenar en Memoria SPIFFS"
✓ ¡Datos guardados!
```

### "Necesito WiFi y cloud"
```
1. INSTALACION.md → verificar librerías WiFi
2. ejemplos/mqtt_wifi.cpp
3. README.md → "Envío por MQTT"
✓ ¡Datos en la nube!
```

### "Algo no funciona"
```
1. TROUBLESHOOTING.md
2. Encontrar síntoma similar
3. Seguir solución
✓ ¡Funcionando!
```

---

## 📱 Versión Móvil

**Si eres de móvil y prefieres lectura rápida:**
- Comienza con: [INICIO_RAPIDO.md](INICIO_RAPIDO.md)
- Referencia rápida: [ESTRUCTURA.md](ESTRUCTURA.md)
- Problemas: [TROUBLESHOOTING.md](TROUBLESHOOTING.md)

---

## 🌐 Enlaces Externos Útiles

- [Arduino Official](https://www.arduino.cc/)
- [ESP32 Documentation](https://docs.espressif.com/)
- [DS18B20 Datasheet](https://www.maxim-integrated.com/en/products/sensors/DS18B20)
- [Fritzing (Esquemas)](https://fritzing.org/)
- [Arduino Forum](https://forum.arduino.cc/)

---

**Última actualización:** 28 de Junio, 2026  
**Versión:** 1.0  
**Mantenimiento:** Activo ✅

---

## 🎉 ¿Listo?

```
┌─────────────────────────────────────┐
│  COMIENZA AQUÍ: INICIO_RAPIDO.md    │
│  ↓                                  │
│  Luego: README.md                   │
│  ↓                                  │
│  ¡Éxito!                            │
└─────────────────────────────────────┘
```
