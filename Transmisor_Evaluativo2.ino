#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <MFRC522.h>

// --- Configuración nRF24L01 (Según tu diagrama) ---
#define CE_PIN   4
#define CSN_PIN  5
RF24 radio(CE_PIN, CSN_PIN);
const byte direccion[6] = "00001"; // Debe ser igual en el receptor

// --- Configuración RFID-RC522 (Pines libres asignados) ---
#define SS_PIN   27  // SDA conectado a D27
#define RST_PIN  14  // RST conectado a D14
MFRC522 mfrc522(SS_PIN, RST_PIN);

void setup() {
  Serial.begin(115200);
  SPI.begin(); // Inicializa bus SPI compartido (18, 19, 23)
  
  // Inicializar RFID
  mfrc522.PCD_Init();
  
  // Inicializar Antena
  if (!radio.begin()) {
    Serial.println("Error: Hardware de antena no detectado");
    while (1); 
  }
  
  radio.openWritingPipe(direccion);
  radio.setPALevel(RF24_PA_LOW); // Nivel bajo para evitar ruidos en pruebas cortas
  radio.stopListening();
  
  Serial.println(">>> TRANSMISOR LISTO <<<");
  Serial.println("Pasa una tarjeta por el lector...");
}

void loop() {
  // 1. Revisar si hay una tarjeta presente
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  // 2. Mostrar UID en monitor serial (opcional)
  Serial.print("Tarjeta detectada. Enviando señal...");
  
  // 3. Enviar comando por aire
  const char comando[] = "TOGGLE";
  bool enviado = radio.write(&comando, sizeof(comando));

  if (enviado) {
    Serial.println(" [OK] Señal enviada.");
  } else {
    Serial.println(" [ERROR] No se pudo enviar.");
  }

  // Pausa para evitar lecturas infinitas de la misma tarjeta
  delay(2000); 
  mfrc522.PICC_HaltA();
}