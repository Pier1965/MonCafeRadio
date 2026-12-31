#include "project.h"
//WiFiMulti wifiMulti; // Er 02
WiFiClient client;
// decoder mp3
//VS1053 player(VS1053_CS, VS1053_DCS, VS1053_DREQ);
ESP32_VS1053_Stream stream;
// Interrupt
portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
// Sensore IR
IRrecv irrecv(kRecvPin);
decode_results results;
// Oled Display
#ifdef OLEDJMDO
  Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
#endif
// Display TFT 2.8 ST7789
#ifdef ST7789
  Arduino_DataBus *bus = new Arduino_ESP32SPI(TFT_DC /* DC */, TFT_CS /* CS */, TFT_SCL /* SCK */, TFT_SDA /* MOSI */, GFX_NOT_DEFINED /* MISO */, VSPI /* spi_num */);
  Arduino_GFX *display = new Arduino_ST7789(  bus, TFT_RST /* RST */, 1 /* rotation */);
#endif
// Ora data
String time_string;
struct tm timeinfo;
time_t now;
String Data;
String Ora;
String minuti;
//
// Partenza del web server per la gestione delle radio memorizzate
WebServer server(80);
WebSocketsServer webSocket = WebSocketsServer(81);
//
StaticJsonDocument<DIMJSONDOC> jsonDoc_tx;
JsonArray radioRecords = jsonDoc_tx.to<JsonArray>();
// Documento json in cui memorizzarei le posizioni delle stazioni
// da modificare e l'operazione di modifica da fare
// due campi numerici Pos_1 Pos_2 e uno stringa Operation
StaticJsonDocument<200> jsonDoc_rx;
JsonArray radioAlterate = jsonDoc_rx.to<JsonArray>();
JsonObject record;
// pacchetto json per invio info sazione e evolume alla pag html
StaticJsonDocument<200> jsonDoc_STVOL;
// Oggetto json stringhificato per comunicazione via websocket
String jsonString = "";
String jsonString1 = "";
// Oggetti del display touch NEXTION
#ifdef NEXTOUCH
  NexButton pvsBtn = NexButton(0, 2, "b1");
  NexButton nxtBtn = NexButton(0, 3, "b2");
  NexButton vdnBtn = NexButton(0, 4, "b3");
  NexButton vupBtn = NexButton(0, 5, "b4");
  NexTouch *nex_list[] = {
    &pvsBtn,
    &nxtBtn,
    &vdnBtn,
    &vupBtn,
    NULL
  };
#endif
// Modulo radio FM
#ifdef FMMOD
  TEA5767Radio radioFM = TEA5767Radio();
#endif

