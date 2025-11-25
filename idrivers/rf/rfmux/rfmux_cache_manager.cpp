#include "rfmux_cache_manager.h"

using namespace RFMUX;


RFMUX_CACHE_MANAGER &RFMUX_CACHE_MANAGER::get()
{
    static RFMUX_CACHE_MANAGER *self(new RFMUX_CACHE_MANAGER);
    return *self;
}

RFMUX_CACHE_MANAGER::RFMUX_CACHE_MANAGER() {}
RFMUX_CACHE_MANAGER::~RFMUX_CACHE_MANAGER() {}
