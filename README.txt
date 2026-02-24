Componentes utilizados.
•	Placa ESP32 con conexión Bluetooth.
•	Celular Android.
•	Foco
•	Relevador de 5V
•	Socket para foco
•	Protoboard
•	Jumpers

Objetivo del proyecto.
Diseñar e implementar un sistema de control inalámbrico que simule IoT para controlar un foco mediante una conexión BLE a través de una aplicación realizada en MIT App Inventor, dicha aplicación instalada en un dispositivo Android con conexión Bluetooth. El foco estará conectado a una placa ESP32.
Descripción del proyecto.
El presente proyecto consiste en el diseño e implementación de un sistema de control inalámbrico que simula el funcionamiento de una solución IoT (Internet of Things) para el encendido y apagado de un foco utilizando tecnología BLE.
El sistema estará compuesto por:
•	Una placa ESP32 encargada de controlar el foco.
•	Una aplicación móvil desarrollada en MIT App Inventor.
•	Un dispositivo Android con conectividad Bluetooth.
•	Comunicación inalámbrica mediante BLE.
El objetivo principal es demostrar cómo un dispositivo móvil puede interactuar de forma inalámbrica con un microcontrolador para controlar un relevador, simulando un entorno IoT doméstico.
1.	La placa ESP32 se configura como dispositivo BLE servidor.
2.	La aplicación móvil desarrollada en MIT App Inventor actúa como cliente BLE.
3.	El usuario abre la aplicación en su teléfono Android.
4.	La app se conecta vía Bluetooth a la ESP32.
5.	Mediante botones en la interfaz, el usuario envía comandos:
•	"Encender"
•	"Apagar"
6.	La placa ESP32 recibe el comando y activa o desactiva el pin digital conectado al foco a través del relevador.

Conexiones
Componente	Conectado a	Descripción
Relevador In	GPIO ESP32 17	Conexión para recibir la señal vía Bluetooth
Relevador VCC	ESP32 5V	Recibir energía
Relevador GND	ESP32 GND	Completa el circuito del relevador al ESP32
Socket	Cable pelado a Relevador y al enchufe	Recibir energía y señal del relevador
Foco	Conectado al socket	Recibir energía
ESP32	Conectado a computadora	Cargar código y energizar a placa 

Comandos
Comando	Acción	GPIO
B	Enciende foco	17
b	Apaga foco	17

Código Arduino IDE
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

#define SERVICE_UUID        "12345678-1234-1234-1234-1234567890ab"
#define CHARACTERISTIC_UUID "abcd1234-5678-1234-5678-abcdef123456"

#define LED2_PIN 17
bool dispositivoConectado = false;
void setAll(bool on) {
  
  digitalWrite(LED2_PIN, on ? HIGH : LOW);
  
}

class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) override {
    dispositivoConectado = true;
    Serial.println("Conectado");
  }
  void onDisconnect(BLEServer* pServer) override {
    dispositivoConectado = false;
    Serial.println("Desconectado");
    pServer->getAdvertising()->start(); // reanunciar
  }
};

class MyCallbacks : public BLECharacteristicCallbacks {
  
void onWrite(BLECharacteristic* pCharacteristic) override {
  String rx = pCharacteristic->getValue();   // ahora rx es String (Arduino)
  if (rx.length() == 0) return;

  char c = rx.charAt(0);                     // tomamos el primer carácter
  Serial.print("📩 Recibido: ");
  Serial.println(c);

  switch (c) {

    case 'B': digitalWrite(LED2_PIN, HIGH); break;
    case 'b': digitalWrite(LED2_PIN, LOW);  break;

    case 'Y': setAll(true);  break;
    case 'X': setAll(false); break;
    default:
      Serial.println("⚠️ Comando no reconocido");
      break;
  }
}

};

void setup() {
  Serial.begin(115200);


  pinMode(LED2_PIN, OUTPUT);

  setAll(false);

  BLEDevice::init("ESP32_LEDs_Axel_fOCO"); // nombre amigable
  BLEServer *pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  BLEService *pService = pServer->createService(SERVICE_UUID);

  BLECharacteristic *pCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_UUID,
    BLECharacteristic::PROPERTY_WRITE     |
    BLECharacteristic::PROPERTY_WRITE_NR  | // por si la app escribe "sin respuesta"
    BLECharacteristic::PROPERTY_READ
  );

  pCharacteristic->setCallbacks(new MyCallbacks());

  pService->start();
  pServer->getAdvertising()->start();

  Serial.println("📡 ESP32 listo (BLE)");
}

void loop() {
}


Lógica del programa
1. Inicialización

Se configura BLE con:
Service UUID: 12345678-1234-1234-1234-1234567890ab
Characteristic UUID: abcd1234-5678-1234-5678-abcdef123456

2. Conexión desde App

La app escanea y muestra el dispositivo ESP32_Axel_foco.
Al conectarse:
Serial: “Conectado”
Se habilitan botones de control en la app

3. Recepción de comandos
La app envía un carácter a la característica BLE:
Comando Acción que le envía la app al esp32.

‘B’Enciende Enciende foco
‘b’Apaga Foco

4. Desconexión
Serial: “Desconectado” y vuelve a buscar dispositivos nuevos
el esp32 se desconecta de la aplicación o del teléfono para que otro teléfono con la aplicación pueda conectarse

Cómo usar la App en MIT App Inventor
Instalar extensión BluetoothLE.

Agregar componentes:
BluetoothLE1
ListView para dispositivos
Botones de control (B/b)


Escanear luego seleccionar ESP32 y conectarlo conectar
La interfaz cambia a botones de control
Cada botón envía un carácter a la ESP32 para que se pueda prender o apagar un led


Configuración BLE para el Funcionamiento de la practica:
Callbacks para conexión/desconexión
Interpretación de comandos BLE
Control de un foco físico
Mensajes por monitor serial


Cómo ejecutar
Conectar ESP32 a la PC
Cargar el programa proporcionado
Abrir monitor serial (115200) para ver si manda los mensajes de conectado, desconectado y el botón que se presiono en la aplicación 

En MIT App Inventor:
Abrir App, luego Escanear y Conectamos el esp32
Usar los botones para encender/apagar el foco en tiempo real


Características especiales que se usaron:
Comunicación BLE compatible con Android y iOS
App cambia automáticamente de interfaz al conectarse haciendo que ahora pase a conectado
Comandos simples (1 carácter), baja latencia
Estados visuales con un foco
