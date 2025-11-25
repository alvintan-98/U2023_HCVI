#pragma once
//
//**************************************************************
//
//  Workfile:   CSCDibuBaseClass.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2005
//
//--------------------------------------------------------------

#if !defined( __CSCDIBU_BASE_CLASS_H__ )
#define __CSCDIBU_BASE_CLASS_H__




#include "CSCHP34401AMeter.h"

#include "CSCDiagSigGroup.h"

#include "DIBUType.h"
#include "DiagDisplayUtil.h"
#include "CSCAbortTestException.h"


class CTaskBase;

namespace CSC {
    namespace Diag {
	namespace Dibu {

	    struct DisplayStruct {
		double   m_highGB    ;
		double   m_lowGB     ;
		double   m_offsetAdj ;
		double   m_rngError  ;
		int m_fail_cntr ;
		teTestDetail m_TestDetail;
	    };

	    class CSCDibuDiagBaseClass {
	    public:
		    CSCDibuDiagBaseClass( CTaskBase* dcInterface );

		    virtual ~CSCDibuDiagBaseClass(  );

		    virtual int runTest(void) = 0;

	     //----------------------------------------------
	     //
	    protected:
		    void init(int slot);

		    void initDibu ( );

		    bool createDmmObject ( ) ;

		    CSCMessageDriverInterface*  getMsgIf ( ) { return  m_MsgIF; }

		    csc::UINT32 signalIdFor ( int signal ) {
			return m_cscSigGroup->signalIdFor(signal, m_currentSlot);
		    }

		    teDcState reportAtestResult ( bool testPassed );

		    bool displayOneCompareResult ( unsigned long long    expectedValue,
						   unsigned long long    readValue,
						   csc::UINT32           address = 0xFFFFFFFF,
						   bool                  reportResult = true,
						   unsigned long long    mask = 0xFFFFFFFFFFFFFFFFULL );


			bool displayOneCompareResultOSI (
							 int				 test_id,
							 int				 slot,
							 int				 chan,
                             const string& 		 comm,
							 unsigned long long  expectedValue,
						     unsigned long long  readValue,
						     csc::UINT32         adrs = 0xFFFFFFFF,
						     unsigned long long  mask = 0xFFFFFFFFFFFFFFFFULL );

		    bool displayOneCompareResult(  const std::string& regName,
						   const std::string& unit,
						   DisplayStruct&     displayStruct,
						   double             expectData,
						   double             actualData,
						   int&               hdrflag,
						   int                limitFlag = DISP_LIMIT_FLAG );

		    void displayOneCompareResult ( bool&              compareOk,
						   const std::string& dataName,
						   unsigned int       expectedValue,
						   unsigned int       readValue,
						   unsigned int       adrs,
						   unsigned int       mask,
						   bool               reportResult = true);


		    bool isThmbPresent ( ) { return m_THConfig->isThmbPresent ( ); }

		    bool isStarBP ( ) { return m_THConfig->isStarBPM ( ); }

	     //----------------------------------------------
	     //
	    private:
		    CSCDibuDiagBaseClass( );

		    void initAllInstruments ( );

	     //----------------------------------------------
	     //
	    protected:
	            CSC::Services::Dibu::DIBUType*       m_DIBUType;

		    CSC::Services::Dibu::DIBUCardImp*    m_DIBUCardImp;

		    CSC::Services::Dibu::DIBUCardImp*    m_slot9Dibu;

	            CSCHP34401AMeter*                    m_dvm;

		    CSCTHConfigMap*                      m_THConfig;

		    std::stringstream                    m_strStrm;

		    int                                  m_currentSlot;

		    teDcState                            m_userResponse;

		    CSC::Diag::DiagDisplayUtil*         m_diagDisplayUtil;

		    int                                 m_hdrDisplayedFlag;


	     //----------------------------------------------
	     //
	    private:
		    CSCRM_ServicesResMapInterfaceImpl*   m_ResMapIfImpl;

		    CSCRM_ServicesResMapInterface*       m_ResMap;

		    CSCInstrumentManager*                m_IManager;

		    CSCMessageDriverInterface*           m_MsgIF;

		    CSC::Diag::CSCDiagSigGroup*         m_cscSigGroup;

	    };

	} // name space Dibu
    } // name space Diag
} // namespace CSC


#endif // __CSCDIBU_BASE_CLASS_H__
