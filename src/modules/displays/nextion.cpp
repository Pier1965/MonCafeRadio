#include "project.h"
#ifdef NEXTOUCH
    // Gestione del touch screen NEXTION
    // Inizializzazione Nextion
    bool initNex(){
        if(!nexInit()){
        DEBUG_PRINTLN("Errore di inizializzazione Nextion");
        return false;
      }
      pvsBtn.attachPop(pvsBtnNex, &pvsBtn);
      nxtBtn.attachPop(nxtBtnNex, &nxtBtn);
      vdnBtn.attachPop(vdnBtnNex, &vdnBtn);
      vupBtn.attachPop(vupBtnNex, &vupBtn);
      DEBUG_PRINTLN("NEXTION inizializzato");
      return true;
    }
    void pvsBtnNex(void *ptr){
      DEBUG_PRINTLN("Previous Station Nextion");
      if(STATION>0)
          STATION--;
        else
          STATION = NR-1;
        nxtButton = 0;
        prvButton = 1;
    }
    void nxtBtnNex(void *ptr){
      DEBUG_PRINTLN("Next Station Nextion");
        if(STATION<NR-1)
          STATION++;
        else
          STATION = 0;
        nxtButton = 1;
        prvButton = 0;
    }
    void vdnBtnNex(void *ptr){
      DEBUG_PRINTLN("Vol Up Nextion");
      VOLUME > DVOL ? VOLUME -= DVOL : VOLUME = 0;
    }
    void vupBtnNex(void *ptr){
      DEBUG_PRINTLN("Vol Down Nextion");
      VOLUME < (100 - DVOL) ? VOLUME += DVOL : VOLUME = 100;
    }
    /////////////////////////////////////////////////////
    // Gestione output su Nextion
    void sendNextionCommand(const char* command){
      nexSerial.print(command);
      nexSerial.write(0xFF);
      nexSerial.write(0xFF);
      nexSerial.write(0xFF);
    }
    void updateSCR_nex(){
      char comando[100];
      comando[0] = '\0';
      strcpy(comando, "g0.txt=\"");
      const char *nomeradio;
      record = radioRecords[STATION].as<JsonObject>();
      if(record.containsKey(POS3)){
        nomeradio = record[POS3];
      }
      strcat(comando, nomeradio);
      strcat(comando,"\"");
      sendNextionCommand(comando);
      // Invio numero stazione a Nextion
      char append[3];
      append[0] = '\0';
      comando[0] = '\0';
      strcpy(comando, "n0.val=");
      sprintf(append,"%d", STATION);
      strcat(comando, append);
      sendNextionCommand(comando);
      // Invio volume a Nextion
      append[0] = '\0';
      comando[0] = '\0';
      strcpy(comando, "j0.val=");
      sprintf(append,"%d", VOLUME);
      strcat(comando, append);
      sendNextionCommand(comando);
      // Invio data ora a Nextion
      comando[0] = '\0';
      strcpy(comando, "t0.txt=\"");
      strcat(comando, Data.c_str());
      strcat(comando, " - ");
      strcat(comando, Ora.c_str());
      strcat(comando, "\"");
      sendNextionCommand(comando);
      // Invio SSID e IP
      comando[0] = '\0';
      IPAddress LocalIP = WiFi.localIP();
      strcpy(comando, "g1.txt=\"SSID: ");
      strcat(comando, WiFi.SSID().c_str());
      strcat(comando, " - ");
      strcat(comando, "IP: ");
      for (int i=0; i<3; i++){
        append[0] = '\0';
        sprintf(append, "%d", LocalIP[i]);
        strcat(comando, append);
        strcat(comando, ".");
      }
      append[0] = '\0';
      sprintf(append, "%d", LocalIP[3]);
      strcat(comando, append);
      strcat(comando, " - ");
      strcat(comando, "Segnale: ");
      append[0] = '\0';
      sprintf(append, "%d", WiFi.RSSI());
      strcat(comando, append);
      strcat(comando, "\"");
      sendNextionCommand(comando);
    }
    void updateTimeScr_nex(){
      char comando[100];
      comando[0] = '\0';
      strcpy(comando, "g0.txt=\"");
      strcat(comando, Data.c_str());
      strcat(comando, " - ");
      strcat(comando, Ora.c_str());
      strcat(comando, "\"");
      sendNextionCommand(comando);
      // Invio numero stazione a Nextion
      char append[3];
      append[0] = '\0';
      comando[0] = '\0';
      strcpy(comando, "n0.val=");
      sprintf(append,"%d", STATION);
      strcat(comando, append);
      sendNextionCommand(comando);
      // Invio volume stazione a Nextion
      append[0] = '\0';
      comando[0] = '\0';
      strcpy(comando, "j0.val=");
      sprintf(append,"%d", VOLUME);
      strcat(comando, append);
      sendNextionCommand(comando);
      // Invio data ora a Nextion
      comando[0] = '\0';
      strcpy(comando, "t0.txt=\"OROLOGIO\"");
      sendNextionCommand(comando);
    }
#endif
