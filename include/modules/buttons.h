#pragma once
// Gestione pulsanti e modalita clock <-> radio
void checkResetHw();
// Gestione pulsanti cambio canale
void checkPreviousButton();
void checkNextButton();
// Gestione pulsanti via interrupt regolazione volume
void checkvolumeDown();
void checkvolumeUp();
// controllo di tutti i pulsanti
void checkHwBtns();
// impostazione modalita pulsanti
void setupBtn();
// Scansione pulsanti
int checkButtons();

