#pragma once



#if defined(BOARD_V_5_2) || defined(BOARD_V_5_0_1) || defined(BOARD_V_5_0)

constexpr int rsEkspanderNumberRelay[]  = { 0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1 };
constexpr int rsPinUpRelay[]            = { 0,  2,  4,  6,  8, 10, 12, 14,  0,  2,  4,  6,  8, 10, 12, 14 };
constexpr int rsPinDownRelay[]          = { 1,  3,  5,  7,  9, 11, 13, 15,  1,  3,  5,  7,  9, 11, 13, 15 };

constexpr int rsEkspanderNumberButton[] = { 2,  2,  2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3,  3,  3,  3 };
constexpr int rsPinUpButton[]           = { 0,  2,  4,  6,  8, 10, 12, 14,  0,  2,  4,  6,  8, 10, 12, 14 };
constexpr int rsPinDownButton[]         = { 1,  3,  5,  7,  9, 11, 13, 15,  1,  3,  5,  7,  9, 11, 13, 15 };

constexpr int EkspanderNumberRelay[]    = { 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 };
constexpr int relayPin[]                = { 0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15,  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15 };

constexpr int EkspanderNumberButton[]   = { 2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2, 2,   3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3, 255, 255, 255, 255, 255, 255, 255, 255 };
constexpr int buttonPin[]               = { 0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15,  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15,   1,   2,   3,   4,   5,   6,   7,   8 };








#elif defined(BOARD_V_8RELAY_AC)

constexpr byte rsEkspanderNumberRelay[]  = { 0,  0,  0,  0 };
constexpr byte rsPinUpRelay[]            = { 0,  2,  4,  6 };
constexpr byte rsPinDownRelay[]          = { 1,  3,  5,  7 };

//constexpr byte rsEkspanderNumberButton[] = { 0,  0,  0,  0 };
//constexpr byte rsPinUpButton[]           = { 8, 10, 12, 14 };
//constexpr byte rsPinDownButton[]         = { 9, 11, 13, 15 };

constexpr byte EkspanderNumberRelay[]    = { 0,  0,  0,  0,  0,  0,  0,  0 };
constexpr byte relayPin[]                = { 0,  1,  2,  3,  4,  5,  6,  7 };

constexpr byte EkspanderNumberButton[]   = { 0,  0,  0,  0,  0,  0,  0,  0,   255, 255, 255, 255 };
constexpr byte buttonPin[]               = { 8,  9, 10, 11, 12, 13, 14, 15,   34,   35,  36,  39 };




#elif defined(BOARD_WAVESHARE_ESP32_S3_ETH_8DI_8RO)


constexpr byte rsEkspanderNumberRelay[]  = { 0,  0,  0,  0 };
constexpr byte rsPinUpRelay[]            = { 0,  2,  4,  6 };
constexpr byte rsPinDownRelay[]          = { 1,  3,  5,  7 };

//constexpr byte rsEkspanderNumberButton[] = { 0,  0,  0,  0 };
//constexpr byte rsPinUpButton[]           = { 4,  6,  8, 10 };
//constexpr byte rsPinDownButton[]         = { 5,  7 , 9, 11 };

constexpr byte EkspanderNumberRelay[]    = { 0,  0,  0,  0,  0,  0,  0,  0 };
constexpr byte relayPin[]                = { 7,  6,  5,  4,  3,  2,  1,  0 };

constexpr byte EkspanderNumberButton[]   = { 255, 255, 255, 255, 255, 255, 255, 255 };
constexpr byte buttonPin[]               = {  4,    5,   6,   7,   8,   9,  10,  11 };





#endif
