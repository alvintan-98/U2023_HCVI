#ifndef _CSC_DPIN96_TG_
#define _CSC_DPIN96_TG_

#include "CSCCP_VecDataCol.h"
#include "CSCCP_DrvDataCol.h"
#include "CSCWaveSchemePerSite.h"

class CSCDPIN96TG {

 public:

  virtual ~CSCDPIN96TG() { };

  virtual void updateFromHardware() = 0;

  virtual void updateFromHardware( std::vector<csc::Channel> &vecChannel ) = 0;

  virtual void convVecDataToDrvData( CSCCP_VecDataCol *pVecDataCol, 
			     CSCCP_DrvDataCol *pDrvDataCol) = 0;

  virtual void updateSeqVecDataToDrvData( CSCCP_VecDataCol *pVecDataCol,
					  CSCCP_DrvDataCol *pDrvDataCol )= 0;

  virtual void convVecDataToWaveScheme( csc::UINT32 siteNum, 
					CSCCP_VecDataCol *pVecDataCol, 
					std::vector<csc::SignalID> &vecElementalSigID,
					std::vector<csc::Channel> &vecChannel,
					CSCWaveSchemePerSite *pSchemePerSite ) = 0;


  // get from software image
  virtual csc::UINT32 getTset( csc::UINT32 chanNum, csc::UINT32 offset, csc::keTG_Edge tgEdge ) = 0;
  
  // get from software image
  virtual void getTset( csc::UINT32 chanNum, csc::UINT32 offset, 
			std::vector<csc::keTG_Edge> &edgeLst,
			std::vector<csc::UINT32> &tsetValueLst ) =0;


  virtual double getTGResolution() = 0;

  virtual csc::UINT32 getPeriodRawVal( csc::UINT32 offset ) = 0;
};

#endif
