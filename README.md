entregame este readme en ingles: # 🔊 Simulador Acústico Híbrido: Ray Tracing + Radiosidad

<div align="center">
  <img src="https://img.shields.io/badge/Language-C++17-blue.svg?style=for-the-badge&logo=c%2B%2B" />
  <img src="https://img.shields.io/badge/Render-OpenGL%20%7C%20FreeGLUT-red.svg?style=for-the-badge" />
  <img src="https://img.shields.io/badge/IDE-Code::Blocks-green.svg?style=for-the-badge" />
  <br>
  <br>
  
  <img src="animacion.gif" alt="Animación de Simulación Acústica" width="100%">
  
  <p><i>Visualización en tiempo real de la propagación de rayos acústicos (340 m/s) en un recinto cúbico.</i></p>
</div>

---

## 📋 Descripción del Proyecto

Este proyecto implementa un **motor de física acústica** capaz de simular la respuesta al impulso de un recinto cerrado. A diferencia de las simulaciones puramente geométricas, este software utiliza un **enfoque híbrido** que combina:

1.  **Trazado de Rayos (Ray Tracing):** Para calcular con precisión milimétrica el sonido directo y las reflexiones especulares tempranas.
2.  **Radiosidad (Sistema Difuso):** Para modelar la energía reverberante tardía mediante matrices de transferencia de energía ($n \times n$) entre superficies.

El resultado es una simulación que respeta la **Ley del Cuadrado Inverso**, los coeficientes de absorción de los materiales y la geometría vectorial de la sala.

---

## ⚙️ Características Técnicas

* **Motor Híbrido C++:** Algoritmos optimizados para el cálculo de intersecciones Rayo-Triángulo y Rayo-Esfera.
* **Matrices de Radiosidad:** Cálculo automático de:
    * **Matriz de Distancias:** Distancia euclidiana entre todos los parches de la sala.
    * **Matriz de Tiempos:** Tiempos de vuelo discretizados en milisegundos.
    * **Matriz de Factores de Forma:** Cálculo de ángulos sólidos para determinar la visibilidad entre superficies.
* **Física Realista:**
    * Velocidad del sonido: $340 \text{ m/s}$.
    * Pérdida de energía por distancia ($1/d^2$).
    * Absorción ($\alpha$) y Difusión ($\delta$) configurables por material.
* **Exportación de Datos:** Generación de archivos `.txt` planos para análisis externo (Python/Matlab).

---

## 🧪 Validación Matemática (Prueba Unitaria)

Para garantizar que el simulador no solo "dibuje líneas" sino que respete la física, se realizó una prueba de conservación de energía:

**Escenario de Prueba:**
* **Energía Fuente:** $1000 \text{ J}$
* **Rayos Emitidos:** $90$
* **Energía Teórica por Rayo:** $1000 / 90 = \mathbf{11.1111... \text{ J}}$

**Resultado de la Simulación:**
El sistema detectó un impacto directo en el **Rayo 75** (sin rebotes previos). El log del sistema confirmó la precisión del cálculo:

<div align="center">
  <img src="consola_impactos.png" width="80%" alt="Log de Consola Validando Energía">
</div>

```text
>>> IMPACTO! Rayo 75 (Rebote 0) <<<
 - Tiempo: 6 ms
 - Energia Entregada: 11.1111 J  <-- VALIDADO (Error 0.0%)

```

---

## 📊 Resultados: Respuesta al Impulso

Al procesar los datos exportados (`DatRecep.txt`), se obtiene la curva de energía recibida en el oyente a lo largo del tiempo.

<div align="center">
<img src="DatRecep_0_0_0.png" width="70%" alt="Gráfica de Energía vs Tiempo">
</div>

* **Pico Inicial:** Corresponde al sonido directo (aprox. 6-7ms).
* **Picos Secundarios:** Reflexiones especulares fuertes.
* **Caída Exponencial:** La "cola" de la curva demuestra la reverberación difusa generada por el algoritmo de radiosidad.


## 📂 Estructura del Repositorio

| Archivo / Carpeta | Descripción |
| --- | --- |
| `main.cpp` | **Entry Point:** Configuración de OpenGL, cámara, luces y bucle de simulación. |
| `cabecera.h` | **Core Engine:** Contiene la lógica física. Clases `RayTracing`, `DiffuseSystem`, `Room`, `Source`, `Receptor`. |
| `Data/` | Carpeta de salida donde se guardan las matrices (`MatEnergia.txt`, etc.). |
| `Ambiente 3D v6.cbp` | Archivo de proyecto para abrir directamente en **Code::Blocks**. |

---

## 🚀 Instalación y Uso

### Prerrequisitos

* **IDE:** Code::Blocks (recomendado) o Visual Studio.
* **Librerías:** FreeGLUT / OpenGL configurado en el compilador (MinGW).

### Pasos

1. **Clonar el repositorio:**
```bash
git clone [https://github.com/sindkz/Simulacion-Acustica-Hibrida.git](https://github.com/sindkz/Simulacion-Acustica-Hibrida.git)

```


2. **Abrir el proyecto:**
* Doble clic en `Ambiente 3D v6.cbp`.


3. **Compilar y Correr:**
* Presiona `F9` (Build and Run).
* *Nota:* Asegúrate de tener las DLLs de GLUT en la carpeta del sistema o junto al ejecutable.



### Controles en la Simulación

* `Clic Izquierdo + Arrastrar`: Rotar la cámara.
* `Rueda del Ratón`: Zoom In / Out.
* `Espacio`: Iniciar/Pausar la animación de los rayos.
* `R`: Reiniciar la simulación.

---

## 👨‍💻 Autor

**Wilson Inga**

* *Ingeniería en Computación / Simulación Computacional*
* [GitHub Profile](https://github.com/sindkz)

---

<p align="center">
<sub>Este proyecto fue desarrollado con fines académicos para la asignatura de Modelos y Simulación.</sub>
</p>

```

```
</div>
