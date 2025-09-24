/*
	Autor: Bruno Vega
	Fecha: 2025
    Blink usando Maquina de Estados Finitos (MEF) dentro de clases para poder controlar
    multiples LEDs de forma independiente.
	CC0 1.0 Universal (CC0 1.0) Public Domain Dedication
*/

#include <Arduino.h>
#define LEDPIN 11 //Pin del LED

class ledBlinker { 
  public:
    ledBlinker(char pin) //Constructor de objetos
	: PIN(pin),
	  TIEMPO(0),
	  t(0), 
	  out(false), 
	  currentState(INIT) {} 
    
    void update() { 
      if(currentState == INIT) { //Estado INIT
          t = TIEMPO;
          pinMode(PIN, OUTPUT);
          currentState = (TIEMPO > 0) ? ON : INIT;
      }
      
      if (currentState == ON && t > 0) { //Tiempo Encendido
          t--;
      }
      if (currentState == ON && t == 0) { //Estado ON
          out = true;
          t = TIEMPO;
          currentState = OFF;
      }
      if (currentState == OFF && t > 0) { //Tiempo Apagado
          t--;
      }
      if (currentState == OFF && t == 0) { //Estado OFF
          out = false;
          t = TIEMPO;
          currentState = ON;
      }
      
      digitalWrite(PIN, out);
    }

    void setPeriod(int nuevoTiempo) {//Funcion para Asignar Periodo
      TIEMPO = nuevoTiempo;
    }

  private: //Declaracion de Variables Privadas
    char PIN;
    int TIEMPO;
    int t; 
    bool out;

    enum State { INIT, ON, OFF };
    State currentState;
};

ledBlinker led1(LEDPIN); //Instanciador de Objetos LEDBlinker {NOMBRE}(PIN)

void setup() {
    led1.setPeriod(1000); //Periodo led1 1000mS
}

void loop() {
    led1.update(); //Actualizacion de la MEF
}
