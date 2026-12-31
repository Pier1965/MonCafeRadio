#pragma once
void webSocketEvent(byte num, WStype_t type, uint8_t * payload, size_t length);
void startServer();
// Upload del file lista radio
void handleUploadDone();
void handleFileUpload();
