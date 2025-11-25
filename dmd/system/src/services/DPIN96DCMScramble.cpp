#include "DPIN96DCMScramble.h"
#include "dmd_addr.h"
#include "CDPIN96RegDef.h"
#include "climits"
#include <string>

#include <iomanip>

#include "DPIN96_BI.h"
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

//#define DCM_LOOP_BACK_HW_DEBUG
using namespace std;
using namespace csc;
using namespace LTXC;

CSCDPIN96DCMScramble::CSCDPIN96DCMScramble(Core::InstrumentInfo const * instInfo,
    csc::UINT32 slot) :
    m_uiSlot(slot),
    m_pInstInfo(instInfo),
    m_dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"))
{
}

CSCDPIN96DCMScramble::CSCDPIN96DCMScramble( CSCDPIN96DCMScramble &src ) :
   m_dmdBus(src.m_dmdBus)
{
    // private constructor.. Not Allow to called
}

CSCDPIN96DCMScramble::~CSCDPIN96DCMScramble()
{
    clear();
}

bool CSCDPIN96DCMScramble::init()
{
    writeDCM_SCRAM_PSB_ENABLE( 0x0 );

    return true;
}


bool CSCDPIN96DCMScramble::clear()
{
    return true;
}


bool CSCDPIN96DCMScramble::readDPIN96Reg( csc::UINT32 pageNum, csc::UINT32 addr, 
                                          csc::UINT32 &data)
{
    // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, pageNum);
    data = reg.read(addr);
    return true; 
}


bool CSCDPIN96DCMScramble::writeDPIN96Reg( UINT32 pageNum, UINT32 addr, UINT32 data)
{
    // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, pageNum);
    reg.write(addr, data);
    return true;
}


bool CSCDPIN96DCMScramble::writeDCMScrambleMemory(int startIndex, int endIndex, csc::UINT32 *pData)
{
    bool fstatus = false;

    if( (endIndex - startIndex +1) > 32 ) {
        cerr << "invalid passing parameter " << endl;
        return false;
    }
   
    UINT32 *pTemp  = pData;
    UINT32 regAddr = A_IC_DCM_SCRAM_REMAP_VALUE + 4 * startIndex;
    UINT32 regPage = dpin96::Page_IC_0;

    for( int i= startIndex; i <= endIndex; i++ ) {

        *pTemp   = *pTemp & M_IC_DCM_SCRAM_REMAP_VALUE;
        fstatus = fstatus || (!writeDPIN96Reg( regPage, regAddr, *pTemp ));        
        regAddr+= 4;
        if( i != endIndex ){
            pTemp++;
        }
    }

    if( fstatus == true ){
        //throw exception
        CSCErrorHardwareFailureException e("writeDCMScrambleMemroy()");
        e.setFormattedMessage(e.getFormat(), "write DCM Scramble Memory");
        THROW_FORMAT(e);
    }

    return true;
}


bool CSCDPIN96DCMScramble::writeDCM_SCRAM_PSB_ENABLE( csc::UINT32 value)
{

   
    UINT32 regAddr = A_IC_DCM_SCRAM_PSB_ENABLE;
    UINT32 regPage = dpin96::Page_IC_0;

    return (writeDPIN96Reg( regPage, regAddr, value ));
}


bool CSCDPIN96DCMScramble::writeDCM_Scram_Mode_Width( CSC::Services::DCMScramblWdth scrmblWdth )
{
    
    UINT32 regAddr = A_IC_DCM_SCRAM_CSR1;
    UINT32 regPage = dpin96::Page_IC_0;
    UINT32 regData = 0x0;

    readDPIN96Reg( regPage, regAddr, regData );
    regData = regData & 0x1F;

    switch( scrmblWdth ){
    case CSC::Services::DCM_SCRAMBL_16BIT:
        regData = regData | (0x0 << 8 );
        break;
    case CSC::Services::DCM_SCRAMBL_32BIT:
        regData = regData | (0x1 << 8 );
        break;
    case CSC::Services::DCM_SCRAMBL_48BIT:
        regData = regData | (0x2 << 8 );
        break;
    case CSC::Services::DCM_SCRAMBL_64BIT:
        regData = regData | (0x3 << 8 );
        break;
    default:
        return false;
        break;
    }
#ifdef DCM_LOOP_BACK_HW_DEBUG
    regData = 0x1104;
    return (writeDPIN96Reg( regPage, regAddr, regData));
#else
    return (writeDPIN96Reg( regPage, regAddr, regData));
#endif

}


bool CSCDPIN96DCMScramble::writeDCM_Scram_Source( csc::UINT32 value)
{
    UINT32 regAddr = A_IC_DCM_SCRAM_CSR1;
    UINT32 regPage = dpin96::Page_IC_0;
    UINT32 regData = 0x0;
    bool   fstatus = false;

    fstatus = fstatus || (!readDPIN96Reg( regPage, regAddr, regData ));
    regData = regData & 0x3E0;

    switch( value ){
    case 0:
        regData = regData | 0x08;
        break;
    case 1:
        regData = regData | 0x09;
        break;
    default:
        return false;
        break;
    }
#ifdef DCM_LOOP_BACK_HW_DEBUG
    regData = 0x1104;
    fstatus = fstatus || (!writeDPIN96Reg( regPage, regAddr, regData));
#else
    fstatus = fstatus || (!writeDPIN96Reg( regPage, regAddr, regData));
#endif
    return (!fstatus );
}


bool CSCDPIN96DCMScramble::DCM_Scram_Abort( )
{    
    UINT32 regAddr = A_IC_DCM_SCRAM_CSR0;
    UINT32 regPage = dpin96::Page_IC_0;
    UINT32 regData = 0x02;
   
    if(writeDPIN96Reg( regPage, regAddr, regData) == false ){
        return false;
    }
    return true;
}

bool CSCDPIN96DCMScramble::DCM_Scram_Reset( )
{    
    UINT32 regAddr = A_IC_DCM_SCRAM_CSR0;
    UINT32 regPage = dpin96::Page_IC_0;
    UINT32 regData = 0x08;
   
    if(writeDPIN96Reg( regPage, regAddr, regData) == false ){
        return false;
    }
    return true;
}

