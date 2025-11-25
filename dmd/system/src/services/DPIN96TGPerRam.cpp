#include <iomanip>
#include "DPIN96TGPerRam.h"
#include "CDPIN96RegDef.h"
#include "climits"

#include "DPIN96_BI.h"
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

using namespace std;
using namespace csc;
using namespace LTXC;

CSCDPIN96TGPerRam::CSCDPIN96TGPerRam( Core::InstrumentInfo const * instInfo ):
  TG_PER_RAM_BYTE_SIZE( sizeof(unsigned int) * S_TG_PER_RAM ),
  m_pInstInfo(instInfo),
  m_dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"))
{
  m_pData = new char[ TG_PER_RAM_BYTE_SIZE * 2];
  memset( m_pData, 0, TG_PER_RAM_BYTE_SIZE * 2);
}

CSCDPIN96TGPerRam::CSCDPIN96TGPerRam( CSCDPIN96TGPerRam & src ):
  TG_PER_RAM_BYTE_SIZE( sizeof(unsigned int) * S_TG_PER_RAM ), m_dmdBus(src.m_dmdBus)
{
  m_pInstInfo   = src.m_pInstInfo;
  m_pData = new char[ TG_PER_RAM_BYTE_SIZE * 2];
  memcpy( m_pData, src.m_pData, TG_PER_RAM_BYTE_SIZE * 2 );
}

CSCDPIN96TGPerRam::~CSCDPIN96TGPerRam()
{
  delete []m_pData;

}

#if 0
CSCDPIN96TGPerRam & CSCDPIN96TGPerRam::operator = ( CSCDPIN96TGPerRam & rhs )
{
  if( this != &rhs ) {
    m_pInstInfo    = rhs.m_pInstInfo;
    memcpy( m_pData, rhs.m_pData, TG_PER_RAM_BYTE_SIZE * 2);
  }
  return *this;
}
#endif

void CSCDPIN96TGPerRam::updateFromHardware()
{
  UINT32 i       = 0;
  UINT32 pageNum = dpin96::Page_Omni_0;
  UINT32 addr    = 0;
  UINT32 *pData  = 0;
  bool   fstatus = false;

  pData = (UINT32 *) m_pData;
  for( i=0, addr =A_TG_PER_RAM; i < S_TG_PER_RAM; i++, pData++ ) {
    fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData));
    *pData  = *pData & M_TG_PER_RAM;
    addr   += 4; 
  }

  pageNum = dpin96::Page_Omni_1;
  for( i=0, addr =A_TG_PER_RAM; i < S_TG_PER_RAM; i++, pData++ ) {
    fstatus = fstatus || (!readDPIN96Reg( pageNum, addr, *pData));
    *pData  = *pData & M_TG_PER_RAM;
    addr   += 4; 
  }
}

bool CSCDPIN96TGPerRam::readDPIN96Reg( UINT32 pageSelect, UINT32 addr, UINT32 &data)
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


void CSCDPIN96TGPerRam::getPerValue( csc::UINT32 offset, csc::UINT32 &perVal)
{
  UINT32 *pData = (UINT32 *) m_pData;
  pData += offset;
  perVal = *pData;
}

  
csc::UINT32 CSCDPIN96TGPerRam::rawDataToReal( csc::UINT32 data )
{
  double fval = data * 1e3;
  UINT32 val  = (UINT32) fval;
  return val;
}

std::ostream& operator << (std::ostream & os, CSCDPIN96TGPerRam& obj )
{
  UINT32 data;
  UINT32 i;

  os << "DPIN96TGPerRam: " << endl;
  os << "PER_RAM Value: " << endl;
  for ( i=0; i < S_TG_PER_RAM * 2; i++ ) { 
    if( i % 4 == 0 ) {
      os << "RAM Index = " << hex << showbase << i << endl;
    }
    obj.getPerValue( i, data);
    os << hex << showbase << dec << setw(8) << obj.rawDataToReal(data ) << "ps\t";
    if( i % 4 == 3 ) {
      os << endl;
    } 
  }
  os << endl;

  return os;
}

