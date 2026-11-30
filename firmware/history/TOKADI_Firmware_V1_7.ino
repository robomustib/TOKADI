#include <MX1508.h> // Bibliothek für die Motorsteuerung
#include <LedControl.h> // Bibliothek für die LED-Matrix

// Pins für die LED-Matrix
const int DIN_PIN = 12;
const int CS_PIN = 13;
const int CLK_PIN = 11;

// Pins für Taster und LEDs
const int button1Pin = A0; // Taster 1: Vorwärts fahren
const int button2Pin = A1; // Taster 2: Links abbiegen
const int button3Pin = A2; // Taster 3: Rechts abbiegen
const int recordButtonPin = A3; // Taster 4: Aufnahme, Speichern und Abspielen der Sequenz
const int clearButtonPin = 7; // Taster 5: Löschen der Sequenz
const int matrixButtonPin = 8; // Taster 6: LED-Matrix randomisiertes Bild
const int redLEDPin = A4; // Rote LED
const int greenLEDPin = A5; // Grüne LED

// Motorsteuerung
#define PINA 9
#define PINB 10
#define PINC 5
#define PIND 6
MX1508 motorA(PINA, PINB, FAST_DECAY, 2); // Motor A
MX1508 motorB(PINC, PIND, FAST_DECAY, 2); // Motor B

LedControl lc = LedControl(DIN_PIN, CLK_PIN, CS_PIN, 1);

bool isRecording = false;
bool isSequenceReady = false;
int sequence[10]; // Sequenz der Tasteraktionen
int sequenceIndex = 0;

byte symbols[6][8] = {
  { B00011000, B00111100, B01111110, B11111111, B11111111, B01111110, B00111100, B00011000 }, // Symbol 1 (Raute)
  { B00000000, B01100110, B11111111, B11111111, B11111111, B01111110, B00111100, B00011000 }, // Symbol 2 (Herz)
  { B11111111, B10000001, B10111101, B10111101, B10111101, B10111101, B10000001, B11111111 } // Symbol 4 (Quadrat)
};

byte aktion[6][8] = {
  { B00111100, B01000010, B10100101, B10000001, B10100101, B10011001, B01000010, B00111100 }, // Symbol 5 (Aufnahme gestartet - Lächeln)
  { B00000000, B00000001, B00000010, B00000100, B10001000, B01010000, B00100000, B00000000 }  // Symbol 6 (Aufnahme beendet - Häkchen)
};

byte pfeile[6][8] = {
  { B00001111, B00011110, B00111100, B01111000, B01111000, B00111100, B00011110, B00001111 }, // Pfeil links
  { B10000001, B11000011, B11100111, B11111111, B01111110, B00111100, B00011000, B00000000 }, // Pfeil unten
  { B00000000, B00011000, B00111100, B01111110, B11111111, B11100111, B11000011, B10000001 }, // Pfeil oben
  { B11110000, B01111000, B00111100, B00011110, B00011110, B00111100, B01111000, B11110000 }, // Pfeil rechts
  { B10000001, B01000010, B00100100, B00011000, B00011000, B00100100, B01000010, B10000001 } // X-Symbol
};


void setup() {
  // Initialisieren der Tasterpins mit internem Pull-Up-Widerstand
  pinMode(button1Pin, INPUT_PULLUP);
  pinMode(button2Pin, INPUT_PULLUP);
  pinMode(button3Pin, INPUT_PULLUP);
  pinMode(recordButtonPin, INPUT_PULLUP);
  pinMode(clearButtonPin, INPUT_PULLUP);
  pinMode(matrixButtonPin, INPUT_PULLUP);
  
  // Initialisieren der LED-Pins
  pinMode(redLEDPin, OUTPUT);
  pinMode(greenLEDPin, OUTPUT);

  // Initialisieren der LED-Matrix
  lc.shutdown(0, true); // Matrix ausschalten
  lc.clearDisplay(0); // Matrix löschen
  lc.setIntensity(0, 8); // Helligkeit der Matrix auf Mittelwert setzen

  // Zufallszahlengenerator initialisieren
  randomSeed(millis());
  
  // Debug-Ausgabe starten
  Serial.begin(115200);

}

// Funktion zum Stoppen der Motoren
void stopMotors() {
  motorA.motorGo(0);
  motorB.motorGo(0);
}

// Motorsteuerungsfunktionen, Vorwärts, Links abbiegen, Rechts abbiegen
void moveForward() {
  motorA.motorGo(-150); // Motor A vorwärts
  motorB.motorGo(150);  // Motor B vorwärts
  lc.shutdown(0, false);  // Matrix einschalten
  displaySymbol(pfeile[2]);  // Geradeaus Symbol anzeigen
  delay(500); // Warte 1/2 Sekunde zwischen den Aktionen
  lc.shutdown(0, true);  // Matrix ausschalten
}

void turnLeft() {
  motorA.motorGo(150);  // Motor A rückwärts
  motorB.motorGo(150);  // Motor B vorwärts
  lc.shutdown(0, false);  // Matrix einschalten
  displaySymbol(pfeile[0]);  // Links Symbol anzeigen
  delay(500); // Warte 1/2 Sekunde zwischen den Aktionen
  lc.shutdown(0, true);  // Matrix ausschalten
}

void turnRight() {
  motorA.motorGo(150);  // Motor A vorwärts
  motorB.motorGo(-150); // Motor B rückwärts
  lc.shutdown(0, false);  // Matrix einschalten
  displaySymbol(pfeile[3]);  // Rechts Symbol anzeigen
  delay(500); // Warte 1/2 Sekunde zwischen den Aktionen
  lc.shutdown(0, true);  // Matrix ausschalten
}

// Funktion zum Anzeigen eines Symbols auf der LED-Matrix
void displaySymbol(byte symbol[8]) {
  for (int i = 0; i < 8; i++) {
    lc.setRow(0, i, symbol[i]);
  }
}

// Funktion zur Anzeige eines zufälligen Symbols auf der LED-Matrix
void displayRandomSymbol() {
  lc.shutdown(0, false); // Matrix einschalten
  Serial.println("Displaying random symbol..."); // Debugging-Ausgabe
    
  unsigned long startTime = millis();
  while (millis() - startTime < 3000) {
    for (int i = 0; i < 3; i++) {
      displaySymbol(symbols[i]);
      delay(200);
    }
  }

  // Zeige ein zufälliges Symbol an
  int randomIndex = random(0, 3);  // Die Anzahl der Symbole ist 3
  Serial.print("Random index: ");
  Serial.println(randomIndex); // Debugging-Ausgabe
  displaySymbol(symbols[randomIndex]);
  delay(3000); // Zeige das zufällige Symbol für 3 Sekunden an
  lc.clearDisplay(0); // Matrix löschen
  lc.shutdown(0, true); // Matrix ausschalten
}

void loop() {

  int button1State = digitalRead(button1Pin);
  int button2State = digitalRead(button2Pin);
  int button3State = digitalRead(button3Pin);
  int recordButtonState = digitalRead(recordButtonPin);
  int clearButtonState = digitalRead(clearButtonPin);
  int matrixButtonState = digitalRead(matrixButtonPin);

  // Direkte Steuerung der Motoren durch die Tastereingaben
  if (!isRecording) {
    if (button1State == LOW) {
      Serial.println("Vorwärts fahren");
      moveForward();
    } else if (button2State == LOW) {
      Serial.println("Links abbiegen");
      turnLeft();
    } else if (button3State == LOW) {
      Serial.println("Rechts abbiegen");
      turnRight();
    } else {
      stopMotors();
    }
  } else {
    stopMotors(); // Motoren während der Aufnahme stoppen
  }

  // Taster für LED-Matrix (Taster 6) überwachen
  static unsigned long lastMatrixButtonPress = 0;
  if (matrixButtonState == LOW && millis() - lastMatrixButtonPress > 500) {
    lastMatrixButtonPress = millis();
    Serial.println("Matrix button pressed"); // Debugging-Ausgabe
    displayRandomSymbol();
  }
  
  // Aufnahmetaste (Taster 4) überwachen
  if (recordButtonState == LOW && millis() - lastMatrixButtonPress > 500) {
    lastMatrixButtonPress = millis();
    if (!isRecording && !isSequenceReady) {
      // Aufnahme starten
      isRecording = true;
      sequenceIndex = 0;
      digitalWrite(greenLEDPin, HIGH); // Grüne LED an
      stopMotors(); // Motoren stoppen, wenn die Aufnahme beginnt
      lc.shutdown(0, false);  // Matrix einschalten
      displaySymbol(aktion[0]); // Symbol Lächeln (Aufnahme gestartet)
      delay(500); // Warte 1/2 Sekunde zwischen den Aktionen
      lc.shutdown(0, true);  // Matrix ausschalten
      Serial.println("Aufnahme gestartet...");
    } else if (isRecording) {
      // Aufnahme beenden
      isRecording = false;
      isSequenceReady = true;
      lc.shutdown(0, false);  // Matrix einschalten
      displaySymbol(aktion[1]); // Häkchen anzeigen (Aufnahme beendet)
      delay(500); // Warte 1/2 Sekunde zwischen den Aktionen
      lc.shutdown(0, true);  // Matrix ausschalten
      Serial.println("Aufnahme beendet.");
    } else if (isSequenceReady) {
      // Sequenz abspielen
      
      //Grün blinken
      digitalWrite(greenLEDPin, LOW); // Grüne LED aus
      delay(500); // Warte 500 Millisekunden
      digitalWrite(greenLEDPin, HIGH); // Grüne LED an
      delay(500); // Warte 500 Millisekunden
      digitalWrite(greenLEDPin, LOW); // Grüne LED aus
      playSequence();
    }
  }

  // Löschtaste (Taster 5) überwachen
  if (clearButtonState == LOW && millis() - lastMatrixButtonPress > 500) {
    lastMatrixButtonPress = millis();
    if (isSequenceReady || isRecording) {
      isSequenceReady = false;
      isRecording = false;
      sequenceIndex = 0; // Index zurücksetzen
      memset(sequence, 0, sizeof(sequence)); // Array leeren
      lc.shutdown(0, false);  // Matrix einschalten
      displaySymbol(pfeile[4]);  // X-Symbol anzeigen
      delay(500); // Warte 1/2 Sekunde zwischen den Aktionen
      digitalWrite(redLEDPin, HIGH);
      delay(1000);
      digitalWrite(redLEDPin, LOW);
      lc.clearDisplay(0); // Matrix löschen nach dem Löschen der Sequenz
      Serial.println("Sequenz gelöscht.");
    }
  }

  // Speichern der Tastenaktionen in die Sequenz, wenn aufgenommen wird
  if (isRecording) {
    stopMotors(); // Motoren stoppen, während der Aufnahme
    if (button1State == LOW && sequenceIndex < 10) {
      sequence[sequenceIndex] = 1; // Vorwärts fahren in die Sequenz aufnehmen
      sequenceIndex++;
      lc.shutdown(0, false);  // Matrix einschalten
      displaySymbol(pfeile[2]);  // Geradeaus Symbol anzeigen
      delay(500); // Warte 1/2 Sekunde zwischen den Aktionen
      lc.shutdown(0, true);  // Matrix ausschalten
    } else if (button2State == LOW && sequenceIndex < 10) {
      sequence[sequenceIndex] = 2; // Links abbiegen in die Sequenz aufnehmen
      sequenceIndex++;
      lc.shutdown(0, false);  // Matrix einschalten
      displaySymbol(pfeile[0]);  // Links Symbol anzeigen
      delay(500); // Warte 1/2 Sekunde zwischen den Aktionen
      lc.shutdown(0, true);  // Matrix ausschalten
    } else if (button3State == LOW && sequenceIndex < 10) {
      sequence[sequenceIndex] = 3; // Rechts abbiegen in die Sequenz aufnehmen
      sequenceIndex++;
      lc.shutdown(0, false);  // Matrix einschalten
      displaySymbol(pfeile[3]);  // Rechts Symbol anzeigen
      delay(500); // Warte 1/2 Sekunde zwischen den Aktionen
      lc.shutdown(0, true);  // Matrix ausschalten
    }
  }
}

// Funktion zum Abspielen der gespeicherten Sequenz
void playSequence() {
  lc.shutdown(0, false);  // Matrix einschalten
  Serial.println("Playing sequence...");
  
  for (int i = 0; i < sequenceIndex; i++) {
    switch (sequence[i]) {
      case 1:
        moveForward();
        break;
      case 2:
        turnLeft();
        break;
      case 3:
        turnRight();
        break;
    }
    delay(1000); // Wartezeit zwischen den Befehlen
  }

  lc.clearDisplay(0); // Matrix löschen
  lc.shutdown(0, true);  // Matrix ausschalten
  Serial.println("Sequence playback finished.");
}
