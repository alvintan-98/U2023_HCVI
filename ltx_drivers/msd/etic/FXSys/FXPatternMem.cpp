#include <FXPatternMem.h>
#include <EVm_Exception.h>
#include <FXConst.h>

const int32 FXPatternMem::CBALL_AUTO_INCREMENT_WRITE_BIT = 0x08;
const int32 FXPatternMem::CBALL_AUTO_INCREMENT_BIT = 0x04;

const unsigned char FXPatternMem::PIN_STATE_TO_DATA [] = {    
// must agree with enum ChannelValue from Core/Include/ChannelData.h
    0x02, //CV_0 = 0,
    0x03, //CV_1,
    0x04, //CV_L,
    0x05, //CV_H,
    0x02, //CV_W, register send
    0x07, //CV_V,
    0x00, //CV_M, = "X" in pattern do not care, mask output
    0x06, //CV_T, = "M" in pattern, compare mid-band
    0x02, //CV_S, = "N", DSP send without increment
    0x01, //CV_REP, // repeat previous vector
    0x02, //CV_SEND, = "S", DSP Send with increment
    0x04, //CV_DSPCOMP_INC = "<", compare to DSP send data, increment
    0x03, //CV_I, // inverted register send
    0x04, //CV_R, compare to register send
    0x05, //CV_C, compare to register send inverted
    0x04, //CV_DSPCOMP_NOINC = "|", compare to DSP send data, no increment
};

FXPatternMem::FXPatternMem()
    :m_chanMap(16), m_numSites(1), m_execMode(MSD_PATTERN_EXEC_SVM), 
     m_startAddr(INVALID_ADDR), m_bufferSize(0),
	 m_firstChanPgid(EV_Pgid::NIL), m_disableReadModifyWrite(false),
     m_autoIncrementEnabled(false)
{
    m_CurAddr = INVALID_ADDR;

}
                   
void FXPatternMem::ClearChannelMap()
{
    m_chanMap.clear();
	m_firstChanPgid = EV_Pgid::NIL;
    FreeBuffer();
}

void FXPatternMem::SetCurAddr ( const unsigned long addr )
{
    if (!IsValidAddr((address_t) addr)) 
        throw e_invalid_addr(addr, __FILE__, __LINE__);
    
    m_CurAddr = addr;
}

void FXPatternMem::SetAutoIncrementEnabled(bool enabled)
{
    m_autoIncrementEnabled = enabled;
    int32 exData = this->m_autoIncrementEnabled ? CBALL_AUTO_INCREMENT_BIT : 0x00;
    exData |= CBALL_AUTO_INCREMENT_WRITE_BIT;
    msd_write_int(CBALL, exData);
}

