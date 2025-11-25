#include "hmm_cache_manager.h"

using namespace mmWave_HMM;

HMM_CACHE_MANAGER &HMM_CACHE_MANAGER::get()
{
    static HMM_CACHE_MANAGER *self(new HMM_CACHE_MANAGER);
    return *self;
}

HMM_CACHE_MANAGER::HMM_CACHE_MANAGER() {}
HMM_CACHE_MANAGER::~HMM_CACHE_MANAGER() {}