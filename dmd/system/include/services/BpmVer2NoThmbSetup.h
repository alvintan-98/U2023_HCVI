//
//*******************************************************************
//
//	BpmVer2Setup.h
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
//-------------------------------------------------------------------
//

 #if !defined( __BPM_VER2_NO_THMB_SETUP_H__ )
 #define __BPM_VER2_NO_THMB_SETUP_H__

#include <map>
#include <set>



#include "BpmSetupInterface.h"


namespace CSC {
    namespace Services {

	class BpmVer2NoThmbSetup : public BpmSetupInterface {

	public:
	    BpmVer2NoThmbSetup ( CSCRM_ResMapInterface* pRsMap,
			   CSCInstrumentType*     pDibu );

	    bool sameResMapAndDibu ( CSCRM_ResMapInterface* pRsMap,
				     CSCInstrumentType*     pDibu) {
		return ( pRsMap == m_pRsMap && pDibu == m_dibuType );
	    }

	    bool setupForTestRuns ( unsigned int masterModule, 
				    unsigned int masterSlot );

	    bool setupAllForTestRuns ( unsigned int masterModule, 
				       unsigned int masterSlot );

	    bool testingIsDone ( );

	private:
	    BpmVer2NoThmbSetup ( );

	    CSC::Services::Dibu::DIBUCardImp* 
		getDibuCardImp ( unsigned int module, unsigned int slot );

	    CSC::Services::BPMSpiInterfaceImp*
		getBpmInterface ( unsigned int module, unsigned int slot );

	    void connectActiveEvents ( );
	    
	    void clearAllEventConnections ( );

	    void setupOneModuleEvents ( unsigned int       module,
					const SetOfSlots&  slots);

	    void orActiveSlotsEvents ( const std::vector<unsigned int>&  events,
				       unsigned int                      module,
				       const SetOfSlots&                 slots);
    
	    void routeEvents ( const std::vector<unsigned int>&  events,
			       unsigned int             module,
			       const SetOfSlots&        slots);

	    void setEventsSyncMode (  unsigned int      module,
				      const SetOfSlots& slots );


	    void display ( );

	private:
	    CSC::Services::Dibu::DIBUType*  m_dibuType;

	    CSCRM_ResMapInterface*          m_pRsMap;
	};

    } // namespace services
} // namespace CSC


 #endif // __BPM_VER2_NO_THMB_SETUP_H__
