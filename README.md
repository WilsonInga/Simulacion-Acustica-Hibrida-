# 🔊 Simulador Acústico Híbrido

### *Ray Tracing + Radiosidad*

<div align="center">

<img src="https://img.shields.io/badge/Language-C++17-blue.svg?style=for-the-badge&logo=c%2B%2B" />
<img src="https://img.shields.io/badge/Render-OpenGL%20%7C%20FreeGLUT-red.svg?style=for-the-badge" />
<img src="https://img.shields.io/badge/IDE-Code::Blocks-green.svg?style=for-the-badge" />

<br><br>

<img src="animacion.gif" alt="Animación de Simulación Acústica" width="100%">

<i>Visualización en tiempo real de la propagación de rayos acústicos (340 m/s) en un recinto cúbico.</i>

</div>

---

## 📌 Descripción del Proyecto

Este proyecto implementa un **motor de física acústica** capaz de simular la respuesta al impulso de un recinto cerrado.
A diferencia de las simulaciones puramente geométricas, este software utiliza un **enfoque híbrido** que combina:

1. **Trazado de Rayos (Ray Tracing)**
   Para calcular con precisión milimétrica el sonido directo y las reflexiones especulares tempranas.

2. **Radiosidad (Sistema Difuso)**
   Para modelar la energía reverberante tardía mediante matrices de transferencia de energía ($n \times n$) entre superficies.

El resultado es una simulación que respeta:

* Ley del Cuadrado Inverso
* Coeficientes de absorción de materiales
* Geometría vectorial de la sala

---

## ⚙️ Características Técnicas

### 🔹 Motor

* Motor híbrido desarrollado en **C++**
* Intersecciones:

  * Rayo–Triángulo
  * Rayo–Esfera

### 🔹 Sistema de Radiosidad

Cálculo automático de:

* Matriz de Distancias
* Matriz de Tiempos
* Matriz de Factores de Forma

### 🔹 Física Realista

* Velocidad del sonido: $340 \text{ m/s}$
* Pérdida energética: $1/d^2$
* Absorción ($\alpha$) configurable
* Difusión ($\delta$) configurable

### 🔹 Exportación

* Archivos `.txt` para análisis externo (Python / Matlab)

---

## 🧪 Validación Matemática

### Prueba Unitaria de Conservación de Energía

**Escenario**

* Energía Fuente: $1000 \text{ J}$
* Rayos Emitidos: $90$
* Energía por Rayo:

[
\frac{1000}{90} = \mathbf{11.1111... \text{ J}}
]

**Resultado**

Impacto directo detectado en **Rayo 75**:

<div align="center">
<img src="consola_impactos.png" width="80%" alt="Log de Consola Validando Energía">
</div>

```text
>>> IMPACTO! Rayo 75 (Rebote 0) <<<
 - Tiempo: 6 ms
 - Energia Entregada: 11.1111 J  <-- VALIDADO (Error 0.0%)
```

---

## 📊 Resultados

### Respuesta al Impulso

Datos procesados desde `DatRecep.txt`:

<div align="center">
<img src="DatRecep_0_0_0.png" width="70%" alt="Gráfica de Energía vs Tiempo">
</div>

Interpretación:

* Pico Inicial → Sonido directo
* Picos Secundarios → Reflexiones tempranas
* Caída Exponencial → Reverberación difusa

---

## 📂 Estructura del Repositorio

| Archivo / Carpeta    | Descripción                        |
| -------------------- | ---------------------------------- |
| `main.cpp`           | Entry Point: OpenGL, cámara, luces |
| `cabecera.h`         | Lógica física y clases principales |
| `Data/`              | Matrices exportadas                |
| `Ambiente 3D v6.cbp` | Proyecto Code::Blocks              |

---

## 🚀 Instalación y Uso

### 🔧 Prerrequisitos

* Code::Blocks o Visual Studio
* FreeGLUT / OpenGL
* MinGW

---

### 📥 Clonar

```bash
git clone https://github.com/sindkz/Simulacion-Acustica-Hibrida.git
```

---

### ▶ Abrir

* Doble clic en `Ambiente 3D v6.cbp`

---

### ⚡ Ejecutar

* Presionar `F9`
* Verificar DLLs de GLUT

---

## 🎮 Controles

| Acción       | Control                     |
| ------------ | --------------------------- |
| Rotar cámara | Click izquierdo + arrastrar |
| Zoom         | Rueda                       |
| Play / Pause | Espacio                     |
| Reiniciar    | R                           |

---

## 👨‍💻 Autor

**Wilson Inga**
Ingeniería en Computación / Simulación Computacional

🔗 [https://github.com/sindkz](https://github.com/sindkz)

---

<div align="center">
<sub>Proyecto desarrollado con fines académicos – Asignatura: Modelos y Simulación</sub>
</div>

---
