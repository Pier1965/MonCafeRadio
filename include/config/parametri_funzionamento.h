#pragma once
// incremento volume click
constexpr unsigned int DVOL = 5;
// Valori ritornati da cambio stazione o volume
constexpr unsigned int STNCH = 1;
constexpr unsigned int VOLCH = 2;
// gestione valori in flash eeprom
// memorizziamo STATION e VOLUME
constexpr unsigned int EEPROM_SIZE = 2;
// Tempo attesa riaccensione dopo spegnimento per evitare bump casse
constexpr unsigned long Tdebump = 10000;
// Upate time screen in modalità clock
constexpr unsigned long UPDATETMRSCR = 5000;
// Timeout access point e connessione
constexpr unsigned long TIMEOUT1 = 10;
constexpr unsigned long TIMEOUT = 120;
// Documento json in cui memorizzarei dati del file con la lista delle radio
// 50 radio 4 campi
#ifdef WROVER
  constexpr unsigned int DIMJSONDOC = 25600;
#endif
#ifdef WROOM
  constexpr unsigned int DIMJSONDOC = 12800;
#endif
// 
// Nome host e AP
constexpr const char* hostname  = "ESP32Radio";
constexpr const char* APEsp32   = "WebRadioAP";
// inclusione del file pagina web
constexpr const char* fileRadio = "/radio.txt";
//
// campi della stringa json
//
constexpr const char* POS1 = "pos";
constexpr const char* POS2 = "stream";
constexpr const char* POS3 = "nome";
constexpr const char* POS4 = "genere";
// Server NTP e costanti trattamento ora e giorno
constexpr const char* ntpServer= "pool.ntp.org";
constexpr long  gmtOffset_sec = 3600;   // Eastern Standard Time
constexpr int   daylightOffset_sec = 3600;
constexpr unsigned long updateTime = 60000; // 1 min aggiorno orologio su scr
constexpr unsigned long updateWsTime = 60000; // aggiornamento websocket
// gestione valori di input da pagina web per gestione degli stream
constexpr const char* PARAM_INPUT_1 = "pos1Delete";
constexpr const char* PARAM_INPUT_2 = "pos2Swap";
constexpr const char* PARAM_INPUT_3 = "pos3Swap";
constexpr const char* PARAM_INPUT_4 = "pos4AddStream";
constexpr const char* PARAM_INPUT_5 = "stream5AddStream";
constexpr const char* PARAM_INPUT_6 = "cerca6CercaKeyword";
constexpr const char* PARAM_INPUT_7 = "nomeStazione";
constexpr const char* PARAM_INPUT_8 = "genereStazione";
// Inserire qui la timezone come da ->  https://github.com/nayarsystems/posix_tz_db/blob/master/zones.csv
// Europe/Rome 	CET-1CEST,M3.5.0,M10.5.0/3
constexpr const char* timezone = "CET-1CEST,M3.5.0,M10.5.0/3";
