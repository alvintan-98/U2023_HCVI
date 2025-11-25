#ifndef _DPIN96_TG_TSET_RAM_H_
#define _DPIN96_TG_TSET_RAM_H_

#include <iostream>

#include "CDPIN96RegDef.h"
#include "climits"

#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"

class CSCDPIN96TGTsetRam{
 public:
  CSCDPIN96TGTsetRam( LTXC::Core::InstrumentInfo const * instInfo, csc::UINT32 vpOffset);
  CSCDPIN96TGTsetRam( CSCDPIN96TGTsetRam &src );
  ~CSCDPIN96TGTsetRam();

  void getTsetValue(csc::UINT32 chanNum, csc::UINT32 offset,
		    csc::keTG_Edge tgEdge,
		    csc::UINT32 &tsetVal );

  void getTsetValue(csc::UINT32 chanNum, csc::UINT32 offset,
		    std::vector<csc::keTG_Edge> &tsetNum,
		    std::vector<csc::UINT32> &tsetVal ); 

  void getTsetRawValue( csc::UINT32 chanNum,
			csc::UINT32 offset,
			csc::keTG_Edge tgEdge,
			csc::UINT32 &tsetVal );


  void updateFromHardware();
  void updateFromHardware( std::vector<csc::Channel> &vecChan );

  csc::UINT32 rawDataToReal( csc::UINT32 data );

  friend std::ostream& operator << (std::ostream&os, CSCDPIN96TGTsetRam &obj );

 private:

   void updateFromHardware( csc::Channel chanNum );
  // assigment operation not allow for caller 
  //CSCDPIN96TGTsetRam & operator = ( CSCDPIN96TGTsetRam &rhs );

  bool readDPIN96Reg(csc::UINT32 pageSelect, csc::UINT32 addr, csc::UINT32 &data);
  bool writeDPIN96Reg(csc::UINT32 pageSelect, csc::UINT32 addr, csc::UINT32 data);
  bool setChanReg( csc::UINT32 omni_num, csc::UINT32 chanNum );

  const csc::UINT32 TG_RAM_BYTE_SIZE;
  csc::UINT32 m_uiVPOffset;
  char * m_pTGA_Data[dpin96::IC_VPM_IO_CHAN_NUM];
  char * m_pTGB_Data[dpin96::IC_VPM_IO_CHAN_NUM];
  char * m_pTGC_Data[dpin96::IC_VPM_IO_CHAN_NUM];
  char * m_pTGD_Data[dpin96::IC_VPM_IO_CHAN_NUM];

  LTXC::Core::InstrumentInfo const * m_pInstInfo;
  LTXC::Core::RegisterBus & m_dmdBus;
  
};

#endif // _DPIN96_DT_TSET_RAM_H_
