#pragma once
//void setNumberStation(unsigned int digitSent);
void StartIR();
//-----------------------------------------------------------------------------------
// Elaborazione comandi da telecomando, tasto singolo e gestione canali a 2 cifre
void checkIR();
//-----------------------------------------------------------------------------------
// Controllo del cambio stato clock <-> radio in modalità clock del solo tasto reset
void checkResetIR();
