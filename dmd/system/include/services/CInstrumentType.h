#pragma once
//*******************************************************************
//
// Revision Information:
// $Revision: 9 $
// $Date: 2/25/03 4:26p $
// $Author: Cko $
//
//*******************************************************************
//
//	$Workfile: CInstrumentType.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	Feb, 20, 2003
//
// Author: Karen Shi
//
// Description: This is the base class to support all Diamond's instrument
//              type. This class will replace current CSCInstrumentCard class.
//             
// Revisions:
// 06/16/03 KS  Created.
// 08/27/03 KS Add getPPmuFailSignals()
// 09/03/03 KS CR11821 PinPMU implementation. Rename pin pmu related API with xxPPmuxx
// 09/12/03 KS Added new APIs to read back Drive, Compare, FV, PPmu voltage ranges
// 10/14/03 KS CR 13762 Add error exception handle.
// 10/22/03 KS CR14796- Add set/getIClamp(). Note: So far, no any functional instrument supports 
//                     this API for Pin PMU test. 
// 11/04/03 KS CR14846 Add functions supporting Pin PMU read back data.          
// 01/15/04 KS CR15177 Add ADC Measurement APIs.
// 03/4/04 gls CR24982 Add Capture APIs.
//
//-------------------------------------------------------------------
                                       
#ifndef _INC_CSCINSTRUMENTTYPE_3D8B9DB10149_INCLUDED
#define _INC_CSCINSTRUMENTTYPE_3D8B9DB10149_INCLUDED

#include "CardImpBase.h"
#include "CSCRM_SigSiteMap.h"
#include "CSCRM_ScanChainMap.h"
#include "CSCGenericException.h"
#include "CInstrumentException.h"
#include "CSCRM_ResourceInfo.h"
#include "CSCRM_ResMapInterface.h"
#include "VIS16Def.h"
#include "CSCCP_DrvDataCol.h"
#include "system/include/common/CSCBasicTypes.h"
#include "CSCWaveSchemePerSite.h"
#include "system/include/common/CSCBasicTypes.h"
#include "system/include/common/CSCWaveSchemePerEvent.h"
#include "system/include/common/CSCInstrumentTypes.h"
#include "CSCFixtureCalTypes.h"
#include "CSCAPGCounterGroupBase.h"
#include "CSCAPGMiscCountersBase.h"
#include "CSCAPGDataGenInMuxBase.h"
#include "system/include/common/CSCAPGCmnConstants.h"
#include "CSCAPGDataGenRamBase.h"
#include "CSCAPGScrambleRamBase.h"
#include "CSCAPGScramTopoInMuxBase.h"
#include "CSCAPGTopoRamBase.h"
#include "CSCDPIN96VMCOpCode.h"
#include "CSCEvent.h"
#include "CSCDF_FailDataCol.h"

#include "ResourceMapUtil.h"
#if ((__GNUC__ == 4) && (__GNUC_MINOR__ >= 3))
// This forward declaration is reported by GCC 4.3 and higher as meaningless
#else
namespace LTXC { namespace Core {
class InstrumentInfo;
} }
#endif

namespace CSC {
  namespace Services {

    enum DCMFilterMode {
      DCM_FILTER_THRU,      // FILTER_ALL
      DCM_FILTER_DATA_ONLY, // FILTER_TYPE_DATA_ONLY
      DCM_FILTER_FAIL_ONLY, // FILTER_TYPE_ERROR_ONLY
    };

    enum DCMRecordSize {
      REC_SIZE_32BIT = 1, // 32 bit xfer mode
      REC_SIZE_64BIT = 2, // 64 bit xfer mode
      REC_SIZE_96BIT = 3, // 96 bit xfer mode
    };
  
    enum DCMScramblWdth {
      DCM_SCRAMBL_16BIT = 0,
      DCM_SCRAMBL_32BIT = 1,
      DCM_SCRAMBL_48BIT = 2,
      DCM_SCRAMBL_64BIT = 3,
    };

    enum CCTestSection {
      CCTEST_SECTION_NONE= -1, // not running concurrently
    };
  }
}

class CSCPT_SeqBuf;

typedef   std::vector<csc::UINT32> fmtLgcMem ;

// This is the base class to support all Diamond instrument types. Each
// instrument type is a child of this base class. It defines all Services layer
// API. The implementation of each API is at the child class. In the future,
// when  a new instrument is introduced, all the APIs defined the 
// operations of that instrument must be added on this class.  
class CSCThreadableInstrumentItf;
class CSCInstrumentType 
{
public:   
	//-----------------------------------------------------------------------------------
	//For threaded support the instrument Type is shadowed with a ThreadAccess interface.
	// The threaded interface is accessed through the CInstrumentType::ThreadTable object.
	// Each type can support thread access by filling in the threadTable when requested.
	// *** ThreadTable & CSCThreadableInstrumentItf are intended as STACK based objects 
	//     Created and used at the point of access when needed.
	//  ThreadAccess wraps the CSCInstrumentType to support extension of thread
	//   access on all interfaces without needing a fully mirrored thread object.
	//   An init method is needed: as in initUODVecLoader(ThreadTable&);
	class ThreadTable {
		typedef std::vector<CSCThreadableInstrumentItf*> ThreadITypeTable;
		ThreadITypeTable _threadedParents;
	public:
		ThreadTable();
		~ThreadTable(); // Deletes parents when destroyed.
		void registerParent(CSCThreadableInstrumentItf*);
		typedef ThreadITypeTable::const_iterator const_iterator;
		const_iterator begin() const { return _threadedParents.begin(); }
		const_iterator   end() const { return _threadedParents.end();   }
	private: // Disallow copies of any kind.
		ThreadTable(const ThreadTable&);
		ThreadTable &operator=(const ThreadTable&);
	};
	//-----------------------------------------------------------------------------------
			
	CSCInstrumentType( );

   // Constructor that accepts a CSCRM_ResMapInterface pointer so that the
   // member data variable of that type may be initialized...
   CSCInstrumentType(CSCRM_ResMapInterface* pRsMap);
 
   virtual int getMaxScanChains();

   virtual int getMaxScanBusCount();

   virtual csc::VecMemAddr getVMemDepth(csc::UINT32 slotNum);

   virtual csc::VecMemAddr getValidScanAddress(csc::VecMemAddr uiAddr);

   virtual bool enrollDriver(csc::UINT32 slotNum, LTXC::Core::InstrumentInfo const * instInfo);

    virtual csc::teInstrumentType getInstrumentTypeId ( );

    // -------------------------------------------------------------------
    // NAME
    // 
    //      loadScanConfigMap
    // 
    // SYNOPSIS
    // 
    // 
    //      loadScanConfigMap(csc::UINT32 mod, csc::UINT32 slot, CSCRM_ScanChainMap *pScanChainMap, csc::UINT32 uiScanMode, bool unload)
    // 
    //           
    // 
    // 
    // RETURN VALUE
    // 
    //    bool 
    // 
    // ARGUMENTS
    // 
    //    IN  csc::UINT32 slot      slot
    //    IN  CSCRM_ScanChainMap * pScanChainMap  pointer which hold ScanChainMap
    //    IN  csc::UINT32 uiScanMode    scan mode
    //    IN  bool unload    set to true if you want to unload this scan config map
    // 
    // DESCRIPTIONS:
    //  
    //       This method loads the Scan Mode register.
    // -------------------------------------------------------------------
    virtual bool loadScanConfigMap(csc::UINT32 slot, CSCRM_ScanChainMap *pScanChainMap, 
				   csc::UINT32 uiScanMode, bool unload = false);

    //virtual bool loadScanMode(csc::UINT32 uiScanMode);

    virtual bool loadResource(csc::UINT32 slot, CSCRM_SigSiteMap* pSigSiteMap);

    virtual bool updateHWPinGrp(csc::UINT32 slot, 
                                csc::UINT32 groupID, CSCRM_SigSiteMap* pSigSiteMap);

    virtual bool getInstantiatedBrdList( std::vector<csc::UINT32> &brdLst );


    virtual bool generateTables(csc::UINT32 sigGroupCount, csc::UINT32 siteCount, csc::UINT32 channelCount,
                   CSCRM_SigSiteMap* pSigSiteMap) = 0;

    //##Documentation
    //## Sets Signal/Site information.
    virtual bool setTableInfo( csc::SignalID sigGroupID, csc::Site site, csc::Channel channel,
                               CSCRM_SigSiteMap* pSigSiteMap, bool bGroup, CSC::DMD::CSCSignalType sigType) = 0;

    virtual CSCCardImpBase *getPGMasterBoard();
  
    virtual bool chooseMaster() ;

    virtual ~CSCInstrumentType();

    virtual bool isADCTestAvailable();

    virtual bool isPinPMUTestAvailable();

    virtual bool isFuncTestAvailable();

    virtual bool isIddAvailable();

    virtual bool isCaptureMemoryAvailable();

    virtual bool isAPGAvailable();

    virtual bool getFailStatus();

    virtual void getTsetFset(csc::VecMemAddr starrAddr, csc::VecMemAddr endAddr,
                                   std::set<std::pair<csc::UINT32, csc::UINT32> >& setTsetFset);

    virtual bool getQualifySite( int &siteCount, csc::UINT32 *qualifiedSiteBits);

    virtual bool setQualifySite( int siteCoumt, csc::UINT32 *qualifiedSiteBits );
    virtual bool updateQualifySite( int siteCount, int wordOffset, int wordCoumt, csc::UINT32 *qualifiedSiteBits );


    ////////////////////////////////////////////
    //  DC support
    ////////////////////////////////////////////
	 
	//## setVIH()
	//## 
    //## Description:
	//## To set VIH level on Planet ATE associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  void setVIH( 
	//##		csc::SignalID sigID,
	//##		const double range
    //##      const double vih  )
	//##
	//## Argument
	//## 
	//## sigID:     specifies signal ID
	//##
	//## range:     specifies voltage range 
	//##
    //## vih:       voltage value    
    //## 
	//## Return Value
	//##
	//##      
   virtual void setVIH(csc::SignalID sigID, const double range, const double vih) ;

	//## getVIH()
	//## 
    //## Description:
	//## To retrive VIH level value from Planet ATE associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//## bool getVIH(
	//## csc::SignalID sigID,
	//## double &vih  )
	//##
	//## Argument
	//## 
	//## sigID: specified signal ID
	//##
    //## vih: returned VIH value read from Planet ATE    
    //##        
   virtual void getVIH (csc::SignalID sigID, double &vih) ;

	//## setVIL()
	//## 
    //## Description:
	//## To set VIL level on Planet ATEs associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool setVIL( 
	//##        csc::SignalID sigID,
	//##        const double range
    //##        const double vil  )
	//##
	//## Argument
	//## 
	//## sigID: specifies signal ID
	//##
	//## range: specifies voltage range 
	//##
    //## vil:   voltage value    
    //##   
    virtual void setVIL(csc::SignalID sigID, const double range, const double vil) ;

    
   	//## getVIL()
	//## 
    //## Description:
	//## To retrive VIL level value from Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool getVIL( 
	//##    csc::SignalID sigID,
	//##    double &vil  )
	//##
	//## Argument
	//## 
	//## sigID: specifies signal ID
	//##
    //## vil:   returned voltage value read from Planet ATE    
    //##
    virtual void getVIL (csc::SignalID sigID, double &vil) ;

    
  	//## setVOH()
	//## 
    //## Description:
	//## To set VOH level on Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool setVOH( 
	//##    csc::SignalID sigID,
	//##    const double range
    //##    const double voh  )
	//##
	//## Argument
	//## 
	//## sigID:     specifies signal ID
	//##
	//## range:     specifies voltage range 
	//##
    //## vih:       voltage value    
    //##    
    virtual void setVOH(csc::SignalID sigID, const double range, const double voh) ;
   
  
	//## getVOH()
	//## 
    //## Description:
	//## To retrive VOH level value from Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool getVOH( 
	//##	 csc::SignalID sigID,
	//##   double &voh  )
	//##
	//## Argument
	//## 
	//## sigID:     specifies signal ID
	//##
    //## voh:       returned voltage value read from Planet ATE    
    //##
    virtual void getVOH (csc::SignalID sigID, double &voh) ;
	
  
	//## setVOL()
	//## 
    //## Description:
	//## To set VOL level on Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool setVOL( 
	//##		csc::SignalID sigID,
	//##		const double range
    //##      const double vol  )
	//##
	//## Argument
	//## 
	//## sigID:     specifies signal ID
	//##
	//## range:     specifies voltage range 
	//##
    //## vol:       voltage value    
    //## 
    virtual void setVOL(csc::SignalID sigID, const double range, const double vol) ;

	//## getVOL()
	//## 
    //## Description:
	//## To retrive VOL level value from Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool getVOL( 
	//##    csc::SignalID sigID,
	//##    double &vol  )
	//##
	//## Argument
	//## 
	//## sigID:     specifies signal ID
	//##
    //## vih:       returned voltage value read from Planet ATE    
    //##  
    virtual void getVOL (csc::SignalID sigID, double &vol) ;

	//## setVForce()
	//## 
    //## Description:
	//## To set force voltage value on Planet ATE s associated w/ specified signals.
    //## or set the voltage for DPS
	//## 
	//## Functional Prototype
	//## 
	//##  bool setVForce( 
	//##		csc::SignalID sigID,
	//##		const double range
    //##      const double vForce  )
	//##
	//## Argument
	//## 
	//## sigID:     specifies signal ID
	//##
	//## range:     specifies voltage range 
	//##
    //## vForce:    force voltage value    
    //##   
    virtual void setVForce(csc::SignalID sigID, const double range, const double vForce) ;

	//## getVForce()
	//## 
    //## Description:
	//## To retrive force voltage value from Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool getVForce( 
	//##		csc::SignalID sigID,
	//##      double &vForce  )
	//##
	//## Argument
	//## 
	//## sigID:  specifies signal ID
	//##
    //## vForce: returned force voltage value read from Planet ATE    
    //##    
    virtual void getVForce (csc::SignalID sigID, double &vForce) ;
	
    
	//## setIForce()
	//## 
    //## Description:
	//## To set force current value on Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool setIForce( 
	//##		csc::SignalID sigID,
	//##		const double range
    //##      const double iForce  )
	//##
	//## Argument
	//## 
	//## sigID:     specifies signal ID
	//##
	//## range:     specifies current range 
	//##
    //## iForce:    force current value    
    //##
    virtual void setIForce(csc::SignalID sigID, const double range, const double iForce) ;
   
    
   	//## getIForce()
	//## 
    //## Description:
	//## To retrive current force value from Planet ATE s associated w/ pecified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool getIForce( 
	//##		csc::SignalID sigID,
	//##      double &iForce  )
	//##
	//## Argument
	//## 
	//## sigID:     specifies signal ID
	//##
    //## iForce:   returned force current value read from Planet ATE    
    //##
    virtual void getIForce (csc::SignalID sigID, double &iForce) ;
	
     
	//## setVClampHi()
	//## 
    //## Description:
	//## To set voltage clamp_hi value on Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool setVClampHi( 
	//##		csc::SignalID sigID,
	//##		const double range
    //##      const double vClampHi  )
	//##
	//## Argument
	//## 
	//## sigID:     specifies signal ID
	//##
	//## range:     specifies voltage range 
	//##
    //## vClampHi:  voltage clamp high value    
    //##
    virtual void setVClampHi(csc::SignalID sigID, const double range, const double vClampHi) ;
    virtual void dcLevelsSetVClampHi(csc::SignalID sigID, const double range, const double vClampHi) ;

 
	//## getVClampHi()
	//## 
    //## Description:
	//## To retrive voltage clamp_hiigh value from Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool getVClampHi( 
	//##		csc::SignalID sigID,
	//##      double &vClampHi  )
	//##
	//## Argument
	//## 
	//## sigID:     specifies signal ID
	//##
    //## vClampHi:   returned current value read from Planet ATE    
    //##
    virtual void getVClampHi (csc::SignalID sigID, double &vClampHi) ;
    virtual void dcLevelsGetVClampHi (csc::SignalID sigID, double &vClampHi) ;
	
    
	//## setVClampLo()
	//## 
    //## Description:
	//## To set voltage clamp_low value on Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool setVClampLo( 
	//##		csc::SignalID sigID,
	//##		const double range
    //##      const double vClampLo  )
	//##
	//## Argument
	//## 
	//## sigID:     specifies signal ID
	//##
	//## range:     specifies voltage range 
	//##
    //## vClampLo:  voltage clamp low value    
    //##
    virtual void setVClampLo(csc::SignalID sigID, const double range, const double vClampLo) ;
    virtual void dcLevelsSetVClampLo(csc::SignalID sigID, const double range, const double vClampLo) ;
    
	//## getVClampLo()
	//## 
    //## Description:
	//## To retrive voltage clamp_low value from Planet ATE s associated w/ specified signals
	//## 
	//## Functional Prototype
	//## 
	//##  bool getVClampLo( 
	//##		csc::SignalID sigID,
	//##      double &vClampLo  )
	//##
	//## Argument
	//## 
	//## sigID:     specifies signal ID
	//##
    //## vClampLo:   returned current value read from Planet ATE    
    //##
    virtual void getVClampLo (csc::SignalID sigID, double &vClampLo) ;
    virtual void dcLevelsGetVClampLo (csc::SignalID sigID, double &vClampLo) ;


    //## setPE_IOMode()
    //##
    //## This API sets I/O mode on Planet ATEs asscoiated w/ given signals
    //##
    //## Functional Prototype
    //## 
    //## bool setPE_IOMode(
    //##              csc::UINT32 sigID );
    //##
    //## Argument
    //## 
    //## sigID         specifies signal ID      
    //##
    virtual void setPE_IOMode(csc::SignalID sigID) ;


    //## resetPE_IOMode()
    //##
    //## This API resets I/O mode on Planet ATEs asscoiated w/ assigned signals
    //##
    //## Functional Prototype
    //## 
    //## bool resetPE_IOMode(
    //##           csc::UINT32 sigID );
    //##
    //## Argument
    //## 
    //## sigID         specifies signal ID      
    //##
    virtual void resetPE_IOMode(csc::SignalID sigID) ;
 
    
   	//## driverDisable
	//## 
	//## This api disable driver channels associated w/ specified signal ID.
	//##
	//## Functional Prototype
	//##
	//## 	bool driverDisable(
	//##		csc::SignalID sigID);
	//##		
	//## Argument
	//##  sigID      signal ID		
    //##
    virtual void driverDisable(csc::SignalID sigID) ;

    
	//## driverEnable
	//## 
	//## This api enable driver channels associated w/ specified signal ID.
	//##
	//## Functional Prototype
	//##
	//## bool driverEnable(
	//##     csc::SignalID sigID);
	//##		
	//## Argument
	//##   sigID		signal ID.
	//##
    virtual void driverEnable(csc::SignalID sigID) ;
   
    // forceOverrideDriver
	// 
    // Description:
	// This api Force drvier enabled on signals associated w/ specified signal ID.
	//
	// Functional Prototype
	// bool forceOverrideDriver( csc::SignalID sigID);
	//		
	// Argument
	//   sigID		signal ID
	//
   virtual void forceOverrideDriver(csc::SignalID sigID) ;


    // getDriverStatus
    // 
    // Description:
    //    Get driver status (driver enabled or disabled) on given signal.
    //
    // Functional Prototype
    //    bool getDriverStatus (csc::SignalID sigID, CSCDriverStatus &drStatus)
    //
    // Argument
    //   Input:
    //      sigID:  signal ID.
    //   Output:
    //      drStatus: signal driver status: DRIVER_ENABLE, or DRIVER_DISABLE
    //    
   virtual void getDriverStatus (csc::SignalID sigID, CSC::DMD::CSCDriverStatus &drStatus) ;

 
 	//## setForceHi()
	//## 
    //## Description:
    //## VIH applied as static drive high during pattern execution, 
    //## overriding the pattern data. 
	//## 
	//##  bool setForceHi( 
	//##     csc::SignalID sigID)
	//##
	//## Argument
	//## 
	//## sigID:    specifies signal ID
    //##
    virtual void setForceHi (csc::SignalID sigID) ;

  
 	//## setForceLo()
	//## 
    //## Description:
    //## VIL applied as static drive low during pattern execution, 
    //## overriding the pattern data. 
	//## 
	//##  bool setForceHi( 
	//##      csc::SignalID sigID)
	//##
	//## Argument
	//## 
	//## sigID:     specifies signal ID
	//##
    virtual void setForceLo (csc::SignalID sigID) ;

    
 	//## setForcePattern()
	//## 
    //## Description:
    //## No static drive voltage is overridden during pattern execution. 
	//## 
	//##  bool setForceHi( 
	//##     csc::SignalID sigID)
	//##
	//## Argument
	//## 
	//## sigID:     specifies signal ID
	//##
    virtual void setForcePattern (csc::SignalID sigID) ;
 
    //## setForceHold()
    //## 
    //## Description:
    //## Takes value from vector memory but keeps the state of driver unchanged 
    //## at the time of call of this function
    //## 
    //##  bool setForceHold( 
    //##  csc::SignalID sigID)
    //##
    //## Argument
    //## 
    //## sigID:     specifies signal ID
    //##
    virtual void setForceHold (csc::SignalID sigID) ;

	//## setForceOff()
    //## 
    //## Description:
    //## This API to complement setForceLo/Hi/Pattern.  When in drive mode VIHH (VTT), 
	//## this is the only way to statically force VIHH.
    //## 
    //##  bool setForceOff( 
    //##  csc::SignalID sigID)
    //##
    //## Argument
    //## 
    //## sigID:     specifies signal ID
    //##
    virtual void setForceOff (csc::SignalID sigID) ;

	//## getForce()
	//## 
    //## Description:
	//## Get force state. One of ForceHi, ForceLo, or ForcePattern 
    //##
	//## Functional Prototype
	//## 
	//##  bool getForce( 
	//##    csc::SignalID sigID,
	//##    enum CSCVForceMode &state )
	//##
	//## Argument
	//## 
	//## sigID:   specifies signal ID
	//##
    //## state:   return force state: FORCE_HI, FORCE_LOW, FORCE_PATTERN, FORCE_OFF or UNKNOWN_VFORCEMODE   
    //##
    virtual void getForce (csc::SignalID sigID, CSC::DMD::CSCVForceMode &state) ;

    // enableVClamp
    // 
    // Description:
    //      Enable voltage clamp on Planet ATE.
    // 
    // Functional Prototype
    //          bool enableVClamp (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    //
    //		true or false
    //
    virtual void enableVClamp (csc::SignalID sigID) ;
    virtual void dcLevelsEnableVClamp (csc::SignalID sigID) ;

    // disableVClamp
    // 
    // Description:
    //      Disable voltage clamp on Planet ATE.
    // 
    // Functional Prototype
    //          bool disableVClamp (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    //
    //		true or false
    //
    virtual void disableVClamp (csc::SignalID sigID) ;
    virtual void dcLevelsDisableVClamp (csc::SignalID sigID) ;

    // getVClampStatus
    // 
    // Description:
    //    Get voltage clamp setup status (enabled or disabled) on given signal.
    //
    // Functional Prototype
    //    void getVClampStatus (csc::SignalID sigID, CSCVClampStatus &vcStatus)
    //
    // Argument
    //   Input:
    //      sigID:  signal ID.
    //   Output:
    //      vcStatus: signal voltage clamp status: VCLAMP_ENABLE, or VCLAMP_DISABLE
    //
   virtual void getVClampStatus (csc::SignalID sigID, CSC::DMD::CSCVClampStatus &vcStatus) ;
   virtual void dcLevelsGetVClampStatus (csc::SignalID sigID, CSC::DMD::CSCVClampStatus &vcStatus) ;

    // enableComparator
    // 
    // Description:
    //      enable comparator for the given signal
    // 
    // Functional Prototype
    //      bool enableComparator (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    //
    //		true or false
    //
    virtual void enableComparator (csc::SignalID sigID) ;

    // disableComparator
    // 
    // Description:
    //      Disable comparator for the given signal
    // 
    // Functional Prototype
    //          bool disableComparator (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    //
    //		true or false
    //
    virtual void disableComparator(csc::SignalID sigID) ;

    // disableEdges
    // 
    // Description:
    //      Disable edges for the given signal
    // 
    // Functional Prototype
    //          void disableEdges (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    //
    //		void
    //
    virtual void disableEdges(csc::SignalID sigID) ;

    // enableEdges
    // 
    // Description:
    //      Enable edges for the given signal
    // 
    // Functional Prototype
    //          void enableEdges (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    //
    //		void
    //
    virtual void enableEdges(csc::SignalID sigID) ;

    // getComparatorStatus
    // 
    // Description:
    //      
    // 
    // Functional Prototype
    //          CSCCmpStatus getComparatorStatus (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    //
    //		CMP_ENABLE if the comparator is enabled
    //          CMP_DISABLE if the comparator is disabled 
    //
   virtual CSC::DMD::CSCCmpStatus getComparatorStatus(csc::SignalID sigID);

    // getDriveVRange
    // 
    // Purpose: Get drive voltage range setting from planet ATE HW
    //	 
    // Prototype:
    // bool getDriveVRange (csc::SignalID sigID, double &range)
    //
    // Argument
    //   Input:
    //      sigID: system signal ID 
    //   Output:
    //      range: return to caller drive voltage range value.
    //
    // Return Value
    //  true or false
    //
   virtual void getDriveVRange (csc::SignalID sigID, double &range) ;

    // getCompareVRange
    // 
    // Purpose: Get comparator voltage range setting from planet ATE HW
    //	 
    // Prototype:
    // bool getCompareVRange (csc::SignalID sigID, double &range)
    //
    // Argument
    //   Input:
    //      sigID: system signal ID 
    //   Output:
    //      range: return to caller comparator voltage range value.
    //
    // Return Value
    //  true or false
    //
   virtual void getCompareVRange (csc::SignalID sigID, double &range) ;

    // getForceClampVRange
    // 
    // Purpose: Get force voltage / voltage clamp voltage range setting from planet ATE. 
    //          FV and Vclamp share the same voltage range bit field on HW.
    //	 
    // Prototype:
    // bool dcLevelsGetForceClampVRange (csc::SignalID sigID, double &range)
    //
    // Argument
    //   Input:
    //      sigID: system signal ID 
    //   Output:
    //      range: return to caller force voltage / voltage clamp range value.
    //
    // Return Value
    //  true or false
    //
   virtual void dcLevelsGetForceClampVRange (csc::SignalID sigID, double &range) ;
   virtual void getForceClampVRange (csc::SignalID sigID, double &range) ;
   
   // setVIHH()
	// 
    // Description:
	// Load high vih value to PlanetATEs associated w/ given signal ID. 
    //
	// Functional Prototype
	//  void setVIHH( csc::UINT32 sigID, double range, double vihh)
	//
	// Argument
	// sigID: specifies signal ID
    // vihh:  voltage value to load to HW.
    // range: range to set to HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
   virtual void setVIHH(csc:: UINT32 sigID, double range, double vihh) ;;

    // getVIHH()
	// 
    // Description:
	// Read high vih value from PlanetATE associated w/ given signal ID. 
	// The signal here is an elemental signal. The channel on the first site
	// is used for reading back data.
    //
	// Functional Prototype
	//  void getVIHH(csc::UINT32 sigID, double &vihh)
	//
	// Argument
	// sigID: specifies signal ID
    // vihh:   returned high vih value read from HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
   virtual void getVIHH(csc::UINT32 sigID, double &vihh) ;;

    // setDriveModeVIHH
	// 
    // Description:
	// Set to "Three Level" (high vih where the driver can be selected to high vih
    // level with the driver enable bit) mode on Planet ATE associated to given signal
    // number. 
	//
	// Functional Prototype:
	// void setDriveModeVIHH( csc::UINT32 sigID);
	//		
	// Argument
	// sigID: signal ID.
	//
	// Return Value
	//  true:  pass
    //  false: error
    //
   virtual void setDriveModeVIHH(csc::UINT32 sigID) ;;

    // getPathResistance
    //
    // Description:
    // Get the path resistance between PPMU and DUT of the specified signal pin.
    //
    // Functional Prototype:
    // void getPathResistance (csc::SignalID sigID, double &resistance);
    //
    // Argument
    // sigID: signal ID
    // resistance: return path resistance
    //
    // Return Value
    // void
    //
    virtual void getPathResistance (csc::SignalID sigID, double &resistance, 
                                    bool &bApply);;

    // getPathResistance
    //
    // Description:
    // Get the path resistance between PPMU and DUT of the specified signal pin.
    //
    // Functional Prototype:
    // void getPathResistance (csc::SignalID sigID, double &resistance,
    //                         csc::UINT32 siteNum);
    //
    // Argument
    // sigID: signal ID
    // resistance: return path resistance
    // siteNum: site number 
    //
    // Return Value
    // void
    //
    virtual void getPathResistance (csc::SignalID sigID, double &resistance,
                                    bool &bApply, 
                                    csc::UINT32 siteNum);;



    virtual void getPathResisMask( csc::SignalID sigID,
                                    bool &bApply );


    virtual void getPathResisMask( csc::SignalID sigID,
                                   bool &bApply,
                                   csc::UINT32 siteNum  );



    virtual void setPathResisMask( csc::SignalID sigID,
                                   bool bApply );


    virtual void setPathResisMask( csc::SignalID sigID, 
                                   bool bApply,  
                                   csc::UINT32 siteNum );

    // setDriveModeHiZ
	// 
    // Description:
	// Set to normal HiZ drive mode where "driver enable" turn on/off driver
    // on Planet ATE associated to given signal ID. 
	//
	// Functional Prototype:
	// void setDriveModeHiZ( csc::UINT32 sigID);
	//		
	// Argument
	// sigID: signal ID.
	//
	// Return Value
	//  true:  pass
    //  false: error
    //
   virtual void setDriveModeHiZ(csc::UINT32 sigID) ;;

    // getDriveMode
	// 
    // Description:
	// Read back Drive Mode setup from Planet ATE associated to specified signal.
	// The signal here is an elemental signal. The channel on the first site
	// is used for reading back data.
	//
	// Functional Prototype:
	// void getDriveMode( csc::UINT32 sigID, CSCDriveMode &drMode);
	//		
	// Argument
	// sigID: signal ID.
    // drMode: return current drive mode setup {VIHH, HIZ}
	//
	// Return Value
	//  true:  pass
    //  false: error
    //
   virtual void getDriveMode(csc::UINT32 sigID, CSC::DMD::CSCDriveMode &drMode) ;

   // setDCLevelsDelay
   // 
   // Description:
   // Set delay time (in seconds) applied on all the DCLevels "voltage setter". The default
   // delay time is zero. This delay is stored on software.
   // 
   // Functional Prototype
   //   void setDCLevelsDelay(const double delayTime)
   //
   // Argument
   // delayTime: delay time (in seconds) user defined.
   // 
   // Return Value
   //   void
   //
   virtual void setDCLevelsDelay(const double delayTime); 

   // getDCLevelsDelay
   // 
   // Description:
   // Get delay time (in seconds) applied on all the DCLevels "voltage setter". The default
   // delay time is zero. This delay is only stored on software. 
   // 
   // Functional Prototype
   //   void getDCLevelsDelay(double& delayTime)
   //
   // Argument
   // delayTime: returned delay time (in seconds) stored on software
   // 
   // Return Value
   //   none
   //
   virtual void getDCLevelsDelay(double& delayTime);


    //////////////////////////////////////////////
    // Sequencer Control
    //////////////////////////////////////////////
    // This api gets the Pattern Failed status bit
    virtual void getSeqFailStatus(  bool& status)
         ;

    // This api start Pattern Generator
    virtual void startSequencer()
         ;

    // This api stop Pattern Generator
    virtual void stopSequencer();

    // This api gets patterns running status
    virtual void getSeqRunStatus(bool &curr_status )
         ;
    // This api gets patterns running status
    virtual void getMatchTimeOutStatus(CSC::DMD::CSCMatchStatus& status )
         ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      setStopOnFail
   // 
   // SYNOPSIS
   //       
   //       void setStopOnFail(bool bStop)
   // 
   // 
   // RETURN VALUE
   // 
   //    void 
   // 
   // ARGUMENTS
   // 
   //   IN   bool bStop:  stop on fail flag value
   //   
   // DESCRIPTIONS:
   //  
   //   This function will set the stop on fail condition.
   // -------------------------------------------------------------------
   virtual void setStopOnFail(bool bStop) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      isStopOnFail
   // 
   // SYNOPSIS
   //       
   //       bool isStopOnFail()
   // 
   // 
   // RETURN VALUE
   // 
   //    bool 
   // 
   // ARGUMENTS
   // 
   // DESCRIPTIONS:
   //  
   //   This function returns whether PG stops on fail or not.
   // -------------------------------------------------------------------
   virtual bool isStopOnFail() ;

    // This api gets patterns pause status
    virtual void getSeqPauseStatus( bool &curr_status )
         ;

	// This api resume the pattern from pause state and lets the pattern generator proceed to next instruction.
   //  This function only takes effect when sequencer is in 'PAUSED' state.
	virtual void resume() ;
    // getMatchModeStatus
    // 
    // This function gets the match Mode of DPIN96 
    // 
    // Functional Prototype
    //
    //	void getMatchModeStatus(bool &status)
    //		
    // Argument
    //    CSCControlFlags status: status of match mode 
    //
    // Return Value
    //		bool 
    //
   virtual void getMatchModeStatus(bool &status) ;

   // getSeqCurrentAddress
   // 
   // This function gets the curr
   // 
   // Functional Prototype
   //
   //	void getSeqCurrentAddress(csc::SeqMemAddr &currAddr ) 
   //		
   // Argument
   //      OUT currAddr: return back the Sequencer's Current Memory address
   //
   //
   // Return Value
   //		void
   //
   // Description
   //       This API returns Sequencer Memory address
   //
   virtual void getSeqCurrentAddress(csc::SeqMemAddr &currAddr  )
         ;


    /////////////////////////////////////////////
    // Fail Capture
    /////////////////////////////////////////////
   virtual void getFuncFailBrdList(std::vector<csc::UINT32> &param_in);

    virtual void getPPmuFailBrdList(std::vector<csc::UINT32> &param_in);

    virtual void setFMemAddrPtr(csc::Slot slot, csc::FailMemAddr param_in);

    virtual void getFMemAddrPtr(csc::Slot slot, csc::FailMemAddr & param_in);

    // This api gets the fail pin vector
    virtual void getFailPin(csc::Slot slot, csc::UINT32 &widthInByte,
                            csc::UINT08 *& pData, csc::UINT32 depth );

    virtual void getFailInfo(csc::Slot slot, 
                              csc::UINT32 depth, csc::UINT32 &numOfChan,
                              bool *&failResult, CSC::DMD::CSCCompareState *&actual, 
                              CSC::DMD::CSCCompareState *&expect,
                              std::vector<CSC::DMD::CSCCompareState> &actualPerEdge1,
                              std::vector<CSC::DMD::CSCCompareState> &actualPerEdge2,
                              std::vector<CSC::DMD::CSCCompareState> &actualPerEdge3,
                              std::vector<CSC::DMD::CSCCompareState> &actualPerEdge4,
                              std::vector<CSC::DMD::CSCCompareState> &expectPerEdge1,
                              std::vector<CSC::DMD::CSCCompareState> &expectPerEdge2,
                              std::vector<CSC::DMD::CSCCompareState> &expectPerEdge3,
                              std::vector<CSC::DMD::CSCCompareState> &expectPerEdge4);


    // This api gets the current failed
    virtual void getFailPin(csc::Slot slot, csc::UINT32 &widthInByte, csc::UINT08 *& pData);

    // This api gets the failed pin address vector
    virtual void getFailPinAdd(csc::Slot slot, std::vector<csc::VecMemAddr>& param_in, csc::UINT32 depth);

    // This api gets the failed pin address
    virtual void getFailPinAdd(csc::Slot slot, csc::VecMemAddr &failPinAddr);

    // This api gets the failed cycle count vector
    virtual void getFailCycleCount(csc::Slot slot, std::vector<csc::CycleCount>& param_in, csc::UINT32 depth);

    // This api gets the current failed cycle count
    virtual void getFailCycleCount(csc::Slot slot, csc::CycleCount &cyclyCount);
 
    // This api gets the number of fail counter
    virtual void getFailNumCounter(csc::Slot slot, csc::UINT32 &failNum);

    virtual void getPinFailBits(csc::Slot slot, csc::UINT32 &widthInByte, csc::UINT08 *& pData);

    virtual void getCumPinFail(csc::Slot slot, csc::UINT32 &widthInByte, csc::UINT08 *& pData);


    ////////////////////////////////////////////////////////////////
    // Gemini Timing
    //
    ////////////////////////////////////////////////////////////////


    // Arguments
	//   sigID	virtual channel group...
	//   offset start addr in format logic memory
	//   ram0 vector containing reg contents for fmt def's reg0
	//   ram1 vector containing reg contents for fmt def's reg2
    virtual void setFormatLogic(csc::SignalID sigID, int offset,
				    fmtLgcMem& ram0, fmtLgcMem& ram1);

 
	// setDriveTime
	// 
	// Sets the drive timing value( first edge or second edge) to HW.
	//
	// Functional Prototype
	//
    //bool setDriveTime(csc::SignalID sigID, 
	//                  const csc::UINT08 tsetNum,
	//                  const csc::UINT08 edgeNum,
	//	                const csc::TIMINGVALUE drTime);
	//		
	// Argument
	//		sigID	signal ID
	//      tsetNum	timeset number range from 0 -- 15
	//      edgeNum timing edge index, zero or one
	//		format	Drive timing value
	//
	// Return Value
	//		true or false
	//	
	// Note: edge number must be zero-based.
	virtual bool setDriveTime(csc::SignalID sigID, const int tsetNum, 
		              const int edgeNum, const csc::TimingValue drTime);


	// getDriveTime
	// 
	// Gets the drive timing value( first edge or second edge) from HW.
	//
	// Functional Prototype
	//
    //bool getDriveTime(csc::SignalID sigID, 
	//                  const csc::UINT08 tsetNum,
	//                  const csc::UINT08 edgeNum,
	//	                csc::TIMINGVALUE &drTime);
	//		
	// Argument
	//		sigID	signal ID
	//      tsetNum	timeset number range from 0 -- 15
	//      edgeNum timing edge index, range zero or one
	//		format	return Drive timing value
	//
	// Return Value
	//		true or false
	//	
	virtual bool getDriveTime(csc::SignalID sigID, const int tsetNum, 
		              const int edgeNum, csc::TimingValue &drTime);

	// setCompareTime
	// 
	// Sets the compare timing value to HW.
	//
	// Functional Prototype
	//
    //bool setCompareTime(csc::SignalID sigID, 
	//                    const csc::UINT08 tsetNum,
	//	                  const csc::TIMINGVALUE cmpTime);
	//		
	// Argument
	//		sigID	signal ID
	//      tsetNum	timeset number range from 0 -- 15
	//		cmpTime	compare timing value
	//
	// Return Value
	//		true or false
	//	 
    virtual bool setCompareTime(csc::SignalID sigID, const int tsetNum, 
                        const csc::TimingValue cmpTime);


	// getCompareTime
	// 
	// gets the compare timing value from HW.
	//
	// Functional Prototype
	//
    //bool getCompareTime(csc::SignalID sigID, 
	//                    const csc::UINT08 tsetNum,
	//	                  csc::TIMINGVALUE &cmpTime);
	//		
	// Argument
	//		sigID	signal ID
	//      tsetNum	timeset number range from 0 -- 15
	//		cmpTime	compare timing value
	//
	// Return Value
	//		true or false
	//	
    virtual bool getCompareTime(csc::SignalID sigID, const int tsetNum, 
                        csc::TimingValue &cmpTime);
   
    // setPeriod
	// 
	// Set timeset period value to HW.
	//
	// Functional Prototype
	//
    //bool setPeriod(const csc::UINT08 tsetNum, 
	//                    const csc::PeriodValue period)
	//		
	// Argument
	//		tsetNum   timeset number
	//      period	  timeset period value.
    //
	// Return Value
	//		true or false
	//	
    // Note: 7/18/03 KS: This API is intented to support both Omni and Gemini timing since 
    //                   Period is as global for the system and only need to pass timeset 
    //                   number. Someone (Caller???) must 
    //                   do the valid timeset number check since there are 16 timeset for Gemini 
    //                   timing and 256(?) timeset for Omni.
    virtual void setPeriod(const int tsetNum, const csc::PeriodValue period);

    // getPeriod
	// 
	// Get timeset period value from HW.
	//
	// Functional Prototype
	//
    //bool getPeriod(const csc::UINT08 tsetNum, 
	//                    csc::PeriodValue&  period)
	//		
	// Argument
	//		tsetNum   timeset number
	//      period	  returned timeset period value read from HW.
    //
	// Return Value
	//		true or false
	//	
    // Note: 7/18/03 KS: This API is intented to support both Omni and Gemini timing since 
    //                   Period is as global for the system and only need to pass timeset 
    //                   number. Someone (Caller???) must 
    //                   do the valid timeset number check since there are 16 timeset for Gemini 
    //                   timing and 256(?) timeset for Omni.
    virtual void getPeriod(const int tsetNum, csc::PeriodValue& period);

  ////////////////////////////////////////////////////////////////
  // DPIN96 Timing
  //
  ////////////////////////////////////////////////////////////////
  
  // setTiming
  // 
  // Load a timing edge value to a offset in timing memory.
  //
  // Functional Prototype
  //
  //void setTiming(csc::SignalID sigID, int offset, int edgeNum, 
  //const csc::TimingValue edgePlacement);
  //		
  // Argument
  //	sigID	        signal ID
  //      offset          offset in timing memory
  //      edgeNum         edge 0..3
  //      edgePlacement   timing value for edge
  //
  // Return Value
  //	  none
  //
  virtual void setTiming(csc::SignalID sigID, 
                         int offset, 
                         int edgeNum, 
                         const csc::UINT32 edgePlacement);


  virtual void setTiming_waveform(csc::SignalID sigID, 
                         int offset, 
                         int edgeNum, 
                         const csc::UINT32 edgePlacement);
  // getTiming
  // 
  // get a timing edge value from an offset in timing memory.
  //
  // Functional Prototype
  //
  //void getTiming(csc::SignalID sigID, int offset, int edgeNum, csc::UINT32 &edgePlacement);
  //		
  // Argument
  //	sigID	        signal ID
  //      offset          offset in timing memory
  //      edgeNum         edge 0..3
  //      edgePlacement   timing value for edge
  //
  // Return Value
  //	  none
  //
  virtual void getTiming(csc::SignalID sigID, 
                         int offset, 
                         int edgeNum, 
                         csc::UINT32 &edgePlacement);

  // setFormat
  // 
  // set the UINT32 format value as the combination of formats for all edges
  // to an offset in channel format memory.
  //
  // Functional Prototype
  //
  // void setFormat(csc::SignalID sigID, int offset, csc::UINT32 format);
  //		
  // Argument
  //	sigID	        signal ID
  //    offset          offset in channel format memory
  //    format          combination format values for all 4 edges
  //
  // Return Value
  //	  none
  //
   virtual void setFormat(csc::SignalID sigID, 
                          int offset,  
                          csc::UINT32 format);
  
  // getFormat
  // 
  // get the UINT32 format value as the combination of formats for all edges
  // from an offset in channel format memory.
  //
  // Functional Prototype
  //
  // void getFormat(csc::SignalID sigID, int offset, csc::UINT32& format);
  //		
  // Argument
  //	sigID	        signal ID
  //    offset          offset in channel format memory
  //    format          combination format values for all 4 edges
  //
  // Return Value
  //	  none
  //
   virtual void getFormat(csc::SignalID sigID, 
                         int offset,  
                         csc::UINT32& format);
    
  // loadEdgePlacement
  // 
  // load timing edge value(s) to an offset in timing memory.
  //
  // Functional Prototype
  //
  // bool loadEdgePlacement(csc::SignalID sigID, vector<UINT32>& EPList);
  //		
  // Argument
  //	sigID	        signal ID
  //      edgePlacement   vector of timing edge values starting at offset zero
  //
  // Return Value
  //	  none
  //
  virtual void loadEdgePlacement(csc::SignalID sigID, 
                                 csc::UINT32 edge,
                                 std::vector<csc::UINT32> &EPList);
  
  
  // loadFormat
  // 
  // load format(s) to format memory
  //
  // Functional Prototype
  //
  // bool loadFormat(csc::SignalID sigID, vector<UINT32>& FormatList);
  //		
  // Argument
  //	sigID	        signal ID
  //      FormatList      vector of 32-bit values each composed of four formats
  //
  // Return Value
  //	 none
  //
  virtual void loadFormat(csc::SignalID sigID, 
                          std::vector<csc::UINT32> &FormatList);
  
  // -------------------------------------------------------------------
  // NAME
  //
  //      loadPeriod
  //
  // SYNOPSIS
  //       
  //      void loadPeriod()
  // 
  // RETURN VALUE
  //
  //    void
  //
  // ARGUMENTS
  //
  //    a vector of period values 
  // 
  // DESCRIPTIONS:
  //    
  //       This method loads the 64 deep Omni period memory
  //
  // -------------------------------------------------------------------
  virtual void loadPeriod(std::vector<csc::UINT32>& PeriodList);

  // setPeriod
  // 
  // Set timeset period value to HW.
  //
  // Functional Prototype
  //
  //void setPeriod(const csc::UINT08 tsetNum, 
  //                    const csc::PeriodValue period)
  //		
  // Argument
  //	    tsetNum   timeset number
  //      period	  timeset period value.
  //
  // Return Value
  //	 none
  //	
  virtual void setPeriod(const int tsetNum, const csc::UINT32 period);

  // getPeriod
  // 
  // Get timeset period value from HW.
  //
  // Functional Prototype
  //
  //void getPeriod(const csc::UINT08 tsetNum, 
  //                    csc::PeriodValue&  period)
  //		
  // Argument
  //	    tsetNum   timeset number
  //      period	  returned timeset period value read from HW.
  //
  // Return Value
  //	none
  //	
  virtual void getPeriod(const int tsetNum, csc::UINT32& period);
  
  // -------------------------------------------------------------------
  // NAME
  //
  //      setPinFailMode
  //
  // SYNOPSIS
  //       
  //      void setPinFailMode()
  // 
  // RETURN VALUE
  //
  //    void
  //
  // ARGUMENTS
  //
  //    32 bit word - one byte for each TG
  // 
  // DESCRIPTIONS:
  //    
  //       This method set Timing Generator Fail Mode, one per channel
  //
  // -------------------------------------------------------------------
  virtual void setPinFailMode(csc::SignalID sigID,  
			     csc::UINT32 mode);

  // -------------------------------------------------------------------
  // NAME
  //
  //      setActivePeriodRatio
  //
  // SYNOPSIS
  //       
  //      void setActivePeriodRatio(const long double ratio)
  // 
  // RETURN VALUE
  //
  //    void
  //
  // ARGUMENTS
  //
  //     active period ratio
  // 
  // DESCRIPTIONS:
  //    
  //       This method set active period ratio for variable master clock
  //
  // -------------------------------------------------------------------
  virtual void setActivePeriodRatio(const long double ratio);

  // -------------------------------------------------------------------
  // NAME
  //
  //      getActivePeriodRatio
  //
  // SYNOPSIS
  //       
  //      void getActivePeriodRatio(long double &ratio)
  // 
  // RETURN VALUE
  //
  //    void
  //
  // ARGUMENTS
  //
  //    active period ratio
  // 
  // DESCRIPTIONS:
  //    
  //       This method get active period ratio for variable master clock
  //
  // -------------------------------------------------------------------
  virtual void getActivePeriodRatio(long double &ratio);

  // -------------------------------------------------------------------
  // NAME
  //
  //      getActiveTimingPeriodLSB
  //
  // SYNOPSIS
  //       
  //      void getActiveTimingPeriodLSB(double &lsb)
  // 
  // RETURN VALUE
  //
  //    void
  //
  // ARGUMENTS
  //
  //    active period lsb
  // 
  // DESCRIPTIONS:
  //    
  //       This method get active period lsb for variable master clock
  //
  // -------------------------------------------------------------------
  virtual void getActiveTimingPeriodLSB(double &lsb);
  // -------------------------------------------------------------------
  // NAME
  //
  //      getActivePeriodExpLSB
  //
  // SYNOPSIS
  //       
  //      void getActivePeriodExpLSB(double &exp_lsb)
  // 
  // RETURN VALUE
  //
  //    void
  //
  // ARGUMENTS
  //
  //    active period lsb
  // 
  // DESCRIPTIONS:
  //    
  //       This method get active period lsb for variable master clock
  //
  // -------------------------------------------------------------------
  virtual void getActivePeriodExpLSB(double &exp_lsb);
  
  // setResistiveLoad()
  // 
  // This function sets current high limit based on resistance value passed in
  // 
  // Functional Prototype
  //
  //	setResistiveLoad( 
  //		csc::SignalID sigID, 
  //		const double rLoad)
  //		
  // Argument
  //      sigID: system siganl ID
  //	  rLoad: resistance value
  //
  // Return Value
  //	  None
  //
  virtual void setResistiveLoad(csc::SignalID sigID, const double rLoad);

    /////////////////////////////////////////////////
    // Load Pin Group (LPG)
    /////////////////////////////////////////////////
 
	// Need to do:
	// How to restructure SDC_LPG_CHNS_LST ???

    // This api set pin group data to SDC's LPG memory
    // 7/9/03 KS: comment out parameters for build only. Will revisit.
    virtual bool setLPG( /*CSCSdcLPGChns &lpgChns */ );
  
    // This api gets list of pin group data from SDC's LPG memory
    // 7/9/03 KS: comment out parameters for build only. Will revisit.
    virtual bool getLPG( /*const unsigned int grpNo, CSCSdcLPGChns &lpgChns*/ );


	/////////////////////////////////////////////////////////////////
	//Pin PMU 
	//
	/////////////////////////////////////////////////////////////////
  
    
    // getVRange
    // 
    // Purpose: Get voltage range setting from planet ATE HW
    //		
    // Argument
    //   Input:
    //      sigID: system signal ID 
    //   Output:
    //      range: return to caller voltage range value.
    //
    // Return Value
    //
    //  true or false
    //
    // 10/14/03 KS: don't need this API since it is replced by individual get*Vrange() such as getPPmuLimitVRange(). 
    virtual bool getVRange (csc::SignalID sigID, double &range);

    virtual void setApplyCalWithPpmuRangeChange( bool state, bool setToMidrange = true );

    // getPPmuLimitVRange
    // 
    // Purpose: Get PPmu voltage limit range setting from planet ATE HW
    //	 
    // Prototype:
    // bool getPPmuLimitVRange (csc::SignalID sigID, double &range)
    //
    // Argument
    //   Input:
    //      sigID: system signal ID 
    //   Output:
    //      range: return to caller ppmu voltage limit range value.
    //
    // Return Value
    //  true or false
    //
   virtual void getPPmuLimitVRange (csc::SignalID sigID, double &range) ;

    // getIRange
    // 
    // Purpose: Get current range setting from planet ATE HW
    //		
    // Argument
    //   Input:
    //      sigID: system signal ID 
    //   Output:
    //      range: return to caller current range value.
    //
    // Return Value
    //
    //  true or false
    //
    virtual void getIRange (csc::SignalID sigID, double &range) ;

    // Need to check if HW will support this feature.
    // Return collection of failing sites. 
    virtual bool getFailedSites (std::vector<unsigned int> &failSites);

    // setPPmuForceMode()
    // 
    // Sets "Force Voltage, Measure Current" or "Force Current, Measure Voltage" mode
    //
    // Functional Prototype
    //
    //	setPPmuForceMode( 
    //		csc::SignalID sigID, 
    //		const enum CSCForceMode Fmode);
    //		
    // Argument
    //      sigID:  system signal ID
    //		Fmode:  pin pmu force mode type: IFVM or VFIM
    //
    // Return Value
    //		true:  Ok
    //      false: error
    //
    virtual void setPPmuForceMode (csc::SignalID sigID, const CSC::DMD::CSCForceMode Fmode) ;

    // setPPmuForceModeMultiChannel()
    // 
    // Sets "Force Voltage, Measure Current" or "Force Current, Measure Voltage" mode for all the channels in a pin group with a single write by using the VPM
    //
    // Functional Prototype
    //
    //	setPPmuForceMode( 
	//      brdIndex:   the board we are writing to.  we can more quickly go by board.
    //		int VPMaddress, 
    //		const enum CSCForceMode Fmode);
    //		
    // Argument
	//      brdIndex:   the board we are writing to.  we can more quickly go by board.
    //      VPMaddress: address in VPM memory to find the pin group to be written
    //		Fmode:      pin pmu force mode type: IFVM or VFIM to be applied to all of the channels simultaneously
    //
    // Return Value
    //		true:  Ok
    //      false: error
    //
    virtual void setPPmuForceModeMultiChannel (int brdIndex, int VPMaddress, const CSC::DMD::CSCForceMode Fmode) ;

    // getPPmuForceMode()
    // 
    // This function returns current Force mode setting to user. It would be one of 
    // "Force Voltage, Measure Current", "Force Current, Measure Voltage" or "Mixed"
    // where "Mixed" means channels associated w/ given signal ID have different 
    // force mode setup. 
    //
    // Functional Prototype
    //
    // getPPmuForceMode( 
    //		csc::SignalID sigID, 
    //		enum CSCForceMode &Fmode);
    //		
    // Argument
    //      sigID:  system signal ID
    //		Fmode:  returned pin pmu force mode setup: IFVM, VFIM or Mixed
    //
    // Return Value
    //		true:  Ok
    //      false: error
    //
	virtual void getPPmuForceMode (csc::SignalID sigID, CSC::DMD::CSCForceMode &Fmode) ;

    // connectPPmu
    // 
    // Description:
    //      Do all necessary setup for a Pin PMU test..
    // 
    // Functional Prototype
    //      void connectPPmu (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    //      Throws error exception when error is occured.
    //
    virtual void connectPPmu (csc::SignalID sigID) ;  

    // disconnectPPmu
    // 
    // Description:
    //      disconnect Pin PMU after the test
    // 
    // Functional Prototype
    //      void disconnectPPmu (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    //      Throws error exception when error is occured.
    //
    virtual void disconnectPPmu (csc::SignalID sigID) ;

    // connectPPmuByPattern
    // 
    // Description:
    //      Establishes necessary  vector controlled connection to Pin PMU circuitry and DUT.
    // 
    // Functional Prototype
    //      void connectPPmuByPattern (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    //      Throws error exception when error is occured.
    //
    virtual void connectPPmuByPattern (csc::SignalID sigID) ;  

    // getPPmuConnectStatus
    // 
    // Description:
    //    Get Pin PMU connect status on given signal.
    //
    // Functional Prototype
    //    void getPPmuConnectStatus (csc::SignalID sigID, CSCConnectStatus &conStatus)
    //
    // Argument
    //   Input:
    //      sigID:  signal ID.
    //   Output:
    //      conStatus: signal ppmu connection status: DISCONNECT, CONNECT or PATTERN
    //
    // Return Value
    //      Throws error exception when error is occured.
    //
    virtual void getPPmuConnectStatus (csc::SignalID sigID, CSC::DMD::CSCConnectStatus &conStatus) ;

   // connectPPmuCalBus
    // 
    // Description:
    //      Connect the PPMU to the Cal Bus FH.
    // 
    // Functional Prototype
    //      void connectPPmuCalBus (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    //      Throws error exception when error is occured.
    //
    virtual void connectPPmuCalBus (csc::SignalID sigID) ;  

    // disconnectPPmuCalBus
    // 
    // Description:
    //      disconnect Pin PMU from CalBus FH.
    // 
    // Functional Prototype
    //      void disconnectPPmuCalBus (csc::SignalID sigID)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    // Return Value
    //      Throws error exception when error is occured.
    //
    virtual void disconnectPPmuCalBus (csc::SignalID sigID) ;

    // turnOnPPmu
    // 
    // Description:
    //      enable Pin PMU for the test
    // 
    // Functional Prototype
    //          bool turnOnPPmu (csc::SignalID sigID, bool clearTightLoop)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    //      clearTightLoop: Determines whether the PPMU is being turned ON with TightLoop OFF (true) or unchanged (false).
    //                      The PPMU should be turned on with tight Loop OFF (true) for for ForceV and ForceI modes and
    //                      tightLoop unchanged (false) for ForceR modes. Defaulted to false for legacy mode.
    //
    //
    // Return Value
    //
    //		true or false
    //
    virtual void turnOnPPmu (csc::SignalID sigID, bool clearTightLoop = false) ;

    // turnOffPPmu
    // 
    // Description:
    //      disable Pin PMU
    // 
    // Functional Prototype
    //          bool turnOffPPmu (csc::SignalID sigID, setTightLoop)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //
    //      setTightLoop: Determines whether the PPMU is being turned off with TightLoop On (true) or unmodified (false).
    //                    Defaulted to false for legacy mode.
    //
    // Return Value
    //
    //		true or false
    //
    virtual void turnOffPPmu (csc::SignalID sigID, bool setTightLoop = false) ;

    // getPPmuStatus
    // 
    // Description:
    //    Get Pin PMU On/Off status on given signal.
    //
    // Functional Prototype
    //    void getPPmuStatus (csc::SignalID sigID, CSCPinPMUStatus &ppmuStatus)
    //
    // Argument
    //   Input:
    //      sigID:  signal ID.
    //   Output:
    //      ppmuStatus: signal ppmu on/off status: PINPMU_ON, or PINPMU_OFF
    //
   virtual void getPPmuStatus (csc::SignalID sigID, CSC::DMD::CSCPinPMUStatus& ppmuStatus) ;


    // getPPmuFailStatus
    // 
    // Description:
    //      Get fail status of Pin PMU go - no_go test. Read status of high/low limit 
	//      comparato on given group. Returns "FAIL" if status bit of high or low comparator
	//      is set. Otherwise, returns "PASS". 
    // 
    // Functional Prototype
    // void getPPmuFailStatus (csc::SignalID sigID, CSCControlFlags &failstatus)
    //
    // Argument
    //   Input:
    //      sigID: signal ID
    //      failstatus: returned value indicates pin pmu test pass or fail status.
    //
    // Return Value
    //      true:  pass
    //		false: error
    //
   virtual void getPPmuFailStatus (csc::SignalID sigID, CSC::DMD::CSCControlFlags& failstatus) ;


    virtual bool getFailSignals (csc::UINT32 siteNum, std::vector<csc::SignalID> &FailSignals );
    
    // getPPmuFailSignals
    // 
    // Description:
    // Get collection of all fail singals on given signal Returned signal ID
    // is elemental signal ID.
    // 
    // Functional Prototype
    //          void getPPmuFailSignals (csc::SignalID sigID, 
    //                   std::vector<csc::SignalID>& failSignalList)
    //
    // Argument
    // sigID: given signal ID
    // failSignalList: returned list of fail signals.
    //
    // Return Value
    //		Throw error exception when error occured.
	// 
   virtual void getPPmuFailSignals(csc::SignalID sigID, std::vector<csc::SignalID>& failSignalList) ;

    // getPPmuFailSites
    // 
    // Description:
    // Get collection of all fail sites on given signal. 
    // 
    // Functional Prototype
    // void getPPmuFailSites (csc::SignalID sigID, std::vector<csc::Site>& failSiteList)
    //
    // Argument
    // sigID: given signal ID
    // failSiteList: returned list of fail site.
    //
    // Return Value
    //		Throw error exception when error occured.
	// 
   virtual void getPPmuFailSites (csc::SignalID sigID, std::vector<csc::Site>& failSiteList ) ;

    // getPPmuFailStatusBySite
    // 
    // Description:
    // Check status of all the channels of given signal on given site. 
    // 
    // Functional Prototype
    // void getPPmuFailStatusBySite (csc::SignalID sigID, 
	//                               csc::Site siteNum, CSCControlFlags &failStatus)
    //
    // Argument
    // sigID: given signal ID
	// siteNum: site number
    // failStatus: returned site fail status.
    //
    // Return Value
    //		Throw error exception when error occured.
	// 
   virtual void getPPmuFailStatusBySite (csc::SignalID sigID, csc::Site siteNum, CSC::DMD::CSCControlFlags& failStatus ) ;

    // getPPmuFailSignalsBySite
    // 
    // Description:
    // Check status of all the channels of given signal on given site. 
    // 
    // Functional Prototype
    // void getPPmuFailSignalsBySite (csc::SignalID sigID, 
	//                               csc::Site siteNum, std::vector<csc::SignalID>& failSignalList)
    //
    // Argument
    // sigID: given signal ID
	// siteNum: site number
    // failSignalList: returned failed signal on given signal and given site.
    //
    // Return Value
    //		Throw error exception when error occured.
	// 
   virtual void getPPmuFailSignalsBySite (csc::SignalID sigID, csc::Site siteNum, std::vector<csc::SignalID>& failSignalList ) ;


   // setPPmuVHighLimit()
   // 
   // This function sets voltage high limit
   // 
   // Functional Prototype
   //
   //	setPPmuVHighLimitLevel( 
   //		csc::SignalID sigID, 
   //		const double range, 
   //      const double level)
   //		
   // Argument
   //      sigID: system siganl ID
   //		range: voltage range.
   //      level: high limit value
   //
   // Return Value
   //		true or false
   //
   virtual void setPPmuVHighLimit(csc::SignalID sigID, const double range, const double level);

   // same function as setPPmuVHighLimit, but It write to hardware by individual channel without
   // broadcast write
   virtual void setPPmuVHighLimit(csc::SignalID sigID, const double range, const double level,
                                  csc::UINT32 siteNum );


   // getPPmuVHighLimit()
   // 
   // This function reads voltage high limit from HW.  
   // 
   // Functional Prototype
   //
   //	getPPmuVHighLimit( 
   //		csc::SignalID sigID,  
   //      double &limit)
   //		
   // Argument
   //      sigID: system signal ID
   //		limit: returned voltage high limit value read from HW. The range to be used is read
   //             from HW. 
   //
   // Return Value
   //		true or false
   //
   virtual void getPPmuVHighLimit (csc::SignalID sigID, double &limit) ;

   virtual void getPPmuVHighLimit (csc::SignalID sigID, double &limit, csc::UINT32 siteNum) ;

   // setPPmuVLowLimit()
   // 
   // This function sets voltage low limit
   // 
   // Functional Prototype
   //
   //	setPPmuVLowLimit( 
   //		csc::SignalID sigID, 
   //		const double range, 
   //      const double level)
   //		
   // Argument
   //      sigID: system siganl ID
   //		range: voltage range.
   //      level: low limit value
   //
   // Return Value
   //		true or false
   //
   virtual void setPPmuVLowLimit (csc::SignalID sigID, const double range, const double level) ;

   // same function as setPPmuVLowLimit() but it write by each individual channel
   virtual void setPPmuVLowLimit(csc::SignalID sigID, const double range, const double level,
                                 csc::UINT32 siteNum );

   // getPPmuVLowLimit()
   // 
   // This function reads voltage low limit from HW.  
   // 
   // Functional Prototype
   //
   //	getPPmuVLowLimit( 
   //		csc::SignalID sigID,  
   //      double &limit)
   //		
   // Argument
   //      sigID: system signal ID
   //		limit: returned voltage low limit value read from HW. The range to be used is read
   //             from HW. 
   //
   // Return Value
   //		true or false
   //
   virtual void getPPmuVLowLimit (csc::SignalID sigID, double &limit) ;

   virtual void getPPmuVLowLimit (csc::SignalID sigID, double &limit, csc::UINT32 siteNum) ;
   // setPPmuIHighLimit()
   // 
   // This function sets current high limit
   // 
   // Functional Prototype
   //
   //	setPPmuIHighLimit( 
   //		csc::SignalID sigID, 
   //		const double range, 
   //      const double limit)
   //		
   // Argument
   //      sigID: system siganl ID
   //		range: current range.
   //      limit: current high limit value
   //
   // Return Value
   //		true or false
   //
   virtual void setPPmuIHighLimit (csc::SignalID sigID, const double range, const double limit) ;

   // getPPmuIHighLimit()
   // 
   // This function reads current high limit from HW.  
   // 
   // Functional Prototype
   //
   //	getPPmuIHighLimit( 
   //		csc::SignalID sigID,  
   //      double &limit)
   //		
   // Argument
   //      sigID: system signal ID
   //		limit: returned current high limit value read from HW. The range to be used is read
   //             from HW. 
   //
   // Return Value
   //		true or false
   //
   virtual void getPPmuIHighLimit (csc::SignalID sigID, double &limit) ;


   // setPPmuILowLimit()
   // 
   // This function sets current low limit
   // 
   // Functional Prototype
   //
   //	setPPmuILowLimit( 
   //		csc::SignalID sigID, 
   //		const double range, 
   //      const double limit)
   //		
   // Argument
   //      sigID: system siganl ID
   //		range: current range.
   //      limit: current low limit value
   //
   // Return Value
   //		true or false
   //
   virtual void setPPmuILowLimit (csc::SignalID sigID, const double range, const double limit) ;


   // getPPmuILowLimit()
   // 
   // This function reads current low limit from HW.  
   // 
   // Functional Prototype
   //
   //	getPPmuILowLimit( 
   //		csc::SignalID sigID,  
   //      double &limit)
   //		
   // Argument
   //      sigID: system signal ID
   //		limit: returned current low limit value read from HW. The range to be used is read
   //             from HW. 
   //
   // Return Value
   //		true or false
   //
   virtual void getPPmuILowLimit (csc::SignalID sigID, double &limit) ;

   // convertRawVMeasToPPmuVMeas
   // 
   // Description: 
   // Converts voltage value read from ADC to Pin PMU voltage measurement calibrated result. Returned  
   //  value is the data applied Pin PMU voltage measurement calibration factor.
   //     result = (rawData - Vmid) * ppmuGain + Vmid + ppmuOffset  
   // (# Vcal = (Vreadback -Vmid)* gain_cor + Vmid + offset_cor ) 
   //  where ppmuGain and ppmuOffset are per pin cal factor and stored on Instrument layer software.  
   //
   // Functional Prototype
   // bool convertRawVMeasToPPmuVMeas(csc::SignalID sigID, double rawValue, double range, double &result);
   //
   // Argument
   // sigID:   signal ID
   // brdIndex: Board index
   // chanNum: channel number on the board
   // rawValue: result from ADC measurement.
   // range:    voltage range
   // result: return calibrated pin pmu voltage measured result.
   //
   // Return Value
   //		Throw error exception when error occured.
   // 
   virtual void convertRawVMeasToPPmuVMeas(csc::SignalID sigID, const double rawVMeas, const double range, double& result) ;



   virtual void convertRawVMeasToPPmuVMeas(csc::SignalID sigID, const double rawVMeas, const double range, csc::UINT32 siteNum, double& result) ;

   virtual void convertRawVMeasToPPmuVMeas( int brdIndex, csc::Channel chanNum, const double rawVMeas, const double range, double& result) ;
   
   // convertRawIMeasToPPmuIMeas
   // 
   // Description: 
   // Converts voltage value read from ADC to Pin PMU current measurement result. 
   //
   // Functional Prototype
   // bool convertRawIMeasToPPmuIMeas(csc::SignalID sigID, double rawValue, double range, double &result);
   //
   // Argument
   // sigID:   signal ID
   // brdIndex: Board index
   // chanNum: channel number on the board
   // rawValue: result from ADC measurement.
   // range:    current range
   // result: return pin pmu current measured result.
   //
   // Return Value
   //		Throw error exception when error occured.
   // 
   // Note: for now, no cal factor applied on returned result.
   //
   virtual void convertRawIMeasToPPmuIMeas(csc::SignalID sigID, const double rawVMeas, const double range, const double forceVoltage, double& result) ;

   virtual void convertRawIMeasToPPmuIMeas(int brdIndex, csc::Channel chanNum, const double rawVMeas, const double range, const double forceVoltage, double& result) ;

   // setPPmuDelay
    // 
    // Description:
    // Set delay time (in seconds) applied on all the Pin PMU "voltage/current setter". The default
    // delay time is zero. This delay is stored on software.
    // 
    // Functional Prototype
    //   void setPPmuDelay(const double delayTime)
    //
    // Argument
    // delayTime: delay time (in seconds) user defined.
    //
    // Return Value
    //   void
    //
   virtual void setPPmuDelay(const double delayTime);

    // getPPmuDelay
    // 
    // Description:
    // Get delay time (in seconds) applied on all the Pin PMU "voltage/current setter". The default
    // delay time is zero. This delay is only stored on software. 
    // 
    // Functional Prototype
    //   void getPPmuDelay(double& delayTime)
    //
    // Argument
    // delayTime: return delay time (in seconds) user defined.
    // 
    // Return Value
    //   void
    //
   virtual void getPPmuDelay(double& delayTime);

   // getPPmuPassFailRawData
   // 
   // Description:
   //      Get Pass/Fail raw data on Pin PMU go - no_go test. 
   //      Read back data from DPIN128 RDCMPH and RDCMPL registers. Returns Pass / Fail raw data 
   //      to the caller. On each bit, '1' indicates Fail channel, '0' means pass.It is caller's 
   //      responsibility to allocate data memory. 
   // 
   // Note: Upon DPIN128 CBFS version 1.4, RDCMPH and RDCMPL register, as default, comparators are
   //       always an odd channel. But, HW has the ability to let user using even channel's comparator.
   //       For now, comparators still must be the odd channels on software.
   //         
   // Functional Prototype
   //          void getPPmuPassFailRawData (
   //                     csc::Slot    slotNum, 
   //                     csc::UINT32* arrRawData)
   //
   // Argument
   //   Input:
   //      slotNum:   slot number
   //   Output:
   //      arrRawData:  return pass/ fail data
   //
   // Return Value
   //
   //		None
   //
   //
   virtual void getPPmuPassFailRawData(csc::Slot slotNum, csc::UINT32* arrRawData);


   // getChannelCount
   // 
   // Description:
   //      Get maximum channel number on the board. It is based on DPIN128 CBFS. 
   // 
   //         
   // Functional Prototype
   //          csc::UINT32 getChannelCount ( )
   //
   // Argument
   //
   //      None
   //
   // Return Value
   //
   //		Maximum number of channels on board.  
   //
   //
   virtual csc::UINT32 getChannelCount() ;

   // getBrdList
   // 
   // Description:
   //      Get list of DPIN128 resources on the system. Each element of the list
   //      encodes slot number (lower 32 bits) to 32 integer. 
   // 
   //         
   // Functional Prototype
   //          void getBrdList(std::vector<csc::UINT32>& brdList);
   //
   // Argument
   //
   //      brdList: returned vector containing resource slot information 
   //
   // Return Value
   //
   //		None
   //
   //
   virtual void getBrdList(std::vector<csc::UINT32>& brdList) ;


   ////////////////////////////////////////////////////
   // Capture APIs 
   ////////////////////////////////////////////////////
   

   // -------------------------------------------------------------------
   // NAME
   //
   //      setTriggerCondition
   //
   // SYNOPSIS
   //       
   //      bool setTriggerCondition(const CSCCaptureTrigCond, const csc::UINT32 value)
   // 
   // RETURN VALUE
   //
   //    bool
   //
   // ARGUMENTS
   //
   //    an enumerated trigger condition
   //    a value for the enumerated trigger condition
   // 
   // DESCRIPTIONS:
   //    
   //       This method loads the trigger condition for capture storage
   //
   // -------------------------------------------------------------------
   virtual bool setTriggerCondition(const CSC::DMD::CSCCaptureTrigCond condition, const csc::UINT32 value);

   // -------------------------------------------------------------------
   // NAME
   //
   //      setCaptureMode()
   //
   // SYNOPSIS
   //       
   //      bool setCaptureMode(const CSCCaptureMode mode)
   // 
   // RETURN VALUE
   //
   //    bool
   //
   // ARGUMENTS
   //
   //    an enumerated capture mode
   // 
   // DESCRIPTIONS:
   //    
   //       This method loads the capture storage mode
   //
   // -------------------------------------------------------------------
   virtual bool setCaptureMode(const CSC::DMD::CSCCaptureMode mode);

   // -------------------------------------------------------------------
   // NAME
   //
   //      getCaptureMode()
   //
   // SYNOPSIS
   //       
   //      bool getCaptureMode(const CSCCaptureMode mode)
   // 
   // RETURN VALUE
   //
   //    bool
   //
   // ARGUMENTS
   //
   //    an enumerated capture mode
   // 
   // DESCRIPTIONS:
   //    
   //       This method gets the capture storage mode
   //
   // -------------------------------------------------------------------
   virtual bool getCaptureMode(CSC::DMD::CSCCaptureMode &mode);

   ////////////////////////////////////////////////////
   // APIs could be on multiple type of instruments
   //
   ////////////////////////////////////////////////////

   // setIClamp()
   // 
   // This function sets current clamp value to HW.  
   // 
   // Functional Prototype
   //
   //	setIClamp( 
   //		csc::SignalID sigID,
   //       const double range,
   //       const double clamp)
   //		
   // Argument
   //      sigID: system signal ID
   //      range: current range
   //      clamp: current clamp value.  
   
   // Return type
   // will throw error exception if error occurs.
   //
   virtual void setIClamp (csc::SignalID sigID, const double range, const double clamp) ;

   // getIClamp()
   // 
   // This function gets current clamp value from HW.  
   // 
   // Functional Prototype
   //
   //	getIClamp( 
   //		csc::SignalID sigID,
   //       double &clamp)
   //		
   // Argument
   //      sigID: system signal ID
   //      clamp: returned current clamp value read back from HW.  
   //
   // Return type
   // will throw error exception if error occurs.
   //
   virtual void getIClamp (csc::SignalID sigID, double &clamp) ;     // system init
    // the following two functions are pure virtual, each card type 
    // needs defines the two functions.

    // inititalize the instruments. 
   virtual void initInstruments() = 0;

   // check after the initInstruments() function
   virtual void validate_initInstruments();

   // sot 
   virtual void sot() = 0;
    // shutdown each card.
   virtual void eot() = 0;

   // This function is called at end of site
   // The default behavior is doing nothing, if perticular instrument needs
   // do something in the eos, please overload this one in its Type class.
   virtual void eos() {};
   
   // This funciton is called at job unload and TestExec exit
   // The default behavior is doing nothing, if perticular instrument needs
   // do something in the unload, please overload this one in its Type class.
   // Fow now, DIBU supports unload() routine which is to shut down all power
   // supplies because eot() may not shut down all
   virtual void unload() {};

   // load time init
   virtual void loadInit()  = 0;

   virtual void initSource();

  virtual void loadFixtureCal(PerInstrumentTypeFixtureCalMap &perInstrTypeCals, bool measTDR = false) {}
  virtual void measurePathLengths(PerInstrumentTypeFixtureCalMap &perInstrTypeCals, double vih, double vil) {}

   virtual void disableMasterMask() ;

   // setIRange()
   // 
   // This function sets measure current range to DPS.  
   // 
   // Functional Prototype
   //
   //	setIRange( 
   //		csc::SignalID sigID,
   //       double range)
   //		
   // Argument
   //      sigID: system signal ID
   //      range: measure current range
   //
   // Return type
   // will throw error exception if error occurs.      
   //
   virtual void setIRange (csc::SignalID sigID, double range) ;

   // connectOutPut()
   // 
   // This function connect DPS output or other instrument.  
   // 
   // Functional Prototype
   //
   //	connectOutPut( 
   //		csc::SignalID sigID)
   //		
   // Argument
   //      sigID: system signal ID
   //
   // Return type
   // will throw error exception if error occurs.
   //
   virtual void connectOutPut (csc::SignalID sigID) ;

   // disConnectOutPut()
   // 
   // This function disconnect DPS or other instrument.  
   // 
   // Functional Prototype
   //
   //	disConnectOutPut( 
   //		csc::SignalID sigID)
   //		
   // Argument
   //      sigID: system signal ID
   //
   // Return type
   // will throw error exception if error occurs.
   //
   virtual void disConnectOutPut (csc::SignalID sigID) ;

   // setMeasFilter()
   // 
   // This function sets measure filter to DPS.  
   // 
   // Functional Prototype
   //
   //	setMeasFilter( 
   //		csc::SignalID sigID,
   //       double time)
   //		
   // Argument
   //      sigID: system signal ID
   //      time: a time constant for filter
   //
   // Return type
   // will throw error exception if error occurs.
   //
   virtual void setMeasFilter (csc::SignalID sigID, double time) ;
   virtual void getMeasFilter(csc::SignalID sigID, double &time);

   // setMeasParam()
   // 
   // This function sets measure parameter to DPS ADC.  
   // 
   // Functional Prototype
   //
   //	setMeasParam( 
   //       unsigned int loc,
   //       double delay,
   //       double sampleInterval,
   //       unsigned int numOfSamples)
   //		
   // Argument
   //      loc: parameter location
   //      delay: delay time for starting the ADC
   //      sampleInterval: the time interval for each sample
   //      numOfSamples: number of samples
   //
   // Return type
   // will throw error exception if error occurs.
   //
   virtual void setMeasParam (
       csc::SignalID,
       csc::UINT32 loc,
       double delay,
       double sampleInterval,
       csc::UINT32 numOfSamples);
   
   virtual void getMeasParam (
       csc::SignalID,
       csc::UINT32 loc,
       double &delay,
       double &sampleInterval,
       csc::UINT32 &numOfSamples);

   // please refer to DPS16Type::readADCDataViaRAM()
   virtual void readADCDataViaRAM(csc::UINT32 slot,
                                  csc::UINT32 &numOfData,
                                  double *&data);

   // please refer to DPS16Type::startMeas()
   virtual void startMeas(csc::SignalID, csc::UINT32 locationIndex);

   // please refer to DPS16Type::getMeasData()
   virtual double getMeasData(csc::SignalID sigID, csc::Site siteNum);

   // please refer to DPS16Type::getCurParamIndex()
   virtual csc::UINT32 getCurParamIndex(csc::SignalID sigID);

   // please refer to DPS16Type::checkOverCurrentSrcLatch()
   virtual void checkOverCurrentSrcLatch();

   // please refer to DPS16Type::checkOverCurrentSrcLatch()
   virtual void getOverCurrentSrcLatchViaReg(
    csc::UINT32 slot,
    csc::UINT32 &data);

   virtual bool getOverCurrentLatchStatus(
    csc::SignalID sigID,
    csc::Site siteNum);

   // please refer to DPS16Type::getOutPutConnectStatus()
   virtual CSC::DMD::CSCConnectStatus getOutPutConnectStatus (
    csc::SignalID sigID);

   virtual void setMeasVRange (csc::SignalID sigID, double range);

   virtual double getMeasVRange (csc::SignalID sigID);

    /////////////////////////////////////////
    //
    //   ADC Measuremnt APIs
    //
    ////////////////////////////////////////

    // setupADC
    //
    // Description:
    //    Setup ADCs behavior parameters for DPIN96
    //
    // Functional Prototype
    //    void setupADC (csc::SignalID sigID, csc::UINT32 nSamples, double fDelay, 
    //						bool bAverage, double fConversionTime = 0x7f);
    //
    // Argument
    //    Input:
    //      sigID	        signal ID
    //      nSamples:	measurement samples count ( min val - 1, max val - 1024 for average measurements
    //							and 256 for samples measurements )
    //      fDelay:		time delay between samples ( seconds )
    //      bAverage:	true if average measurement will be performed
    //      fConversionTime:	conversion wait time ( seconds, min val - 1.28e-6 s, max val - 655.36e-6 s )
    //
    // Return Type
    //    none
    //
    virtual void setupADC (csc::SignalID sigID, csc::UINT32 nSamples, double fDelay, 
    					bool bAverage, double fConversionTime = 1.28e-6);
   
    // setupADC
    //
    // Description:
    //    Setup ADCs behavior parameters for DPIN96
    //
    // Functional Prototype
    //    void setupADC ( int brdIndex, csc::UINT32 nSamples, double fDelay, 
    //						bool bAverage, double fConversionTime = 0x7f);
    //
    // Argument
    //    Input:
    //      brdIndex	        board index
    //      nSiteCount		parameter for setQualifySite() method
    //      setSiteBit		parameter for setQualifySite() method
    //      nSamples:	measurement samples count ( min val - 1, max val - 1024 for average measurements
    //							and 256 for samples measurements )
    //      fDelay:		time delay between samples ( seconds )
    //      bAverage:	true if average measurement will be performed
    //      fConversionTime:	conversion wait time ( seconds, min val - 1.28e-6 s, max val - 655.36e-6 s )
    //
    // Return Type
    //    none
    //
    virtual void setupADC ( int brdIndex, int nSiteCount, csc::UINT32 *setSiteBit, csc::UINT32 nSamples, double fDelay, 
    					bool bAverage, double fConversionTime = 1.28e-6);
   
    // setupADCMultiChannel
    //
    // Description:
    //    Setup ADCs behavior parameters for DPIN96 prior to triggering the Firmware to cycle through all the pins
	//     note: there is a separate method for writing to the VP_MAP_RAMx to select which channels to measure
    //
    // Functional Prototype
    //    void setupADC ( int brdIndex, csc::UINT32 nSamples, double fDelay, 
    //						bool bAverage, double fConversionTime = 0x7f);
    //
    // Argument
    //    Input:
    //      brdIndex	        board index
    //      nSiteCount		parameter for setQualifySite() method
    //      setSiteBit		parameter for setQualifySite() method
    //      nSamples:	measurement samples count ( min val - 1, max val - 1024 for average measurements
    //							and 256 for samples measurements )
    //      fDelay:		time delay between samples ( seconds )
    //      bAverage:	true if average measurement will be performed
    //      fConversionTime:	conversion wait time ( seconds, min val - 1.28e-6 s, max val - 655.36e-6 s )
    //
    // Return Type
    //    none
    //
    virtual void setupADCMultiChannel ( int brdIndex, csc::UINT32 nSamples, double fDelay, bool bAverage, double fConversionTime = 1.28e-6);

    // getFIFOCount
    //
    // Description:
    //    Get count of samples stored in the FIFO. 
    //
    // Functional Prototype
    //    csc::UINT32 getFIFOCount (csc::SignalID sigID );
    //
    // Argument
    //    Input:
    //      sigID	signal ID. Only first channel will be affected.
    //
    // Return Type
    //    Stored samples count
    //
    virtual csc::UINT32 getFIFOCount (csc::SignalID sigID );
   
    // clearMeasurements
    //
    // Description:
    //    Reset ADC and clear FIFO 
    //
    // Functional Prototype
    //    void clearMeasurements (csc::SignalID sigID );
    //
    // Argument
    //    Input:
    //      sigID	signal ID.
    //
    // Return Type
    //    none
    //
    virtual void clearMeasurements (csc::SignalID sigID );
   
    // connectADC
    // 
    // Description: 
    //    Close corresponding relays for ADC measurement  on given signal ID. 
    //    It will add necessary delay (software delay) after closing the relays. This API is to support user API connect(). 
    //    It will return error status if given signal group are crossed multiple boards. 
    //
    //
    // Functional Prototype
    //    void connectADC (csc::UINT32 sigID);
    //
    // Argument
    //    Input:
    //        sigID:  signal ID number 
    //
    // Return Type
    //    void
    // 
	virtual void connectADC (csc::UINT32 sigID) ;
	virtual void connectMultipleADC (csc::UINT32 sigID) ;

    // connectMultipleADC
    //
    // Description:
    //    Performs the same as connectMultipleADC, but with delay after all connections.
    //    Call disconnectMultipleADC (std::map<int, csc::Channel> &disconnectFromAdcMap) for dissconnect ADCs properly
    //
    // Functional Prototype
    //    void connectMultipleADC (std::map<int, csc::Channel> &connectToAdcMap);
    //
    // Argument
    //    Input:
    //      connectToAdcMap        BoardIndex - channel  pairs, which should be connected
    //
    // Return Type
    //    void
    //
    // Note:
    //    This method realized for parallel measurements on two and more DPIN96 boards
    //
	virtual void connectMultipleADC (std::map<int, csc::Channel> &connectToAdcMap) ;
	
    // connectADCMultiChannel
    //
    // Description:
    //    Writes the correct bit field to A_IC_VP_MAP_RAM, A_IC_VP_MAP_RAM1, A_IC_VP_MAP_RAM2, A_IC_VP_MAP_RAM3
	//     which matches the channels to be included in the next measurement cycle.
    //
    // Functional Prototype
    //    void connectADCMultiChannel (std::map<int, csc::Channel> &connectToAdcMap);
    //
    // Argument
    //    Input:
    //      connectToAdcMap        BoardIndex - channel  pairs, which should be connected
    //
    // Return Type
    //    void
    //
    // Note:
    //    This method realized for parallel measurements on two and more DPIN96 boards
    //
    virtual void connectADCMultiChannel (int nBoard, int VPMaddress);
	virtual void connectADCMultiChannel ( int nBoard, std::map<int, double*> &instanceValue, std::map<int, int> &instanceNchannel);
	
    // disconnectADC
    // 
    // Description: 
    //    Open corresponding relays after an ADC measurement is complete on given signal ID. 
    //    This API is to support user API disconnect(). 
    //
    // Functional Prototype
    //    void disconnectADC (csc::UINT32 sigID);
    //
    // Argument
    //    Input:
    //        sigID:  signal ID number 
    //
    // Return Type
    //    void
    //
	virtual void disconnectADC (csc::UINT32 sigID) ;
	virtual void disconnectMultipleADC (csc::UINT32 sigID) ;

    // disconnectMultipleADC
    //
    // Description:
    //    Call after connectMultipleADC (std::map<int, csc::Channel> &connectToAdcMap) for dissconnect ADCs properly
    //
    // Functional Prototype
    //    void disconnectMultipleADC (std::map<int, csc::Channel> &disconnectFromAdcMap) ;
    //
    // Argument
    //    Input:
    //      disconnectFromAdcMap        BoardIndex - channel  pairs, which should be disconnected
    //
    // Return Type
    //    void
    //
    // Note:
    //    This method realized for parallel measurements on two and more DPIN96 boards
    //
    virtual void disconnectMultipleADC (std::map<int, csc::Channel> &disconnectFromAdcMap) ;
	
    // startADCConversion
    //
    // Description: 
    //    Start the ADC conversion.  
    //
    // Functional Prototype
    //    void startADCConversion(csc::UINT32 sigID);
    //
    // Argument
    //    Input:
    //        sigID:  signal ID number 
    //
    // Return Type
    //    void
    //
	virtual void startADCConversion(csc::UINT32 sigID) ;
	virtual void startADCConversion() ;

    // startMultipleADCConversion
    //
    // Description:
    //    Call after connectMultipleADC (std::map<int, csc::Channel> &connectToAdcMap) for starting conversion on multiple ADCs
    //
    // Functional Prototype
    //    void startMultipleADCConversion (std::map<int, csc::Channel> &startAdcMap) ;
    //
    // Argument
    //    Input:
    //      startAdcMap        BoardIndex - channel  pairs, for which conversion would be started
    //
    // Return Type
    //    void
    //
    // Note:
    //    This method realized for parallel measurements on two and more DPIN96 boards
    //
    virtual void startMultipleADCConversion (std::map<int, csc::Channel> &startAdcMap) ;
	
    // startADCMultiChannel
    //
    // Description:
    //    Call after connectADCMultiChannel (std::map<int, csc::Channel> &connectToAdcMap) for starting conversion on multiple ADCs
    //
    // Functional Prototype
    //    void startMultipleADCConversion (std::map<int, csc::Channel> &startAdcMap) ;
    //
    // Argument
    //    Input:
    //      startAdcMap        BoardIndex - channel  pairs, for which conversion would be started
    //
    // Return Type
    //    void
    //
    // Note:
    //    This method realized for parallel measurements on two and more DPIN96 boards
    //
	virtual void startADCMultiChannel (int nBoard, int method) ;
    
    // getADCMeasResult
    //
    // Description: 
    //   Read back ADC measurement calibrated result. It will return error status if channels mapped to given signal
    //   ID are crossed boards. i.e. all the channels associated with given signal ID must be on one board. Returned  
    //
    // Functional Prototype
    //    void getADCMeasResult(csc::UINT32 sigID, double &result);
    //
    // Argument
    //    Input:
    //        sigID:  signal ID number 
    //    Output:
    //        result: return calibrated ADC data.
    //
    // Return Type
    //    void
    //	
	virtual void getADCMeasResult(csc::UINT32 sigID, double &result) ;
	virtual void getADCMeasResult(double &result) ;
	virtual void getADCMeasResult(csc::UINT32 sigID, std::vector< double > &result) ;
	virtual void getADCMeasResult( std::vector< double > &result) ;
    
    // getMultipleADCMeasResult
    //
    // Description: 
    //   Read back ADC measurement calibrated average result from different boards in parallel mode.
    //
    // Functional Prototype
    //    void getMultipleADCMeasResult( std::map<int, double * > aBoardVal );
    //
    // Argument
    //    aBoardVal	map of board indices and returned values
    //
    // Return Type
    //    void
    //	
   virtual void getMultipleADCMeasResult( std::map<int, double * > &aBoardVal );
    
    // getMultipleADCMeasResult
    //
    // Description: 
    //   Read back ADC measurement calibrated results from different boards in parallel mode.
    //
    // Functional Prototype
    //    void getMultipleADCMeasResult( std::map<int, std::vector< double > * > &aBoardVal );
    //
    // Argument
    //    aBoardVal	map of board indices and returned values
    //
    // Return Type
    //    void
    //	
   virtual void getMultipleADCMeasResult( std::map<int, std::vector< double > * > &aBoardVal );
   virtual void getADCMeasMultiChannel( int board, std::map< int, double* > &instanceValue );
    
    // getADCConnectStatus
    // 
    // Description: 
    // Read back connection status of given pin to dpin brd ADC.
    //  
    // Functional Prototype
    // void getADCConnectStatus(csc::SignalID sigID, CSCConnectStatus &conStatus);
    //
    // Argument
    // sigID:  signal ID number 
    // conStatus: connection status. Either CONNECT or DISCONNECT
    //
    // Return Type
    // void
    // 
   virtual void getADCConnectStatus (csc::SignalID sigID, CSC::DMD::CSCConnectStatus &conStatus) ;

    // setADCDelay
    // 
    // Description: 
    // To set delay time before trigger ADC to start the conversion. 
    // Note: this delay is stored in software. The default value is zero. 
    //  
    // Functional Prototype
    // void setADCDelay (const double delay) ;
    //
    // Argument
    // delay: delay time to set 
    //
    // Return Type
    //    Throw error exception when error occured.
    //     
   virtual void setADCDelay (const double delay);

    // getADCDelay
    // 
    // Description: 
    // To read back ADC delay time that set via setADCDelay(). 
    // Note: this is the software delay. 
    //  
    // Functional Prototype
    // void getADCDelay (double& delay) ;
    //
    // Argument
    // delay: return ADC delay time. 
    //
    // Return Type
    //    Throw error exception when error occured.
    //     
   virtual void getADCDelay (double& delay);

   // The followins are VIS funcitons
   virtual void setIClamp(csc::SignalID sigGroupID, double iRange, double posClamp, double negClamp) ;

   virtual double setIClampNoWait(csc::SignalID sigGroupID, double iRange, double posClamp, double negClamp) ;

   virtual void trigger(csc::SignalID sigGroupID, unsigned int mask) ;

   virtual void getMeasuredValue(csc::SignalID sigID, csc::Site site, double &value) ;

   virtual void getSampledValues(csc::SignalID sigID, csc::Site site, csc::UINT32 offset, csc::UINT32 count, std::vector<double> &values) ;

   virtual void getIClampRange (csc::SignalID sigID, double &iRange) ;

   virtual void getINegClamp (csc::SignalID sigID, double &clamp) ;

   virtual void getIPosClamp (csc::SignalID sigID, double &clamp) ;

   virtual void setSupplyRanges(csc::SignalID sigGroupID, double vPosSupply, double vNegSupply) ;

   //virtual void getVNegSupplyRange(csc::SignalID sigID, double &vSupply) ;

   virtual void getVPosSupplyRange(csc::SignalID sigID, double &vSupply) ;

   virtual void setVGate(csc::SignalID sigGroupID, enum vis16::CSCVIS16GateState vGate) ;

   virtual void setIGate(csc::SignalID sigGroupID, enum vis16::CSCVIS16GateState iGate) ;

   virtual void getVGate (csc::SignalID sigID, enum vis16::CSCVIS16GateState &vGate) ;

   virtual void getIGate (csc::SignalID sigID, enum vis16::CSCVIS16GateState &vGate) ;

   virtual void setOGateHigh(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state) ;

   virtual void setOGateLow(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state) ;

   virtual void getOGateHigh(csc::SignalID sigID, vis16::CSCVIS16GateState &state) ;

   virtual void getOGateLow(csc::SignalID sigID, vis16::CSCVIS16GateState &state) ;

   virtual void stopTimers(csc::SignalID sigGroupID);

   virtual void setVGateTimer(csc::SignalID sigGroupID,  double delay, double duration, vis16::CSCVIS16TriggerSource trg) ;

   virtual void setIGateTimer(csc::SignalID sigGroupID,  double delay, double duration, vis16::CSCVIS16TriggerSource trg) ;

   virtual void setOGateHighTimer(csc::SignalID sigGroupID,  double delay, double duration, vis16::CSCVIS16TriggerSource trg) ;

   virtual void setOGateLowTimer(csc::SignalID sigGroupID,  double delay, double duration, vis16::CSCVIS16TriggerSource trg) ;

   virtual void getVGateTimer(csc::SignalID sigID,  double &delay, double &duration, vis16::CSCVIS16TriggerSource &trg) ;

   virtual void getIGateTimer(csc::SignalID sigID,  double &delay, double &duration, vis16::CSCVIS16TriggerSource &trg) ;

   virtual void getOGateHighTimer(csc::SignalID sigID,  double &delay, double &duration, vis16::CSCVIS16TriggerSource &trg) ;

   virtual void getOGateLowTimer(csc::SignalID sigID,  double &delay, double &duration, vis16::CSCVIS16TriggerSource &trg) ;

   virtual void linkFS(csc::SignalID sigGroupID) ;

   virtual void unlinkFS(csc::SignalID sigGroupID) ;

   virtual void getLinkFS(csc::SignalID sigID, bool &link) ;

   virtual void setClampFS (csc::SignalID sigGroupID, bool sw) ;

   virtual void getClampFS (csc::SignalID sigID, bool &sw) ;

   virtual void setMeasMode(csc::SignalID sigGroupID, CSC::DMD::CSCMeasMode source) ;

   virtual void getMeasMode(csc::SignalID sigID, CSC::DMD::CSCMeasMode &source) ;

   virtual void setDiffVMRange(csc::SignalID sigGroupID, double range) ;

   virtual void getDiffVMRange(csc::SignalID sigID, double &range) ;

   virtual void setMeasSampleCount(csc::SignalID sigGroupID, csc::UINT32 sampleCount, CSC::DMD::CSCSampleMode sampleMode) ;

   virtual void getMultiple(csc::SignalID sigID, csc::UINT32 &sampleCount) ;

   virtual void setPeriods(csc::SignalID sigGroupID, csc::UINT32 periodCount) ;

   virtual void getPeriods(csc::SignalID sigID, csc::UINT32 &periodCount) ;

   virtual void setSampleFrequency(csc::SignalID sigGroupID, double frequency) ;
   
   virtual void getSampleFrequency(csc::SignalID sigGroupID, double &frequency) ;

   virtual void setDelay(csc::SignalID sigGroupID, double delay) ;

   virtual void getDelay(csc::SignalID sigID, double &delay) ;

   virtual void setVoltageSlewRate(csc::SignalID sigGroupID, const CSC::DMD::CSCSlewRateSetting slewRate) ;

   virtual void getVoltageSlewRate(csc::SignalID sigGroupID, CSC::DMD::CSCSlewRateSetting &slewRate) ;

   virtual void setCompensation(csc::SignalID sigGroupID, CSC::DMD::CSCCompensationSetting compensation) ;

   virtual void getCompensation(csc::SignalID sigGroupID, CSC::DMD::CSCCompensationSetting &compensation) ;

   virtual void gateOn(csc::SignalID) ;

   virtual void gateOff(csc::SignalID) ;

   virtual void connect(csc::SignalID sigGroupID) ;

   virtual void disconnect(csc::SignalID sigGroupID) ;

   virtual CSC::DMD::CSCConnectStatus getConnectStatus(csc::SignalID sigGroupID, CSC::DMD::CSCVISConns) ;

   virtual void open(csc::SignalID sigGroupID, const CSC::DMD::CSCVISConns connection) ;

   virtual void close(csc::SignalID sigGroupID, const CSC::DMD::CSCVISConns connection) ;
   
   virtual void resetAlarms(csc::SignalID sigGroupID) ;

   virtual csc::UINT32 getAlarmStatus(csc::SignalID sigGroupID) ;
   
   // Reads Timing attributes of the vector at given VMem address.
   // If parameter is NULL, it is not read.
   // For DPIN96 these values are read from DRAM.
   virtual void readVectorTimingAttr(const csc::VecMemAddr addr, csc::UINT32& ulFSet, csc::UINT32& ulTSet);

   // Writes Timing attributes of the vector at given VMem address 
   // If parameter is NULL, it is not changed.
   // For DPIN96 these values are written into DRAM.
   virtual void writeVectorTimingAttr(const csc::VecMemAddr addr, csc::UINT32* pFSet, csc::UINT32* pTSet);

   // Reads loop count field value at the given VMem address
   virtual void readLoopCount(const csc::VecMemAddr addr, csc::UINT32& uiLoopCount);

   // Modifies loop count field value at the given VMem address
   virtual void writeLoopCount(const csc::VecMemAddr addr, csc::UINT32 uiLoopCount);

   virtual bool isLoopStart(const csc::VecMemAddr addr);
   virtual bool isLoopEnd(const csc::VecMemAddr addr);
   virtual bool isScan(const csc::VecMemAddr addr);
   virtual bool isIdle(const csc::VecMemAddr addr);

   // Returns ICS bit values
   virtual void getICSBits(const csc::VecMemAddr addr, csc::UINT32& uiICS);

   // Modifies ICS bit values
   virtual void setICSBits(const csc::VecMemAddr addr, bool* pIBit, bool* pCBit, bool* pSBit);

   // Reads vector data from given VMem address
   virtual void readVectorData(const csc::VecMemAddr addr, 
    const std::vector<csc::SignalID>& arrSigID,
    std::vector<csc::UINT32>& bits);

   virtual void readScanVectorData(const csc::VecMemAddr addr,
    csc::UINT32 offset, csc::UINT32 length, csc::SignalID sigID,
	std::vector<csc::UINT32>& bits);

   virtual void writeScanVectorData(const csc::VecMemAddr addr,
	csc::UINT32 offset, csc::SignalID sigID, const std::vector<csc::UINT32>&
	bits, bool bQualifiedSitesOnly);

  virtual void dumpScanVectorData(const csc::VecMemAddr startAddr, 
     csc::UINT32 numAddresses, csc::SignalID sigID);

  virtual void readDSMVectorData(const csc::ResID resID, const csc::Channel channel, const csc::VecMemAddr addr, 
       const csc::UINT32 scanBus, const csc::UINT32 offset, const csc::UINT32 scanMode,
       const csc::CycleCount size, std::vector<csc::UINT32>& bits);

  virtual void writeDSMVectorData(const csc::ResID resID, const csc::Channel channel, const csc::VecMemAddr addr, 
       const csc::UINT32 scanBus, const csc::UINT32 offset, const csc::UINT32 scanMode, 
       const std::vector<csc::UINT32>& bits, bool writeScanID = false);

  virtual void initScanBusID(csc::SignalID sigID, const csc::VecMemAddr startAddr, csc::UINT32 numAddr, csc::UINT32 scanBusID);

  virtual void getDPIN96VMCInstruction(const csc::VecMemAddr addr,
    enum CSC::DMD::DPIN96VMCOpCode& opCode, csc::UINT32& operand);
  virtual void setDPIN96VMCInstruction(const csc::VecMemAddr addr,
				       enum CSC::DMD::DPIN96VMCOpCode opCode, 
				       csc::UINT32 operand, 
				       enum CSC::DMD::DPIN96VMCCond cond);

   // Read vector data by given VMem Address and Site
   virtual void readVectorDataBySite( const csc::UINT32 siteNum,
    const csc::UINT32 startAddr, const csc::UINT32 size,
    CSCCP_DrvDataCol *pVecData, csc::SignalID sigID );

    virtual void setSeqStartAddress(csc::VecMemAddr startAddr, CSCPT_SeqBuf* pBuf, 
        csc::VecMemAddr uiScanPtr, csc::UINT32 uiScanOffs, csc::UINT32 uiPatFileVer, bool bChangeStartAddr);

    virtual void setSeqStartAddress(csc::VecMemAddr startAddr, CSCPT_SeqBuf* pBuf, 
				    csc::VecMemAddr uiScanPtr, csc::UINT32 uiScanOffs, 
				    csc::UINT32 uiPatFileVer, bool bChangeStartAddr,
				    csc::VecMemAddr uiCapStrAddr);
    
    virtual void setCaptureStoreAddr( csc::VecMemAddr uiCapStorePtr );
    virtual void flush_now_capture_store_cache();

   //virtual void addSeqBuffer(const csc::ResID resID, const csc::VecMemAddr startAddr, char* pBuffer, csc::UINT32 uiBufSize);
   //virtual void getSeqBuffers(const csc::ResID resID, std::map<csc::VecMemAddr, BufSizePair*>& mapBuffers);
   //virtual void modifySeqBuffer(const csc::ResID resID, const csc::VecMemAddr startAddr, char* pBuffer, csc::UINT32 uiBufSize);
   //virtual void clearSeqBuffers();

   virtual void getWaveSchemeBySite( const csc::UINT32 siteNum, 
				     const csc::CycleCount startCyc,
				     const csc::CycleCount cycCnt,
				     const csc::VecMemAddr startVecAddr,
				     const csc::VecMemAddr vecCnt,
				     std::vector<csc::SignalID> &vecSigID,
				     CSCWaveSchemePerSite *&pSchemePerSite);
   
   // Writes vector data into given VMem address
   virtual void writeVectorData(const csc::VecMemAddr addr, const std::vector<csc::SignalID>& arrSigID, 
       const std::vector<csc::UINT32>& bits, bool bQualifiedSitesOnly);

   virtual void enableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                                      const std::vector<csc::VecMemAddr> &endAddrList,
                                      csc::SignalID &signalID, CSC::DMD::CSCDCMMode &dcmScrmableMode );

   virtual void enableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                                      const std::vector<csc::VecMemAddr> &endAddrList,
                                      csc::SignalID &signalID,
                                      const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                      const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList );

   virtual void enableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                                      const std::vector<csc::VecMemAddr> &endAddrList,
                                      const std::vector<csc::ResID> &resIDList,
                                      const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                      const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList );

   virtual void enableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                                      const std::vector<csc::VecMemAddr> &endAddrList,
                                      const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                      const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList );

   virtual void enableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                                      const std::vector<csc::VecMemAddr> &endAddrList );

   virtual void enableCaptureSegments(const std::vector<csc::VecMemAddr> &addrList);


   virtual void disableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                                       const std::vector<csc::VecMemAddr> &endAddrList,
                                       csc::SignalID &signalID,
                                       const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                       const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList );

   virtual void disableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                                       const std::vector<csc::VecMemAddr> &endAddrList,
                                       const std::vector<csc::ResID> &resIDList,
                                       const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                       const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList );


   virtual void disableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                                       const std::vector<csc::VecMemAddr> &endAddrList,
                                       const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                       const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList );

   virtual void disableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
				       const std::vector<csc::VecMemAddr> &endAddrList );

   virtual void disableCaptureSegments(const std::vector<csc::VecMemAddr> &addrList);


   virtual void setCaptureStorePtr(csc::VecMemAddr vecAddr );
   virtual csc::VecMemAddr getCaptureStorePtr();
   
   virtual csc::UINT32 getOmniCycleCount();
   virtual csc::UINT32 getCaptureCycleCount();
   virtual csc::UINT32 getCaptureCycleCount(csc::SignalID sigID);

   virtual void getCaptureData( csc::UINT32 startAddress, csc::UINT32 size, 
                    std::vector<std::vector<unsigned long long> > &data, 
                    csc::SignalID sigID );

   virtual void getCaptureDataBySite( const csc::UINT32 siteNum, const csc::UINT32 startAddr, 
                              const csc::UINT32 size, std::vector<unsigned long long> &data,
                              csc::SignalID sigID, CSC::DMD::CSCDCMMode dcmMode );

   virtual void getCaptureDataBySite( const csc::UINT32 siteNum, const csc::UINT32 startAddr, 
                              const csc::UINT32 size, csc::UINT32 *pData,
                              csc::SignalID sigID, CSC::DMD::CSCDCMMode dcmMode);

   virtual void getCaptureDataBySite( const csc::UINT32 siteNum,
			      const csc::UINT32 startAddr, 
                              const csc::UINT32 size,
			      csc::UINT32 *pData,
			      const csc::SignalID sigID,
			      const CSC::DMD::CSCDCMMode dcmMode,
			      const CSC::Services::DCMFilterMode filterMode,
			      const CSC::Services::DCMRecordSize recSize,
			      const csc::UINT32 scrambleBitCount_Row,
			      const csc::UINT32 scrambleBitCount_Column,
			      const csc::UINT32 scrambleBitCount_IO
			      );

	virtual void getDESCaptureDataBySite( const csc::UINT32 siteNum,
                    const csc::UINT32 startAddr, 
                    const csc::UINT32 size,
                    csc::UINT32 *pData,
                    const csc::SignalID sigID,
                    const CSC::DMD::CSCDCMMode dcmMode,
                    const CSC::Services::DCMFilterMode filterMode,
                    const CSC::Services::DCMRecordSize recSize,
                    const csc::ResID resID, 
                    std::vector<csc::Channel> &vecChannel, 
                    std::vector<csc::UINT32> &vecDESNum
			      );

   virtual void getFCMDataBySite( const csc::UINT32 siteNum,
				  std::vector<csc::SignalID> &vecSigID,
				  CSCDF_FailDataCol *&pFailDataCol );

   virtual void getCaptureData_96bit_BySite(  const csc::UINT32 siteNum ,
					      const csc::UINT32 startAddr,
					      const csc::UINT32 vecCount,
					      csc::SignalID signalID, 
					      csc::UINT32 *pData );
   
   virtual void getActualWaveSchemeBySite( const csc::UINT32 siteNum,
					   csc::VecMemAddr startAddr, 
					   csc::VecMemAddr vecCount, 
					   std::vector<csc::SignalID> &vecElementalSigID,
					   std::vector<double> &vecLevels,
					   double deltaTime,
					   csc::UINT32 nSample,
					   csc::CycleCount startCyc,
					   csc::CycleCount cycSize,
					   CSCWaveSchemePerSite *&pSchemePerSite );

   virtual void getPeriodByVecMem( csc::CycleCount cycOffset, 
				   std::vector<csc::VecMemAddr> &vecCycMemAddr,
				   CSCWaveSchemePerSite *&pSchemePerSite );
   

   //-------------------------------------------------------------------
   // 
   // DIBU section
   //
   virtual CSC::DMD::CSCConnectStatus getConnectStatus(csc::SignalID sigGroupID);

   virtual void turnOnSupply(csc::SignalID sigGroupID, CSC::DMD::CSCSupplyMode supplyMode);

   virtual void turnOffSupply(csc::SignalID sigGroupID);
   
   virtual CSC::DMD::CSCSupplyStatus getSupplyStatus(csc::SignalID sigGroupID);

   virtual void turnOnCBits(csc::SignalID sigGroupID);

   virtual void turnOffCBits(csc::SignalID sigGroupID);

   virtual void setCBits(csc::SignalID sigGroupID, unsigned long long cBitValue);
   virtual void setCBits(csc::SignalID sigGroupID, 
			 const std::vector<unsigned long long>& cBitValue);

   virtual unsigned long long getCBits(csc::SignalID sigGroupID);
   virtual unsigned long long getCBits(csc::SignalID sigGroupID, 
				       std::vector<unsigned long long>& cBitValue);

   virtual unsigned long long readCBits(csc::SignalID sigGroupID);
   virtual unsigned long long readCBits(csc::SignalID sigGroupID,
					std::vector<unsigned long long>& cBitValue);

   virtual CSC::DMD::CSCDIBStatus getDIBStatus(csc::SignalID sigGroupID);
   virtual CSC::DMD::CSCDIBUChannelType getResourceTypeOfSignal(csc::SignalID sigGroupID, csc::Site siteNum);

   virtual bool isBpmAccessable ( unsigned int module );
   
   virtual bool setBpmInstrumentFailMask ( unsigned int module,
					   unsigned int slot,
					   bool         instrumentMaskState );
   
   virtual bool setBpmInstrumentFailMask ( unsigned int                     module,
					   const std::vector<unsigned int>& vSlot,
					   bool            instrumentFailMaskState );
   
   virtual bool getBpmInstrumentFailMask ( unsigned int module,
					   unsigned int slot,
					   bool&        instrumentFailMaskState );

   virtual bool setInterModuleTriggerMask ( unsigned int module,
					    bool         allowInterModuleTrigger );
   
   virtual bool setBpmInstrumentFailGroup ( unsigned int module,
					    unsigned int slot, 
					    int          failGroupNumber );
   
   virtual bool setBpmInstrumentFailGroup ( unsigned int                     module,
					    const std::vector<unsigned int>& vSlot,
					    int                     failGroupNumber );
   
   virtual bool getBpmInstrumentFailGroup ( unsigned int module,
				    unsigned int slot, 
				    int&         failGroupNumber );
   
   virtual bool getBpmVersionInfo ( unsigned int  module,
				    unsigned int& versionInfo ); 
   
   virtual bool setBpmGlobalFailTestMask ( unsigned int module,
					   bool         failTestMask );

   virtual bool isDibuPresent(unsigned int slot);

    void getAsigGroupChannelsForAsite ( csc::SignalID          sigGroupID,
					int                    siteNum, 
					SlotChannelList& siteChannels );

    void getChannelsOfSigGroupfromResMap ( csc::SignalID sigID,
					   SlotChannelsMap& slotChannelsMap );


   // The followings are for TMS support 
   virtual void tmsSignalClear(csc::SignalID sigID);

   virtual void tmsSetStartSignal(csc::SignalID sigID, csc::SignalID startSigID);

   virtual csc::SignalID tmsGetStartSignal(csc::SignalID sigID);

   virtual void tmsSetStopSignal(csc::SignalID sigID, csc::SignalID startSigID);

   virtual csc::SignalID tmsGetStopSignal(csc::SignalID sigID);

   virtual void tmsFcTrigger(csc::SignalID sigID);

   virtual csc::UINT32 tmsFcGetStatus(csc::SignalID sigID);

   virtual double tmsFcGetMeasData(csc::SignalID sigID);

   virtual double tmsFcGetMeasPeriod(csc::SignalID sigID);

   virtual void tmsFcSetMeasPeriod(csc::SignalID sigID, const double period);

   virtual void tmsIcTrigger(csc::SignalID sigID);

   virtual csc::UINT32 tmsIcGetStatus(csc::SignalID sigID);

   virtual double tmsIcGetMeasData(csc::SignalID sigID);

   virtual void tmsIcSetStartSlope(csc::SignalID sigID, CSC::DMD::CSCPolarity polarity);

   virtual void tmsIcSetStopSlope(csc::SignalID sigID, CSC::DMD::CSCPolarity ploarity);

   virtual CSC::DMD::CSCPolarity tmsIcGetStartSlope(csc::SignalID sigID);

   virtual CSC::DMD::CSCPolarity tmsIcGetStopSlope(csc::SignalID sigID);

   // VIS advanced features
   // New measurement functions
   virtual void getMeasData(csc::SignalID sigID, csc::Site site, csc::UINT32 offset, csc::UINT32 count, std::vector<double> &values) ;
   virtual void getMeasCount(csc::SignalID sigID, csc::Site site, csc::UINT32& count);
   virtual void setMeasTriggerLine(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger) ;
   virtual void getMeasTriggerLine(csc::UINT32 channel, vis16::CSCVIS16TriggerLine &trigger) ;
   virtual void resetDigitizer(csc::SignalID sigGroupID) ;
   virtual void setContinuousMeasMode(csc::SignalID sigGroupID, bool enable);
   virtual void getContinuousMeasMode(csc::SignalID sigID, bool& enabled);
   virtual void setExtMeasTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerSource source) ;
   virtual void getExtMeasTrigger(csc::SignalID sigID, vis16::CSCVIS16TriggerSource &source) ;
   // Modulation support
   virtual void setGenerator(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state) ;
   virtual void getGenerator(csc::SignalID sigID, vis16::CSCVIS16GateState &state) ;
   virtual void setGeneratorTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger) ;

   virtual void getGeneratorTrigger(csc::SignalID sigID, vis16::CSCVIS16TriggerLine &trigger) ;
   virtual void setGeneratorTimer(csc::SignalID sigGroupID,  double delay, double duration, vis16::CSCVIS16TriggerSource source) ;
   virtual void getGeneratorTimer(csc::SignalID sigID,  double &delay, double &duration, vis16::CSCVIS16TriggerSource &source) ;
   virtual void setGeneratorWaveform(csc::SignalID sigGroupID, const std::string& wfName);
   virtual void getGeneratorWaveform(csc::SignalID sigID, std::string& wfName);
   virtual void setGeneratorStepTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger);
   virtual void getGeneratorStepTrigger(csc::SignalID sigID, vis16::CSCVIS16TriggerLine& trigger);

   virtual void visSetGenModulationMode(csc::SignalID sigID, CSC::DMD::CSCModulationMode mode);
   virtual void visGetGenModulationMode(csc::SignalID sigID, 
                                        csc::Site     site,
                                        CSC::DMD::CSCModulationMode &mode);

   virtual void visSetGeneratorMode(csc::SignalID sigGroupID, vis16::CSCVIS16Waveforms waveform, bool extStep, bool extDir, bool forward);
   virtual void visGetGeneratorStepMode( csc::SignalID sigGroupID, 
                                         csc::Site     site,
                                         bool& useStepMode);
   virtual void visGetGenDirectionForward(csc::SignalID sigID, 
                                          csc::Site     site,
                                          bool& useForward);
 
   virtual void visSetGenFrequency(csc::SignalID sigGroupID, csc::UINT32 frequ);
   virtual void visGetGenFrequency(csc::SignalID sigID, 
                                   csc::Site     site,
                                   csc::UINT32 &frequ);

   virtual void visSetGenIncrement(csc::SignalID sigGroupID, csc::UINT32 increment);
   virtual void visGetGenIncrement(csc::SignalID sigGroupID, 
                                   csc::Site     site,
                                   csc::UINT32 &increment);

   virtual void visSetGenStartValue(csc::SignalID sigID, csc::UINT32 value);
   virtual void visGetGenStartValue(csc::SignalID sigID, 
                                    csc::Site     site,
                                    csc::UINT32 &value);

   virtual void visSetGenStopValue(csc::SignalID sigGroupID, csc::UINT32 value);
   virtual void visGetGenStopValue(csc::SignalID sigGroupID, 
                                   csc::Site     site,
                                   csc::UINT32 &value);

   virtual void visSetGenInitialValue(csc::SignalID sigID, csc::UINT32 phase);
   virtual void visGetGenInitialValue(csc::SignalID sigID, 
                                      csc::Site     site,
                                      csc::UINT32 &phase);

   virtual void visSetGenAmplitude(csc::SignalID sigID, csc::UINT32 amplitude);
   virtual void visGetGenAmplitude(csc::SignalID sigID, 
                                   csc::Site     site,
                                   csc::UINT32 &amplitude);

   virtual void visSetGenLoopCount(csc::SignalID sigID, csc::UINT32 count);
   virtual void visGetGenLoopCount(csc::SignalID sigID, 
                                   csc::Site     site,
                                   csc::UINT32 &count);

   virtual void visLoadWaveform(csc::SignalID sigGroupID, csc::UINT32 offset, 
                                CSC::DMD::CSCModulationMode modulationMode,
                                std::vector<double>& waveDoubData);

   virtual bool downloadWaveform(csc::SignalID sigGroupID, const std::string& wave);
   virtual CSC::DMD::CSCCompareState getVComp(csc::SignalID sigID, csc::Site site);
   virtual CSC::DMD::CSCCompareState getIComp(csc::SignalID sigID, csc::Site site);
   
   // Memory Configuration
   virtual void setMemoryConfiguration(csc::SignalID sigGroupID, csc::UINT32 waveMemory, csc::UINT32 measureMemory, csc::UINT32 sampleMemory, csc::UINT32 tmuMemory);
   virtual void getMemoryConfiguration(csc::SignalID sigID, csc::UINT32 &waveMemory, csc::UINT32 &measureMemory, csc::UINT32 &sampleMemory, csc::UINT32 &tmuMemory);
                               
   // Kelvin Test Functions
   virtual void doKelvinTest(csc::SignalID sigGroupID);
   virtual void getKelvin(csc::SignalID sigID, csc::Site site, CSC::DMD::CSCKelvinResult& res);
   
   // Additional TMS stuff
   virtual void tmsSetStartLine(csc::SignalID sigID, vis16::CSCVIS16TriggerLine line);
   virtual vis16::CSCVIS16TriggerLine tmsGetStartLine(csc::SignalID sigID);
   virtual void tmsSetStopLine(csc::SignalID sigID, vis16::CSCVIS16TriggerLine line);
   virtual vis16::CSCVIS16TriggerLine tmsGetStopLine(csc::SignalID sigID);
   virtual void tmsIcSetArm(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state) ;
   virtual void tmsIcGetArm(csc::SignalID sigID, vis16::CSCVIS16GateState &state) ;
   virtual void tmsIcSetArmTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger) ;
   virtual void tmsIcGetArmTrigger(csc::SignalID sigID, vis16::CSCVIS16TriggerLine &trigger) ;
   virtual void tmsIcSetArmTimer(csc::SignalID sigGroupID,  double delay, double duration, vis16::CSCVIS16TriggerSource source);
   virtual void tmsIcGetArmTimer(csc::SignalID sigGroupID,  double& delay, double& duration, vis16::CSCVIS16TriggerSource& source);

   virtual void setMGate(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state);
   virtual void getMGate(csc::SignalID sigID, vis16::CSCVIS16GateState &state);
   virtual void setMGateTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger);
   virtual void getMGateTrigger(csc::SignalID sigID, vis16::CSCVIS16TriggerLine &trigger);
   virtual void setMGateTimer(csc::SignalID sigGroupID,  double delay, double duration, vis16::CSCVIS16TriggerSource source);
   virtual void getMGateTimer(csc::SignalID sigID,  double &delay, double &duration, vis16::CSCVIS16TriggerSource &source);
   
   
   //-------------------------------------------------------------------
   // 
   // LDIS section
   //

   //
   //-------------------------------------------------------------------
   // setIOL sets up IOL ( the current source ) and the current range
   //       of the signals associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   // [in] double current
   //        the desired current. the value depends on the range
   //
   // [in] double range
   //        range can be one of the following
   //        4e-6, 40e-6, 400e-6, 4e-3, 10e-3
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void setIOL ( csc::SignalID sigID,   double sourceCurrent, double range );

   //
   //-------------------------------------------------------------------
   //
   // getIOL gets IOL ( current source ) of the first channel
   //       associated with signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   // return double 
   //        the current
   //-------------------------------------------------------------------
   //
   virtual double getIOL ( csc::SignalID sigID );
   
   //
   //-------------------------------------------------------------------
   //
   // setIOL sets up IOL ( the current source ) and the current range
   //        of the signals associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   // [in] double current
   //        the desired current. the value depends on the range
   //
   // [in] double range
   //        range can be one of the following
   //        4e-6, 40e-6, 400e-6, 4e-3, 10e-3
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void setIOH ( csc::SignalID sigID,   double sourceCurrent, double range );

   //
   //-------------------------------------------------------------------
   //
   // getIOL gets IOH ( current sink ) of the first channel
   //        associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   // return double 
   //        the current
   //-------------------------------------------------------------------
   //
   virtual double getIOH ( csc::SignalID sigID );

   //
   //-------------------------------------------------------------------
   //
   // getLoadIRange gets current range of the first channel
   //               associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   // return double 
   //        the current range
   //-------------------------------------------------------------------
   //
   virtual double getLoadIRange ( csc::SignalID sigID );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  setLodVref0 sets voltage force 0 of the signals 
   //              associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   // [in] double voltage
   //        the desired voltage the value depends on the range
   //
   // [in] double range
   //        range can be one of the following
   //        4, 8, 16, 32
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void setLoadVref0 ( csc::SignalID sigId, 
			       double        voltage, 
			       double        range );

   //
   //-------------------------------------------------------------------
   //
   //  getLodVref0 gets the voltage force 0 setting of the first channel
   //       associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   // return double 
   //        the force voltage
   //-------------------------------------------------------------------
   //
   virtual double getLoadVref0 ( csc::SignalID sigId );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  setLodVref1 sets voltage force 1 of the signals 
   //              associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   // [in] double voltage
   //        the desired voltage the value depends on the range
   //
   // [in] double range
   //        range can be one of the following
   //        4, 8, 16, 32
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void setLoadVref1 ( csc::SignalID sigId, 
			       double        voltage, 
			       double        range );

   //
   //-------------------------------------------------------------------
   //
   //  getLodVref1 gets voltage force 1 setting of the first channel
   //       associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   // return double 
   //        the force voltage
   //-------------------------------------------------------------------
   //
   virtual double getLoadVref1 ( csc::SignalID sigId );

   //
   //-------------------------------------------------------------------
   //
   // getLoadVRange gets the voltage range of the first channel
   //               associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   // return double 
   //        the voltage range
   //-------------------------------------------------------------------
   //
   virtual double getLoadVRange ( csc::SignalID sigId );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  setForceLoadVRef0 select force voltage 0 as the forcing voltage
   //                    of the signals associated with the signal
   //                    group.
   //
   // [in]  csc::SignalID           sigId
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void setForceLoadVRef0 ( csc::SignalID sigId );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  setForceLoadVRef1 select force voltage 1 as the forcing voltage
   //                    of the signals associated with the signal
   //                    group.
   //
   // [in]  csc::SignalID           sigId
   //
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void setForceLoadVRef1 ( csc::SignalID sigId );

   //
   //-------------------------------------------------------------------
   //
   //  getLoadVrefSelectStatus get the forceing voltage source of the 
   //                          first channel associated with the 
   //                          signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   // return unsigned int
   //        0 or 1.
   //-------------------------------------------------------------------
   //
   virtual unsigned int getLoadVrefSelectStatus  ( csc::SignalID sigId );

   //
   //-------------------------------------------------------------------
   //
   // setMeasMode sets up the measure mode of the signals 
   //             associated with the signal group. The Ldis can measure
   //             current or voltage.
   //
   // [in]  csc::SignalID           sigId
   //
   // [in] CSC::DMD::CSCMeasMode mode
   //        one of the following MEAS_VOLTAGE or MEAS_CURRENT
   //
   // [in] range
   //        range can be one of the following
   //        for voltage 3.5, 5, 20, or 24
   //        for current 4e-6, 40e-6, 400e-6, 4e-3, 10e-3
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void setMeasMode ( csc::SignalID           sigId, 
			      CSC::DMD::CSCMeasMode   measureMode,
			      double                  range );
				      
   //-------------------------------------------------------------------
   //
   // getMeasMode gets the current measure mode of the first channel
   //       associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   // [out] CSC::DMD::CSCMeasMode& mode
   //        one of the following MEAS_VOLTAGE or MEAS_CURRENT
   //
   // [out] double& range
   //        range can be one of the following
   //        for voltage 3.5, 5, 20, or 24
   //        for current 4e-6, 40e-6, 400e-6, 4e-3, 10e-3
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void getMeasMode ( csc::SignalID           sigId, 
			      CSC::DMD::CSCMeasMode&  measureMode,
			      double&                 range );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  setVLimitHi set the expected high voltage of the signals 
   //                  associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   // [in] double hiLimit
   //        the value is dependent on the range
   //
   // [in] double range
   //        range can be one of the following
   //        
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void setVLimitHi ( csc::SignalID    sigId,
			      double           hiLimit,
			      double           vrange );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  getVLimitHi get the expected high limit of the first channel
   //                  associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   //
   // return double
   //       the expected high limit
   //-------------------------------------------------------------------
   //
   virtual double getVLimitHi ( csc::SignalID    sigId );


   //
   //-------------------------------------------------------------------
   //
   // 
   //  setVLimitLo set the expected low voltage of the signals 
   //                  associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   // [in] double hiLimit
   //        the value is dependent on the range
   //
   // [in] double range
   //        range can be one of the following
   //        
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void setVLimitLo ( csc::SignalID    sigId,
			      double           hiLimit,
			      double           vrange );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  getVLimitHi get the expected low limit of the first channel
   //                  associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   //
   // return double
   //       the expected low limit
   //-------------------------------------------------------------------
   //
   virtual double getVLimitLo ( csc::SignalID    sigId );
				      

   //
   //-------------------------------------------------------------------
   //
   // 
   //  setILimitHi set the expected high current of the signals 
   //                  associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   // [in] double hiLimit
   //        the value is dependent on the range
   //
   // [in] double range
   //        range can be one of the following
   //        
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void setILimitHi ( csc::SignalID    sigId,
			      double           hiLimit,
			      double           vrange );
   //
   //-------------------------------------------------------------------
   //
   // 
   //  getILimitHi get the expected high limit of the first channel
   //                  associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   //
   // return double
   //       the expected low limit
   //-------------------------------------------------------------------
   //
   virtual double getILimitHi ( csc::SignalID    sigId );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  setILimitLo set the expected low current of the signals 
   //                  associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   // [in] double hiLimit
   //        the value is dependent on the range
   //
   // [in] double range
   //        range can be one of the following
   //        
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void setILimitLo ( csc::SignalID    sigId,
			      double           hiLimit,
			      double           vrange );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  getILimitHi get the expected low limit of the first channel
   //                  associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   //
   // return double
   //       the expected low limit
   //-------------------------------------------------------------------
   //
   virtual double getILimitLo ( csc::SignalID    sigId );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  setStaticExpectDataMask set the static expect data mask.
   //                               ie. expect H,L,Z, X
   //
   // [in]  csc::SignalID           sigId
   //
   // [in] CSC::DMD::CSCCompareState one of the following
   //           CMPSTATE_H
   //           CMPSTATE_L
   //           CMPSTATE_V
   //           CMPSTATE_Z
   //           CMPSTATE_X
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void setStaticExpectDataMask ( csc::SignalID             sigId,
					  CSC::DMD::CSCCompareState compareState);

   //
   //-------------------------------------------------------------------
   //
   // 
   //  getStaticExpectDataMask gets the static expect data mask of the 
   //                  the first channel associated with the signal group.
   //
   // [in]  csc::SignalID           sigId
   //
   // return CSC::DMD::CSCCompareState one of the following
   //           CMPSTATE_H
   //           CMPSTATE_L
   //           CMPSTATE_V
   //           CMPSTATE_Z
   //           CMPSTATE_X
   //
   //-------------------------------------------------------------------
   //
   virtual CSC::DMD::CSCCompareState getStaticExpectDataMask ( csc::SignalID sigId );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  arm arm the instrument
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void arm ( );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  disarm : disarm the instrument
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void disArm ( );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  setNumberOfVectorsToCollect set the number of vectors to collect
   //                              on all the instruments the user
   //                              is using in the test
   //
   // [in] unsigned int 
   //        the number of samples to take per sample
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void setNumberOfVectorsToCollect ( unsigned int numberOfVectors );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  getNumberOfVectorsToCollect get the number of vectors to collect
   //                              on the first instrument associated
   //
   // [in]  csc::SignalID           sigId
   //
   // return unsigned int
   //       the number of samples per vector
   //-------------------------------------------------------------------
   //
   virtual unsigned int getNumberOfVectorsToCollect (  );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  setNumberOfSamplesPerVector set the number of samples to take per
   //                              vector on all the instruments the user
   //                              is using in the test
   //
   // [in] unsigned int 
   //        the number of samples to take per sample
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void setNumberOfSamplesPerVector ( unsigned int samplesPerVector );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  getNumberOfSamplesPerVector gets the number of samples to take per
   //                              vector on the first instrument 
   //                              the user is using in his test
   //
   //
   // return unsigned int
   //       the number of samples per vector
   //-------------------------------------------------------------------
   //
   virtual unsigned int getNumberOfSamplesPerVector (  );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  setCompareMode sets the compare mode of the LDIS instruments
   //                 the compare mode can be  DYNAMIC or STATIC
   //
   // [in]  CSCLDICompMode compareMode 
   //                      one of  DYNAMIC or STATIC
   //
   // return void
   //
   //-------------------------------------------------------------------
   //
   virtual void setCompareMode ( CSC::DMD::CSCLDICompMode compareMode );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  getCompareMode gets the compare mode of the LDIS instruments
   //                 the compare mode can be DYNAMIC or STATIC
   //
   //
   // [in]  csc::SignalID           sigId // FIX do we need this
   //
   // return CSCLDICompMode
   //       
   //-------------------------------------------------------------------
   //
   virtual CSC::DMD::CSCLDICompMode getCompareMode ( );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  setFailMask sets the fail mask for all the channels given
   //                 by sigId. ie. If a fail is generated by the channels
   //                 in sigId the hardware will ignaore them
   //
   // [in]  csc::SignalID           sigId 
   //
   // return void
   //       
   //-------------------------------------------------------------------
   //
   virtual void setFailMask ( csc::SignalID sigId );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  clearFailMask clears the fail mask for all the channels given
   //                 by sigId. ie. 
   //
   // [in]  csc::SignalID           sigId 
   //
   // return void
   //       
   //-------------------------------------------------------------------
   //
   virtual void clearFailMask ( csc::SignalID sigId );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  getFailMask gets the fail mask for the first channel
   //                 in the first acitve site. If the fail mask is set
   //                 a true is returned
   //
   // [in]  csc::SignalID           sigId 
   //
   // return true if fail mask set else false
   //       
   //-------------------------------------------------------------------
   //
   virtual bool getFailMask ( csc::SignalID sigId );

   //
   //-------------------------------------------------------------------
   //
   // 
   //  getCapturedData gets the captured data for the channels in sigid
   //
   // [in]  vecOfChnls a vector of channels whose captured data is fetched
   // [in]  starrtRecord which vector do we start on
   // [in]  recorodCount the number of vectors for each channel we read
   // [in]  signalMajor
   // [out] capturedData pointer to where the data is going to be placed.
   // [out] failStatus  pointer to where the status of the channel is placed.
   //
   // return void
   //       
   //-------------------------------------------------------------------
   //
   virtual void getCapturedData ( csc::SignalID              sigId,
			  int                        siteNumber,
			  csc::UINT32              startRecord,
			  csc::UINT32              recordCount,
			  bool                       signalMajorOrder,
			  csc::UINT32*             capturedData,
			  CSC::DMD::CSCControlFlags* failstatus	);

   //
   //-------------------------------------------------------------------
   //
   // Get instrument board index and first channel number on the first
   // qualified site from the given signal ID.
   //
   // [out]  
   //
   // return 
   //       
   //-------------------------------------------------------------------
   //
   bool getFirstSiteChanBySig(csc::SignalID sigID,  
                             int&           brdIndex,
                             csc::Channel&  chanNum);

   bool getSpecifiedSiteChanBySig(
                             csc::UINT32  siteNum,
                             csc::SignalID  sigID,  
                             int&           brdIndex, 
                             csc::Channel&  chanNum);

   virtual void setJTC( std::vector< csc::UINT32 > &vecJTC, std::vector< csc::VecMemAddr> &vecAddr );
   virtual void loadAPGCounterGroups( CSCAPGCounterGroupBlockBase &apgCounterGrpBlk );   
   virtual void loadAPGMiscCounters( CSCAPGMiscCountersGroupBase &miscCounter );                   
   virtual void loadAPGAddrOutputTGInputMux( csc::SignalID sigID, csc::UINT32 mux,
                                             csc::UINT32 regValue );   
   virtual void loadAPGTopoOutputTGInputMux( csc::SignalID sigID, csc::UINT32 mux,
                                             csc::UINT32 regValue );   
   virtual void loadAPGDataGenInMuxes( CSCAPGDataGenInMuxGroupBase &apgInMuxGroupBase ); 
   virtual void loadAPGDataSetRAM( CSCAPGDataGenRamBlockBase &apgGenRamBlockBase ); 
   virtual void loadAPGScramTopoInMuxes(CSCAPGScramTopoInMuxGroupBase& scramTopoMuxes);
   virtual void loadAPGScrambleRam(CSCAPGScrambleRamGroupBase& scramRam);
   virtual void loadAPGTopoRAM(CSCAPGTopoRamGroupBase& topoRam); 
  virtual void loadHistControl(CSC::DMD::CSCCaptureMode mode,csc::UINT32 stopCounter,
                        std::vector< CSC::DMD::CSCHistArm>&arm_en,std::vector<unsigned long long>& arm_val,
                        std::vector< CSC::DMD::CSCHistTrig>&trig_en,std::vector<unsigned long long>& trig_val);



   // APIs for APG
   // ------------------------------------------------------------------
   // NAME
   // 
   //      getAPGCounterGroupCounter
   // 
   // SYNOPSIS
   //       
   //      int getAPGCounterGroupCounter(CSCAPGCounterGroup cg, unsigned & z, unsigned &y, unsigned &z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the read back value of the counter 
   //   
   // DESCRIPTIONS:
   //  
   //   This function gets the counter value of APG
   // -------------------------------------------------------------------
   virtual int getAPGCounterGroupCounter(csc::UINT32 chan_num,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      setAPGCounterGroupCounter
   // 
   // SYNOPSIS
   //       
   //       int setAPGCounterGroupCounter(CSCAPGCounterGroup cg, unsigned z, unsigned y, unsigned z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the value write to the counter 
   //   
   // DESCRIPTIONS:
   //  
   //   This function sets the counter value of APG
   // -------------------------------------------------------------------
   virtual int setAPGCounterGroupCounter(CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      getAPGCounterGroupIdx
   // 
   // SYNOPSIS
   //       
   //       void getAPGCounterGroupIdx(CSCAPGCounterGroup cg, unsigned & z, unsigned &y, unsigned &z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the read back value of the index counter
   //   
   // DESCRIPTIONS:
   //  
   //   This function gets the counter value of index counter APG
   // -------------------------------------------------------------------
   virtual int getAPGCounterGroupIdx(csc::UINT32 chan_num,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      setAPGCounterGroupIdx
   // 
   // SYNOPSIS
   //       
   //       void setAPGCounterGroupIdx(CSCAPGCounterGroup cg, unsigned z, unsigned y, unsigned z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the value write to the index counter 
   //   
   // DESCRIPTIONS:
   //  
   //   This function sets the counter value of index counter of APG
   // -------------------------------------------------------------------
   virtual int setAPGCounterGroupIdx(CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;


   // ------------------------------------------------------------------
   // NAME
   // 
   //      getAPGCounterGroupCmp
   // 
   // SYNOPSIS
   //       
   //       void getAPGCounterGroupCmp(CSCAPGCounterGroup cg, unsigned & z, unsigned &y, unsigned &z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the read back value of the compare counter
   //   
   // DESCRIPTIONS:
   //  
   //   This function gets the counter value of compare counter APG
   // -------------------------------------------------------------------
   virtual int getAPGCounterGroupCmp(csc::UINT32 chan_num,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      setAPGCounterGroupCmp
   // 
   // SYNOPSIS
   //       
   //       void setAPGCounterGroupCmp(CSCAPGCounterGroup cg, unsigned z, unsigned y, unsigned z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the value write to the compare counter 
   //   
   // DESCRIPTIONS:
   //  
   //   This function sets the counter value of compare counter of APG
   // -------------------------------------------------------------------
   virtual int setAPGCounterGroupCmp(CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      getAPGCounterGroupMsk
   // 
   // SYNOPSIS
   //       
   //       int getAPGCounterGroupMsk(CSCAPGCounterGroup cg, unsigned & z, unsigned &y, unsigned &z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the read back value of the enable counter 
   //   
   // DESCRIPTIONS:
   //  
   //   This function get the counter value from enable counter of APG
   // -------------------------------------------------------------------
   virtual int getAPGCounterGroupMsk(csc::UINT32 chan_num,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      setAPGCounterGroupMsk
   // 
   // SYNOPSIS
   //       
   //       int setAPGCounterGroupMsk(CSCAPGCounterGroup cg, unsigned z, unsigned y, unsigned z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the value write to the enable counter 
   //   
   // DESCRIPTIONS:
   //  
   //   This function get the counter value of enable counter of APG
   // -------------------------------------------------------------------
   virtual int setAPGCounterGroupMsk(CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;

  // ------------------------------------------------------------------
   // NAME
   // 
   //      getAPGCounterGroupPre
   // 
   // SYNOPSIS
   //       
   //       int getAPGCounterGroupPre(CSCAPGCounterGroup cg, unsigned & z, unsigned &y, unsigned &z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the read back value of the preset counter 
   //   
   // DESCRIPTIONS:
   //  
   //   This function gets the counter value from preset counter of APG
   // -------------------------------------------------------------------
   virtual int getAPGCounterGroupPre(csc::UINT32 chan_num,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      setPGCounterGroupPre
   // 
   // SYNOPSIS
   //       
   //       int setPGCounterGroupPre(CSCAPGCounterGroup cg, unsigned z, unsigned y, unsigned z)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   cg:  which counter group
   //        z, y, x : the value write to the enable counter 
   //   
   // DESCRIPTIONS:
   //  
   //   This function sets the counter value of preset counter of APG
   // -------------------------------------------------------------------
   virtual int setAPGCounterGroupPre(CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x) ;

   // ------------------------------------------------------------------
    // NAME
    // 
    //      getAPGLoopCounter
    // 
    // SYNOPSIS
    //       
    //       int getAPGLoopCounter(CSCAPGLoopCounter lc, unsigned & loopcnt)
    // 
    // 
    // RETURN VALUE
    // 
    //    OK (0) or ERROR (-1)
    // 
    // ARGUMENTS
    // 
    //   IN   lc:  which loop counter  -- could be one of (APG_LC0, APG_LC1, APG_LC2, APG_LC3)
    //        loopcnt : the read back value of the enable counter 
    //   
    // DESCRIPTIONS:
    //  
    //   This function get the value loop counter of APG
    // -------------------------------------------------------------------
   virtual int getAPGLoopCounter(csc::UINT32 chan_num,CSC::DMD::CSCAPGLoopCounter lc, csc::UINT32 &loopcnt) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      setAPGLoopCounter
   // 
   // SYNOPSIS
   //       
   //       int setAPGLoopCounter(CSCAPGLoopCounter lc, unsigned loopcnt)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   lc:  which loop counter -- could be one of (APG_LC0, APG_LC1, APG_LC2, APG_LC3)
   //        loopcnt: the value write to the enable counter 
   //   
   // DESCRIPTIONS:
   //  
   //   This function sets the value of loop counter of APG
   // -------------------------------------------------------------------
   virtual int setAPGLoopCounter(CSC::DMD::CSCAPGLoopCounter lc, csc::UINT32 loopcnt) ;

  

   // ------------------------------------------------------------------
   // NAME
   // 
   //      getAPGDgramOutWord
   // 
   // SYNOPSIS
   //       
   //       int getAPGDgramOutWord(CSCAPGDG dg, unsigned addr, unsigned &outword)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   dg :  which dg -- could be one of (APG_DGA or APG_DGB)
   //        addr : 0 - 63
   //        outword: the value read back from the dg ram outword  
   //   
   // DESCRIPTIONS:
   //  
   //   This function gets the value of Dg ram outword of APG
   // -------------------------------------------------------------------
   virtual int getAPGDgramOutWord(csc::UINT32 chan_num,CSC::DMD::CSCAPGDG dg, csc::UINT32 addr, unsigned long long&outword) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      setAPGDgramOutWord
   // 
   // SYNOPSIS
   //       
   //       int  setAPGDgramOutWord(CSCAPGDG dg, unsigned addr, unsigned outword)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   dg :  which dg -- could be one of (APG_DGA or APG_DGB)
   //        addr : 0 - 63
   //        loopcnt: the value write to the dg ram outword  
   //   
   // DESCRIPTIONS:
   //  
   //   This function sets the value of Dg ram outword of APG
   // -------------------------------------------------------------------
   virtual int setAPGDgramOutWord(CSC::DMD::CSCAPGDG dg, csc::UINT32 addr, unsigned long long word) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      getAPGDgramInWord
   // 
   // SYNOPSIS
   //       
   //       int getAPGDgramInWord(CSCAPGDG dg, unsigned addr, unsigned &word)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   dg :  which dg -- could be one of (APG_DGA or APG_DGB)
   //        addr : 0 - 63
   //        word: the value read back from the dg ram input dataword 
   //   
   // DESCRIPTIONS:
   //  
   //   This function gets the value of Dg ram input dataword of APG
   // -------------------------------------------------------------------
   virtual int getAPGDgramInWord(csc::UINT32 chan_num,CSC::DMD::CSCAPGDG dg, csc::UINT32 addr, unsigned long long &word) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //      setAPGDgramInWord
   // 
   // SYNOPSIS
   //       
   //       int  setAPGDgramInWord(CSCAPGDG dg, csc::UINT32 addr, csc::UINT32 word)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   dg :  which dg -- could be one of (APG_DGA or APG_DGB)
   //        addr : 0 - 63
   //        word: the value write to the dg ram input dataword  
   //   
   // DESCRIPTIONS:
   //  
   //   This function sets the value of Dg ram input dataword of APG
   // -------------------------------------------------------------------
   virtual int setAPGDgramInWord(CSC::DMD::CSCAPGDG dg, csc::UINT32 addr, unsigned long long word) ;


   // ------------------------------------------------------------------
   // NAME
   // 
   //       getUramLoadValField
   // 
   // 
   // SYNOPSIS
   //       
   //      int getUramLoadValField(unsigned pc, CSCUramLoadField fd, unsigned& loadval)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   pc :  0 -1023 (Uram addr)
   //        fd : one of (X_LoadField, Y_LoadField, Z_LoadField)
   //        loadval: the value read back from the uram6 and first byte of uram7.
   //   
   // DESCRIPTIONS:
   //  
   //   This function gets the value of load val from uram
   // -------------------------------------------------------------------
   virtual int getUramLoadValField(csc::UINT32 chan_num,csc::UINT32 pc, CSC::DMD::CSCUramLoadField fd,  csc::UINT32 &loadval) ;

   // ------------------------------------------------------------------
   // NAME
   // 
   //       modifyUramLoadValField
   // 
   // 
   // SYNOPSIS
   //       
   //      int modifyUramLoadValField(unsigned pc, CSCUramLoadField fd, unsigned loadval)
   // 
   // 
   // RETURN VALUE
   // 
   //    OK (0) or ERROR (-1)
   // 
   // ARGUMENTS
   // 
   //   IN   pc :  0 - 1023 (Uram addr)
   //        fd : one of (X_LoadField, Y_LoadField, Z_LoadField)
   //        loadval: the value writes to the corresponding field of load value of uram
   //   
   // DESCRIPTIONS:
   //  
   //   This function writes the corresponding field of load val to uram
   // -------------------------------------------------------------------
   virtual int modifyUramLoadValField(csc::UINT32 pc, CSC::DMD::CSCUramLoadField fd,  csc::UINT32 loadval) ;



   //New functions for PG Communication RAM access
  virtual void clearCommRAM(csc::SignalID sigID);
  virtual unsigned long long getCommRAMEntry(csc::SignalID sigID,
                                             const csc::UINT32 address);
  virtual void clearCommRAM(csc::SignalID sigID,
                            const csc::UINT32 address);

  virtual void readTGHistRAM(const csc::SignalID sigID, const std::string& sigName,
                             std::vector<std::string>& sigList, std::vector<csc::UINT32>& fCntAList,
                             std::vector<csc::UINT32>& fCntBList, std::vector<csc::UINT32>& tgData);

  virtual void readTGHistRamBySite(csc::UINT32 siteNum,const csc::SignalID sigID, const std::string& sigName,
                                  std::vector<std::string>& sigNameList, std::vector<csc::UINT32>& fCntAList,
                             std::vector<csc::UINT32>& fCntBList, std::vector<csc::UINT32>& tgData);

    // SPI control
    virtual void setSPITransferLength(csc::SignalID sigGroupID, csc::Site site, const csc::UINT32 length);

    virtual csc::UINT32 getSPITransferLength(csc::SignalID sigGroupID, csc::Site site);

    virtual void setSPIClockRate(csc::SignalID sigGroupID, csc::Site site, const double frequency);

    virtual double getSPIClockRate(csc::SignalID sigGroupID, csc::Site site);

    virtual void setSPITransferOrder(csc::SignalID sigGroupID, csc::Site site, const CSC::DMD::CSCSPITransferOrder transferOrder);

    virtual CSC::DMD::CSCSPITransferOrder getSPITransferOrder(csc::SignalID sigGroupID, csc::Site site);

    virtual void writeSPI(csc::SignalID sigGroupID, csc::Site site, const csc::UINT32 data);

    virtual csc::UINT32 readSPI(csc::SignalID sigGroupID, csc::Site site);

    virtual void enableSPI(csc::SignalID sigGroupID, csc::Site site, bool enable);

    virtual bool isSPIEnabled(csc::SignalID sigGroupID, csc::Site site);

    virtual void setSPITimeout(csc::SignalID sigGroupID, csc::Site site, const double frequency);

    virtual double getSPITimeout(csc::SignalID sigGroupID, csc::Site site);

   //-------------------------------------------------------------------
   //
   // routeEvents routes event lines to event resources on a particular board.
   //
   // [in]  csc::Slot       slot - Instrument slot
   // [in]  const set<const CSCEvent, csc::RouteID, CSCEvent>&  mapEvents - map events to their route IDs
   // [in]  const set<UINT32>&  setEventLines - set of available event lines
   //
   // [out] map<UINT32, const CSCEvent*>&   mapConnections - map event lines to events
   //        after routing
   //
   // return void  
   //-------------------------------------------------------------------
   //
  virtual void routeEvents(const csc::Slot slot, 
      const std::map<const CSCEvent, csc::RouteID, CSCEvent>& mapEvents, 
      const std::set<csc::UINT32>& setEventLines, 
      std::multimap<csc::UINT32, const CSCEvent*>& mapConnections);

   //-------------------------------------------------------------------
   //
   // routeLocalEvents routes event lines locally on a particular board.
   // Function returns true if local routing is possible and false otherwise.
   //
   // [in]  csc::Slot       slot - Instrument slot
   // [in]  const CSCEvent  src - Event source
   // [in]  const vector<CSCEvent>&  listDest - list of destinations
   //
   // return bool  
   //-------------------------------------------------------------------
   //
   virtual bool routeLocalEvents(const csc::Slot slot, 
        const CSCEvent& src, const std::vector<CSCEvent>& listDest);

   //-------------------------------------------------------------------
   //
   // clearRoutes routes clears all allocated event routing resources on the board.
   //
   // [in]  csc::Slot       slot - Instrument slot
   //
   // return void  
   //-------------------------------------------------------------------
   //
  virtual void clearRoutes(const csc::Slot slot);

   //-------------------------------------------------------------------
   //
   // generates a soft trigger.
   //
   // [in]  csc::SignalID  sigGroupID - Signal ID
   // [in]  CSC::DMD::CSCEventType  trigType - Trigger source type
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void generateTrigger(csc::SignalID sigGroupID, CSC::DMD::CSCEventType trigType);

   //-------------------------------------------------------------------
   //
   // Resets a trigger monitor.
   //
   // [in]  csc::SignalID  sigGroupID - Signal ID
   // [in]  CSC::DMD::CSCEventType  trigType - Trigger monitor type
   //
   // return void  
   //-------------------------------------------------------------------
   //
   virtual void resetTriggerMonitor(csc::SignalID sigGroupID, CSC::DMD::CSCEventType trigType);

   //-------------------------------------------------------------------
   //
   // Checks a trigger monitor.
   //
   // [in]  csc::SignalID  sigGroupID - Signal ID
   // [in]  CSC::DMD::CSCEventType  trigType - Trigger monitor type
   //
   // return bool  
   //-------------------------------------------------------------------
   //
   virtual bool isTriggered(csc::SignalID sigGroupID, CSC::DMD::CSCEventType trigType);

  virtual void loadIdleBuf(char* pIdleBuf);

  virtual void initFormatLogicRam();

  virtual void getConnectedADCSignals(std::set<csc::SignalID> &sigIDList);
  virtual bool isDMACapable(const std::vector<csc::ResID>& vecResID) { return false; }

  virtual void setDCMCaptureStartAddress(unsigned long long address);

  virtual void unsetDCMCaptureStartAddress();

  virtual void setDCMCaptureMatchAddress(unsigned long long address);

  virtual void unsetDCMCaptureMatchAddress(unsigned long long address);

   //-------------------------------------------------------------------
   //
   //  sets the 
   //
   // 
   // 
   //
   // return void  
   //-------------------------------------------------------------------
   //
  virtual void getAllAcTgEdgeTypes ( const csc::SignalID  sigID,
				     std::vector<int>&    allTgEdgeTypes );

  virtual void setAcCalibratedState ( const csc::SignalID sigID,
				      bool  calibratedState );

  virtual void getAcCalibratedState ( const csc::SignalID sigID,
				      bool&               calibratedState );
    
  virtual void setAcCalRevLevel ( const csc::SignalID sigID,
				  unsigned int        majorRev,
				  unsigned int        minorRev);

  virtual void getAcCalRevLevel ( const csc::SignalID sigID,
				  unsigned int&       majorRev,
				  unsigned int&       minorRev);

  virtual void setAcCalibrationDate ( const csc::SignalID sigID,
				      const time_t&       date );

  virtual void getAcCalibrationDate ( const csc::SignalID sigID ,
				      time_t&             date );
    
  virtual void setAcCalVenusType ( const csc::SignalID sigID ,
				   unsigned int venusType );

  virtual void getAcCalVenusType ( const csc::SignalID sigID ,
				   unsigned int& venusType );

  virtual void setAcCalTimeScale ( const csc::SignalID sigID ,
				   double timeScale );

  virtual void getAcCalTimeScale ( const csc::SignalID sigID ,
				   double& timeScale );

  virtual void setAcCalibrationData ( const csc::SignalID                             sigID,
				      const std::string&                              edgeTypeName,
				      const std::vector< std::vector<unsigned int> >& calValues);

  virtual void getAcCalibrationData ( const csc::SignalID                       sigID,
				      const std::string&                        edgeTypeName,
				      std::vector< std::vector<unsigned int> >& calValues);

  virtual void saveAcCalibrationData ( const csc::SignalID sigID);

  virtual void setAcCalTypeLegacyCommonNode  ( const csc::SignalID sigID );

  virtual bool isMixedAcCalTimingTypes ( const csc::SignalID sigID );

  virtual const std::string& getAcCalSerialNum ( const csc::SignalID sigID );

// new DCM fail capture additions
  virtual void getFailInfoFromDCM(csc::Slot slot, 
                               csc::UINT32 depth, csc::UINT32 mc_num,
                               bool *&failResult, CSC::DMD::CSCCompareState *&actual, 
                               CSC::DMD::CSCCompareState *&expect, std::vector<csc::CycleCount> &cycleList, 
                               csc::UINT32 &actualDepth,
                               csc::UINT32 &chanStart,
                               csc::UINT32 &chanEnd);
  virtual void getFailInfoFromDCM(csc::Slot slot, 
                               csc::UINT32 depth, csc::UINT32 mc_num,
                               bool *&failResult, CSC::DMD::CSCCompareState *&actual, 
                               CSC::DMD::CSCCompareState *&expect, std::vector<csc::CycleCount> &cycleList, 
                               std::vector<csc::VecMemAddr> &addrList, csc::UINT32 &actualDepth,
                               csc::UINT32 &chanStart,
                               csc::UINT32 &chanEnd);
  virtual void getCapInfoFromDCM(csc::Slot slot, csc::UINT32 depth,
                               std::map<int, csc::VecMemAddr> &cycAddrMap,
                               std::set<std::pair<csc::UINT32, csc::UINT32> > &tsetFset,
                               std::map< csc::VecMemAddr, csc::UINT32 > &vmemPeriod);

  virtual csc::UINT32 getFailedCycleCount(csc::SignalID sigID);

  virtual csc::UINT32 getCapturedCycleCount_DC(csc::SignalID sigID);

  virtual csc::UINT32 getCapturedCycleCount_TOTAL(csc::SignalID sigID);
  virtual csc::UINT32 getCapturedCycleCount_TOTAL_BySite(const csc::UINT32 siteNum, csc::SignalID sigID);

  virtual void setStopCounter(const csc::UINT32 stopCounter);

  virtual csc::UINT32 getStopCounter();

  virtual void enableStopCounter();

  virtual void disableStopCounter();

  virtual CSC::DMD::CSCEnableStatus getStopCounterStatus();

  virtual void selectCaptureAttribute(const CSC::DMD::CSCDCMAttr attribute);

  virtual void selectCaptureAttribute(const CSC::DMD::CSCDCMAttr attribute, int mc_num);

  virtual CSC::DMD::CSCDCMAttr getCaptureAttribute();

  virtual void setArmControl(const CSC::DMD::CSCDCMArm);

  virtual CSC::DMD::CSCDCMArm getArmControl();

  virtual void setArmAddr(const unsigned long long vMemAddr);

  virtual void getArmAddr(unsigned long long &vMemAddr);

  virtual void setTrigCycle(const csc::UINT32 cycle);

  virtual csc::UINT32 getTrigCycle();

  virtual void setTrigControl(const CSC::DMD::CSCDCMTrig trig); 

  virtual CSC::DMD::CSCDCMTrig getTrigControl();

  virtual void resetArmTrig();

  virtual void setDCMQualifyMode(const csc::UINT32 mode);

// end of DCM fail capture additions
// HDVI
    virtual void enableAlarm(
                    CSC::DMD::CSCHDVIAlarmCond toBeEnabled);
    virtual void disableAlarm(
                    CSC::DMD::CSCHDVIAlarmCond toBeDisabled);
    virtual void getAlarmEnableStatus(
                    CSC::DMD::CSCHDVIAlarmCond& alarmCond);
    virtual void getRealtimeAlarm(
                    bool& alarm);
    virtual void getLatchedAlarm(
                    bool& alarm);
    virtual void resetAlarm(); //should be removed, but cant for some reason...
    virtual void resetAlarms();
    virtual void resetAlarm(
                    CSC::DMD::CSCHDVIAlarmCond toBeReset);

//HDVI Signal
    virtual void readReg(
                    const csc::Slot slot, 
                    const csc::UINT32 address,
                    csc::UINT32& data);
    virtual void writeReg(
                    const csc::Slot slot, 
                    const csc::UINT32 address, 
                    const csc::UINT32 data);
    virtual void acquire(
                    const csc::SignalID sigID);
    virtual void select(
                    const csc::SignalID sigID);
    virtual void setGroupMode(
                const csc::UINT32 sigID, 
                CSC::DMD::CSCHDVIMode mode);
    virtual void getGroupMode(
                const csc::UINT32 sigID, 
                CSC::DMD::CSCHDVIMode& mode);
    virtual void close(
                    const csc::SignalID sigID, 
                    CSC::DMD::CSCHDVIVISConns connection);
    virtual void open(
                    const csc::SignalID sigID, 
                    CSC::DMD::CSCHDVIVISConns connection);
    virtual void getConnectedStatus(
                    const csc::SignalID sigID,
                    CSC::DMD::CSCHDVIVISConns& status);
    
    virtual void turnOn(
                    const csc::SignalID sigID);
    virtual void turnOff(
                    const csc::SignalID sigID);
    virtual void getOnOffStatus(
                    const csc::SignalID sigID,
                    CSC::DMD::CSCHDVIOnOffStatus& status);
    virtual void getGangFlag(
                    const csc::SignalID sigID,
                    bool & flag);
    virtual void setGangFlag(
                    const csc::SignalID sigID,
                    bool flag);
    virtual void getDynamicGangingEnable(csc::SignalID sigID, bool & flag);
    virtual void setDynamicGangingEnable(csc::SignalID sigID, bool flag);
        
//HDVI Shared functions between VIS and PAS. Signal->select determines the behaviour of these functions
    virtual void setLoopMode(
                    const csc::SignalID sigID, 
                    const bool loopEnable);
    virtual void getLoopMode(
                    const csc::SignalID sigID,
                    bool& mode);

    virtual void getForceVRange(
                    const csc::SignalID sigID,
                    double& vrange);

    virtual void setRunParameters(
                    const csc::SignalID sigID,
                    const std::string& waveformName);
    virtual void setStartAddress(
                    const csc::SignalID sigID, 
                    const csc::UINT32 startAddress);
    virtual void getStartAddress(
                    const csc::SignalID sigID,
                    csc::UINT32& address);
    virtual void setStopAddress(
                    const csc::SignalID sigID, 
                    const csc::UINT32 stopAddress);
    virtual void getStopAddress(
                    const csc::SignalID sigID,
                    csc::UINT32& address);
     
    virtual void isBusy(
                    const csc::SignalID sigID,
                    bool& isBusy);
    
    virtual void loadWaveform(
                    const csc::SignalID sigID, 
                    const std::string& waveformName, 
                    const std::vector<double>& samples);
    virtual void loadWaveform(
                    const csc::SignalID sigID, 
                    const std::string& waveformName, 
                    const CSC::DMD::CSCForceMode mode, 
                    const double & forceRange, 
                    const double & waveformRange, 
                    const std::vector<double>& samples);
    virtual void unloadWaveform(
                    const csc::SignalID sigID, 
                    const std::string& waveformName);
    virtual void unloadAllWaveforms(
                    const csc::SignalID sigID);
    virtual void getLoadedWaveforms(
                    const csc::SignalID sigID, 
                    std::vector<std::string>& waveformNames, 
                    std::vector<csc::UINT32>& addresses, 
                    std::vector<csc::UINT32>& sizes);
    
    virtual void trigger(
                    const csc::SignalID sigID,
                    const CSC::DMD::CSCHDVIRunDirection runDirection);
    virtual void trigger(
                    const csc::SignalID sigID);
    
    virtual void getAvailableVRanges(
                    const csc::SignalID sigID, 
                    std::vector<double>& availableVRanges);

//HDVI VIS
    virtual void  selectVISMode(
                    const csc::SignalID sigID,
                    const CSC::DMD::CSCHDVIVISMode mode);
    virtual void  getSelectedVISMode(
                    const csc::SignalID sigID,
                    CSC::DMD::CSCHDVIVISMode& mode);
    virtual void setForceMode(
                    const csc::SignalID sigID, 
                    const CSC::DMD::CSCForceMode mode);
    virtual void setForceMode(
                    const csc::SignalID sigID, 
                    const CSC::DMD::CSCForceMode mode, 
                    const std::vector<std::string>& gangSlaveSignals);
    virtual void getForceMode(
                    const csc::SignalID sigID,
                    CSC::DMD::CSCForceMode& mode);
    virtual void getGangedSignals(
                    const csc::SignalID sigID, 
                    std::vector<std::string>& gangedSignals);
	 virtual void connectDiffMeasPair(
                    const csc::SignalID sigID, 
                    const csc::SignalID pairedSigID);
    virtual void disconnectDiffMeasPair(
                    const csc::SignalID sigID);
    virtual void getDiffMeasPair(
                    const csc::SignalID sigID,
                    csc::SignalID& pairedSigID);
   
    virtual void getAvailableIRanges(
                    const csc::SignalID sigID, 
                    std::vector<double>& availableIRanges);
    
    virtual void setIClampSrc(
                    const csc::SignalID sigID, 
                    const double current, 
                    const double range);
    virtual void setIClampSink(
                    const csc::SignalID sigID, 
                    const double current, 
                    const double range);
    virtual void getIClampSrc(
                    const csc::SignalID sigID,
                    double& value);
    virtual void getIClampSink(
                    const csc::SignalID sigID,
                    double& value);
    virtual void enableIClamp(
                    const csc::SignalID sigID);
    virtual void disableIClamp(
                    const csc::SignalID sigID);
    virtual void getIClampStatus(
                    const csc::SignalID sigID,
                    CSC::DMD::CSCIClampStatus& status);

    virtual void enableAlarm(
                    const csc::SignalID sigID, 
                    CSC::DMD::CSCHDVIAlarmCond toBeEnabled);
    virtual void disableAlarm(
                    const csc::SignalID sigID, 
                    CSC::DMD::CSCHDVIAlarmCond toBeDisabled);
    virtual void getAlarmEnableStatus(
                    const csc::SignalID sigID,
                    CSC::DMD::CSCHDVIAlarmCond& alarmCond);
    virtual void getRealtimeAlarmStatus(
                    const csc::SignalID sigID,
                    CSC::DMD::CSCHDVIAlarmCond& alarmCond);
    virtual void getLatchedAlarmStatus(
                    const csc::SignalID sigID,
                    CSC::DMD::CSCHDVIAlarmCond& alarmCond);
    virtual void resetAlarm(
                    const csc::SignalID sigID, 
                    CSC::DMD::CSCHDVIAlarmCond toBeReset);
    virtual void setAlarmLimit(
                    const csc::SignalID sigID, 
                    CSC::DMD::CSCHDVIAlarmCond alarmType, 
                    const double limitValue);
    virtual void getAlarmLimit(
                    const csc::SignalID sigID, 
                    CSC::DMD::CSCHDVIAlarmCond alarmType,
                    double& limit);
    
    virtual void measure(
                    const csc::SignalID sigID,
                    double& measuredValue);
    // To support UOD, need to start the measurement without reading
    virtual void startMeasure(
                    const csc::SignalID sigID);
    // start the measurement with a delay and make sure that a captured count increment by 1
    // return true if start measurement is successful; otherwise, false
    virtual void startMeasure(
                    const csc::SignalID sigID,
                    unsigned int uCpuTrigDelay);
    // To support UOD, need to read the measurement without starting
    virtual void readMeasure(
                    const csc::SignalID sigID,
                    double& measuredValue);
    // To support UOD, need to clear measure memory without reading
    virtual void clearMeasureMemory(
                    const csc::SignalID sigID);
    virtual void getCapturedSampleCount(
                    const csc::SignalID sigID,
                    csc::UINT32& count);
    virtual void setSampleAverageCount(
                    const csc::SignalID sigID, 
                    const csc::UINT32 numberOfSamples);
    virtual void getSampleAverageCount(
                    const csc::SignalID sigID, 
                    csc::UINT32& numberOfSamples);
    virtual void getCapturedDataBySite(
                    const csc::SignalID sigID, 
                    const csc::UINT32 siteNum, 
                    std::vector<double>& measuredvalues);
    
    virtual void setAccuracyMode(
                    const csc::SignalID sigID,    
                    const CSC::DMD::CSCHDVIAccuracyMode mode);
    virtual void getAccuracyMode(
                    const csc::SignalID sigID,    
                    CSC::DMD::CSCHDVIAccuracyMode& mode);
    
//HDVI PAS
	virtual void  selectPASMode(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIPASMode mode);
    virtual void  getSelectedPASMode(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIPASMode& mode);
    virtual void setRunMode(
                    const csc::SignalID sigID, 
                    CSC::DMD::CSCHDVIRunMode runMode);
    virtual void getRunMode(
                    const csc::SignalID sigID,
                    CSC::DMD::CSCHDVIRunMode& mode);
    virtual void setClockFrequency(
                    const csc::SignalID sigID, 
                    const double clockFrequency);
    virtual void getClockFrequency(
                    const csc::SignalID sigID,
                    double& frequency);
    virtual void setBaselineCalibration(
                    const csc::SignalID sigID,
                    signed int interval);
    virtual void getBaselineCalibration(
                    const csc::SignalID sigID,
                    signed int& interval);
     
   // Returns concurrent cycle counter value
   virtual csc::UINT32 getConcurrentCycleCount(csc::SignalID sigID);

   // Returns OMNI cycle counter value
   virtual csc::UINT32 getOMNITagCounter(csc::SignalID sigID);

   // Returns concurrent cycle counter value of the first mismatch between tag counters.
   virtual csc::UINT32 getDiscrepantConcurrentCycle(csc::SignalID sigID);

   // Returns VMC cycle counter value
   virtual csc::UINT32 getVMCTagCounter();

   // Returns OMNI cycle counter value
   virtual csc::UINT32 getOMNITagCounter();

   // Returns concurrent cycle counter value
   virtual csc::UINT32 getConcurrentCycleCount();

   // Returns concurrent cycle counter value of the first mismatch between tag counters.
   virtual csc::UINT32 getDiscrepantConcurrentCycle();

   // Enables tagged cycle couting
   virtual void enableTagCounters(bool enableOmni, bool enableVmc, bool enableConcurrent);

   //loads APG ECR MUX in OMNI
   virtual void loadAPGCaptureConfig(std::vector<CSC::DMD::CSCAPGResourceID>& rows, 
                             std::vector<CSC::DMD::CSCAPGResourceID>& columns);

   virtual bool getCalDescription(csc::UINT32 slot, std::string& desc);
   virtual void enableDeserializers(unsigned int wordSize, bool endianMode, csc::SignalID frameSignalID, 
									std::map<csc::ResID , unsigned int*> &mapDESSignal,
									std::map<csc::ResID , unsigned int*> &mapDESFrameSignal);

   virtual void disableDeserializers();

   virtual void enableDeserializerMode();

   virtual csc::UINT32 getCaptureDESRecordCount(csc::ResID resID, csc::Channel channel, unsigned int DESNum, csc::UINT32& residualCount);

   virtual void setOutputFilter_for_deserializers(csc::ResID resID, csc::Channel channel, csc::SignalID signalID, unsigned int DESNum);

  // VIS16 read total number of samples in sample RAM
  virtual void getSampleDataCount(csc::SignalID sigID, csc::Site site, csc::UINT32 &count);

  // DPIN96 pin states
  virtual void setDriveState(csc::SignalID sigID, CSC::DMD::CSCPinDriveState state); 
  virtual void getDriveState(csc::SignalID sigID, CSC::DMD::CSCPinDriveState& state, bool isDrvOnMode = false); 
  virtual void getCompareState(csc::SignalID sigID, CSC::DMD::CSCPinCompareState& state); 

  // DPIN96 additions for Unison on Diamond
  virtual void setIgnoreFailCount(csc::UINT32 ignoreCount);
  virtual csc::UINT32 getIgnoreFailCount();
  virtual void setIgnoreFailCountEnable(bool flag);
  virtual bool getIgnoreFailCountEnable();
  virtual void setTriggerOnCount(csc::UINT32 trigCount);
  virtual csc::UINT32 getTriggerOnCount();
  virtual void setTriggerOnCountEnable(bool flag);
  virtual bool getTriggerOnCountEnable();
  virtual void connectPatternTrigger(csc::UINT32 brdIdx, csc::UINT32 vmcNum, csc::UINT32 eventLine, bool isPGMaster);
  virtual void disconnectPatternTrigger(csc::UINT32 brdIdx, csc::UINT32 vmcNum, csc::UINT32 eventLine);
  virtual void setStopOnFailEnable(bool flag);
  virtual bool getStopOnFailEnable();
  virtual void setFccRegisterEnable(bool flag);
  virtual bool getFccRegisterEnable();
  virtual void setIgnoreFailToggleEnable(bool flag);
  virtual bool getIgnoreFailToggleEnable();
  virtual void setMatchCycleCountDisable(bool flag);
  virtual bool getMatchCycleCountDisable();
  virtual csc::UINT32 getSeqCurrIptr();
  virtual csc::UINT32 getPinFailCounter(csc::Site site, csc::SignalID sigID);
  virtual void enableIgnoreFailRegion(csc::VecMemAddr startAddr, csc::VecMemAddr stopAddr);
  virtual void disableIgnoreFailRegion(csc::VecMemAddr startAddr, csc::VecMemAddr stopAddr);

  virtual void setTimingStoredStateTsetBitmap(const std::vector<csc::UINT32> & timesets);
  virtual bool getTimingStoredStateTsetBitmap(std::vector<csc::UINT32> & timesets);
  virtual void setTimingStoredStateFsetBitmap(const std::vector<csc::UINT32> & formatSets);
  virtual bool getTimingStoredStateFsetBitmap(std::vector<csc::UINT32> & formatSets);
  virtual void saveTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum);
  virtual void restoreTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum);
  virtual bool getNumTimingStoredStateRecordsTransferred(int & records, int & headers);

  virtual bool getSequencerFlagBySite(csc::Site site, unsigned int flagNum);
  virtual void setSequencerFlag(unsigned int flagNum, bool value);
  virtual void setSequencerFlagBySite(csc::Site site, unsigned int flagNum, bool value);
  virtual bool getFailStatusBySite(csc::SignalID sigId, csc::Site site);
  virtual bool getMatchTimeOutStatusBySite(csc::Site site);
  virtual void getPinFailCntBySite(csc::SignalID sigID, csc::Site site, std::vector<csc::UINT32> & failCounts);
  virtual bool getFuncFailStatus();

  virtual void initUODVecLoader(ThreadTable&); // Thread Loader which supports loadUOD*Vector methods.
  virtual void loadUODVectors(csc::UINT32* pvsBuf, csc::UINT32 startAddr, csc::UINT32 pvsSize);
  virtual void loadUODScanVectors(csc::UINT32* svsBuf, csc::UINT32 startAddr, csc::UINT32 svsSize);

  virtual void initBurstResultReaderMT(const csc::SignalID sigID, ThreadTable&); // Thread Reader which supports Burst Result methods.
  virtual void getBurstResultMT(const csc::SignalID sigID, LTXC::Cosmos::BitMask &failSites); // used by MT

  // get Burst Result for all Active Sites (NOT used by MT)
  virtual void getBurstResult(const csc::SignalID sigID, LTXC::Cosmos::BitMask &failSites); 

  virtual void clearPinFailCountFilter();
  virtual void addToPinFailCountFilter(csc::SignalID sigID);

  virtual void connectSyncEvent(csc::SignalID sigId, csc::Site site, CSC::DMD::CSCEventType eventType, int syncLine);
  virtual void disconnectSyncEvent(csc::SignalID sigId, csc::Site site, CSC::DMD::CSCEventType eventType, int syncLine);
  virtual void disconnectAllSyncEvents();
  virtual void configDigitalSetup(int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum, csc::SignalID sigID);
  virtual void setDigitalSetup(int section, int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum);
  virtual void enableDigitalSetup(int section, int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum);
  virtual void releaseDigitalSetup(int section, int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum);
  virtual bool isThereResourceConflictInDigitalSetup(int digiSetupId, 
						     csc::UINT32 vSegId_1, 
						     csc::UINT32 siteNum_1,
						     csc::SignalID sigID_1,
						     csc::UINT32 vSegId_2, 
						     csc::UINT32 siteNum_2,
						     csc::SignalID sigID_2,
						     std::vector<int> & vec_intersect);
  virtual bool isThereResourceConflictBetweenDigitalSetups(int digiSetupId_1, 
							   csc::SignalID sigID_1,
							   int digiSetupId_2, 
							   csc::SignalID sigID_2,
							   std::vector<int> & vec_intersect);
// API to check if a resource is in the active concurrent segment
  virtual bool isResourceInActiveSegment( const csc::ResID resId );
  virtual void setLastLoadedScanSetup( int lastLoaded );

// methods to access the status of the hdvi_reset_at_eot flag
  virtual bool getResetAtEOT();
  virtual bool setResetAtEOT(bool flag);

// DPIN96 Slot2Slot Cal specific for Unison
  virtual void diagS2SInit(csc::SignalID sigID);
  virtual void diagS2SSetupForTest(csc::SignalID sigID, bool isCalMode); // per cage
  virtual void diagS2SLoadPattern(csc::SignalID sigID);
  virtual bool diagS2SCheckCal(csc::SignalID sigID);
  virtual void diagS2SSetupAndGetStartStopPt_Ref(csc::SignalID sigID, double& startPt, double& stopPt,  int& width,  double& bestFind); // per slot
  virtual void diagS2SSetupAndGetStartStopPt(csc::SignalID sigID, double& startPt, double& stopPt,  int& width,  double& bestFind); // per slot
  virtual void diagS2SSetupFinal_ref(csc::SignalID sigID);
  virtual void diagS2SSetEdgeStartTime(csc::SignalID sigID, unsigned int offset, unsigned int width);
  virtual void diagS2SSetupForPatternStart(csc::SignalID sigID, unsigned int startAddress); // per cage
  virtual void diagS2SPostPatternStart(); // per cage
  virtual void diagS2SSetupForPatternStop(); // per cage
  virtual void diagS2SPostPatternStop(); // per cage
  virtual void diagS2SSaveCal(csc::SignalID sigID, float val, float calTemperatures[]);// per slot
  virtual void diagS2SCleanUp(csc::SignalID sigID); // per cage

  // for debug print of VMC CGEN register contents
  virtual void dumpVMC_CGEN();

protected:

//	CSCImpInstrumentCard* getImpInstrDriver_Base();

	//CSCInstrumentType();

    CSCRM_ResMapInterface *m_pRsMap;

protected:




 private:
   void throwNotSupportedMethod ( const std::string& funcName );
   bool _getFirstSiteChanBySig(
                               std::vector<csc::Site> *qualifiedSites,
                               csc::SignalID sigID,  
                               int &brdIndex, 
                               csc::Channel &chanNum);


   std::string m_dummyString;
};

class CSCThreadableInstrumentItf : public CSCInstrumentType {
 public:
	CSCThreadableInstrumentItf();
	~CSCThreadableInstrumentItf();
	virtual void waitForDone(double timeout);
 private:
	// Manditory methods defaulted for exceptions.
	bool generateTables(csc::UINT32, csc::UINT32, csc::UINT32, CSCRM_SigSiteMap*);
	bool setTableInfo(csc::SignalID, csc::Site, csc::Channel, CSCRM_SigSiteMap*, bool, CSC::DMD::CSCSignalType);
	void initInstruments();
	void sot();
	void eot();
	void loadInit();

	// Disallow copies of any kind.
	CSCThreadableInstrumentItf(const CSCThreadableInstrumentItf&);
	CSCThreadableInstrumentItf &operator=(const CSCThreadableInstrumentItf&);
};

#endif // _INC_CSCINSTRUMENTTYPE_3D8B9DB10149_INCLUDED
