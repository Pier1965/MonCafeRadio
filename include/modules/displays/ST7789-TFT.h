#pragma once
// funzione che pulisce lo schermo per aggirare i problemi di memoria che si hanno 
// con il NodeMcu WROOM e la funzione display->fillScreen
void clearScreen(uint16_t colore);
void clearScreen(uint16_t x0, uint16_t y0, uint16_t xw, uint16_t yh, uint16_t colore);
void initSCR();
void updateSCR();
void updateTimeScr();
void printSCR_notavail();
void printSCR_yesnet();
void printSCR_nomp3();
void printSCR_nonet();
void printSCR_attesaWL();
void updateAPSCR(unsigned int utimeout);
