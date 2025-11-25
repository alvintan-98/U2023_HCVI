#pragma once

#include "thor_driver/Thor/thor.h"

void DI_UILB_Connect(THOR_PORT thorSrcPort, THOR_PORT thorMsrPort, int rackNum /* 1-2 */, int enclosureNum /* 1-4 */);
void DI_UILB_DisConnect();
