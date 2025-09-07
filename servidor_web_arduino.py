from flask import Flask, render_template_string, request
import serial
import time

# Configura el puerto y baudios según tu Arduino
PUERTO = 'COM3'
BAUDIOS = 9600

try:
    arduino = serial.Serial(PUERTO, BAUDIOS, timeout=1)
    time.sleep(2)
except Exception as e:
    arduino = None
    print(f"No se pudo conectar al Arduino: {e}")

app = Flask(__name__)

HTML = '''
<!DOCTYPE html>
<html lang="es">
<head>
    <meta charset="UTF-8">
    <title>Boton Simon</title>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <style>
        body {
            background: linear-gradient(135deg, #232526 0%, #414345 100%);
            min-height: 100vh;
            margin: 0;
            font-family: 'Segoe UI', Arial, sans-serif;
            display: flex;
            flex-direction: column;
            align-items: center;
        }
        h1 {
            color: #fff;
            margin-top: 40px;
            font-size: 2.5em;
            letter-spacing: 2px;
            text-shadow: 0 2px 8px #0008;
        }
        .botones {
            display: grid;
            grid-template-columns: repeat(3, 100px);
            grid-gap: 25px;
            margin: 60px 0 0 0;
            background: rgba(255,255,255,0.05);
            padding: 40px;
            border-radius: 30px;
            box-shadow: 0 8px 32px 0 rgba(31,38,135,0.37);
        }
        button {
            width: 100px;
            height: 100px;
            border-radius: 50%;
            border: none;
            font-size: 1.3em;
            font-weight: bold;
            color: #fff;
            background: linear-gradient(135deg, #43cea2 0%, #185a9d 100%);
            box-shadow: 0 4px 16px 0 #0005;
            cursor: pointer;
            transition: transform 0.1s, box-shadow 0.1s, background 0.2s;
        }
        button:hover {
            transform: scale(1.08);
            box-shadow: 0 8px 32px 0 #43cea2cc;
            background: linear-gradient(135deg, #185a9d 0%, #43cea2 100%);
        }
        .mensaje {
            margin-top: 30px;
            color: #43cea2;
            font-size: 1.2em;
            text-align: center;
            min-height: 1.5em;
        }
        @media (max-width: 600px) {
            .botones {
                grid-template-columns: repeat(3, 70px);
                padding: 15px;
            }
            button {
                width: 70px;
                height: 70px;
                font-size: 1em;
            }
        }
    </style>
</head>
<body>
    <h1>Boton Simon</h1>
    <form method="POST">
        <div class="botones">
            {% for i in range(1,10) %}
            <button name="boton" value="{{i}}">{{i}}</button>
            {% endfor %}
        </div>
    </form>
    <div class="mensaje">{{mensaje}}</div>
</body>
</html>
'''

@app.route('/', methods=['GET', 'POST'])
def index():
    mensaje = ''
    if request.method == 'POST':
        n = request.form.get('boton')
        if arduino:
            comando = f"BTN{n}\n"
            arduino.write(comando.encode())
            mensaje = f"Enviado: Botón {n}"
        else:
            mensaje = "No hay conexión con Arduino."
    return render_template_string(HTML, mensaje=mensaje)

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000, debug=True)

if arduino:
    arduino.close()
