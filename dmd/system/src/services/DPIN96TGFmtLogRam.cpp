#include <iomanip>
#include "DPIN96TGFmtLogRam.h"
#include "dmd_addr.h"
#include "CSCGenericException.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"

#include "DPIN96_BI.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

using namespace std;
using namespace csc;
using namespace LTXC;

// RAM 0 MASK definition
const UINT32 M_TG_FMT_DD          = 0x00001f;
const UINT32 M_TG_FMT_MISC        = 0x0003e0;
const UINT32 M_TG_FMT_HIZ         = 0x007c00;
const UINT32 M_TG_FMT_CMP_HI      = 0x0f8000;
const UINT32 M_TG_FMT_CMP_LO_RAM0 = 0xf00000;

// RAM 1 MASK definition
const UINT32 M_TG_FMT_CMP_LO_RAM1 = 0x00000001;
const UINT32 M_TG_FMT_OW          = 0x0000001e;
const UINT32 M_TG_FMT_CW          = 0x000007e0;
const UINT32 M_TG_FMT_FF          = 0x0000f800;   
const UINT32 M_TG_FMT_IGNF        = 0x001f0000;  
const UINT32 M_TG_FMT_CAL         = 0x03e00000;     
const UINT32 M_TG_FMT_FMX         = 0x7c000000;
const UINT32 M_TG_FMT_DRV_EXP     = 0x80000000;

// RAM 0 shift definition
const UINT32 SH_TG_FMT_DD              = 0;
const UINT32 SH_TG_FMT_HIZ             = 10;
const UINT32 SH_TG_FMT_MISC            =  5;
const UINT32 SH_TG_FMT_CMP_HI          = 15;
const UINT32 SH_TG_FMT_CMP_LO_RAM0     = 20;

// RAM 1 shift definition
const UINT32 SH_TG_FMT_CMP_LO_RAM1     = 0;
const UINT32 SH_TG_FMT_OW              = 1;
const UINT32 SH_TG_FMT_CW              = 6;
const UINT32 SH_TG_FMT_FF              = 11;
const UINT32 SH_TG_FMT_IGNF            = 16;
const UINT32 SH_TG_FMT_CAL             = 21;
const UINT32 SH_TG_FMT_FMX             = 26;
const UINT32 SH_TG_FMT_DRV_EXP         = 31;
const UINT32 TG_FMT_LOG_RAM_BYTE_SIZE  = sizeof(unsigned int ) * S_TG_FMT_LOG_RAM0;

CSCDPIN96TGFmtLogRam::CSCDPIN96TGFmtLogRam(
  Core::InstrumentInfo const * instInfo,
  UINT32 vpOffset) :
  m_uiVPOffset( vpOffset ),
  m_bUpdate(false),
  m_dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"))
{
  m_pInstInfo = instInfo;

  for( UINT32 i=0; i < dpin96::IC_VPM_IO_CHAN_NUM; i++ ) {
    m_pTGFmtLogRam0[i] = new char [TG_FMT_LOG_RAM_BYTE_SIZE ];
    m_pTGFmtLogRam1[i] = new char [TG_FMT_LOG_RAM_BYTE_SIZE ];
    memset( m_pTGFmtLogRam0[i], 0, TG_FMT_LOG_RAM_BYTE_SIZE );
    memset( m_pTGFmtLogRam1[i], 0, TG_FMT_LOG_RAM_BYTE_SIZE );
  } 

}

CSCDPIN96TGFmtLogRam::CSCDPIN96TGFmtLogRam( CSCDPIN96TGFmtLogRam & src ) : m_dmdBus(src.m_dmdBus)
{
  m_pInstInfo = src.m_pInstInfo;
  m_uiVPOffset= src.m_uiVPOffset;
  m_bUpdate   = src.m_bUpdate;
  for( UINT32 i=0; i < dpin96::IC_VPM_IO_CHAN_NUM; i++ ) {
    m_pTGFmtLogRam0[i] = new char [TG_FMT_LOG_RAM_BYTE_SIZE ];
    m_pTGFmtLogRam1[i] = new char [TG_FMT_LOG_RAM_BYTE_SIZE ];
    memcpy( m_pTGFmtLogRam0[i], src.m_pTGFmtLogRam0[i], TG_FMT_LOG_RAM_BYTE_SIZE );
    memcpy( m_pTGFmtLogRam1[i], src.m_pTGFmtLogRam1[i], TG_FMT_LOG_RAM_BYTE_SIZE );
  } 
}


CSCDPIN96TGFmtLogRam::~CSCDPIN96TGFmtLogRam()
{
  // no delete m_pDev

  for( UINT32 i=0; i < dpin96::IC_VPM_IO_CHAN_NUM; i++ ) {
    delete []m_pTGFmtLogRam0[i];
    m_pTGFmtLogRam0[i] = 0;

    delete []m_pTGFmtLogRam1[i];
    m_pTGFmtLogRam1[i] = 0;

  }
}


void CSCDPIN96TGFmtLogRam::updateFromHardware()
{
  UINT32 addr     = 0;
  UINT32 pageNum  = dpin96::Page_Omni_0;
  UINT32 *pData;
  UINT32 i=0;
  UINT32 j=0;

  bool fstatus = false;

  if( m_bUpdate == false ) {
    // first Omni 
    pageNum  = dpin96::Page_Omni_0;
    for( i=0; i <  dpin96::Num_Chans_On_Omni; i++ ) {
      
      //set chan regsiter
      fstatus = fstatus || (!setChanReg( 0, i+ m_uiVPOffset ));
      
      pData = (UINT32*) m_pTGFmtLogRam0[i];
      for( j=0, addr = A_TG_FMT_LOG_RAM0; j < S_TG_FMT_LOG_RAM0; j++, pData++ ) {
	
	fstatus = fstatus || (!readPageDPIN96Reg( pageNum, addr, *pData ));
	*pData  = *pData & M_TG_FMT_LOG_RAM0;
	addr += 4;
      }
      
      pData = (UINT32*) m_pTGFmtLogRam1[i];
      for( j=0, addr = A_TG_FMT_LOG_RAM1; j < S_TG_FMT_LOG_RAM1; j++, pData++ ) {
	
	fstatus = fstatus || (!readPageDPIN96Reg( pageNum, addr, *pData ));
	*pData  = *pData & M_TG_FMT_LOG_RAM1;
	addr += 4;
      }
      
      if( fstatus == true ) {
        CSCErrorHardwareFailureException e("CSCDPIN96TGFmtLogRam::updateFromHardware");
        e.setFormattedMessage(e.getFormat(), "read TG_FMT_LOG_RAM");
        THROW_FORMAT(e); 
      }
    }
    
    // second Omni 
    UINT32 offset =48;
    pageNum  = dpin96::Page_Omni_1;
    for( i=offset; i <  dpin96::IC_VPM_IO_CHAN_NUM; i++ ) {
      
      //set chan regsiter
      fstatus = fstatus || (!setChanReg( 1, i + m_uiVPOffset ));
      
      pData = (UINT32*) m_pTGFmtLogRam0[i];
      for( j=0, addr = A_TG_FMT_LOG_RAM0; j < S_TG_FMT_LOG_RAM0; j++, pData++ ) {
	
	fstatus = fstatus || (!readPageDPIN96Reg( pageNum, addr, *pData ));
	*pData  = *pData & M_TG_FMT_LOG_RAM0;
	addr += 4;
      }
      
      pData = (UINT32*) m_pTGFmtLogRam1[i];
      for( j=0, addr = A_TG_FMT_LOG_RAM1; j < S_TG_FMT_LOG_RAM1; j++, pData++ ) {
	
	fstatus = fstatus || (!readPageDPIN96Reg( pageNum, addr, *pData ));
	*pData  = *pData & M_TG_FMT_LOG_RAM1;
	addr += 4;
      }
      
      if( fstatus == true ) {
        CSCErrorHardwareFailureException e("CSCDPIN96TGFmtLogRam::updateFromHardware");
        e.setFormattedMessage(e.getFormat(), "read TG_FMT_LOG_RAM");
        THROW_FORMAT(e); 
      }
    }
    
    //required by OMNI chip
    setChanReg( 0, dpin96::IC_VPM_SYS_NULL);
    setChanReg( 1, dpin96::IC_VPM_SYS_NULL);
   
    m_bUpdate = true;
  }
}

void CSCDPIN96TGFmtLogRam::updateFromHardware( vector<csc::Channel> &vecChannel )
{
  vector<csc::Channel>::const_iterator chanIter;
  for( chanIter = vecChannel.begin();
       chanIter != vecChannel.end();
       ++chanIter ) {
    updateFromHardware( *chanIter );
  }

  setChanReg( 0, dpin96::IC_VPM_SYS_NULL);
  setChanReg( 1, dpin96::IC_VPM_SYS_NULL);
}

void CSCDPIN96TGFmtLogRam::updateFromHardware( csc::Channel chanNum )
{

  UINT32 addr     = 0;
  bool fstatus = false;
  UINT32 *pData;
  UINT32   pageNum  = dpin96::Page_Omni_0;
  Channel  currChan = 0;
  UINT32   omniNum  = 0;
  if( chanNum < dpin96::Num_Chans_On_Omni ){
    pageNum  = dpin96::Page_Omni_0;
    currChan = chanNum;
    omniNum  = 0;
  } else {
    pageNum  = dpin96::Page_Omni_1;
    currChan = chanNum;
    omniNum  = 1;
  }
  
  int j;
  //set chan regsiter
  fstatus = fstatus || (!setChanReg( omniNum, currChan+ m_uiVPOffset ));
  pData = (UINT32*) m_pTGFmtLogRam0[chanNum];
  for( j=0, addr = A_TG_FMT_LOG_RAM0; j < S_TG_FMT_LOG_RAM0; j++, pData++ ) {
    
    fstatus = fstatus || (!readPageDPIN96Reg( pageNum, addr, *pData ));
    *pData  = *pData & M_TG_FMT_LOG_RAM0;
    addr += 4;
  }
  
  pData = (UINT32*) m_pTGFmtLogRam1[chanNum];
  for( j=0, addr = A_TG_FMT_LOG_RAM1; j < S_TG_FMT_LOG_RAM1; j++, pData++ ) {
    
    fstatus = fstatus || (!readPageDPIN96Reg( pageNum, addr, *pData ));
    *pData  = *pData & M_TG_FMT_LOG_RAM1;
    addr += 4;
  }
  
  if( fstatus == true ) {
    CSCErrorHardwareFailureException e("CSCDPIN96TGFmtLogRam::updateFromHardware");
    e.setFormattedMessage(e.getFormat(), "read TG_FMT_LOG_RAM");
    THROW_FORMAT(e); 
  }
  
}

bool CSCDPIN96TGFmtLogRam::readPageDPIN96Reg( UINT32 pageSelect, UINT32 address, UINT32 &data)
{
  // change each caller to use XDB register *.h file as they call the readPageDPIN96Reg directly
  // pageSel is not need with the new *.h file

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  reg.write(BI_PAGE, pageSelect);
  data = reg.read(address);
  return true;
}

bool CSCDPIN96TGFmtLogRam::writePageDPIN96Reg( UINT32 pageSelect, UINT32 address, UINT32 data)
{
  // change each caller to use XDB register *.h file as they call the writePageDPIN96Reg directly
  // pageSel is not need with the new *.h file
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  reg.write(BI_PAGE, pageSelect);
  reg.write(address, data);
  return true;
}

bool CSCDPIN96TGFmtLogRam::setChanReg( csc::UINT32 omni_num, csc::UINT32 chanNum )
{
  UINT32 pageNum = dpin96::Page_Omni_0;
  UINT32 addr    =  A_CHAN_REG; 

  switch( omni_num ){
  case 0:
    pageNum = dpin96::Page_Omni_0;
    break;
  case 1:
    pageNum = dpin96::Page_Omni_1;
    break;
  default:
    pageNum = dpin96::Page_Omni_All;
    break;
  }
  
  chanNum = chanNum & M_CHAN_REG;
  return (writePageDPIN96Reg( pageNum, addr , chanNum));

}


void CSCDPIN96TGFmtLogRam::getFmt_DD( UINT32 chanNum, UINT32 offset, dpin96::keTG_Fmt &tgFmt )
{
  if( chanNum >= dpin96::IC_VPM_IO_CHAN_NUM ) {
    cerr << "Error: invalid cahnNum " << chanNum << endl;
    return;
  }

  /*
  if( chanNum >= dpin96::Num_Chans_On_Omni ){
    chanNum -= dpin96::Num_Chans_On_Omni;
  }
  */

  UINT32 *pData = (UINT32 *) m_pTGFmtLogRam0[chanNum];
  pData += offset;
  tgFmt =  (dpin96::keTG_Fmt)((*pData & M_TG_FMT_DD) >> SH_TG_FMT_DD);

}


void CSCDPIN96TGFmtLogRam::getFmt_HIZ( UINT32 chanNum, UINT32 offset, dpin96::keTG_Fmt &tgFmt )
{
  if( chanNum >= dpin96::IC_VPM_IO_CHAN_NUM ) {
    cerr << "Error: invalid cahnNum " << chanNum << endl;
    return;
  }
  /*
  if( chanNum >= dpin96::Num_Chans_On_Omni ){
    chanNum -= dpin96::Num_Chans_On_Omni;
  }
  */
  
  UINT32 *pData = (UINT32 *) m_pTGFmtLogRam0[chanNum];
  pData += offset;
  tgFmt =  (dpin96::keTG_Fmt)((*pData & M_TG_FMT_HIZ) >> SH_TG_FMT_HIZ);
}

void CSCDPIN96TGFmtLogRam::getFmt_IgnFail( UINT32 chanNum, UINT32 offset, dpin96::keTG_Fmt &tgFmt )
{
  if( chanNum >= dpin96::IC_VPM_IO_CHAN_NUM ) {
    cerr << "Error: invalid cahnNum " << chanNum << endl;
    return;
  }
  /*
  if( chanNum >= dpin96::Num_Chans_On_Omni ){
    chanNum -= dpin96::Num_Chans_On_Omni;
  }
  */
  
  UINT32 *pData = (UINT32 *) m_pTGFmtLogRam1[chanNum];
  pData += offset;
  tgFmt =  (dpin96::keTG_Fmt)((*pData & M_TG_FMT_IGNF) >> SH_TG_FMT_IGNF);
}

void CSCDPIN96TGFmtLogRam::getFmt_HiCmp(  UINT32 chanNum, UINT32 offset, dpin96::keTG_Fmt &tgFmt)
{
  if( chanNum >= dpin96::IC_VPM_IO_CHAN_NUM ) {
    cerr << "Error: invalid cahnNum " << chanNum << endl;
    return;
  }

  /*
  if( chanNum >= dpin96::Num_Chans_On_Omni ){
    chanNum -= dpin96::Num_Chans_On_Omni;
  }
  */
  
  UINT32 *pData = (UINT32 *) m_pTGFmtLogRam0[chanNum];
  pData += offset;
  tgFmt =  (dpin96::keTG_Fmt)((*pData & M_TG_FMT_CMP_HI) >> SH_TG_FMT_CMP_HI);

}
void CSCDPIN96TGFmtLogRam::getFmt_LoCmp(  UINT32 chanNum, UINT32 offset, dpin96::keTG_Fmt &tgFmt )
{
  
  if( chanNum >= dpin96::IC_VPM_IO_CHAN_NUM ) {
    cerr << "Error: invalid cahnNum " << chanNum << endl;
    return;
  }

  /*
  if( chanNum >= dpin96::Num_Chans_On_Omni ){
    chanNum -= dpin96::Num_Chans_On_Omni;
  }
  */
  
  UINT32 *pData = (UINT32 *) m_pTGFmtLogRam0[chanNum];
  pData += offset;
  UINT32 tempData =(*pData & M_TG_FMT_CMP_LO_RAM0) >> SH_TG_FMT_CMP_LO_RAM0;

  pData = (UINT32 *) m_pTGFmtLogRam1[chanNum];
  pData += offset;
  UINT32 tempData2 = (*pData << 4 ) & 0x10;
  tgFmt =  (dpin96::keTG_Fmt) (tempData | tempData2 );
}

void CSCDPIN96TGFmtLogRam::getFmt_OpWnd(  UINT32 chanNum, UINT32 offset, dpin96::keTG_Fmt &tgFmt )
{
  if( chanNum >= dpin96::IC_VPM_IO_CHAN_NUM ) {
    cerr << "Error: invalid cahnNum " << chanNum << endl;
    return;
  }
  /*
  if( chanNum >= dpin96::Num_Chans_On_Omni ){
    chanNum -= dpin96::Num_Chans_On_Omni;
  }
  */
  
  UINT32 *pData = (UINT32 *) m_pTGFmtLogRam1[chanNum];
  pData += offset;
  tgFmt =  (dpin96::keTG_Fmt)((*pData & M_TG_FMT_OW) >> SH_TG_FMT_OW);
}


csc::UINT32 CSCDPIN96TGFmtLogRam::getFmt_DrvExp( csc::UINT32 chanNum, csc::UINT32 offset)
{
  if( chanNum >= dpin96::IC_VPM_IO_CHAN_NUM ) {
    cerr << "Error: invalid cahnNum " << chanNum << endl;
    return 0;
  }

 /*
  if( chanNum >= dpin96::Num_Chans_On_Omni ){
    chanNum -= dpin96::Num_Chans_On_Omni;
  }
 */
  
  UINT32 *pData = (UINT32 *) m_pTGFmtLogRam1[chanNum];
  UINT32 retData= 0x0;
  pData += offset;
  retData = (*pData & M_TG_FMT_DRV_EXP) >> SH_TG_FMT_DRV_EXP;
  return retData;
}

std::ostream& operator << (std::ostream &os, const CSCDPIN96TGFmtLogRam& obj )
{
  UINT32 *pData;
  UINT32 i;

  os << "DPIN96TGFmtRam: " << endl;
  for (UINT32 ch =0; ch <  dpin96::IC_VPM_IO_CHAN_NUM; ch++ ) {
    os << "FMT_LOG_RAM0:\tchannel =" << ch << endl;
    pData = (UINT32 *) obj.m_pTGFmtLogRam0[ch];
    os << setw(8) << "offset" << "\t" << setw(8) << "value" << endl;
    for (i =0; i <  S_TG_FMT_LOG_RAM0 ; i++, pData++ ) {
      os << hex << showbase << setw(8) << i << "\t" << setw(8) << *pData << endl;
    }
    os << endl;
    
    os << "FMT_LOG_RAM1::\tchannel =" << ch << endl;
    pData = (UINT32 *) obj.m_pTGFmtLogRam0[ch];
    pData = (UINT32 *) obj.m_pTGFmtLogRam1[ch];
    for( i=0; i < S_TG_FMT_LOG_RAM1; i++, pData++ ) {
      os << hex << showbase << setw(8) << i << "\t" << setw(8) << *pData << endl;          
    }
    os << endl;
    
  }

  return os;
}

