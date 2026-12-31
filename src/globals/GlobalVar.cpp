#include "project.h"
//
bool WMode, oldWMode;
// Timer
unsigned long elapsedTime;
// Timer spegnimento ampli
unsigned long offTimer;
// Numero di stazioni temporaneo
// Numero di stazioni effettivo verrà recuperato dal file degli streams
unsigned char NR = 2;
// Debouncing parameters
long debT = 50; //Debouncing Time in Milliseconds

// Volume e stazioni
unsigned int STATION = 0;
unsigned int OLDSTATION = STATION;
int nxtButton = 1;
int prvButton = 0;
unsigned int VOLUME = 50;
unsigned int OLDVOLUME = VOLUME;
// Server NTP e costanti trattamento ora e giorno
bool gotTime = false;
unsigned long startMillis;
unsigned long currentMillis;

///
const char *url;
unsigned long startWsMillis = 0;
unsigned long currentWsMillis = 0;
// Inizializzazione NEXTION
bool nexExists = false;
// Modulo radio FM
#ifdef FMMOD
    float frequency = 88.0;    
#endif
