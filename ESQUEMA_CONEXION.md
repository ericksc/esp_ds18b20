# Esquema de Conexión DS18B20 - ESP32

## Diagrama Físico Completo

```mermaid
graph LR
    subgraph ESP32["🔧 ESP32 Dev Board"]
        direction TB
        GND1["GND<br/>(Pines: GND)"]
        VCC1["3.3V"]
        GPIO["GPIO 0-39<br/>(I/O)"]
        ALT["Alternos: GPIO<br/>2,5,12,13,14,15,21,22"]
    end
    
    subgraph Componentes["Conexiones Utilizadas"]
        direction TB
        GND_PIN["🔌 GND Pin"]
        VCC_PIN["🔌 3.3V Pin"]
        GPIO4["🔌 GPIO4<br/>(recomendado para 1-Wire)"]
        PULLUP["⚡ 4.7kΩ Pull-up<br/>(Línea de Datos)"]
    end
    
    subgraph Sensor["Sensor DS18B20"]
        direction TB
        Pin1["📍 Pin 1: GND"]
        Pin2["📍 Pin 2: DQ"]
        Pin3["📍 Pin 3: VCC"]
    end
    
    GND1 --> GND_PIN
    VCC1 --> VCC_PIN
    GPIO --> GPIO4
    GPIO4 --> PULLUP
    PULLUP --> Pin2
    GND_PIN -.->|Cable Negro| Pin1
    VCC_PIN -.->|Cable Rojo| Pin3
    GPIO4 -.->|Cable Amarillo| Pin2
    
    style ESP32 fill:#e3f2fd,stroke:#01579b
    style Componentes fill:#fff9c4,stroke:#f57f17
    style Sensor fill:#f3e5f5,stroke:#6a1b9a
```

## Tabla de Pines (Cable a Cable)

| Componente | Pin/Función | Cable | Destino ESP32 |
|-----------|------------|-------|---------------|
| DS18B20   | GND (1)    | Negro | GND           |
| DS18B20   | DQ (2)     | Amarillo | GPIO4     |
| DS18B20   | VCC (3)    | Rojo  | 3.3V          |
| Resistencia | Un extremo | - | GPIO4 (con DQ)     |
| Resistencia | Otro extremo | - | 3.3V     |

## Conexión Step-by-Step

### Paso 1: Preparar la Resistencia Pull-up

```mermaid
graph TB
    subgraph Setup["⚡ Configuración Pull-up"]
        direction LR
        R["Resistencia 4.7kΩ"]
        E1["Extremo 1"]
        E2["Extremo 2"]
    end
    
    subgraph Conexiones["Conexiones"]
        GPIO4["GPIO4<br/>(Línea de Datos)"]
        VCC["3.3V<br/>(Alimentación)"]
    end
    
    R --> E1
    R --> E2
    E1 --> GPIO4
    E2 --> VCC
    
    style Setup fill:#fff3e0
    style Conexiones fill:#e3f2fd
```

### Paso 2: Conectar DS18B20

```mermaid
graph TB
    subgraph Sensor["🔌 Sensor DS18B20"]
        direction TB
        P1["Pin 1<br/>GND"]
        P2["Pin 2<br/>DQ"]
        P3["Pin 3<br/>VCC"]
    end
    
    subgraph ESP["🔧 ESP32"]
        direction TB
        GND["GND<br/>Cable Negro"]
        GPIO["GPIO4<br/>Cable Amarillo<br/>+ Pull-up"]
        V["3.3V<br/>Cable Rojo"]
    end
    
    P1 --> GND
    P2 --> GPIO
    P3 --> V
    
    style Sensor fill:#f3e5f5,stroke:#6a1b9a
    style ESP fill:#e3f2fd,stroke:#01579b
    style P2 fill:#ffe0b2,stroke:#e65100
```

## Verificación de Conexión

- [ ] DS18B20 Pin 1 (GND) → ESP32 GND (cable negro)
- [ ] DS18B20 Pin 2 (DQ) → ESP32 GPIO4 (cable amarillo)
  - [ ] Resistencia 4.7kΩ conectada entre GPIO4 y 3.3V
- [ ] DS18B20 Pin 3 (VCC) → ESP32 3.3V (cable rojo)
- [ ] Todos los cables firmes y sin flexión excesiva
- [ ] Sin cortocircuitos entre conexiones

## Conexiones Alternativas por Placa

### ESP8266 NodeMCU
| ESP32     | ESP8266 NodeMCU | Función |
|----------|-----------------|---------|
| 3.3V     | 3.3V            | Alimentación |
| GND      | GND             | Tierra |
| GPIO4    | D2 (GPIO4)      | Datos 1-Wire |
| GPIO5    | D1 (GPIO5)      | Datos 1-Wire Alt |

### Espressif ESP32-WROOM-32
| Pin | Función |
|-----|---------|
| Pin 3 (GND) | Tierra |
| Pin 2 (3.3V) | Alimentación |
| Pin 23 (GPIO23) | Datos 1-Wire (alternativa) |
| Pin 32 (GPIO32) | Datos 1-Wire (alternativa) |

## Consideraciones Especiales

### Ruido y EMI
- Mantener cables cortos (< 5m para confiabilidad)
- Alejar del cable de alimentación de 5V
- Usar cable trenzado para línea de datos si hay interferencia

### Múltiples Sensores (Daisy Chain)

```mermaid
graph TB
    subgraph Sensores["🔌 Sensores DS18B20 en Daisy Chain"]
        direction LR
        S1["Sensor #1<br/>GND - DQ - VCC"]
        S2["Sensor #2<br/>GND - DQ - VCC"]
        S3["Sensor #3<br/>GND - DQ - VCC"]
    end
    
    subgraph ESP32["🔧 ESP32 - GPIO4"]
        direction TB
        GPIO["GPIO4"]
        PULL["+ 4.7kΩ<br/>Pull-up"]
    end
    
    S1 -->|GND| GND_BUS["🌐 Línea GND"]
    S2 -->|GND| GND_BUS
    S3 -->|GND| GND_BUS
    
    S1 -->|DQ| DATA_BUS["🌐 Línea Datos"]
    S2 -->|DQ| DATA_BUS
    S3 -->|DQ| DATA_BUS
    
    S1 -->|VCC| VCC_BUS["🌐 Línea 3.3V"]
    S2 -->|VCC| VCC_BUS
    S3 -->|VCC| VCC_BUS
    
    GND_BUS -.-> ESP32
    DATA_BUS --> GPIO
    VCC_BUS -.-> ESP32
    GPIO -.-> PULL
    
    style Sensores fill:#f3e5f5
    style ESP32 fill:#e3f2fd
    style GND_BUS fill:#ffebee
    style DATA_BUS fill:#ffe0b2
    style VCC_BUS fill:#c8e6c9
```

## Problemas Comunes en Conexión

| Problema | Síntoma | Solución |
|----------|---------|----------|
| Resistencia pull-up faltante | "0 sensores detectados" | Agregar 4.7kΩ entre DQ y 3.3V |
| Cable DQ invertido | Datos incoherentes | Verificar polaridad |
| Mala conexión | Lecturas intermitentes | Revisar protoboard |
| GPIO incorrecto | No detecta sensor | Cambiar pin en código |
| Voltaje 5V en DQ | Sensor quemado | Usar 3.3V |
