#pragma once

//ISteamNetworkingSockets
#include "3rd_party\steam\ISteamNetworkingSockets.h"

//Xoring strings
#include "../utils/xorstr.h"


//additional includes

#define IP "127.0.0.1"
#define PORT 8878
#ifdef DEBUG_MODE 
#define TOKEN "YOUR_TOKEN"
#else
#define TOKEN "YOUR_TOKEN"
#endif


#define ALLOW_UDP

#define SUPPORTS_COMPRESSION 
#define CONFIG_FEATURE

#define SHARED_ESP_DATA_SIZE_LIMIT 1024

//GAME IDS
#define CSGO 1 << 0
#define RUST 1 << 1
#define APEX 1 << 2
#define EFT  1 << 3

#define CURRENT_GAME RUST