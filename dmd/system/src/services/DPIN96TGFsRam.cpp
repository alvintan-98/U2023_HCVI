#include <iomanip>
#include "dmd_addr.h"
#include "DPIN96TGFsRam.h"
#include "CSCGenericException.h"

#include "DPIN96_BI.h"
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

using namespace csc;
using namespace std;
using namespace LTXC;

CSCDPIN96TGFsRam::CSCDPIN96TGFsRam(Core::InstrumentInfo const * instInfo, UINT32 vpOffset):
  TG_FS_RAM_BYTE_SIZE( sizeof(unsigned int ) * S_TG_FS_RAM_A ),
  TG_FS_RAM_NUM( 4 ),
  TG_FMT_LOG_RAM_INDEX_MASK( 0x3f ),
  m_uiVPOffset( vpOffset ),
  m_pInstInfo(instInfo),
  m_dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"))
{
  for( UINT32 i=0; i < dpin96::IC_VPM_IO_CHAN_NUM; i++ ) {
    m_pTGFsRamA[i] = new char [TG_FS_RAM_BYTE_SIZE ];
    m_pTGFsRamB[i] = new char [TG_FS_RAM_BYTE_SIZE ];
    m_pTGFsRamC[i] = new char [TG_FS_RAM_BYTE_SIZE ];
    m_pTGFsRamD[i] = new char [TG_FS_RAM_BYTE_SIZE ];
    memset( m_pTGFsRamA[i], 0, TG_FS_RAM_BYTE_SIZE );
    memset( m_pTGFsRamB[i], 0, TG_FS_RAM_BYTE_SIZE );
    memset( m_pTGFsRamC[i], 0, TG_FS_RAM_BYTE_SIZE );
    memset( m_pTGFsRamC[i], 0, TG_FS_RAM_BYTE_SIZE );
  } 
}

CSCDPIN96TGFsRam::CSCDPIN96TGFsRam( CSCDPIN96TGFsRam & src ):
  TG_FS_RAM_BYTE_SIZE( sizeof(unsigned int ) * S_TG_FS_RAM_A ),
  TG_FS_RAM_NUM( 4 ),
  TG_FMT_LOG_RAM_INDEX_MASK( 0x3f ),
  m_pInstInfo(src.m_pInstInfo),
  m_dmdBus(src.m_dmdBus)
{

  m_uiVPOffset = src.m_uiVPOffset;
  for( UINT32 i=0; i < dpin96::IC_VPM_IO_CHAN_NUM; i++ ) {
    m_pTGFsRamA[i] = new char [TG_FS_RAM_BYTE_SIZE ];
    m_pTGFsRamB[i] = new char [TG_FS_RAM_BYTE_SIZE ];
    m_pTGFsRamC[i] = new char [TG_FS_RAM_BYTE_SIZE ];
    m_pTGFsRamD[i] = new char [TG_FS_RAM_BYTE_SIZE ];
    memcpy( m_pTGFsRamA[i], src.m_pTGFsRamA[i], TG_FS_RAM_BYTE_SIZE );
    memcpy( m_pTGFsRamB[i], src.m_pTGFsRamA[i], TG_FS_RAM_BYTE_SIZE );
    memcpy( m_pTGFsRamC[i], src.m_pTGFsRamA[i], TG_FS_RAM_BYTE_SIZE );
    memcpy( m_pTGFsRamC[i], src.m_pTGFsRamA[i], TG_FS_RAM_BYTE_SIZE );
  } 
}

CSCDPIN96TGFsRam::~CSCDPIN96TGFsRam()
{
  for( UINT32 i=0; i < dpin96::IC_VPM_IO_CHAN_NUM; i++ ) {
    delete []m_pTGFsRamA[i];
    m_pTGFsRamA[i] = 0;

    delete []m_pTGFsRamB[i];
    m_pTGFsRamB[i] = 0;

    delete []m_pTGFsRamC[i];
    m_pTGFsRamC[i] = 0;

    delete []m_pTGFsRamD[i];
    m_pTGFsRamD[i] = 0;
  }
}

#if 0
CSCDPIN96TGFsRam & CSCDPIN96TGFsRam::operator = ( CSCDPIN96TGFsRam & rhs )
{
  if( this != &rhs ) {
    m_pInstInfo = rhs.m_pInstInfo;
    m_uiVPOffset = rhs.m_uiVPOffset;
    for( UINT32 i=0; i < dpin96::IC_VPM_IO_CHAN_NUM; i++ ) {
      delete []m_pTGFsRamA[i];
      m_pTGFsRamA[i] = new char [TG_FS_RAM_BYTE_SIZE ];

      delete []m_pTGFsRamB[i];
      m_pTGFsRamB[i] = new char [TG_FS_RAM_BYTE_SIZE ];

      delete []m_pTGFsRamC[i];
      m_pTGFsRamC[i] = new char [TG_FS_RAM_BYTE_SIZE ];

      delete []m_pTGFsRamD[i];
      m_pTGFsRamD[i] = new char [TG_FS_RAM_BYTE_SIZE ];

      memcpy( m_pTGFsRamA[i], rhs.m_pTGFsRamA[i], TG_FS_RAM_BYTE_SIZE );
      memcpy( m_pTGFsRamB[i], rhs.m_pTGFsRamA[i], TG_FS_RAM_BYTE_SIZE );
      memcpy( m_pTGFsRamC[i], rhs.m_pTGFsRamA[i], TG_FS_RAM_BYTE_SIZE );
      memcpy( m_pTGFsRamC[i], rhs.m_pTGFsRamA[i], TG_FS_RAM_BYTE_SIZE );
    }   
  }
  return *this;
}
#endif

void CSCDPIN96TGFsRam::updateFromHardware()
{
  UINT32 addr     = 0;
  UINT32 pageNum  = dpin96::Page_Omni_0;
  UINT32 *pData;
  UINT32 i=0;
  UINT32 j=0;

  bool fstatus = false;
  const UINT32 MASK_RAM = 0xffffff;

  // first Omni 
  pageNum  = dpin96::Page_Omni_0;
  for( i=0; i <  dpin96::Num_Chans_On_Omni; i++ ) {

    //set chan regsiter
    fstatus = fstatus || (!setChanReg( 0, i+ m_uiVPOffset ));

    pData = (UINT32*) m_pTGFsRamA[i];
    for( j=0, addr = A_TG_FS_RAM_A; j < S_TG_FS_RAM_A; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & MASK_RAM;
      addr += 4;
    }

    pData = (UINT32*) m_pTGFsRamB[i];
    for( j=0, addr = A_TG_FS_RAM_B; j < S_TG_FS_RAM_B; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & MASK_RAM;
      addr += 4;
    }

    pData = (UINT32*) m_pTGFsRamC[i];
    for( j=0, addr = A_TG_FS_RAM_C; j < S_TG_FS_RAM_C; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & MASK_RAM;
      addr += 4;
    }

    pData = (UINT32*) m_pTGFsRamD[i];
    for( j=0, addr = A_TG_FS_RAM_D; j < S_TG_FS_RAM_D; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & MASK_RAM;
      addr += 4;
    }

    if( fstatus == true ) {
      cerr << "error: read/write dpin96 register " << endl;
      return;
    }
  }

  // 2nd Omni
  UINT32 offset = 48;
  pageNum  = dpin96::Page_Omni_1;
  for( i=offset; i <  dpin96::IC_VPM_IO_CHAN_NUM; i++ ) {

    //set chan regsiter
    fstatus = fstatus || (!setChanReg( 1, i+ m_uiVPOffset ));

    pData = (UINT32*) m_pTGFsRamA[i];
    for( j=0, addr = A_TG_FS_RAM_A; j < S_TG_FS_RAM_A; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & MASK_RAM;
      addr += 4;
    }

    pData = (UINT32*) m_pTGFsRamB[i];
    for( j=0, addr = A_TG_FS_RAM_B; j < S_TG_FS_RAM_B; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & MASK_RAM;
      addr += 4;
    }

    pData = (UINT32*) m_pTGFsRamC[i];
    for( j=0, addr = A_TG_FS_RAM_C; j < S_TG_FS_RAM_C; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & MASK_RAM;
      addr += 4;
    }

    pData = (UINT32*) m_pTGFsRamD[i];
    for( j=0, addr = A_TG_FS_RAM_D; j < S_TG_FS_RAM_D; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & MASK_RAM;
      addr += 4;
    }

    if( fstatus == true ) {
      cerr << "error: read/write dpin96 register " << endl;
      return;
    }
  }

  //required by OMNI chip
  setChanReg( 0, dpin96::IC_VPM_SYS_NULL );
  setChanReg( 1, dpin96::IC_VPM_SYS_NULL );

}

void CSCDPIN96TGFsRam::updateFromHardware( vector<csc::Channel> &vecChan )
{
    vector<csc::Channel>::const_iterator chanIter;
    for( chanIter =  vecChan.begin();
         chanIter != vecChan.end();
         ++chanIter ) {
        updateFromHardware( *chanIter );
    }
    setChanReg( 0, dpin96::IC_VPM_SYS_NULL );
    setChanReg( 1, dpin96::IC_VPM_SYS_NULL );
}

void CSCDPIN96TGFsRam::updateFromHardware( csc::Channel chanNum )
{
    const UINT32 MASK_RAM = 0xffffff;
    UINT32 addr     = 0;
    bool fstatus = false;
    UINT32 *pData;
    UINT32   pageNum  = dpin96::Page_Omni_0;
    Channel  currChan = 0;
    UINT32 omniNum    = 0;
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
    fstatus = fstatus || (!setChanReg( omniNum, currChan+ m_uiVPOffset ));

    pData = (UINT32*) m_pTGFsRamA[chanNum];
    for( j=0, addr = A_TG_FS_RAM_A; j < S_TG_FS_RAM_A; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & MASK_RAM;
      addr += 4;
    }

    pData = (UINT32*) m_pTGFsRamB[chanNum];
    for( j=0, addr = A_TG_FS_RAM_B; j < S_TG_FS_RAM_B; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & MASK_RAM;
      addr += 4;
    }

    pData = (UINT32*) m_pTGFsRamC[chanNum];
    for( j=0, addr = A_TG_FS_RAM_C; j < S_TG_FS_RAM_C; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & MASK_RAM;
      addr += 4;
    }

    pData = (UINT32*) m_pTGFsRamD[chanNum];
    for( j=0, addr = A_TG_FS_RAM_D; j < S_TG_FS_RAM_D; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & MASK_RAM;
      addr += 4;
    }

    if( fstatus == true ) {
        CSCErrorHardwareFailureException e("CSCDPIN96TGFsRam::updateFromHardware");
        e.setFormattedMessage(e.getFormat(), "read TG_FS_RAM");
        THROW_FORMAT(e); 
    }
  


}
bool CSCDPIN96TGFsRam::readDPIN96Reg( UINT32 pageSelect, UINT32 addr, UINT32 &data)
{
  // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
  // pageSel is not need with the new *.h file
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  reg.write(BI_PAGE, pageSelect);
  data = reg.read(addr);
  return true;
}

bool CSCDPIN96TGFsRam::writeDPIN96Reg( UINT32 pageSel, UINT32 addr, UINT32 data)
{
  // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
  // pageSel is not need with the new *.h file
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  reg.write(BI_PAGE, pageSel);
  reg.write(addr, data);
  return true;
}

bool CSCDPIN96TGFsRam::setChanReg( csc::UINT32 omni_num, csc::UINT32 chanNum )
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
  return (writeDPIN96Reg( pageNum, addr , chanNum));

}

csc::UINT32 CSCDPIN96TGFsRam::getFsRamIndex( UINT32 chanNum, UINT32 offSet, csc::keTG_Edge tgEdge )
{

  UINT32 *pData;
  switch( tgEdge ) {
  case csc::keTG_Edge_T0:
    pData = (UINT32 *)m_pTGFsRamA[chanNum];
    pData += offSet;
    break;
  case csc::keTG_Edge_T1:
    pData = (UINT32 *)m_pTGFsRamB[chanNum];
    pData += offSet;
    break;
  case csc::keTG_Edge_T2:
    pData = (UINT32 *)m_pTGFsRamC[chanNum];
    pData += offSet;
    break;
  case csc::keTG_Edge_T3:
    pData = (UINT32 *)m_pTGFsRamD[chanNum];
    pData += offSet;
    break;
  default:
    break;
  }
  *pData &= TG_FMT_LOG_RAM_INDEX_MASK;

  return *pData;
}


std::ostream& operator << (std::ostream &os, const CSCDPIN96TGFsRam & obj )
{
  UINT32 *pData;
  UINT32 i;

  os << "DPIN96TGFsRam: " << endl;
  for ( UINT32 ch =0; ch <  dpin96::IC_VPM_IO_CHAN_NUM; ch++ ) {

    os << "TG_FS_RAM_A:\tchannel =" << ch << endl;
    pData = (UINT32 *) obj.m_pTGFsRamA[ch];
    for (i =0; i <  S_TG_FS_RAM_A ; i++, pData++ ) {
      os << hex << showbase << setw(8) << i << "\t" << setw(8) << *pData << endl;                 
    }
    os << endl;
    
    os << "TG_FS_RAM_B:\tchannel =" << ch << endl;
    pData = (UINT32 *) obj.m_pTGFsRamB[ch];
    for( i=0; i < S_TG_FS_RAM_B; i++, pData++ ) {
      os << hex << showbase << setw(8) << i << "\t" << setw(8) << *pData << endl;
    }
    os << endl;    

    os << "TG_FS_RAM_C:\tchannel =" << ch << endl;
    pData = (UINT32 *) obj.m_pTGFsRamC[ch];
    for (i =0; i <  S_TG_FS_RAM_C ; i++, pData++ ) {
      os << hex << showbase << setw(8) << i << "\t" << setw(8) << *pData << endl;
    }
    os << endl;
    
    os << "TG_FS_RAM_D:\tchannel =" << ch << endl;
    pData = (UINT32 *) obj.m_pTGFsRamD[ch];
    for( i=0; i < S_TG_FS_RAM_D; i++, pData++ ) {
      os << hex << showbase << setw(8) << i << "\t" << setw(8) << *pData << endl;
    }
    os << endl;    
  }
  return os;
}
