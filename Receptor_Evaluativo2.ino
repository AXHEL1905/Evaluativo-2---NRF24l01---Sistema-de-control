#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// --- Configuración nRF24L01 (Según tu diagrama) ---
#define CE_PIN   4
#define CSN_PIN  5
RF24 radio(CE_PIN, CSN_PIN);
const byte direccion[6] = "00001";

// --- Configuración Relevador ---
#define RELAY_PIN 25 // Pin de control del relevador
bool focoEncendido = false;

void setup() {
  Serial.begin(115200);
  
  // Configurar el relevador como salida
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // Inicia apagado

  // Inicializar Antena
  if (!radio.begin()) {
    Serial.println("Error: Hardware de antena no detectado");
    while (1);
  }
  
  radio.openReadingPipe(0, direccion);
  radio.setPALevel(RF24_PA_LOW);
  radio.startListening(); // Entrar en modo escucha
  
  Serial.println(">>> RECEPTOR LISTO <<<");
  Serial.println("Esperando señal del transmisor...");
}

void loop() {
  if (radio.available()) {
    char mensajeRecibido[32] = "";
    radio.read(&mensajeRecibido, sizeof(mensajeRecibido));
    
    // Comparar el mensaje recibido
    if (String(mensajeRecibido) == "TOGGLE") {
      focoEncendido = !focoEncendido; // Cambiar estado lógico
      
      // Aplicar estado físico al relevador
      digitalWrite(RELAY_PIN, focoEncendido ? HIGH : LOW);
      
      Serial.print("Comando recibido: ");
      Serial.println(focoEncendido ? "Foco ENCENDIDO" : "Foco APAGADO");
    }
  }
}
