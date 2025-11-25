#pragma once
#ifndef _DPIN96_TG_IMPL_H_
#define _DPIN96_TG_IMPL_H_

#include <string>
#include <vector>


#include "climits"
#include "DPIN96TGFmtLogRam.h"
#include "DPIN96TGFsRam.h"
#include "DPIN96TGTsetRam.h"
#include "DPIN96TGPerRam.h"
#include "DPIN96TG.h"


class CSCDPIN96TGImpl: public CSCDPIN96TG {
 public:
  CSCDPIN96TGImpl( LTXC::Core::InstrumentInfo const * instInfo,
                   csc::UINT32 vpOffset, 
                   csc::UINT32 uiSlot );
  CSCDPIN96TGImpl( CSCDPIN96TGImpl &src );
  ~CSCDPIN96TGImpl();

  virtual void updateFromHardware();

  virtual void updateFromHardware( std::vector<csc::Channel> &vecChannel );

  virtual double getTGResolution();

  // get from software image
  csc::UINT32 getTset( csc::UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge );

  csc::UINT32 getTsetRaw( csc::UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge );

  // get from software image
  void getTset( csc::UINT32 chanNum, csc::UINT32 offset, 
		std::vector<csc::keTG_Edge> &edgeLst,
		std::vector<csc::UINT32> &tsetValueLst );


  // raw value
  csc::UINT32 getPeriodRawVal( csc::UINT32 offset );


  dpin96::keTG_Fmt getFset_DD( csc::UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge );

  dpin96::keTG_Fmt getFset_HIZ( csc::UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge );

  
  dpin96::keTG_Fmt getFset_IgnFail( csc::UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge );

  dpin96::keTG_Fmt getFset_HiCmp( csc::UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge);

  dpin96::keTG_Fmt getFset_LoCmp( csc::UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge);

  dpin96::keTG_Fmt getFset_OpWnd( csc::UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge);
 

  csc::UINT32 getFset_DrvExp(csc::UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge );


  virtual void convVecDataToDrvData( CSCCP_VecDataCol *pVecDataCol, 
			    CSCCP_DrvDataCol *pDrvDataCol); 

  virtual void convVecDataToWaveScheme( csc::UINT32 siteNum, 
				CSCCP_VecDataCol *pVecDataCol, 
				std::vector<csc::SignalID> &vecElementalSigID,
				std::vector<csc::Channel> &vecChannel,
				CSCWaveSchemePerSite *pSchemePerSite );

  // 
  // Description: 
  bool construct_edge(csc::CycleCount currCyc,
		      csc::SignalID elemSigID,
		      csc::UINT32 chanNum,
		      csc::UINT08 dataM, 
		      csc::UINT08 dataN, 
		      csc::UINT08 dataO,
		      csc::UINT32 fSetOffset,
		      csc::UINT32 tSetOffset,
		      csc::keTG_Edge tgEdge,
		      CSCWaveSchemePerSite *pSchemePerSite,
		      CSCWaveSchemePerEvent *pSchemeEvent);

  bool construct_elemental(csc::CycleCount currCyc,
			   csc::SignalID elemSigID,
			   csc::UINT32 chanNum,
			   csc::UINT08 dataM, 
			   csc::UINT08 dataN, 
			   csc::UINT08 dataO,
			   csc::UINT32 fSetOffset,
			   csc::UINT32 tSetOffset,
			   csc::SignalID sigID,
			   CSCWaveSchemePerSite *pSchemePerSite,
			   CSCWaveSchemePerElemental *pSchemeElemental);
  

  bool construct_signals(CSCCP_VecData*  pVecData,
			 csc::CycleCount currCyc,
			 csc::SignalID elemSigID,
			 csc::UINT08 dataM,
			 csc::UINT08 dataN,
			 csc::UINT08 dataO,
			 csc::SignalID sigID,
			 csc::Channel  chanNum,
			 CSCWaveSchemePerSite *pSchemePerSite,
			 CSCWaveSchemePerSignals *pSchemeSignal );
    
  bool construct_cycle( CSCCP_VecData *pVecData,
			csc::CycleCount currCyc,
			std::vector<csc::SignalID> &vecElementalSignal,
			std::vector<csc::Channel> &vecChannel,
			CSCWaveSchemePerSite *pSchemePerSite,
			CSCWaveSchemePerCycle *pSchemeCycle);

  bool construct_cycleCollection( CSCCP_VecDataCol *pVecDataCol,
				  std::vector<csc::SignalID> &vecElementalSigID,
				  std::vector<csc::Channel> &vecChannel,
				  CSCWaveSchemePerSite *pSchemePerSite,
				  CSCWaveSchemeCycleCollection *pCycleCollection);


  virtual void updateSeqVecDataToDrvData( CSCCP_VecDataCol *pVecDataCol,
				  CSCCP_DrvDataCol *pDrvDataCol );
 private:

  bool convDD_Fmt ( unsigned char dataM, unsigned char dataN, unsigned char dataO, 
			   dpin96::keTG_Fmt DD_Fmt, csc::UINT32 &resData);
  bool convHIZ_Fmt( unsigned char dataM, unsigned char dataN, unsigned char dataO, 
			   dpin96::keTG_Fmt HIZ_Fmt, csc::UINT32 &resData );

  bool conv_Fmt ( unsigned char dataM, unsigned char dataN, unsigned char dataO, 
		  dpin96::keTG_Fmt data_Fmt, csc::UINT08 &resData,
		  csc::UINT08 &prev_event);
  /*
  bool convHIZ_Fmt( unsigned char dataM, unsigned char dataN, unsigned char dataO, 
		    dpin96::keTG_Fmt HIZ_Fmt, csc::UINT08 &resData,
		    csc::UINT08 &prev_event);
  */

  static std::string    m_arrKalosNMemonicFormats[65];
  CSCDPIN96TGFmtLogRam *m_pTGFmtLogRam;
  CSCDPIN96TGFsRam     *m_pTGFsRam;
  CSCDPIN96TGTsetRam   *m_pTGTsetRam;
  CSCDPIN96TGPerRam    *m_pTGPerRam;
  csc::UINT32           m_uiVPOffset;
  csc::UINT32           m_uiSlot;
};

#endif
