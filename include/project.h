#pragma once
//
#include <Arduino.h>
//
// Config
//
// flag di compilazione condizionale
#include "config/define.h"
// Parametri data ora in 2 lingue
#include "config/lang.h"
// macro funzioni di compilazione condizionale es. DEBUG_PRINT
#include "config/prepro_settings.h"
// configurazione dei pin e dei parametri dell'hw in uso
#include "config/hw_settings.h"
// configurazione dei parametri della prova: intervallo di lettuta e Nmax letture
#include "config/parametri_funzionamento.h"
//
// Librerie
//
#include "config/libs.h"
//
// variabili ed oggetti globali
//
#include "globals/GlobalVar.h"
#include "globals/GlobalObject.h"
#include "globals/index.h"
//
// Moduli
//
#include "modules/ota.h"
#include "modules/buttons.h"
#include "modules/clock.h"
#include "modules/display.h"
#include "modules/eeprom.h"
#include "modules/ir_remote.h"
#include "modules/stations.h"
#include "modules/web_server.h"
#include "modules/wifi_manager.h"
//
// Funzioni
//
#include "modules/map_volume_custom.h"






