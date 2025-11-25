#ifndef _CSCSV_DIGICAPTUREMANAGER_H
#define _CSCSV_DIGICAPTUREMANAGER_H

//**************************************************************
//
//  Revision Information:
//
//  $Revision: $
//  $Date:  $
//  $Author:$
//
//**************************************************************
//
//  $Workfile:  .h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2005
//
//  Version:    1.0
//
//  Date:       02/17/05
//
//  Author:     Charles Ko
//
//  Description:    
//		This is the Digital Capture Manager in Service Layer. This class 
// provide an interface between RTOM layer class and Services Layer class.
//----------------------------------------------------------------------

#include "CInstrumentManager.h"


class CSCSV_DigiCaptureManager {
public:

  // static singleton implementation
  static CSCSV_DigiCaptureManager *getInstance();
  
  // destructor
  ~CSCSV_DigiCaptureManager();
  
  // -------------------------------------------------------------------
  // NAME
  // 
  //     enableCaptureSegments
  // 
  // SYNOPSIS
  // 
  //     void enableCaptureSegments( vector<VecMemAddr> &, 
  //                                 vector<VecMemAddr> &,
  //                                 SignalID &, UINT32 )
  // 
  // RETURN VALUE
  //   
  //    void
  //    
  // ARGUMENTS
  // 
  //     IN vector<VecMemAddr> start address list
  //     IN vector<VecMemAddr> end address list
  //     IN signalID
  //     IN UINT32 dcmScrambleMode. It could be dcm_SW or dcm_HW
  //
  // DESCRIPTIONS:
  //
  // This API set the vector memory for FC_START and FC_END fields by 
  // caller given start and end addresses	
  //     
  // ------------------------------------------------------------------ 
  
  void enableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList,
                    const std::vector<csc::VecMemAddr> &endAddrList );
  
  // -------------------------------------------------------------------
  // NAME
  // 
  //     disableCaptureSegments
  // 
  // SYNOPSIS
  // 
  //     void disableCaptureSegments( vector<VecMemAddr> &, 
  //				      vector<VecMemAddr> &,
  //                                  csc::SignalID &  )
  // 
  // RETURN VALUE
  //   
  //    void
  //    
  // ARGUMENTS
  // 
  //     IN vector<VecMemAddr> start address list
  //     IN vector<VecMemAddr> end address list
  //
  // DESCRIPTIONS:
  //
  // This API resets the vector memory FC_START and FC_END fields by 
  // caller given start and end addresses	
  //     
  // ------------------------------------------------------------------


  void disableCaptureSegments( const std::vector<csc::VecMemAddr> &startAddrList, 
                        const std::vector<csc::VecMemAddr> &endAddrList,
                        const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                        const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList );

  void disableCaptureSegments( const std::vector<csc::VecMemAddr> &startAddrList, 
                        const std::vector<csc::VecMemAddr> &endAddrList );
  
  void setCaptureStorePtr(csc::VecMemAddr vecAddr );

  csc::VecMemAddr getCaptureStorePtr();

  // -------------------------------------------------------------------
  // NAME
  // 
  //     getCaptureCycleCount
  // 
  // SYNOPSIS
  // 
  //     csc::UINT32 getCaptureCycleCount()
  // 
  // RETURN VALUE
  //   
  //    csc::UINT32
  //    
  // ARGUMENTS
  //    csc::SignalID
  //
  // DESCRIPTIONS:
  //
  //     This method returns the number of cycle count has been capture
  // in Capture Memory
  //     
  // -----------------------------------------------------------------


  csc::UINT32 getCaptureCycleCount(); // This invokes Instrument Manager's getCaptureCycleCount()

  

  
  // -------------------------------------------------------------------
  // NAME
  // 
  //     getCaptureDataBySite
  // 
  // SYNOPSIS
  // 
  //     void getCaptureDataBySite( csc::UINT32, csc::UINT32, 
  //				      vector<vector<csc::UINT32 long>>&,
  //				      SignalID )
  // 
  // RETURN VALUE
  //   
  //    void
  //    
  // ARGUMENTS
  // 
  //     IN  siteNum: site number
  //     IN  csc::UINT32 startAddress: start address of capture memory
  //     IN  csc::UINT32 size: depth of capture memory will be return
  //     OUT csc::UINT32 &: capture data 
  //     IN  SignalID signalID: signal ID to be captured
  // DESCRIPTIONS:
  //
  // This API returns capture memory data by given startAddress, size,
  // and signalID. The signal ID will beconverted collection of channels
  // by the resource map.
  //     
  // ------------------------------------------------------------------	
  void getCaptureDataBySite(const csc::UINT32 siteNum, 
			    const csc::UINT32 startAddr, 
			    const csc::UINT32 size, 
			          csc::UINT32 *pData,
			    const csc::SignalID signalID, 
			    const CSC::DMD::CSCDCMMode dcmMode
); 

  // Extended version to cover APG data readback
  void getCaptureDataBySite(const csc::UINT32 siteNum,  
			    const csc::UINT32 startAddr, 
			    const csc::UINT32 size, 
			    csc::UINT32 *pData,
			    const csc::SignalID signalID, 
			    const CSC::DMD::CSCDCMMode dcmMode,
			    const CSC::Services::DCMFilterMode filterMode,
			    const CSC::Services::DCMRecordSize recSize,
			    const csc::UINT32 scrambleBitCount_Row,
			    const csc::UINT32 scrambleBitCount_Column,
			    const csc::UINT32 scrambleBitCount_IO
); 

  // Extended version to cover Deserialize data readback
  void getDESCaptureDataBySite(const csc::UINT32 siteNum,
			    const csc::UINT32 startAddr, 
			    const csc::UINT32 size, 
			    csc::UINT32 *pData,
			    const csc::SignalID signalID, 
			    const CSC::DMD::CSCDCMMode dcmMode,
			    const CSC::Services::DCMFilterMode filterMode,
			    const CSC::Services::DCMRecordSize recSize,
                std::map<csc::ResID, csc::UINT32>& mapResID2DesNum, 
                std::map<csc::ResID, csc::UINT32>& mapResID2Channale );

  // Extended version to cover Deserialize data readback - Multi-Thread version
  void getDESCaptureDataBySiteMT(const csc::UINT32 siteNum,
			    const csc::UINT32 startAddr, 
			    const csc::UINT32 size, 
			    csc::UINT32 *pData,
			    const csc::SignalID signalID, 
			    const CSC::DMD::CSCDCMMode dcmMode,
			    const CSC::Services::DCMFilterMode filterMode,
			    const CSC::Services::DCMRecordSize recSize,
                            csc::ResID resID,
                            csc::UINT32 desNum, 
                            csc::UINT32 ch);


  
  // -------------------------------------------------------------------
  // NAME
  // 
  //     getCaptureDataBySite
  // 
  // SYNOPSIS
  // 
  //     void getCaptureDataBySite( csc::UINT32, csc::UINT32, 
  //				      vector<vector<csc::UINT32 long>>&,
  //				      SignalID )
  // 
  // RETURN VALUE
  //   
  //    void
  //    
  // ARGUMENTS
  // 
  //     IN  siteNum: site number
  //     IN  csc::UINT32 startAddress: start address of capture memory
  //     IN  csc::UINT32 vecCount: depth of vector data will be return
  //     OUT CSCCP_DrvDataCol:  pointer to return data
  //     IN  SignalID signalID: signal ID to be captured
  // DESCRIPTIONS:
  //
  // This API returns vector data by given startAddress, size,
  // and signalID. The signal ID will be converted collection of channels
  // by the resource map.
  //     
  // ------------------------------------------------------------------
  
  
  // -------------------------------------------------------------------
  // NAME
  // 
  //     clear
  // 
  // SYNOPSIS
  // 
  //     void clear()
  // 
  // RETURN VALUE
  //   
  //    void
  //    
  // ARGUMENTS
  //    N/A
  //
  // DESCRIPTIONS:
  //
  //     This method deallocate the data member pointer.
  //     
  // -----------------------------------------------------------------
  void clear();
 

  void getActualWaveSchemeBySite( const csc::UINT32 siteNum,
				  csc::VecMemAddr startAddr, 
				  csc::VecMemAddr vecCount, 
				  std::vector<csc::SignalID> &vecElementalSigID,
				  std::vector<double> &vecLevels,
				  double deltaTime,
				  csc::UINT32 nSample,
				  csc::CycleCount startCyc,
				  csc::CycleCount cycSize,
				  CSCWaveSchemePerSite *&pSchemePerSite );
  

  void setTrigControl(const csc::SignalID signalID, const csc::UINT32 vecMemAddr, const csc::UINT32 cycle); 

  void getTrigControl(const csc::SignalID signalID, csc::UINT32 &vecMemAddr, const csc::UINT32 &cycle); 

  void setStopCounter(const csc::SignalID signalID, const csc::UINT32 stopCounter);

  csc::UINT32 getStopCounter(const csc::SignalID signalID);

  void enableStopCounter(const csc::SignalID signalID);

  void disableStopCounter(const csc::SignalID signalID);

  CSC::DMD::CSCEnableStatus getStopCounterStatus(const csc::SignalID signalID);

  void selectCaptureAttribute(const csc::SignalID signalID, const CSC::DMD::CSCDCMAttr attribute);

  CSC::DMD::CSCDCMAttr getCaptureAttribute(const csc::SignalID signalID);

  csc::UINT32 getCaptureDESRecordCount(csc::ResID resID, csc::Channel channel, csc::SignalID signalID, unsigned int DESNum, csc::UINT32& residualCount);


  void enableDeserializers(unsigned int wordSize, bool endianMode, csc::SignalID frameSignalID,
										std::map<csc::ResID , unsigned int*> &mapDESSignal,
										std::map<csc::ResID , unsigned int*> &mapDESFrameSignal);

  void disableDeserializers();
  
private:
  
  // constructor
  CSCSV_DigiCaptureManager();
  
  //  copy constructor for a singleton class does not make sence because there is 
  //  only one instance of the class, so nothing to copy from.
  //  copy constructor
  //CSCSV_DigiCaptureManager( CSCSV_DigiCaptureManager & src );
  
  // sigleton implmentation.
  static CSCSV_DigiCaptureManager* m_pInstance;
  
  // pointer to instrument manager
  CSCInstrumentManager * m_pIM;
  
};

#endif
