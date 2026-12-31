#pragma once
//WiFiMulti wifiMulti; // Er 02
extern WiFiClient client;
// decoder mp3
//VS1053 player(VS1053_CS, VS1053_DCS, VS1053_DREQ);
extern ESP32_VS1053_Stream stream;
// Interrupt
extern portMUX_TYPE mux;
// Sensore IR
extern IRrecv irrecv;
extern decode_results results;
// Oled Display
#ifdef OLEDJMDO
  extern Adafruit_SSD1306 display;
#endif
// Display TFT 2.8 ST7789
#ifdef ST7789
  extern Arduino_DataBus *bus;
  extern Arduino_GFX *display;
#endif
// Ora data
extern String time_string;
extern struct tm timeinfo;
extern time_t now;
extern String Data;
extern String Ora;
extern String minuti;
// Partenza del web server per la gestione delle radio memorizzate
extern WebServer server;
extern WebSocketsServer webSocket;
//
extern StaticJsonDocument<DIMJSONDOC> jsonDoc_tx;
extern JsonArray radioRecords;
// Documento json in cui memorizzarei le posizioni delle stazioni
// da modificare e l'operazione di modifica da fare
// due campi numerici Pos_1 Pos_2 e uno stringa Operation
extern StaticJsonDocument<200> jsonDoc_rx;
extern JsonArray radioAlterate;
extern JsonObject record;
// pacchetto json per invio info sazione e evolume alla pag html
extern StaticJsonDocument<200> jsonDoc_STVOL;
// Oggetto json stringhificato per comunicazione via websocket
extern String jsonString;
extern String jsonString1;
// Oggetti del display touch NEXTION
#ifdef NEXTOUCH
  extern NexButton pvsBtn;
  extern NexButton nxtBtn;
  extern NexButton vdnBtn;
  extern NexButton vupBtn;
  extern NexTouch *nex_list[];
#endif
// Modulo radio FM
#ifdef FMMOD
  extern TEA5767Radio radioFM;
#endif

