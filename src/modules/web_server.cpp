#include "project.h"
void webSocketEvent(byte num, WStype_t type, uint8_t * payload, size_t length){
  switch (type) {
  case WStype_DISCONNECTED:
    DEBUG_PRINTLN("Client disconnected");
    break;
  case WStype_CONNECTED:
    DEBUG_PRINTLN("Client connected");
    webSocket.sendTXT(num, jsonString);
    updatePlayAndVolumeHtml();
    break;
  case WStype_TEXT:
    DeserializationError error = deserializeJson(jsonDoc_rx, payload);
    if(error){
      DEBUG_PRINTLN("Deserialization jsonDoc_rx failed");
      return;
    } else {
      DEBUG_PRINTLN("Gestione pacchetto jsonDoc_rx ricevuto da client");
      int msg_pos1  = jsonDoc_rx["pos1"];
      int msg_pos2  = jsonDoc_rx["pos2"];
      const char* msg_url = jsonDoc_rx["url"];
      const char* msg_cmd = jsonDoc_rx["cmd"];
      const char* msg_nome = jsonDoc_rx["nome"];
      const char* msg_gene = jsonDoc_rx["gene"];
      DEBUG_PRINTLN("-------------------------");
      DEBUG_PRINTLN("Pos1: " + String(msg_pos1));
      DEBUG_PRINTLN("Pos2: " + String(msg_pos2));
      DEBUG_PRINTLN("Url: " + String(msg_url));
      DEBUG_PRINTLN("Comando: " + String(msg_cmd));
      DEBUG_PRINTLN("Nome: " + String(msg_nome));
      DEBUG_PRINTLN("Genere: " + String(msg_gene));
      DEBUG_PRINTLN("-------------------------");
      String s_msg_cmd = (String) msg_cmd;
      if(s_msg_cmd == "play"){
        DEBUG_PRINTLN("Comando play");
        if(abs(msg_pos1) < NR)
          STATION = abs(msg_pos1);
        return;
      }
      if(s_msg_cmd == "vol"){
        DEBUG_PRINTLN("Comando vol");
        msg_pos1 = abs(msg_pos1);
        if(msg_pos1 <= 100)
          VOLUME = msg_pos1;
        else
          VOLUME = 100;
        return;
      }
      if(s_msg_cmd == "add"){
        DEBUG_PRINTLN("Comando add");
        DEBUG_PRINTLN(msg_pos1);
        DEBUG_PRINTLN(msg_url);
        DEBUG_PRINTLN(msg_nome);
        DEBUG_PRINTLN(msg_gene);
        DEBUG_PRINT("Ora ci sono ");
        DEBUG_PRINTDEC(NR);
        DEBUG_PRINTLN(" stazioni");
        //    
        addRadio( radioRecords, 
            msg_pos1,
            msg_url,
            msg_nome, 
            msg_gene
        );
        if(!updateFileRadio()){
            radioRecords.remove(NR);
        }
        return;
      }
      if(s_msg_cmd == "del"){
        DEBUG_PRINTLN("Comando del");
        delRadio(radioRecords, msg_pos1);
        if(!updateFileRadio()){
            DEBUG_PRINTLN("Impossibile cancellare lo stream");
        }
        return;
      }
      if(s_msg_cmd == "delP1P2"){
        DEBUG_PRINTLN("Comando del da P1 a P2");
        for(int i = 0; i < (msg_pos2-msg_pos1+1); i++)
          delRadio(radioRecords, msg_pos1);
        if(!updateFileRadio()){
            DEBUG_PRINTLN("Impossibile cancellare gli stream");
        }
        return;
      }
      if(s_msg_cmd == "move"){
        DEBUG_PRINTLN("Comando move");
        DEBUG_PRINT("Spostare Pos1: ");
        DEBUG_PRINTDEC(msg_pos1);
        DEBUG_PRINT(" alla Pos2: ");
        DEBUG_PRINTDEC(msg_pos2);
        DEBUG_PRINTLN();
        moveRadio(radioRecords, msg_pos1, msg_pos2);
        if(!updateFileRadio()){
            DEBUG_PRINTLN("Impossibile spostare lo stream");
        }
          return;
      }
      if(s_msg_cmd == "swap"){
        DEBUG_PRINTLN("Comando swap");
        DEBUG_PRINT("Scambiare Pos1: ");
        DEBUG_PRINTDEC(msg_pos1);
        DEBUG_PRINT(" con Pos2: ");
        DEBUG_PRINTDEC(msg_pos2);
        DEBUG_PRINTLN();
        swapRadio(radioRecords, msg_pos1, msg_pos2);
        if(!updateFileRadio()){
            DEBUG_PRINTLN("Impossibile scambiare gli stream");
        }
          return;
      }
      if(s_msg_cmd == "search"){
          DEBUG_PRINTLN("Comando search");
          return;
      }
      if(s_msg_cmd == "update"){
          DEBUG_PRINTLN("Comando update");
          webSocket.broadcastTXT(jsonString);
          return;
      }
      DEBUG_PRINTLN("Comando non previsto");
      DEBUG_PRINTLN(s_msg_cmd);
    }
    break;
  }
}
void handleUploadDone() {
    server.sendHeader("Location", "/");
    server.send(303);
}
void handleFileUpload() {
  static File uploadFile;
  constexpr const char* tmpFile = "/tmp_radio.json";
  HTTPUpload& upload = server.upload();

  if (upload.status == UPLOAD_FILE_START) {
    DEBUG_PRINT("Inizio upload JSON: ");
    DEBUG_PRINTLN(upload.filename);
    if (SPIFFS.exists(tmpFile)) {
      SPIFFS.remove(tmpFile);
    }
    uploadFile = SPIFFS.open(tmpFile, FILE_WRITE);
    if (!uploadFile) {
      DEBUG_PRINTLN("Impossibile aprire file temporaneo in scrittura");
    }
  } else if (upload.status == UPLOAD_FILE_WRITE) {
    if (uploadFile) {
      uploadFile.write(upload.buf, upload.currentSize);
    }
  } else if (upload.status == UPLOAD_FILE_END) {
    if (uploadFile) {
      uploadFile.close();
    }
    DEBUG_PRINT("Upload completato, byte ricevuti: ");
    DEBUG_PRINTLN(upload.totalSize);

    File file = SPIFFS.open(tmpFile, FILE_READ);
    if (!file) {
      DEBUG_PRINTLN("Impossibile riaprire il file temporaneo in lettura");
      return;
    }

    DeserializationError error = deserializeJson(jsonDoc_tx, file);
    file.close();

    if (error) {
      DEBUG_PRINT("JSON parsing failed: ");
      DEBUG_PRINTLN(error.c_str());
    } else {
      radioRecords = jsonDoc_tx.as<JsonArray>();
      if (!updateFileRadio()) {
        DEBUG_PRINTLN("Impossibile aggiornare la lista radio");
      }
    }

    if (SPIFFS.exists(tmpFile)) {
      SPIFFS.remove(tmpFile);
    }
  } else if (upload.status == UPLOAD_FILE_ABORTED) {
    if (uploadFile) {
      uploadFile.close();
    }
    if (SPIFFS.exists(tmpFile)) {
      SPIFFS.remove(tmpFile);
    }
    DEBUG_PRINTLN("Upload JSON annullato");
  }
}
void startServer() {
    server.on("/", [](){
        server.send(200, "text/html", htmlContent);
    });
    server.on("/update", HTTP_POST, handleOtaDone, handleOtaUpload);
    server.on("/upload", HTTP_POST, handleUploadDone, handleFileUpload);
    server.begin();
    delay(1000);
    DEBUG_PRINTLN("HTTP server started");
    webSocket.begin();
    webSocket.onEvent(webSocketEvent);
    jsonString = "";
    serializeJson(jsonDoc_tx, jsonString);
    DEBUG_PRINTLN("-------------- jsonString --------------------");
    DEBUG_PRINTLN(jsonString);
    DEBUG_PRINTLN("-------------- jsonString --------------------");
    delay(1000);
    webSocket.broadcastTXT(jsonString);
    DEBUG_PRINTLN("WebSocket server started");
}

