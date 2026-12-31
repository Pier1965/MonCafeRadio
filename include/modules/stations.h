#pragma once
// Funzione che aggiunge un record di 4 campi all'array di records jsonRecord
// passato (array)  del jsonDoc_tx
void addRadio(JsonArray& array, unsigned char field1, const char* field2, const char* field3, const char* field4);
// Funzione che cancella il record di posizione field1 dall'array di records passato
void delRadio(JsonArray& array, const unsigned char field1);
// Funzione che sposta il record di posizione field1 alla posizione field2
void moveRadio(JsonArray& array, const unsigned char field1, const unsigned char field2);
// Funzione che sposta il record di posizione field1 alla posizione field2
void swapRadio(JsonArray& array, const unsigned char field1, const unsigned char field2);
// Funzione di inizializzazione / recupero file lista radio e memorizzazione
// in un jsonDoc_tx per la memorizzazione delle radio e/o trasmissione al client
bool initRadioFileList();
// Funzione che aggiorna il recode json delle radio e il file html
bool updateFileRadio();
// Funzione che aggiorna la pagina web con stazione in onda e volume
bool updatePlayAndVolumeHtml();
// Funzione di connessione ad una data stazione
void connectToStation();
