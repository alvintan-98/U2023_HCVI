#ifndef _DPIN96_TG_PER_RAM_H_
#define _DPIN96_TG_PER_RAM_H_

#include "dmd_addr.h"
#include "CSCBasicTypes.h"
#include <iostream>

#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"

class CSCDPIN96TGPerRam {
 public:
  CSCDPIN96TGPerRam( LTXC::Core::InstrumentInfo const * instInfo );
  CSCDPIN96TGPerRam( CSCDPIN96TGPerRam & src );
  ~CSCDPIN96TGPerRam();

  //CSCDPIN96TGPerRam & operator = ( CSCDPIN96TGPerRam & rhs );

  // raw value
  void getPerValue( csc::UINT32 offset, csc::UINT32 &perVal);


  csc::UINT32 rawDataToReal( csc::UINT32 data );

  void updateFromHardware();

  friend std::ostream& operator << (std::ostream& os, CSCDPIN96TGPerRam & obj);
 private:

  bool readDPIN96Reg(csc::UINT32 pageSelect, csc::UINT32 addr, csc::UINT32 &data);


  const csc::UINT32 TG_PER_RAM_BYTE_SIZE;

  char * m_pData;

  LTXC::Core::InstrumentInfo const * m_pInstInfo;
  LTXC::Core::RegisterBus & m_dmdBus;
};


#endif
