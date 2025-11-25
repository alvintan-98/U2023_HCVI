#pragma once
//
//*******************************************************************
//
//	CSCVerifyTriggerFromDibu.h
//
//-------------------------------------------------------------------
//
// Copyright (C) 2007 Credence Systems Corporation
//
//_____________________________________________________________________________
//

#if !defined( __CSC_VERIFY_TRIGGER_FROMD_IBU_H__ )
#define __CSC_VERIFY_TRIGGER_FROMD_IBU_H__ 

#include "DPIN96CardImp.h"
#include "DIBUCardImp.h"


#include "DiagDisplayUtil.h"

//_____________________________________________________________________________
//

class CTaskBase;

namespace CSC {
    namespace Diag { 
	namespace Dpin96 {

	    class BackPlaneTriggerManager {
	    public:
		BackPlaneTriggerManager ( CSC::Services::Dibu::DIBUCardImp* dibuCardImp,
					  unsigned int                      dpinSlot );

		virtual ~BackPlaneTriggerManager ( ) { ; }

		virtual void setUpBackPlaneConnectionToTriggerFromDibu ( ) = 0;

		virtual void setUpBackPlaneConnectionToTriggerFromDpin ( ) = 0;

		virtual int numberOfTriggers ( ) = 0;

		BackPlaneTriggerManager ( ) { };

	    protected:


	    protected:
		CSC::Services::Dibu::DIBUCardImp* m_dibuCardImp;
		unsigned int m_dpinSlot;
	    };

	    //_____________________________________________________________________________
	    //

	    class ThmbBackPlaneTriggerManager : public BackPlaneTriggerManager {
		public :
		    ThmbBackPlaneTriggerManager ( CSC::Services::Dibu::DIBUCardImp* dibuCardImp,
						  unsigned int                      dpinSlot );

		~ThmbBackPlaneTriggerManager ( );

		void setUpBackPlaneConnectionToTriggerFromDibu ( );

		void setUpBackPlaneConnectionToTriggerFromDpin ( );

		int numberOfTriggers ( ) { return 10; }

		private :
		    ThmbBackPlaneTriggerManager ( );

		void setUpBackPlaneConnectionCommon(unsigned int trigSrcSlot, unsigned int trigTargetSlot);

	    };

	    //_____________________________________________________________________________
	    //

	    class NoThmbBackPlaneTriggerManager : public BackPlaneTriggerManager {
		public :
		    NoThmbBackPlaneTriggerManager ( CSC::Services::Dibu::DIBUCardImp* dibuCardImp,
						    unsigned int                      dpinSlot );

		~NoThmbBackPlaneTriggerManager ( );

		void setUpBackPlaneConnectionToTriggerFromDibu ( );

		void setUpBackPlaneConnectionToTriggerFromDpin ( );

		int numberOfTriggers ( );

		private :
		    NoThmbBackPlaneTriggerManager ( );
	    };

	    //_____________________________________________________________________________
	    //

	    class BussBackPlaneTriggerManager : public BackPlaneTriggerManager {
	    public:
		    BussBackPlaneTriggerManager ( CSC::Services::Dibu::DIBUCardImp* dibuCardImp,
						  CSC::Services::Dibu::DIBUCardImp* m_other_module_dibuCardImp,
						  unsigned int                      dpinSlot );

		~BussBackPlaneTriggerManager ( );

		void setUpBackPlaneConnectionToTriggerFromDibu ( );

		void setUpBackPlaneConnectionToTriggerFromDpin ( );

		int numberOfTriggers ( );

	    private:
		    BussBackPlaneTriggerManager ( );

	    private:
		    CSC::Services::Dibu::DIBUCardImp* m_other_module_dibuCardImp;
	    };

	    //_____________________________________________________________________________
	    //

	    
	    class TriggerTestCtrl {

	    public:
		TriggerTestCtrl ( CSCDPIN96CardImp*                 dpin96CardImp,
				  CSC::Services::Dibu::DIBUCardImp* dibuCardImp,
				  DiagDisplayUtil*                  diagDisplayUtil,
				  int&                              hdrDisplayedFlag,
				  unsigned int                      testRegAdrs
				  );

		virtual ~TriggerTestCtrl ( );

		unsigned int cmdStackBaseAdrs ( unsigned int triggerNumber );

		unsigned int cmdAdrsOffset ( unsigned int cmdNumber );

		virtual void clearTestRegister ( ) = 0 ;

		virtual void  connectTriggerSource ( unsigned int triggerNumber ) = 0 ;
		
		virtual void armTarget( unsigned int triggerNumber ) = 0;

		virtual bool checkTestRegister ( unsigned int triggerNumber,
                                         unsigned int expectedData,
                                         unsigned int     &testID,
                                         const char       *comment) = 0 ;

		virtual bool didTargetTrigger ( unsigned int triggerNumber,
                                        unsigned int expectedData,
                                        unsigned int     &testID,
                                        const char       *comment) = 0 ;

		virtual void sendTrigger ( unsigned int triggerNumber ) = 0 ;

		virtual void disConnectTriggerSource ( ) = 0 ;


 		virtual void setCommandStack ( unsigned int triggerNumber,
					       unsigned int cmdNumber,
					       unsigned int testData ) = 0;

 		virtual void clearCmdStack ( unsigned int triggerNumber,
					     unsigned int cmdNumber ) = 0;

	    protected:
		void _setCommandStack ( unsigned int triggerNumber,
					unsigned int cmdNumber,
					unsigned int testData,
					unsigned int page,
					unsigned int dataAddress);

	    private:
		TriggerTestCtrl ( );

	    protected:
 		CSCDPIN96CardImp*                 m_dpin96CardImp; 

 		CSC::Services::Dibu::DIBUCardImp* m_dibuCardImp;

 		DiagDisplayUtil*                  m_diagDisplayUtil;

 		int&                              m_hdrDisplayedFlag;
		
 		unsigned int                      m_testRegAdrs;	

	    };

 	    class DibuTriggerSourceCtrl : public TriggerTestCtrl { 

 	    public: 

		DibuTriggerSourceCtrl ( CSCDPIN96CardImp*                 dpin96CardImp,
					CSC::Services::Dibu::DIBUCardImp* dibuCardImp,
					DiagDisplayUtil*                  diagDisplayUtil,
					int&                              hdrDisplayedFlag,
					unsigned int                      testRegAdrs,
					CTaskBase * 					  dcInterface);

 		~DibuTriggerSourceCtrl ( ) {;}


		void clearTestRegister ( );

		void  connectTriggerSource ( unsigned int triggerNumber );
		
		void armTarget( unsigned int triggerNumber );

		bool checkTestRegister ( unsigned int triggerNumber,
                                 unsigned int expectedData,
                                 unsigned int     &testID,
                                 const char       *comment);

		bool didTargetTrigger ( unsigned int triggerNumber,
                                unsigned int expectedData,
                                unsigned int     &testID,
                                const char       *comment);

		void sendTrigger ( unsigned int triggerNumber );

		void disConnectTriggerSource ( );

		void setCommandStack ( unsigned int triggerNumber,
				       unsigned int cmdNumber,
				       unsigned int testData );

 		void clearCmdStack ( unsigned int triggerNumber,
				     unsigned int cmdNumber ); 


	    private:
		DibuTriggerSourceCtrl ( );
		
		CTaskBase * m_dcInterface;
	    };


 	    class Dpin96TriggerSourceCtrl : public TriggerTestCtrl { 

 	    public: 

		Dpin96TriggerSourceCtrl ( CSCDPIN96CardImp*                 dpin96CardImp,
					CSC::Services::Dibu::DIBUCardImp* dibuCardImp,
					DiagDisplayUtil*                  diagDisplayUtil,
					int&                              hdrDisplayedFlag,
					unsigned int                      testRegAdrs,
					CTaskBase * 					  dcInterface);

 		~Dpin96TriggerSourceCtrl ( ) {;}


		void clearTestRegister ( );

		void  connectTriggerSource ( unsigned int triggerNumber );
		
		void armTarget( unsigned int triggerNumber );

		bool checkTestRegister ( unsigned int triggerNumber,
                                 unsigned int expectedData,
                                 unsigned int     &testID,
                                 const char       *comment);

		bool didTargetTrigger ( unsigned int triggerNumber,
                                unsigned int expectedData,
                                unsigned int     &testID,
                                const char       *comment);

		void sendTrigger ( unsigned int triggerNumber );

		void disConnectTriggerSource ( );

		void setCommandStack ( unsigned int triggerNumber,
				       unsigned int cmdNumber,
				       unsigned int testData );

 		void clearCmdStack ( unsigned int triggerNumber,
				     unsigned int cmdNumber ); 


	    private:
		Dpin96TriggerSourceCtrl ( );
		
		CTaskBase * m_dcInterface;

	    };

	    //_____________________________________________________________________________
	    //


	    class CSCVerifyTriggerFromDibu {

	    public:
		CSCVerifyTriggerFromDibu(int slot, CTaskBase *dcInterface);

		~CSCVerifyTriggerFromDibu ( );

		teTaskResult runTest ( );

	    private:
		CSCDPIN96CardImp *createDpin96Instrument(int slot);

		CSC::Services::Dibu::DIBUCardImp *createDibuInstrument(int slot);

		BackPlaneTriggerManager* createBackPlaneTriggerManager ( );


		void cleanup ( );

		bool canRunTest ( );

		void setupTriggerConnectionsToTriggerFromDibu ( );

		void setupTriggerConnectionsToTriggerFromDpin( );

		void testATrigger ( bool&            overAllTestPassed,
                     TriggerTestCtrl* triggerTestCtrl,
                     unsigned int     triggerNumber, 
                     unsigned int     expectedData,
                     unsigned int     &testID,
                     const char       *comment) ;

		void testTriggersCommon ( bool& testPassed, TriggerTestCtrl* triggerTestCtrl,
                                  unsigned int &testID, const char *comment);


		void testTriggersFromDpin96 ( bool& testPassed, unsigned int &testID );

		void testTriggersFromDibu ( bool& testPassed, unsigned int &testID );

	    private:
		int                               m_dpinSlot;

		CSCDPIN96CardImp*                 m_dpin96CardImp;

		CSC::Services::Dibu::DIBUCardImp* m_M0S9dibuCardImp;

		CSC::Services::Dibu::DIBUCardImp* m_other_module_dibuCardImp;

		BackPlaneTriggerManager*          m_backPlaneTriggerManager;

		DiagDisplayUtil*                  m_diagDisplayUtil;

		int                              m_hdrDisplayedFlag;
		
		CTaskBase *						 m_dcInterface;
	    };

	} // namespace Dpin96
    } // namespace Diag
} // namespace CSC

#endif // __CSC_VMC_VEC_INSERT_DELETE_H__
