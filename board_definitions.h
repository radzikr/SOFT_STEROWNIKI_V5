#pragma once

/**
   @file config.h
   @brief Konfiguracja systemu sterownika - Wersja V_5_2
*/

#define SOFT_VERSION "2026.04.19 @KEDAR"

// =============================================================================
// SEKCJA 1: WYBÓR SPRZĘTU (HARDWARE SELECT)
// =============================================================================
//#define BOARD_V_5_2
#define BOARD_V_5_0_1
//#define BOARD_V_5_0_1_24x16A
//#define BOARD_V_5_0_1_20x10A
//#define BOARD_V_5_0


//#define BOARD_V_8RELAY_AC
//#define BOARD_WAVESHARE_ESP32_S3_ETH_8DI_8RO





#if defined(BOARD_V_5_0_1)
#include "BOARD_V_5_0_1.h"
#endif

#if defined(BOARD_V_5_0)
#include "BOARD_V_5_0.h"
#endif

#if defined(BOARD_V_5_2)
#include "BOARD_V_5_2.h"
#endif


#if defined(BOARD_V_8RELAY_AC)
#include "BOARD_V_8RELAY_AC.h"
#endif


#if defined(BOARD_WAVESHARE_ESP32_S3_ETH_8DI_8RO)
#include "BOARD_WAVESHARE_ESP32_S3_ETH_8DI_8RO.h"
#endif
