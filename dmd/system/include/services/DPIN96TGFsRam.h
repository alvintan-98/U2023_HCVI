#ifndef _DPIN96_TG_FS_RAM_H_
#define _DPIN96_TG_FS_RAM_H_

#include "CDPIN96RegDef.h"
#include "climits"

#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"

class CSCDPIN96TGFsRam{
 public:
  CSCDPIN96TGFsRam(LTXC::Core::InstrumentInfo const * instInfo, csc::UINT32 vpOffset);
  CSCDPIN96TGFsRam(CSCDPIN96TGFsRam & src );
  ~CSCDPIN96TGFsRam();

  void updateFromHardware();
  void updateFromHardware( std::vector<csc::Channel> &vecChan );

  // get data from software image. No access to hardware
  csc::UINT32 getFsRamIndex( csc::UINT32 chanNum, csc::UINT32 offSet, csc::keTG_Edge tgEdge);


  //CSCDPIN96TGFsRam & operator = ( CSCDPIN96TGFsRam &rhs );

  friend std::ostream& operator << (std::ostream &os, const CSCDPIN96TGFsRam & obj );
 private:
  void updateFromHardware( csc::Channel chanNum );
  bool readDPIN96Reg(csc::UINT32 pageSelec, csc::UINT32 addr, csc::UINT32 &data);
  bool writeDPIN96Reg(csc::UINT32 pageSelec, csc::UINT32 addr, csc::UINT32 data );
  bool setChanReg( csc::UINT32 omni_num, csc::UINT32 chanNum );

  const csc::UINT32 TG_FS_RAM_BYTE_SIZE; 
  const csc::UINT32 TG_FS_RAM_NUM;             // 4 (TgA, TgB, TgC, TgD )
  const csc::UINT32 TG_FMT_LOG_RAM_INDEX_MASK; // Note: Ram has 8 bits. The LSB 6 bits ( 0x3f) is
                                               // for Fmt log RAM
  char *m_pTGFsRamA[dpin96::IC_VPM_IO_CHAN_NUM];
  char *m_pTGFsRamB[dpin96::IC_VPM_IO_CHAN_NUM];
  char *m_pTGFsRamC[dpin96::IC_VPM_IO_CHAN_NUM];
  char *m_pTGFsRamD[dpin96::IC_VPM_IO_CHAN_NUM];
  csc::UINT32 m_uiVPOffset;

  LTXC::Core::InstrumentInfo const * m_pInstInfo;
  LTXC::Core::RegisterBus & m_dmdBus;
};

#endif
