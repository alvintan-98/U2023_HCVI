//
//*******************************************************************
//
//	BpmSetupInterface.h
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
//-------------------------------------------------------------------
//

#if !defined( __BPM_SETUP_INTERFACE_H__ )
#define __BPM_SETUP_INTERFACE_H__



#include "DIBUType.h"


namespace CSC {
    namespace Services {

	class BpmSetupInterface {

	protected:
	    typedef std::set<unsigned int> SetOfSlots;
	    typedef std::map<unsigned int, SetOfSlots > MapOfModuleSlots;
	    typedef std::set<unsigned int> SetOfModules;


	public:
            virtual ~BpmSetupInterface() {}

	    static BpmSetupInterface* getInstance ( CSCRM_ResMapInterface* pRsMap,
						    CSCInstrumentType*     pDibu,
						    unsigned bpmflag = 0 );

	    virtual bool setupForTestRuns ( unsigned int masterModule, 
					    unsigned int masterSlot ) = 0;

	    virtual bool setupAllForTestRuns ( unsigned int masterModule, 
					       unsigned int masterSlot ) = 0;

	    virtual bool sameResMapAndDibu ( CSCRM_ResMapInterface* pRsMap,
					     CSCInstrumentType*     pDibu) = 0;

	    virtual bool testingIsDone ( ) = 0;

	protected:
	    BpmSetupInterface ( ) {;}

	    static void createBpmInterface ( CSCRM_ResMapInterface* pRsMap,
					     CSCInstrumentType*     pDibu );

	    static void getAllModules ( SetOfModules& allModules );

	    static void getActiveSlots ( MapOfModuleSlots&              mapOfModuleSlots,
					 CSCRM_ResMapInterface*         pRsMap,
					 CSC::Services::Dibu::DIBUType* dibuType);

	private:
	    static size_t numberOfModules ( );
	};

    } // namespace services
} // namespace CSC


#endif // __BPM_SETUP_INTERFACE_H__
