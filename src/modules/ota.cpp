#include "project.h"
void handleOtaDone(){
    if(!Update.hasError()){
        // Trasmissione avvenuta con successo
        server.send(200, "text/plain", "Trasmissione OK");
        delay(500);
        ESP.restart();
    } else {
        // Trasmissione fallita
        server.send(500, "text/plain", "Trasmissione KO");
    }
}
void handleOtaUpload(){
    HTTPUpload& upload = server.upload();
    if (upload.status == UPLOAD_FILE_START){
        // È iniziato ad arrivare il fw
        // Interrompo il flusso audio
        stream.stopSong();
        // spengo l'amplificatore se c'è
        #ifdef HWRCampli
            digitalWrite(HWRC, MODEAMPOFF);
        #endif
        if (!Update.begin(UPDATE_SIZE_UNKNOWN)){
            #ifdef DEBUG   
                Update.printError(Serial);
            #endif
        }
     } else if (upload.status == UPLOAD_FILE_WRITE){
        if (Update.write(upload.buf, upload.currentSize) != upload.currentSize){
            #ifdef DEBUG
                Update.printError(Serial);
            #endif
        }
     } else if (upload.status == UPLOAD_FILE_END){
        if (Update.end(true)) {
            DEBUG_PRINTLN("OTA completato!");
        } else {
            #ifdef DEBUG
                Update.printError(Serial);
            #endif
        }
     } else if (upload.status == UPLOAD_FILE_ABORTED){
        Update.abort(); 
     }
}
