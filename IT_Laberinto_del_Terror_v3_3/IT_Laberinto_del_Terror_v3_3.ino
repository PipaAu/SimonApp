//--------------------------------------------------------------------------
//IT - LABERINTO DEL TERROR V1.0
//--------------------------------------------------------------------------
// Pines
#include <Keypad.h>
#include "SoftwareSerial.h"
#include "DFRobotDFPlayerMini.h"

const int Rx = 10; // Pin10 -> RX,
const int Tx = 11; // Pin11 -> TX
SoftwareSerial mySerial(Rx, Tx); // conectar Tx de Arduino con Rx del modulo y viceversa

DFRobotDFPlayerMini myMP3;
void printDetail(uint8_t type, int value);

//Entradas
#define BOTON_1   A0  //Boton
#define BOTON_2   A1  //Boton
#define BOTON_3   A2
#define BOTON_4   A3
#define BOTON_5   A4
#define BOTON_6   A5
#define BOTON_7   A6
#define BOTON_8   A7
#define BOTON_9   A8

#define BOTON_LED_1  22
#define BOTON_LED_2  24
#define BOTON_LED_3  26
#define BOTON_LED_4  28
#define BOTON_LED_5  30
#define BOTON_LED_6  32
#define BOTON_LED_7  34
#define BOTON_LED_8  36




//Salidas
#define RST    6
#define LUZ_UV 7
#define BUZZER 12



// Variables globales
int estado = 0;

boolean uno_stateold  = 1;
boolean dos_stateold  = 1;
boolean tres_stateold  = 1;
boolean cuatro_stateold  = 1;
boolean cinco_stateold  = 1;
boolean seis_stateold  = 1;
boolean siete_stateold  = 1;
boolean ocho_stateold  = 1;
boolean nueve_stateold  = 1;



int buzzer_count = 0;
boolean buzzer_state = 0;

unsigned long previousMillis = 0;        // Inicio del micro

// Constantes
#define interval 500        // Intervalo entre interrupciones por timer. La mitad de la duracion del pitido
#define tiempoAntirebote 15 // Milisegundos durante el estado debe ser el mismo para que el sistema reconozca dicha pulsacion
///////////////////  Objetos  //////////////////////

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void setup() {
  //=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

  //ENTRADAS
  pinMode (BOTON_1, INPUT_PULLUP);
  pinMode (BOTON_2, INPUT_PULLUP);
  pinMode (BOTON_3, INPUT_PULLUP);
  pinMode (BOTON_4, INPUT_PULLUP);
  pinMode (BOTON_5, INPUT_PULLUP);
  pinMode (BOTON_6, INPUT_PULLUP);
  pinMode (BOTON_7, INPUT_PULLUP);
  pinMode (BOTON_8, INPUT_PULLUP);
  pinMode (BOTON_9, INPUT_PULLUP);

  pinMode (BOTON_LED_1, OUTPUT); digitalWrite(BOTON_LED_1,LOW);
  pinMode (BOTON_LED_2, OUTPUT); digitalWrite(BOTON_LED_2,LOW);
  pinMode (BOTON_LED_3, OUTPUT); digitalWrite(BOTON_LED_3,LOW);
  pinMode (BOTON_LED_4, OUTPUT); digitalWrite(BOTON_LED_4,LOW);
  pinMode (BOTON_LED_5, OUTPUT); digitalWrite(BOTON_LED_5,LOW);
  pinMode (BOTON_LED_6, OUTPUT); digitalWrite(BOTON_LED_6,LOW);
  pinMode (BOTON_LED_7, OUTPUT); digitalWrite(BOTON_LED_7,LOW);
  pinMode (BOTON_LED_8, OUTPUT); digitalWrite(BOTON_LED_8,LOW);
  


  pinMode(LUZ_UV, OUTPUT); digitalWrite(LUZ_UV, HIGH);
  pinMode(RST, OUTPUT); digitalWrite(RST, HIGH);


  // Serial
  mySerial.begin(9600);
  Serial.begin(9600); ("\n\nIniciando");
  while (!Serial); // wait for serial port to connect. Needed for native USB port only


  // Puerto serie
  Serial.begin(9600);
  //  Serial.println(ProyName);
  Serial.println("\n\nIniciando...");

  Serial.println();
  Serial.println(F("DFPlayer Mini Demo"));
  Serial.println(F("Initializando modulo MP3 ... (Puede llevar 3~5 segundos)"));

  if (!myMP3.begin(mySerial)) {
    Serial.println(F("No se puede iniciar:"));
    Serial.println(F("1.Please revisa las conexiones!"));
    Serial.println(F("2.Inserta la tarjeta SD!"));
  }
  Serial.println(F("DFPlayer Mini online."));
  myMP3.volume(27); // Set volumen (0~30).
  // myMP3.volumeUp(); // Volumen Up
  // myMP3.volumeDown();// Volumen Down

  Serial.println("inicio");
}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void loop() {
  //=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

  // ...existing code...

  // --- NUEVO: Leer comandos seriales para simular botones ---
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd == "BTN1") { bien(); digitalWrite(BOTON_LED_1, HIGH); }
    if (cmd == "BTN2") { bien2(); digitalWrite(BOTON_LED_2, HIGH); }
    if (cmd == "BTN3") { bien3(); digitalWrite(BOTON_LED_3, HIGH); }
    if (cmd == "BTN4") { bien4(); digitalWrite(BOTON_LED_4, HIGH); }
    if (cmd == "BTN5") { bien5(); digitalWrite(BOTON_LED_5, HIGH); }
    if (cmd == "BTN6") { bien6(); digitalWrite(BOTON_LED_6, HIGH); }
    if (cmd == "BTN7") { bien7(); digitalWrite(BOTON_LED_7, HIGH); }
    if (cmd == "BTN8") { mal(); }
    if (cmd == "BTN9") { mal(); }
  }

  // ...resto de tu loop...
}

    Serial.print("Estado:\t"); Serial.println(estado);
   Serial.print("Buzzer count:\t"); Serial.println(buzzer_count);
  validar();
    unsigned long currentMillis = millis();
 if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
  // pitar();

   delay(300);
}

void bien() {
  estado++;
  myMP3.playMp3Folder(1); //play specific mp3 in SD:/MP3/0004.mp3; File Name(0~65535)
  delay(1000);
  //buzzer_count++;
}

void bien2() {
  estado++;
  myMP3.playMp3Folder(2); //play specific mp3 in SD:/MP3/0004.mp3; File Name(0~65535)
  //buzzer_count++;
}
void bien3() {
  estado++;
  myMP3.playMp3Folder(3); //play specific mp3 in SD:/MP3/0004.mp3; File Name(0~65535)
  delay(1000);
  //buzzer_count++;
}
void bien4() {
  estado++;
  myMP3.playMp3Folder(4); //play specific mp3 in SD:/MP3/0004.mp3; File Name(0~65535)
  delay(1000);
  //buzzer_count++;
}
void bien5() {
  estado++;
  myMP3.playMp3Folder(5); //play specific mp3 in SD:/MP3/0004.mp3; File Name(0~65535)
  delay(1000);
  //buzzer_count++;
}

void bien6() {
  estado++;
   myMP3.playMp3Folder(6); //play specific mp3 in SD:/MP3/0004.mp3; File Name(0~65535)
  delay(1000);
  //buzzer_count++;
}
void bien7() {
  estado++;
  myMP3.playMp3Folder(7); //play specific mp3 in SD:/MP3/0004.mp3; File Name(0~65535)
  delay(1000);
  //buzzer_count++;
}
void mal() {
  Serial.println("mal");
  myMP3.playMp3Folder(8); //play specific mp3 in SD:/MP3/0004.mp3; File Name(0~65535)
  estado = 0;

  //buzzer_count++;
}

void pitar() {

  if (buzzer_count > 0) {
    buzzer_count--;
    if (buzzer_state == LOW) {
      buzzer_state = HIGH;
    }
    else {
      buzzer_state = LOW;
    }
    digitalWrite(BUZZER, buzzer_state);
  }
  else digitalWrite(BUZZER, LOW);

}

boolean Upd_uno() {
  boolean uno_state  = digitalRead(BOTON_1);    // 1 0 0 1
  if (uno_state  != uno_stateold) {
    if (sinrebote (BOTON_1)) {
      uno_stateold = uno_state;
      return 0;
    }
  }
  uno_stateold = uno_state;
  return 1;
}

boolean Upd_dos() {
  boolean dos_state  = digitalRead(BOTON_2);    // 1 0 0 1
  if (dos_state  != dos_stateold) {
    if (sinrebote (BOTON_2)) {
      dos_stateold = dos_state;
      return 0;
    }
  }
  dos_stateold = dos_state;
  return 1;
}

boolean Upd_tres() {
  boolean tres_state  = digitalRead(BOTON_3);    // 1 0 0 1
  if (tres_state  != tres_stateold) {
    if (sinrebote (BOTON_3)) {
      tres_stateold = tres_state;
      return 0;
    }
  }
  tres_stateold = tres_state;
  return 1;
}

boolean Upd_cuatro() {
  boolean cuatro_state  = digitalRead(BOTON_4);    // 1 0 0 1
  if (cuatro_state  != cuatro_stateold) {
    if (sinrebote (BOTON_4)) {
      cuatro_stateold = cuatro_state;
      return 0;
    }
  }
  cuatro_stateold = cuatro_state;
  return 1;
}

boolean Upd_cinco() {
  boolean cinco_state  = digitalRead(BOTON_5);    // 1 0 0 1
  if (cinco_state  != cinco_stateold) {
    if (sinrebote (BOTON_5)) {
      cinco_stateold = cinco_state;
      return 0;
    }
  }
  cinco_stateold = cinco_state;
  return 1;
}

boolean Upd_seis() {
  boolean seis_state  = digitalRead(BOTON_6);    // 1 0 0 1
  if (seis_state  != seis_stateold) {
    if (sinrebote (BOTON_6)) {
      seis_stateold = seis_state;
      return 0;
    }
  }
  seis_stateold = seis_state;
  return 1;
}

boolean Upd_siete() {
  boolean siete_state  = digitalRead(BOTON_7);    // 1 0 0 1
  if (siete_state  != siete_stateold) {
    if (sinrebote (BOTON_7)) {
      siete_stateold = siete_state;
      return 0;
    }
  }
  siete_stateold = siete_state;
  return 1;
}

boolean Upd_ocho() {
  boolean ocho_state  = digitalRead(BOTON_8);    // 1 0 0 1
  if (ocho_state  != ocho_stateold) {
    if (sinrebote (BOTON_8)) {
      ocho_stateold = ocho_state;
      return 0;
    }
  }
  ocho_stateold = ocho_state;
  return 1;
}

boolean Upd_nueve() {
  boolean nueve_state  = digitalRead(BOTON_9);    // 1 0 0 1
  if (nueve_state  != nueve_stateold) {
    if (sinrebote (BOTON_9)) {
      nueve_stateold = nueve_state;
      return 0;
    }
  }
  nueve_stateold = nueve_state;
  return 1;
}




boolean sinrebote(int pin) {
  int  contador = 0;
  boolean estado;            // guarda el estado del boton
  boolean estadoAnterior;    // guarda el ultimo estado del boton
  do {
    digitalWrite(BUZZER, HIGH);
    estado = digitalRead (pin);
    if (estado != estadoAnterior ) { // comparamos el estado actual
      contador = 0;                   // reiniciamos el contador
      estadoAnterior = estado;
    }
    else {
      contador = contador + 1;      // aumentamos el contador en 1
    }
    delay (1);
  }
  while (contador < tiempoAntirebote);
  if (estado == 1) digitalWrite(BUZZER, LOW);
  return estado;
}

//===========================================================================================================================
void validar() {
  //=========================================================================================================================

  switch (estado) {
    case 0:

      if (!(Upd_cuatro() && Upd_dos() && Upd_tres() && Upd_uno() && Upd_cinco() && Upd_seis() && Upd_siete() && Upd_ocho())) { //Activo Alarma
        bien();
        digitalWrite(BOTON_LED_1,HIGH);
        Serial.println("correcto 1");

      }
      else if (!Upd_nueve()) mal();
      break;

    case 1:
      if (!Upd_seis()) {
        Serial.println("correcto 2");
        bien2();
        digitalWrite(BOTON_LED_2,HIGH);

      }
      else if (!(Upd_uno() && Upd_tres() && Upd_cuatro() && Upd_cinco() && Upd_dos() && Upd_siete() && Upd_ocho())) mal();
      break;

    case 2:
      if (!Upd_tres()) {
        bien3();
        digitalWrite(BOTON_LED_3,HIGH);
        Serial.println("correcto 3");

      }
      else if (!(Upd_uno() && Upd_dos() && Upd_cuatro() && Upd_cinco() && Upd_seis() && Upd_siete() && Upd_ocho())) mal();
      break;

    case 3:
      if (!Upd_uno()) {
        bien4();
        digitalWrite(BOTON_LED_4,HIGH);
        Serial.println("correcto 4");
              
      }
      else if (!(Upd_cuatro() && Upd_dos() && Upd_tres() && Upd_cinco() && Upd_seis() && Upd_siete() && Upd_ocho())) mal();
      break;

    case 4:
      if (!Upd_cinco()) {
        bien5();
        digitalWrite(BOTON_LED_5,HIGH);
        Serial.println("correcto 5");
      }
      else if (!(Upd_uno() && Upd_dos() && Upd_tres() && Upd_cuatro() && Upd_seis() && Upd_siete() && Upd_ocho())) mal();
      break;

    case 5:
      if (!Upd_seis()) {
        bien6();
        digitalWrite(BOTON_LED_6,HIGH);
        Serial.println("correcto 6");
      }
      else if (!(Upd_uno() && Upd_dos() && Upd_tres() && Upd_cuatro() && Upd_cinco() && Upd_siete() && Upd_ocho())) mal();
      break;

    case 6:
      if (!Upd_siete()) {
        bien7();
        digitalWrite(BOTON_LED_7,HIGH);
        Serial.println("correcto 7");
      }
      else if (!(Upd_uno() && Upd_dos() && Upd_tres() && Upd_cuatro() && Upd_cinco() && Upd_seis() && Upd_ocho())) mal();
      break;

    case 7:

      Serial.println("game over");
      
            digitalWrite(LUZ_UV, LOW);
            delay(900000);
            digitalWrite(LUZ_UV, HIGH);
            delay(1000);
            digitalWrite(RST, LOW);
            delay(400);
            digitalWrite(RST, HIGH);
      
      estado = 8;


    default:
      break;
  }
}
