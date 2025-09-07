import tkinter as tk
import serial
import time

# Cambia el puerto COM por el que corresponda a tu Arduino
# Ejemplo: 'COM3' en Windows, '/dev/ttyACM0' en Linux
PUERTO = 'COM3'
BAUDIOS = 9600

try:
    arduino = serial.Serial(PUERTO, BAUDIOS, timeout=1)
    time.sleep(2)  # Espera a que el Arduino reinicie
except Exception as e:
    arduino = None
    print(f"No se pudo conectar al Arduino: {e}")

def enviar_boton(n):
    if arduino:
        comando = f"BTN{n}\n"
        arduino.write(comando.encode())
        print(f"Enviado: {comando.strip()}")

root = tk.Tk()
root.title("Interfaz Arduino - Laberinto del Terror")

for i in range(1, 10):
    btn = tk.Button(root, text=f"Botón {i}", width=15, height=2,
                    command=lambda n=i: enviar_boton(n))
    btn.grid(row=(i-1)//3, column=(i-1)%3, padx=10, pady=10)

root.mainloop()

if arduino:
    arduino.close()