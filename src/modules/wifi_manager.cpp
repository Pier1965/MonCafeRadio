#include "project.h"
bool wifi_connect(){
  WiFi.mode(WIFI_STA); // explicitly set mode, esp defaults to STA+AP 
  WiFi.config(INADDR_NONE, INADDR_NONE, INADDR_NONE, INADDR_NONE);
  WiFi.setHostname(hostname); //define hostname
  //
  WiFiManager wm;
  #ifdef TESTWIFI
    wm.resetSettings();
  #endif
  wm.setConfigPortalTimeout(TIMEOUT);
  bool res;
  res = wm.autoConnect(APEsp32); // password protected ap
  if(!res) {
    DEBUG_PRINTLN("Failed to connect");
    return(false);
  }
  else{
    WiFi.setSleep(false);
  }
  //if you get here you have connected to the WiFi
  DEBUG_PRINTLN("Connesso...");
  delay(2000); 
  return(true); 
}
//
//Connessione con wifimanager
void setSsidPw(){
    DEBUG_PRINTLN("\n Starting AP in clock mode");
    // Il portale non parte piu se non si cancellano i dati wifi
    // forse sono le librerie aggiornate???
    //reset settings - for testing
    WiFiManager wm;
    wm.resetSettings();
    DEBUG_PRINTLN("Reset config WiFi");
    delay(3000);
    ESP.restart();
    delay(5000);
}
