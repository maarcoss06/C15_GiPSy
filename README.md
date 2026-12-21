# C15-GiPSy
Hecho por Marcos Moreno Ruiz e Illán García Olivares
## Índice
-[Objetivo](#objetivo)
-[Estructura](#estructura)
-[Protocolo por el puerto serie](#protocolo-por-el-puerto-serie)
-[El ESP32: Wifi y MQTT](#el-esp32-wifi-y-mqtt)
-[Uso de FreeRTOS](#uso-de-freertos)
-[Control de la línea (PD)](#control-de-la-línea-pd)
-[Problemas encontrados](#problemas-encontrados)

## Objetivo
El objetivo de la práctica es que el robot siga la línea negra del circuito en el menor tiempo posible. Mientras el coche hace la vuelta debe mandar mensajes al servidor informando de su estado.

## Estructura
El trabajo está repartido en dos placas:
    1. El Arduino lleva el robot: lee los sensores, mueve los motores y detecta los eventos de la vuelta.
    2. El ESP32 se encarga solo de la red: se conecta al WiFi y a MQTT y publica los mensajes.

## Protocolo por el puerto serie
Usamos mensajes de texto muy simples:
    • Cada mensaje termina con el carácter '}'.
    • Si el mensaje lleva un dato, va después de dos puntos, como por ejemplo: END_LAP:15320}.
Elegimos este formato porque es fácil de escribir en el Arduino, fácil de leer en el ESP32 y fácil de revisar con el monitor serie.

### Del Arduino al ESP32
Se mandan los mensajes tal y como pone en el enunciado. Para cada evento hay un mensaje, por ejemplo si pierde la línea se envía el mensaje LINE_LOST y a continuación envía el mensaje INIT_LINE_SEARCH para buscar la línea.

### Del ESP32 al Arduino
Cuando el ESP32 ya tiene WiFi y MQTT, envía el texto CONNECTEDREADY, CONNECTED al conectar con MQTT y READY justo después. El Arduino espera en setup() leyendo caracteres hasta recibir ese texto, y solo entonces crea las tareas y arranca. Así el robot no empieza a moverse sin conexión.

## El ESP32: Wifi y MQTT
WiFi: nos conectamos a eduroam (WPA2 Enterprise) con WiFi.begin y las credenciales de la universidad.
MQTT: usamos la librería Adafruit MQTT. Si la conexión falla, se reintenta cada 5 segundos hasta conseguirla.
Topic: publicamos todo en /SETR/2026/10/.
En el loop() el ESP32 lee Serial2 carácter a carácter y los guarda en un texto. Cuando llega un }, mira qué mensaje es, extrae el dato si lo lleva, monta el JSON con sprintf y lo publica. Después vacía el texto para el siguiente mensaje.

Ejemplo del JSON que se publica al terminar la vuelta:
{
    "team_name": "C15-GiPSy",
    "id": "10",
    "action": "END_LAP",
    "time": 15320
}

## Uso de FreeRTOS
Usamos FreeRTOS con tres tareas. Cada una se repite con un periodo fijo gracias a xTaskDelayUntil.

| Tarea | Prioridad | Periodo | Qué hace |
| :--- | :--- | :--- | :--- |
| `controlTask` | 3 (la más alta) | 1 tick (unos 16 ms) | Lee los infrarrojos y mueve los motores |
| `ultraSonicTask` | 2 | 4 ticks (unos 64 ms) | Mide la distancia y detecta el obstáculo |
| `pingTask` | 1 (la más baja) | 249 ticks (unos 4 s) | Envía el mensaje PING |

Las tres tareas usan una pila de 100 palabras. Dimos la prioridad más alta al control porque seguir la línea es lo más importante y no puede retrasarse. El PING es lo menos urgente, por eso tiene la prioridad más baja.
Cuando el ultrasonidos mide menos de 9 cm:
1. Suspende `controlTask` y detiene los motores (velocidad a 0).
2. Calcula el tiempo de vuelta (`millis()` menos el instante de `START_LAP`).
3. Vuelve a medir la distancia y enciende el LED en rojo.
4. Envía los eventos `OBSTACLE_DETECTED` y `END_LAP`.
5. Suspende `pingTask` y se suspende a sí misma.

## Control de la línea (PD)
Para seguir la línea usamos un controlador PD.

1.  Leemos los tres sensores infrarrojos (izquierdo, central y derecho). Si alguno pasa de 700, estamos viendo la línea.
2.  Calculamos el error: error = 1000 * (izquierda - derecha) / (izquierda + central + derecha). Vale 0 si el robot está centrado y su signo indica hacia qué lado se ha desviado.
3.  Calculamos la derivada: derivada = error - error anterior.
4.  La corrección es KP * error + KD * derivada, con KP = 0.16 y KD = 0.415.
5.  Aplicamos la corrección a los motores: izquierdo = 180 + corrección, derecho = 180 - corrección, con un máximo de 255. Si un valor sale negativo, ese motor gira hacia atrás.
Los valores KP, KD y la velocidad base están en Config.h, para poder cambiarlos fácilmente.

### Si se pierde la línea
Si los tres sensores dejan de ver la línea, el LED se pone rojo, se envían LINE_LOST e INIT_LINE_SEARCH, y el robot gira sobre sí mismo a velocidad 80 hacia el lado en el que estaba la línea. Al encontrarla se envían LINE_FOUND y STOP_LINE_SEARCH, el LED vuelve a verde y se retoma el control PD.

## Problemas encontrados

### Tiempo de END_LAP = 0
Al principio el mensaje del tiempo de vuelta salía siempre cero. Leíamos el dato dos veces y la segunda no recibía nada. Lo arreglamos sacando el número del propio mensaje ya recibido.

### Mensajes pegados
En un primer momento los mensajes salían pegados y no se leían bien. Esto se debía a que no había una marca al final del mensaje y el ESP32 no sabía donde acababa cada mensaje. Para solucionarlo añadimos } al final de todos los mensajes.

### Suspensión de la task de control
Hubo una versión del código en la que cuando se estaba a menos de 8cm de la meta los motores se paraban pero no suspendía la task de control y volvia a meter una velocidad nueva a los motores y nunca paraba.

### Otros errores
Durante la práctica hubo varios errores ajenos al código, como subir los cambios al robot teniendo el switch en cam. Otro error fue que no reconocía el puerto de algunos ordenadores y era porque había varioa arduinos abiertos.

## Uso de la IA
Se ha usado la IA para errores puntuales de puertos de arduino y para hacer las tablas en formato markdown.

## Pruebas 
Para ver lo que llega al servidor usamos este comando en un ordenador del laboratorio:
mosquitto_sub -v -h 193.147.79.117 -p 21883 -t /SETR/2026/10/

Vídeo: 

https://github.com/user-attachments/assets/9ab1964e-3f66-4cf5-9c8b-1e12d4422843



