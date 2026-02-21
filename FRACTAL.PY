import numpy as np
import matplotlib.pyplot as plt

# Tamaño de la imagen y número de iteraciones
width, height = 800, 800
max_iter = 100

# Rango de coordenadas del plano complejo
x_min, x_max = -2.0, 1.0
y_min, y_max = -1.5, 1.5

# Crear una malla de coordenadas
x = np.linspace(x_min, x_max, width)
y = np.linspace(y_min, y_max, height)
X, Y = np.meshgrid(x, y)
C = X + 1j * Y
Z = np.zeros_like(C)

# Matriz para guardar los resultados
fractal = np.zeros(C.shape, dtype=int)

# Iterar sobre cada punto para calcular el fractal
for i in range(max_iter):
    mask = np.abs(Z) <= 2
    Z[mask] = Z[mask] ** 2 + C[mask]
    fractal[mask] = i

# Mostrar el fractal con un mapa de colores artístico
plt.figure(figsize=(8, 8))
plt.imshow(fractal, cmap='twilight_shifted', extent=[x_min, x_max, y_min, y_max])
plt.title("Fractal de Mandelbrot - Arte Fractal")
plt.axis('off')
plt.show()
