#include "DPIN96TGTsetRam.h"
#include "system/include/rtlib/dmd_addr.h"
#include "climits"
#include "CSCGenericException.h"

#include <iomanip>

#include "DPIN96_BI.h"
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

using namespace std;
using namespace csc;
using namespace LTXC;

CSCDPIN96TGTsetRam::CSCDPIN96TGTsetRam(Core::InstrumentInfo const * instInfo, UINT32 vpOffset ):
  TG_RAM_BYTE_SIZE( sizeof(unsigned int )  * S_TG_TS_RAM_A ),
  m_uiVPOffset( vpOffset),
  m_pInstInfo(instInfo),
  m_dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"))
{
  UINT32 i = 0;

  for( i=0; i < dpin96::IC_VPM_IO_CHAN_NUM; i++ ) {
    m_pTGA_Data[i] = new char [TG_RAM_BYTE_SIZE ];
    m_pTGB_Data[i] = new char [TG_RAM_BYTE_SIZE ];
    m_pTGC_Data[i] = new char [TG_RAM_BYTE_SIZE ];
    m_pTGD_Data[i] = new char [TG_RAM_BYTE_SIZE ];

    memset( m_pTGA_Data[i], 0, TG_RAM_BYTE_SIZE );
    memset( m_pTGB_Data[i], 0, TG_RAM_BYTE_SIZE );
    memset( m_pTGC_Data[i], 0, TG_RAM_BYTE_SIZE );
    memset( m_pTGD_Data[i], 0, TG_RAM_BYTE_SIZE );
  }
}

CSCDPIN96TGTsetRam::CSCDPIN96TGTsetRam( CSCDPIN96TGTsetRam &src ):
  TG_RAM_BYTE_SIZE( sizeof(unsigned int )  * S_TG_TS_RAM_A ), m_dmdBus(src.m_dmdBus) 
{
  m_pInstInfo    = src.m_pInstInfo;
  m_uiVPOffset   = src.m_uiVPOffset;

  for( UINT32 i=0; i < dpin96::IC_VPM_IO_CHAN_NUM; i++ ) {
    m_pTGA_Data[i] = new char [TG_RAM_BYTE_SIZE ];
    m_pTGB_Data[i] = new char [TG_RAM_BYTE_SIZE ];
    m_pTGC_Data[i] = new char [TG_RAM_BYTE_SIZE ];
    m_pTGD_Data[i] = new char [TG_RAM_BYTE_SIZE ];

    memcpy( m_pTGA_Data[i], src.m_pTGA_Data[i], TG_RAM_BYTE_SIZE );
    memcpy( m_pTGB_Data[i], src.m_pTGB_Data[i], TG_RAM_BYTE_SIZE );
    memcpy( m_pTGC_Data[i], src.m_pTGC_Data[i], TG_RAM_BYTE_SIZE );
    memcpy( m_pTGD_Data[i], src.m_pTGD_Data[i], TG_RAM_BYTE_SIZE );
  }
}

CSCDPIN96TGTsetRam::~CSCDPIN96TGTsetRam()
{
  for( UINT32 i=0; i < dpin96::IC_VPM_IO_CHAN_NUM; i++ ) {
    delete []m_pTGA_Data[i];
    m_pTGA_Data[i] = 0;

    delete []m_pTGB_Data[i];
    m_pTGB_Data[i] = 0;

    delete []m_pTGC_Data[i];
    m_pTGC_Data[i] = 0;

    delete []m_pTGD_Data[i];
    m_pTGD_Data[i] = 0;
  }
}

#if 0
CSCDPIN96TGTsetRam& CSCDPIN96TGTsetRam::operator = ( CSCDPIN96TGTsetRam & rhs )
{
  if( &rhs != this ) {
    m_pInstInfo  = rhs.m_pInstInfo;
    m_uiVPOffset = rhs.m_uiVPOffset;
    for( UINT32 i=0; i < dpin96::IC_VPM_IO_CHAN_NUM; i++ ) {
      m_pTGA_Data[i] = new char [TG_RAM_BYTE_SIZE ];
      m_pTGB_Data[i] = new char [TG_RAM_BYTE_SIZE ];
      m_pTGC_Data[i] = new char [TG_RAM_BYTE_SIZE ];
      m_pTGD_Data[i] = new char [TG_RAM_BYTE_SIZE ];
      
      memcpy( m_pTGA_Data[i], rhs.m_pTGA_Data[i], TG_RAM_BYTE_SIZE );
      memcpy( m_pTGB_Data[i], rhs.m_pTGB_Data[i], TG_RAM_BYTE_SIZE );
      memcpy( m_pTGC_Data[i], rhs.m_pTGC_Data[i], TG_RAM_BYTE_SIZE );
      memcpy( m_pTGD_Data[i], rhs.m_pTGD_Data[i], TG_RAM_BYTE_SIZE );
      
    }
  }
  return *this;
}
#endif

void CSCDPIN96TGTsetRam::getTsetValue(csc::UINT32 chanNum, csc::UINT32 offset,
				      csc::keTG_Edge tgEdge,
				      csc::UINT32 &tsetVal )
{

  UINT32 *pData;
  switch( tgEdge ) {
  case csc::keTG_Edge_T0:
    pData = (UINT32 *) m_pTGA_Data[chanNum];
    break;
  case csc::keTG_Edge_T1:
    pData = (UINT32 *) m_pTGB_Data[chanNum];
    break;
  case csc::keTG_Edge_T2:
    pData = (UINT32 *) m_pTGC_Data[chanNum];
    break;
  case csc::keTG_Edge_T3:
    pData = (UINT32 *) m_pTGD_Data[chanNum];
    break;
  case csc::keTG_Edge_NumOf_TG_Edge:
    break;
  }
  pData += offset;
  tsetVal= rawDataToReal( *pData );

}
void CSCDPIN96TGTsetRam::getTsetValue( csc::UINT32 chanNum,
				       csc::UINT32 offset,
				       std::vector<csc::keTG_Edge> &tsetEdge,
				       std::vector<csc::UINT32> &tsetVal )
{
  UINT32 tA, tB, tC, tD;
  UINT32 tTemp = 0;

  UINT32 *pData = (UINT32 *) m_pTGA_Data[chanNum];
  tTemp = pData[offset];
  tA    = rawDataToReal( tTemp );

  pData = (UINT32 *) m_pTGB_Data[chanNum];
  tTemp = pData[offset];
  tB    = rawDataToReal( tTemp );

  pData = (UINT32 *) m_pTGC_Data[chanNum];
  tTemp = pData[offset];
  tC    = rawDataToReal( tTemp );

  pData = (UINT32 *) m_pTGD_Data[chanNum];
  tTemp = pData[offset];
  tD    = rawDataToReal( tTemp );

  tsetVal.clear();
  tsetVal.push_back( tA );
  tsetVal.push_back( tB );
  tsetVal.push_back( tC );
  tsetVal.push_back( tD );
  tsetEdge.clear();
  tsetEdge.push_back( csc::keTG_Edge_T0 );
  tsetEdge.push_back( csc::keTG_Edge_T1 );
  tsetEdge.push_back( csc::keTG_Edge_T2 );
  tsetEdge.push_back( csc::keTG_Edge_T3 );
  // sort value


  // returns values

}

void CSCDPIN96TGTsetRam::getTsetRawValue( csc::UINT32 chanNum,
					  csc::UINT32 offset,
					  csc::keTG_Edge tgEdge,
					  csc::UINT32 &tsetVal )
{
  UINT32 *pData;
  switch( tgEdge ) {
  case csc::keTG_Edge_T0:
    pData = (UINT32 *) m_pTGA_Data[chanNum];
    break;
  case csc::keTG_Edge_T1:
    pData = (UINT32 *) m_pTGB_Data[chanNum];
    break;
  case csc::keTG_Edge_T2:
    pData = (UINT32 *) m_pTGC_Data[chanNum];
    break;
  case csc::keTG_Edge_T3:
    pData = (UINT32 *) m_pTGD_Data[chanNum];
    break;
  case csc::keTG_Edge_NumOf_TG_Edge:
    break;
  }
  pData += offset;
  tsetVal = *pData;
}


void CSCDPIN96TGTsetRam::updateFromHardware()
{
  UINT32 addr     = 0;
  UINT32 pageNum  = dpin96::Page_Omni_0;
  UINT32 *pData;
  UINT32 i=0;
  UINT32 j=0;

  bool fstatus = false;

  // first Omni 
  pageNum  = dpin96::Page_Omni_0;
  for( i=0; i <  dpin96::Num_Chans_On_Omni; i++ ) {

    // assume TG_A, TG_B, TG_C and TG_D has same size of ram
    //set chan regsiter
    fstatus = fstatus || (!setChanReg( 0, i + m_uiVPOffset ));

    pData = (UINT32*) m_pTGA_Data[i];
    for( j=0, addr = A_TG_TS_RAM_A; j < S_TG_TS_RAM_A; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & M_TG_TS_RAM_A;
      addr += 4;
    }

    pData = (UINT32*) m_pTGB_Data[i];
    for( j=0, addr = A_TG_TS_RAM_B; j < S_TG_TS_RAM_B; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & M_TG_TS_RAM_B;
      addr += 4;
    }

    pData = (UINT32*) m_pTGC_Data[i];
    for( j=0, addr = A_TG_TS_RAM_C; j < S_TG_TS_RAM_C; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & M_TG_TS_RAM_C;
      addr += 4;
    }

    pData = (UINT32*) m_pTGD_Data[i];
    for( j=0, addr= A_TG_TS_RAM_D; j < S_TG_TS_RAM_D; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & M_TG_TS_RAM_D;
      addr += 4;
    }    

    if( fstatus == true ) {
        CSCErrorHardwareFailureException e("CSCDPIN96TGTsetRam::updateFromHardware");
        e.setFormattedMessage(e.getFormat(), "read TG_TS_RAM_RAM");
        THROW_FORMAT(e); 
    }
  }
  // 2nd Omni
  UINT32 offset =48;
  pageNum  = dpin96::Page_Omni_1;
  for( i=offset; i <  dpin96::IC_VPM_IO_CHAN_NUM; i++ ) {

    // assume TG_A, TG_B, TG_C and TG_D has same size of ram
    //set chan regsiter
    fstatus = fstatus || (!setChanReg( 1, i+ m_uiVPOffset ));

    pData = (UINT32*) m_pTGA_Data[i];
    for( j=0, addr = A_TG_TS_RAM_A; j < S_TG_TS_RAM_A; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & M_TG_TS_RAM_A;
      addr += 4;
    }

    pData = (UINT32*) m_pTGB_Data[i];
    for( j=0, addr = A_TG_TS_RAM_B; j < S_TG_TS_RAM_B; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & M_TG_TS_RAM_B;
      addr += 4;
    }

    pData = (UINT32*) m_pTGC_Data[i];
    for( j=0, addr = A_TG_TS_RAM_C; j < S_TG_TS_RAM_C; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & M_TG_TS_RAM_C;
      addr += 4;
    }

    pData = (UINT32*) m_pTGD_Data[i];
    for( j=0, addr= A_TG_TS_RAM_D; j < S_TG_TS_RAM_D; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & M_TG_TS_RAM_D;
      addr += 4;
    }    

    if( fstatus == true ) {
        CSCErrorHardwareFailureException e("CSCDPIN96TGTsetRam::updateFromHardware");
        e.setFormattedMessage(e.getFormat(), "read TG_TS_RAM_RAM");
        THROW_FORMAT(e); 
    }
  }
 
  //required by OMNI 1 chip
  setChanReg( 0, dpin96::IC_VPM_SYS_NULL );
  setChanReg( 1, dpin96::IC_VPM_SYS_NULL );
}

void CSCDPIN96TGTsetRam::updateFromHardware( vector<Channel> &vecChan )
{
    vector<Channel>::const_iterator iter;
    for( iter = vecChan.begin();
         iter != vecChan.end();
         ++iter ) {
        updateFromHardware( *iter );
    }
    setChanReg( 0, dpin96::IC_VPM_SYS_NULL );
    setChanReg( 1, dpin96::IC_VPM_SYS_NULL );
}

void CSCDPIN96TGTsetRam::updateFromHardware( csc::Channel chanNum )
{


  UINT32 addr     = 0;
  UINT32 j=0;
  bool fstatus = false;
 
  UINT32 *pData;
  UINT32   pageNum  = dpin96::Page_Omni_0;
  Channel  currChan = 0;
  UINT32  omniNum   = 0;
  if( chanNum < dpin96::Num_Chans_On_Omni ){
      pageNum  = dpin96::Page_Omni_0;
      currChan = chanNum;
      omniNum  = 0;
  } else {
      pageNum  = dpin96::Page_Omni_1;
      currChan = chanNum;
      omniNum  = 1;
  }
 

  // assume TG_A, TG_B, TG_C and TG_D has same size of ram
  //set chan regsiter
  fstatus = fstatus || (!setChanReg( omniNum, currChan  + m_uiVPOffset ));
  
  pData = (UINT32*) m_pTGA_Data[chanNum ];
  for( j=0, addr = A_TG_TS_RAM_A; j < S_TG_TS_RAM_A; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & M_TG_TS_RAM_A;
      addr += 4;
  }

  pData = (UINT32*) m_pTGB_Data[chanNum ];
  for( j=0, addr = A_TG_TS_RAM_B; j < S_TG_TS_RAM_B; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & M_TG_TS_RAM_B;
      addr += 4;
  }

  pData = (UINT32*) m_pTGC_Data[chanNum ];
  for( j=0, addr = A_TG_TS_RAM_C; j < S_TG_TS_RAM_C; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & M_TG_TS_RAM_C;
      addr += 4;
  }

  pData = (UINT32*) m_pTGD_Data[chanNum ];
  for( j=0, addr= A_TG_TS_RAM_D; j < S_TG_TS_RAM_D; j++, pData++ ) {
   
      fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData ));
      *pData  = *pData & M_TG_TS_RAM_D;
      addr += 4;
  }    

  if( fstatus == true ) {
      CSCErrorHardwareFailureException e("CSCDPIN96TGTsetRam::updateFromHardware");
      e.setFormattedMessage(e.getFormat(), "read TG_TS_RAM_RAM");
      THROW_FORMAT(e); 
  }
}

bool CSCDPIN96TGTsetRam::readDPIN96Reg( UINT32 pageSelect, UINT32 addr, UINT32 &data)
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

bool CSCDPIN96TGTsetRam::writeDPIN96Reg( UINT32 pageSel, UINT32 addr, UINT32 data)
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

bool CSCDPIN96TGTsetRam::setChanReg( csc::UINT32 omni_num, csc::UINT32 chanNum )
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
    cerr << "Invalid Parameter" << endl;
    break;
  }
  
  chanNum = chanNum & M_CHAN_REG;
  return (writeDPIN96Reg( pageNum, addr , chanNum));

}

csc::UINT32 CSCDPIN96TGTsetRam::rawDataToReal( csc::UINT32 data )
{
  double fval = data * 1e3;
  UINT32 val  = (UINT32)fval;
  return val;
}

std::ostream& operator << (std::ostream &os, CSCDPIN96TGTsetRam& obj )
{
  UINT32 *pData;
  UINT32 i;

  os << "DPIN96TGTsetRam: " << endl;
  os << "TG ALLOCATED RAM_BYTE_SIZE: " << obj.TG_RAM_BYTE_SIZE << endl;
  for (UINT32 ch =0; ch <  dpin96::IC_VPM_IO_CHAN_NUM; ch++ ) {
    os << "TG_A:\tchannel =" << ch << endl;
    pData = (UINT32 *) obj.m_pTGA_Data[ch];
    for (i =0; i <  S_TG_TS_RAM_A; i++, pData++ ) {
      os << hex << showbase << setw(8) << obj.rawDataToReal(*pData) << "\t";
      if( i % 4 == 3 ) {
	os << endl;
      }
    }
    os << endl;
    
    os << "TG_B:\tchannel =" << ch << endl;
    pData = (UINT32 *) obj.m_pTGB_Data[ch];
    for( i=0; i < S_TG_TS_RAM_B; i++, pData++ ) {
      os << hex << showbase << setw(8) << obj.rawDataToReal(*pData) << "\t";
      if( i % 4 == 3 ) {
	os << endl;
      }
    }
    os << endl;
    
    os << "TG_C:\tchannel =" << ch << endl;
    pData = (UINT32 *) obj.m_pTGC_Data[ch];
    for( i=0; i < S_TG_TS_RAM_C; i++, pData++ ) {
      os << hex << showbase << setw(8) << obj.rawDataToReal(*pData) << "\t";
      if( i % 4 == 3 ) {
	os << endl;
      }
    }
    os << endl;
    
    os << "TG_D:\tchannel =" << ch << endl;
    pData = (UINT32 *) obj.m_pTGD_Data[ch];
    for( i=0; i < S_TG_TS_RAM_D; i++, pData++ ) {
      os << hex << showbase << setw(8) << obj.rawDataToReal(*pData) << "\t";
      if( i % 4 == 3 ) {
	os << endl;
      }
    }
    os << endl;
  }
  return os;
}
