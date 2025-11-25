//
//*******************************************************************
//
//	$Workfile: BPMI2cInterface.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
//-------------------------------------------------------------------

#if !defined( __BPM_INTERFACE_H__ )
#define __BPM_INTERFACE_H__ 

#include <vector>

#include "DIBURegDef.h"

namespace CSC {
    namespace Services {

	enum eBpmType {
	    ebpmDummy, // a dummy bpm that does nothing
	    ebpmVer1,  // the first bpm with dedicated trigger and fail lines.
	    ebpmVer2,  // this supports the bpm with the generalized events/triggers.
	};

	static const unsigned int SFailEvent = 8;  // the event number for sfail
	static const unsigned int PfailEvent = 9;  // the event number for pfail

	class BPMInterface {
	public:
	    BPMInterface ( ) { }
		
	    virtual ~BPMInterface ( ) { }

	    virtual void init ( unsigned int module, unsigned int slot ) = 0;

	    // -------------------------------------------------------------------
	    // NAME
	    // 
	    //     
	    // 
	    // RETURN VALUE
	    // 
	    //    void
	    // 
	    // ARGUMENTS
	    // 
	    //     IN  
	    // 
	    // DESCRIPTIONS:
	    //  
	    //
	    // -------------------------------------------------------------------
	    virtual bool isBpmAccessable ( unsigned int module ) = 0;

	    virtual eBpmType getBpmType ( ) = 0;

	    virtual void getTheNonSerialEventNumbers ( std::vector<unsigned int>& eventsVector ) = 0;

	    // -------------------------------------------------------------------
	    // NAME
	    // 
	    //     
	    // 
	    // RETURN VALUE
	    // 
	    //    void
	    // 
	    // ARGUMENTS
	    // 
	    //     IN  
	    // 
	    // DESCRIPTIONS:
	    //  
	    //
	    // -------------------------------------------------------------------
	    virtual bool setInstrumentFailMask ( unsigned int module,
						 unsigned int slot,
						 bool         instrumentMaskStateOn ) = 0;

	    // -------------------------------------------------------------------
	    // NAME
	    // 
	    //     
	    // 
	    // RETURN VALUE
	    // 
	    //    void
	    // 
	    // ARGUMENTS
	    // 
	    //     IN  
	    // 
	    // DESCRIPTIONS:
	    //  
	    //
	    // -------------------------------------------------------------------
	    virtual bool setInstrumentFailMask ( unsigned int                     module,
						 const std::vector<unsigned int>& moduleSlot,
						 bool                             instrumentFailGroup ) = 0;

	    // -------------------------------------------------------------------
	    // NAME
	    // 
	    //     
	    // 
	    // RETURN VALUE
	    // 
	    //    void
	    // 
	    // ARGUMENTS
	    // 
	    //     IN  
	    // 
	    // DESCRIPTIONS:
	    //  
	    //
	    // -------------------------------------------------------------------
	    virtual bool getInstrumentFailMask ( unsigned int module,
						 unsigned int slot,
						 bool&        instrumentMaskStateOn ) = 0;

	    // -------------------------------------------------------------------
	    // NAME
	    // 
	    //     
	    // 
	    // RETURN VALUE
	    // 
	    //    void
	    // 
	    // ARGUMENTS
	    // 
	    //     IN  
	    // 
	    // DESCRIPTIONS:
	    //  
	    //
	    // -------------------------------------------------------------------
	    virtual bool setInstrumentFailGroup ( unsigned int module,
						  unsigned int slot, 
						  unsigned int groupNumber ) = 0;

	    virtual bool setModuleNumber ( unsigned int module,
					   unsigned int moduleNumber ) = 0;

	    virtual bool getModuleNumber ( unsigned int  module,
					   unsigned int& moduleNumber ) = 0;

	    virtual bool setInterModuleTriggerMask ( unsigned int module,
						     bool         allowInterModuleTrigger ) = 0;

	    virtual bool getInterModuleTriggerMask ( unsigned int module,
						     bool&        allowInterModuleTrigger ) = 0;

	    // -------------------------------------------------------------------
	    // NAME
	    // 
	    //     
	    // 
	    // RETURN VALUE
	    // 
	    //    void
	    // 
	    // ARGUMENTS
	    // 
	    //     IN  
	    // 
	    // DESCRIPTIONS:
	    //  
	    //
	    // -------------------------------------------------------------------
	    virtual bool setInstrumentFailGroup ( unsigned int                     module,
						  const std::vector<unsigned int>& moduleSlot,
						  unsigned int                     groupNumber ) = 0;

	    // -------------------------------------------------------------------
	    // NAME
	    // 
	    //     
	    // 
	    // RETURN VALUE
	    // 
	    //    void
	    // 
	    // ARGUMENTS
	    // 
	    //     IN  
	    // 
	    // DESCRIPTIONS:
	    //  
	    //
	    // -------------------------------------------------------------------
	    virtual bool getInstrumentFailGroup ( unsigned int  module,
						  unsigned int  slot, 
						  unsigned int& groupNumber ) = 0;


	    virtual bool setSfailTestDiag ( unsigned int module,
					    unsigned int slot, 
					    bool         sFail ) = 0;

	    virtual bool setSfailTestDiag ( unsigned int module,
					    unsigned int sFail ) = 0;

	    virtual bool getSfailTestDiag ( unsigned int  module,
					    unsigned int slot, 
					    bool&        sFail ) = 0;

	    virtual bool getSfailTestDiag ( unsigned int  module,
					    unsigned int& sFail ) = 0;

	    virtual bool getInstrumentSfail ( unsigned int module,
					      unsigned int slot, 
					      bool&        sFail ) = 0;

	    virtual bool getInstrumentSfail ( unsigned int  module,
					      unsigned int& sFail ) = 0;

	    virtual bool setPfailTestDiag ( unsigned int module,
					    unsigned int slot, 
					    bool         pFail ) = 0;

	    virtual bool setPfailTestDiag ( unsigned int module,
					    unsigned int pFail ) = 0;

	    virtual bool getPfailTestDiag ( unsigned int  module,
					    unsigned int slot, 
					    bool&        pFail ) = 0;

	    virtual bool getPfailTestDiag ( unsigned int  module,
					    unsigned int& pFail ) = 0 ;

	    virtual bool getInstrumentPfail ( unsigned int module,
					      unsigned int slot, 
					      bool&        pFail ) = 0;

	    virtual bool getInstrumentPfail ( unsigned int module,
					      unsigned int pFail ) = 0;

	    virtual bool setGlobalFailTestMask ( unsigned int module,
						 bool         failTestMask ) = 0;

	    virtual bool setTestPointFailGroup ( unsigned int module,
						 int         failGroupNumber ) = 0;


	    virtual bool isThmbPresent ( ) = 0;

	    virtual bool getVersionInfo (  unsigned int  module,
					   unsigned int& versionInfo ) = 0;

	};

    } // namespace Services
} // namespace CSC

#endif // __BPM_INTERFACE_H__ 

