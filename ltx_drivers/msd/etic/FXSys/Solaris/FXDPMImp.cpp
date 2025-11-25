#include "pattern_load.h"
#include "rtts_stubs.h"
#include "FXDPMImp.h"

FXDPMSolaris::FXDPMSolaris(): FXDPM()
{
    
}

const address_t FXDPMSolaris::Alloc(process_t process, address_t size, address_t module)
{
    PidType pid;
    address_t addr;
    EVP_ExecutionMode execMode = (m_execMode == MSD_PATTERN_EXEC_DVM) ? EVP_ExecuteDVM : EVP_ExecuteNormal;

    pid = ev_PT_alloc(MsdVSegmentID(), EVr_DPM, size, EVr_PT_NO_PMID, EVr_LOAD_PATTERNS, execMode);
    addr = ev_PT_size(TPA_0, EVr_BASE_ADDRESS, pid, NULL, NULL);
    if (addr > EVe_RTTS_ERRORS) {
        addr = INVALID_ADDR;
    }
    else
        m_pidMap[addr] = pid;

    return addr;
}

void FXDPMSolaris::Free(process_t process, address_t ptr)
{
    PidMap::iterator pid = m_pidMap.find(ptr);
    if (pid != m_pidMap.end()) {
        ev_PT_dealloc((*pid).second);
        m_pidMap.erase(pid);
    }
}

FXDPM* CreateDPM()
{
    FXDPM* dpm = new FXDPMSolaris();
    return dpm;
}

