#pragma once
// Gestione del touch screen NEXTION
bool initNex();
void pvsBtnNex(void *ptr);
void nxtBtnNex(void *ptr);
void vdnBtnNex(void *ptr);
void vupBtnNex(void *ptr);
// Gestione output su Nextion
void sendNextionCommand(const char* command);
void updateSCR_nex();
void updateTimeScr_nex();
////////////////////////////////////////////////////

