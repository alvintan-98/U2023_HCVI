#ifndef _DPIN96_TG_FMT_LOG_RAM_
#define _DPIN96_TG_FMT_LOG_RAM_

#include "CDPIN96RegDef.h"
#include "climits"
#include <iostream>
#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"

struct OMNI_TG_Fmt {
  dpin96::keTG_Fmt TG_FMT_DD;
  dpin96::keTG_Fmt TG_FMT_HIZ;
  dpin96::keTG_Fmt TG_FMT_MISC;
  dpin96::keTG_Fmt TG_FMT_CMP_HI;
  dpin96::keTG_Fmt TG_FMT_CMP_LO;
  dpin96::keTG_Fmt TG_FMT_OW;
  dpin96::keTG_Fmt TG_FMT_CW;
  dpin96::keTG_Fmt TG_FMT_FF;      // force fail
  dpin96::keTG_Fmt TG_FMT_IGNF;    // ignore fail
  dpin96::keTG_Fmt TG_FMT_CAL;     // cal data ram
  dpin96::keTG_Fmt TG_FMT_FMX;     // fail Mux
  dpin96::keTG_Fmt TG_FMT_DRV_EXP;    
};

class CSCDPIN96TGFmtLogRam {
 public:
  CSCDPIN96TGFmtLogRam(LTXC::Core::InstrumentInfo const * instInfo, csc::UINT32 vpOffset );
  CSCDPIN96TGFmtLogRam( CSCDPIN96TGFmtLogRam & src );
  ~CSCDPIN96TGFmtLogRam();
  void updateFromHardware();
  void updateFromHardware( std::vector<csc::Channel> &vecChannel );


  void getFmt_DD( csc::UINT32 chanNum, csc::UINT32 index, dpin96::keTG_Fmt &tgFmt);


  void getFmt_HIZ( csc::UINT32 chanNum, csc::UINT32 index, dpin96::keTG_Fmt &tgFmt );
  void getFmt_IgnFail( csc::UINT32 chanNum, csc::UINT32 index, dpin96::keTG_Fmt &tgFmt );
  void getFmt_HiCmp( csc::UINT32 chanNum, csc::UINT32 index, dpin96::keTG_Fmt &tgFmt);
  void getFmt_LoCmp( csc::UINT32 chanNum, csc::UINT32 index, dpin96::keTG_Fmt &tgFmt);
  void getFmt_OpWnd( csc::UINT32 chanNum, csc::UINT32 index, dpin96::keTG_Fmt &tgFmt);


  csc::UINT32 getFmt_DrvExp( csc::UINT32 chanNum, csc::UINT32 index);

  friend std::ostream& operator << ( std::ostream &os, const CSCDPIN96TGFmtLogRam &obj);

 private:

  void updateFromHardware( csc::Channel chanNum );
  bool readPageDPIN96Reg( csc::UINT32 pageSelect, csc::UINT32 address, csc::UINT32 &data );
  bool writePageDPIN96Reg(csc::UINT32 pageSelect, csc::UINT32 address, csc::UINT32 data  );
  bool setChanReg( csc::UINT32 omni_num, csc::UINT32 chanNum );

  LTXC::Core::InstrumentInfo const * m_pInstInfo;
  char * m_pTGFmtLogRam0[dpin96::IC_VPM_IO_CHAN_NUM];
  char * m_pTGFmtLogRam1[dpin96::IC_VPM_IO_CHAN_NUM];
  csc::UINT32 m_uiVPOffset;
  bool m_bUpdate;
  LTXC::Core::RegisterBus & m_dmdBus;
};


#endif // _DPIN96_TG_FMT_LOG_RAM_
