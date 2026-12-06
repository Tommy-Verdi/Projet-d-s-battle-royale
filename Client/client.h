#pragma once

#include "gestion_TCP.h"
#include "Metadata.h"
#include "Menu.h"
#define NB_MENU 10

extern MetaData metadata;
extern menu_t menus[NB_MENU];

void fin(int signale);