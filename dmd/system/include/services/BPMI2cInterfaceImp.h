//
//*******************************************************************
//
//	$Workfile: BPMI2cInterfaceImp.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
//-------------------------------------------------------------------

#if !defined( __BPM_I2C_INTERFACE_IMP_H__ )
#define __BPM_I2C_INTERFACE_IMP_H__ 


#include "CSCBasicTypes.h"

#include "BPMInterface.h"

#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"

namespace CSC {
    namespace Services {
	namespace Dibu {
	    
	    class BPMI2cInterfaceImp : public BPMInterface {
	    public:

		BPMI2cInterfaceImp ( LTXC::Core::InstrumentInfo const * instInfo,
				     csc::UINT32       module,
				     csc::UINT32       slot );
		    
		~BPMI2cInterfaceImp ( );

		void init ( unsigned int module, unsigned int );

		bool isThmbPresent ( ) { return false; }

		bool getVersionInfo (  unsigned int  module,
				       unsigned int& versionInfo );

		eBpmType getBpmType ( ) { return ebpmVer1; }

		void getTheNonSerialEventNumbers ( std::vector<unsigned int>& eventsVector );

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
		bool isBpmAccessable ( unsigned int module );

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
		bool setInstrumentFailMask ( unsigned int module,
						unsigned int slot,
						bool         instrumentMaskStateOn );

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
		bool setInstrumentFailMask ( unsigned int                     module,
					     const std::vector<unsigned int>& moduleSlot,
					     bool                             instrumentFailGroup );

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
		bool getInstrumentFailMask ( unsigned int module,
						unsigned int slot,
						bool&        instrumentMaskStateOn );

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
		bool setInstrumentFailGroup ( unsigned int module,
					      unsigned int slot, 
					      unsigned int groupNumber );

		bool setModuleNumber ( unsigned int module,
				       unsigned int moduleNumber );

		bool getModuleNumber ( unsigned int  module,
				       unsigned int& moduleNumber );

		bool setInterModuleTriggerMask ( unsigned int module,
						 bool         allowInterModuleTrigger );

		bool getInterModuleTriggerMask ( unsigned int module,
						 bool&        allowInterModuleTrigger );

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
		bool setInstrumentFailGroup ( unsigned int                     module,
					      const std::vector<unsigned int>& moduleSlot,
					      unsigned int                     groupNumber );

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
		bool getInstrumentFailGroup ( unsigned int  module,
					      unsigned int  slot, 
					      unsigned int& groupNumber );


		bool setSfailTestDiag ( unsigned int module,
					   unsigned int slot, 
					   bool         sFail );

		bool setSfailTestDiag ( unsigned int module,
					   unsigned int sFail );

		bool getSfailTestDiag ( unsigned int  module,
					   unsigned int slot, 
					   bool&        sFail );

		bool getSfailTestDiag ( unsigned int  module,
					   unsigned int& sFail );

		bool getInstrumentSfail ( unsigned int module,
					     unsigned int slot, 
					     bool&        sFail );

		bool getInstrumentSfail ( unsigned int  module,
					     unsigned int& sFail );

		bool setPfailTestDiag ( unsigned int module,
					   unsigned int slot, 
					   bool         pFail );

		bool setPfailTestDiag ( unsigned int module,
					   unsigned int pFail );

		bool getPfailTestDiag ( unsigned int  module,
					   unsigned int slot, 
					   bool&        pFail );

		bool getPfailTestDiag ( unsigned int  module,
					   unsigned int& pFail ) ;

		bool getInstrumentPfail ( unsigned int module,
					     unsigned int slot, 
					     bool&        pFail );

		bool getInstrumentPfail ( unsigned int module,
					     unsigned int pFail );

		bool setGlobalFailTestMask ( unsigned int module,
						bool         failTestMask );

		bool setTestPointFailGroup ( unsigned int module,
						int         failGroupNumber );


	    private:
		
		BPMI2cInterfaceImp ( );
		BPMI2cInterfaceImp ( const BPMI2cInterfaceImp& );
		BPMI2cInterfaceImp& operator= ( const BPMI2cInterfaceImp& );

		bool enableI2cCore ( unsigned int I2cCtrlAdrs );

		bool disableI2cCore ( unsigned int I2cCtrlAdrs );

		bool waitForI2cEndOfDataTransfer ( unsigned int I2cCSRAdrs, 
						   csc::UINT32& csr );

		bool I2cTransferInProgress ( unsigned int I2cCSRAdrs,
					     csc::UINT32& csr );

		bool writeBpmReg ( unsigned int  module, 
				   unsigned int  adrs,
				   unsigned int  data );

		bool readBpmReg ( unsigned int  module, 
				  unsigned int  adrs,
				  unsigned int& data );


		void writeReg( csc::UINT32 address,
			       csc::UINT32 data,
			       double      time = -1 );

		void readReg( csc::UINT32  address,
			      csc::UINT32& data,
			      double       time = 0);



	    private:

		LTXC::Core::InstrumentInfo const *m_pInstInfo;
		LTXC::Core::RegisterBus &  m_dmdBus;

		csc::UINT32                m_module;

		csc::UINT32                m_slot;

		unsigned int               m_versionInfo;

		bool                       m_bpmAccessAble;
	    };

	} // namespace Dibu
    } // namespace Services
} // namespace CSC

#endif // __BPM_I2C_INTERFACE_H__ 

