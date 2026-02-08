import matplotlib.pyplot as plt
import numpy as np
import os

# --- CONFIGURACIÓN ---
# Ruta exacta donde guarda tu C++
RUTA_ARCHIVO = r"C:\Users\wil_s\Documents\CodeBlocks\Ambiente 3D v6\Data\DatRecep.txt"
ZOOM_MS = 250  # Ver solo hasta los 250ms

def ver_grafico():
    # Verificar si el archivo existe
    if not os.path.exists(RUTA_ARCHIVO):
        print(f" No encuentro el archivo en: {RUTA_ARCHIVO}")
        # Intenta buscar en la carpeta actual por si acaso
        if os.path.exists("DatRecep.txt"):
            print(" Pero encontré uno en la carpeta actual. Usando ese...")
            ruta_final = "DatRecep.txt"
        else:
            return
    else:
        ruta_final = RUTA_ARCHIVO

    # 2. Leer datos
    energias = []
    try:
        with open(ruta_final, 'r') as f:
            lines = f.readlines()
            # Saltar encabezado "Energia" si existe
            inicio = 1 if "Energia" in lines[0] else 0
            
            for line in lines[inicio:]:
                try:
                    energias.append(float(line.strip()))
                except: continue
    except Exception as e:
        print(f"Error leyendo: {e}")
        return

    # 3. Graficar
    if energias:
        tiempos = np.arange(len(energias))
        
        plt.figure(figsize=(12, 6))
        
        # Línea naranja y relleno suave
        plt.plot(tiempos, energias, color='#ff7f0e', linewidth=1.5, label='Energía')
        plt.fill_between(tiempos, energias, color='#ff7f0e', alpha=0.2)
        
        # Configuración visual
        plt.xlim(0, ZOOM_MS) #
        plt.title(f"Receptor (0, 0, 0)", fontsize=14)
        plt.xlabel("Tiempo (ms)")
        plt.ylabel("Energía")
        plt.grid(True, linestyle='--', alpha=0.5)
        plt.legend()
        
        plt.tight_layout()
        plt.show()
    else:
        print("El archivo está vacío.")

if __name__ == "__main__":
    ver_grafico()