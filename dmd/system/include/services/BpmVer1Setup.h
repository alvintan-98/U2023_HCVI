//
//*******************************************************************
//
//	BpmVer1Setup.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
//-------------------------------------------------------------------
//

 #if !defined( __BPM_VER1_SETUP_H__ )
 #define __BPM_VER1_SETUP_H__



#include "BpmSetupInterface.h"

namespace CSC {
    namespace Services {

	class BpmVer1Setup : public CSC::Services::BpmSetupInterface {
	public:
	    BpmVer1Setup ( CSCRM_ResMapInterface* pRsMap,
			   CSCInstrumentType*      pDibu );

	    bool sameResMapAndDibu ( CSCRM_ResMapInterface* pRsMap,
				     CSCInstrumentType*     pDibu) {
		return ( pRsMap == m_pRsMap && pDibu == m_dibuType );
	    }

	    bool setupForTestRuns ( unsigned int masterModule, 
				    unsigned int masterSlot );

	    bool setupAllForTestRuns ( unsigned int masterModule, 
				       unsigned int masterSlot );

	    bool doHdwsetup ( SetOfModules&  allModules,
			      SetOfModules&  modulesUsed,
			      unsigned int masterModule );

	    bool testingIsDone ( );

	private:
	    BpmVer1Setup ( );
	    
	    bool setupActiveSlotsFailGroup ( const SetOfModules& modulesUsed );

	    bool setupAllActiveSlotsFailGroup ( const SetOfModules& modulesUsed );

	    bool setToDefaultFailMaskAndFailGroup ( const SetOfModules& allModules );

	    bool isInterModuleTriggerAllowed ( const SetOfModules& modulesUsed,
					       bool                setToDefault );

	    bool setupInterModuleTriggerMask ( const SetOfModules& modulesUsed,
					       bool                setToDefault );

	    void connectDibuTriggerLinesInNoneMasterModule ( SetOfModules& allModules,
							     unsigned int masterModule );
 	     
	    void getActiveModules ( SetOfModules& modulesUsed );

	private:
	    CSC::Services::Dibu::DIBUType*  m_dibuType;

	    CSCRM_ResMapInterface*          m_pRsMap;
	};

    } // namespace services
} // namespace CSC


 #endif // __BPM_VER1_SETUP_H__
