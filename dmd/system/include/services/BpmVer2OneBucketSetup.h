//
//*******************************************************************
//
//	BpmVer2OneBucketSetup.h
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
//-------------------------------------------------------------------
//

 #if !defined( __BPM_VER2_ONE_BUCKET_SETUP_H__ )
 #define __BPM_VER2_ONE_BUCKET_SETUP_H__ 

#include <map>
#include <set>



#include "BpmSetupInterface.h"


namespace CSC {
    namespace Services {

	class BpmVer2OneBucketSetup : public BpmSetupInterface {

	public:
	    BpmVer2OneBucketSetup ( CSCRM_ResMapInterface* pRsMap,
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
	    BpmVer2OneBucketSetup ( );

	    CSC::Services::Dibu::DIBUCardImp* 
		getDibuCardImp ( unsigned int module, unsigned slot );

	    CSC::Services::BPMSpiInterfaceImp*
		getBpmInterface ( unsigned int module, unsigned slot );

	    void connectActiveEvents ( );
	    
	    void clearAllEventConnections ( );

	    void setupOneModuleEvents ( unsigned int       module,
					const SetOfSlots&  slots,
					bool               moreThanOneModule );

	    void orActiveSlotsEvents ( const std::vector<unsigned int>&  events,
				       unsigned int                      module,
				       const SetOfSlots&                 slots,
				       bool                              moreThanOneModule);
    
	    void routeEvents ( const std::vector<unsigned int>&  events,
			       unsigned int             module,
			       const SetOfSlots&        slots,
			       bool                     moreThanOneModule );

	    void setEventsSyncMode (  unsigned int      module,
				      const SetOfSlots& slots );


	    void display ( );

	private:
	    CSC::Services::Dibu::DIBUType*  m_dibuType;

	    CSCRM_ResMapInterface*          m_pRsMap;
	};

    } // namespace services
} // namespace CSC


 #endif // __BPM_VER2_ONE_BUCKET_SETUP_H__
