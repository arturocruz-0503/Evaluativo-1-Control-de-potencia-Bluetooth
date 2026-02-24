#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// === UUIDs (los mismos que usas en tu app) ===
#define SERVICE_UUID        "12345678-1234-1234-1234-1234567890ab"
#define CHARACTERISTIC_UUID "abcd1234-5678-1234-5678-abcdef123456"

// === Pines de LEDs ===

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
  // no es necesario hacer nada aquí
}