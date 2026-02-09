# 🔊 Hybrid Acoustic Simulator: Ray Tracing + Radiosity

<div align="center">
  <img src="https://img.shields.io/badge/Language-C++17-blue.svg?style=for-the-badge&logo=c%2B%2B" />
  <img src="https://img.shields.io/badge/Render-OpenGL%20%7C%20FreeGLUT-red.svg?style=for-the-badge" />
  <img src="https://img.shields.io/badge/IDE-Code::Blocks-green.svg?style=for-the-badge" />
  <br>
  <br>
  
  <img src="animacion.gif" alt="Acoustic Simulation Animation" width="100%">
  
  <p><i>Real-time visualization of acoustic ray propagation (340 m/s) in a cubic enclosure.</i></p>
</div>

---

## 📋 Project Description

This project implements an **acoustic physics engine** capable of simulating the impulse response of a closed room. Unlike purely geometric simulations, this software uses a **hybrid approach** that combines:

1. **Ray Tracing:** To accurately calculate direct sound and early specular reflections with millimeter precision.
2. **Radiosity (Diffuse System):** To model late reverberant energy using energy transfer matrices ($n \times n$) between surfaces.

The result is a simulation that respects the **Inverse Square Law**, material absorption coefficients, and the room's vector geometry.

---

## ⚙️ Technical Features

* **C++ Hybrid Engine:** Optimized algorithms for Ray-Triangle and Ray-Sphere intersection calculations.
* **Radiosity Matrices:** Automated calculation of:
    * **Distance Matrix:** Euclidean distance between all room patches.
    * **Time Matrix:** Discretized flight times in milliseconds.
    * **Form Factor Matrix:** Solid angle calculations to determine visibility between surfaces.
* **Realistic Physics:**
    * Speed of sound: $340 \text{ m/s}$.
    * Distance-based energy loss ($1/d^2$).
    * Configurable Absorption ($\alpha$) and Diffusion ($\delta$) per material.
* **Data Export:** Generation of raw `.txt` files for external analysis (Python/Matlab).

---

## 🧪 Mathematical Validation (Unit Test)

To ensure the simulator respects physics rather than just "drawing lines," an energy conservation test was performed:

**Test Scenario:**
* **Source Energy:** $1000 \text{ J}$
* **Emitted Rays:** $90$
* **Theoretical Energy per Ray:** $1000 / 90 = \mathbf{11.1111... \text{ J}}$

**Simulation Result:**
The system detected a direct hit on **Ray 75** (zero previous bounces). The system log confirmed the calculation's precision:

<div align="center">
  <img src="consola_impactos.png" width="80%" alt="Console Log Validating Energy">
</div>

```text
>>> IMPACT! Ray 75 (Bounce 0) <<<
 - Time: 6 ms
 - Delivered Energy: 11.1111 J  <-- VALIDATED (0.0% Error)
