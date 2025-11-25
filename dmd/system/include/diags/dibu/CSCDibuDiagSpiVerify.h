#pragma once
//
//**************************************************************
//
//  Workfile:   CSCDibuDiagSpiVerify.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2005
//
//--------------------------------------------------------------

#if !defined( __CSCDIBU_DIAG_VERIFY_BPM_CLASS_H__ )
#define __CSCDIBU_DIAG_VERIFY_BPM_CLASS_H__ 



#include "CSCDibuDiagBaseClass.h"
#include "system/include/diags/common/RegisterDescriptor.h"

class CTaskBase;
 
namespace CSC {
    namespace Diag { 
	namespace Dibu {

	    const unsigned int c_NoPageReg = 0xFFFF;

	    class RegDescriptorWithDefault : public RegisterDescriptor {
	    public:
		RegDescriptorWithDefault ( const char* sName,
					   unsigned int iAddress, 
					   unsigned int iMask,
					   unsigned int iSize,
					   unsigned int defaultValue,
					   unsigned int startBit,
					   unsigned int writeEnable,
					   unsigned int numberOfElements,
					   unsigned int pageRegister = c_NoPageReg) 
		    : RegisterDescriptor ( sName, iAddress, iMask, iSize ),
		    m_startBit ( startBit ),
		    m_writeEnable ( writeEnable ),
		    m_numberOfElements ( numberOfElements ),
		    m_pageRegister ( pageRegister )
		    { }

		unsigned int m_startBit;
		unsigned int m_writeEnable;
		unsigned int m_numberOfElements;
		unsigned int m_pageRegister;
	    };

	    class CSCDibuDiagSpiVerify : CSCDibuDiagBaseClass {

	    public:
		CSCDibuDiagSpiVerify(int slot, CTaskBase *dcInterface);

		virtual ~CSCDibuDiagSpiVerify ( );

		int  runTest( );

	    private:
		CSCDibuDiagSpiVerify ( );

		CSCDibuDiagSpiVerify ( CSCDibuDiagSpiVerify& );

		CSCDibuDiagSpiVerify& operator== ( CSCDibuDiagSpiVerify& );

		void setupRegisterMasks ( );

		void initForAtestRun ( );

		void cleanup ( );

		void reportTestStatus ( const std::string& testName,
					bool oneTestPassed,
					bool& overAlltestPassed );

		void checkBpmRegisters ( bool& overAlltestPassed );

		void checkDmcRegisters ( bool& overAlltestPassed );

		void checkThmbRegisters ( bool& overAlltestPassed );

		void checkRegisterWalkOneZero ( bool&                    testPassed,
						unsigned int              module,
						unsigned int              address,
						RegDescriptorWithDefault& reg );


		void checkRegister ( bool&                     testPassed,
				     unsigned int              module,
				     RegDescriptorWithDefault& reg );

		CSC::Services::BPMSpiInterfaceImp* bpmSpiInterface ( );
		
		private :
		    
		    CSC::Services::BPMSpiInterfaceImp* m_spiInterface;

	    };

	    class CSCDibuDiagSpiVerifyWrapper : public CTaskBase {
	    public:
		CSCDibuDiagSpiVerifyWrapper ( );
		virtual ~CSCDibuDiagSpiVerifyWrapper( );

		virtual void registerTask();

		virtual int runTask();
	    };

	} // Dibu

    } // Diag

} // CSC

#endif // __CSCDIBU_DIAG_VERIFY_BPM_CLASS_H__ 
