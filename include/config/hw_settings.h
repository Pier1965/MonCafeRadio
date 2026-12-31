#pragma once
////////////////////////////////////////////////////////
// File per la configurazione delle opzioni hardware  //
////////////////////////////////////////////////////////
//
// Pin usato nella mia radio cucina
#define CUCINA
//
// Modulo radio FM se esistente <------------------------------ 
//#define FMMOD
#ifdef FMMOD
	#define RADIOMODE // <--------------- WEB o FM modalità di funzionamento
#endif
// Abilitazione spegnmento ampli audio con rele, se c'è
//#define HWRCampli
// Alcune combinaziono cpu / relè funzionano al contrario
#ifdef HWRCampli
    #define MODEAMPON HIGH //
    #define MODEAMPOFF LOW //
#endif
//
// SELEZIONARE UN DISPLAY DA USARE <---------------------------------
#define SCREEN
// Oled display JMDO 96C-1 OLED SSD1306
// SCL G22
// SDA 21
#define OLEDJMDO
// Display TFT 2.8" 320x240 ST7789
//#define ST7789
// Gestione NEXTION
// Verificare la seriale e i pin da usare in NexHardware.cpp -> nexInit(void)
// #define NEXTOUCH
//
// Modello Telecomando <-----------------------------
//#define APPLE_IR
//#define ELEGO_IR
//#define SAMS_IR
//#define CARMP3
//#define PHILIPSRC5340
//#define KC808 // Bianco
#define TANIX //SMART TV BOX TANIX TX5 MAX cucina
//#define ZODIAC // MonCafe 
//
// Codifica tasti di telecomandi a infrarossi
#include "ir_butt.h"
//
//  Definizione dimensione display selezionato
#ifdef SCREEN
	#ifdef OLEDJMDO
		#define SCREEN_WIDTH 128 // OLED display width, in pixels
		#define SCREEN_HEIGHT 64 // OLED display height, in pixels
		// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
		// The pins for I2C are defined by the Wire-library.
		// On an arduino UNO:       A4(SDA), A5(SCL)
		// On an arduino MEGA 2560: 20(SDA), 21(SCL)
		// On an arduino LEONARDO:   2(SDA),  3(SCL), ...
		// Esp32:   SDA -> G21, SCL -> G22
		#define OLED_RESET     4 // Reset pin # (or -1 if sharing Arduino reset pin)
		#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32
	#endif	
	#ifdef ST7789
		#define SCREEN_WIDTH 320 // OLED display width, in pixels
		#define SCREEN_HEIGHT 240 // OLED display height, in pixels
	#endif
#endif
//
// gpio
//
#include "gpio.h"

