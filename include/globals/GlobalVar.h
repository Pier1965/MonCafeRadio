#pragma once
#include <Arduino.h>
extern bool WMode, oldWMode;
// Timer
extern unsigned long elapsedTime;
// Timer spegnimento ampli
extern unsigned long offTimer;
// Numero di stazioni temporaneo
// Numero di stazioni effettivo verrà recuperato dal file degli streams
extern unsigned char NR;
// Debouncing parameters
extern long debT; //Debouncing Time in Milliseconds

// Volume e stazioni
extern unsigned int STATION;
extern unsigned int OLDSTATION;
extern int nxtButton;
extern int prvButton;
extern unsigned int VOLUME;
extern unsigned int OLDVOLUME;
// Server NTP e costanti trattamento ora e giorno
extern bool gotTime;
extern unsigned long startMillis;
extern unsigned long currentMillis;

///
extern const char *url;
extern unsigned long startWsMillis;
extern unsigned long currentWsMillis;
// Inizializzazione NEXTION
extern bool nexExists;
// Modulo radio FM
#ifdef FMMOD
    extern float frequency;    
#endif
