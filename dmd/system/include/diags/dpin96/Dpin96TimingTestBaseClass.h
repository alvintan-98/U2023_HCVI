#pragma once
#if !defined( __DPIN96_TIMING_BASE_CLASS_H__ )
#define __DPIN96_TIMING_BASE_CLASS_H__

#include <string>
#include <vector>
#include <algorithm>

#include "cstring"
#include "stdlib.h"
#include "iostream"
#include "fstream"
#include "unistd.h"
#include "CSCRM_ServicesResMapInterfaceImpl.h"
#include "map"
#include "CDiagController.h"
#include "vector"
#include<iostream>
#include <sstream>

#include <sstream>                      // ostream
#include <iosfwd>                       // stream classes
#include <iomanip>                      // stream manipulators
#include <fstream>                      // ofstream, ifsream

#include "DPIN96Type.h"
#include <iostream>
#include <map>
#include <set>
#include "CSCDiagSigGroup.h"
#include <time.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/time.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include "DIBUCardImp.h"


#include "testerbus/eventbus/EventFolder.h"

namespace CSC {
    namespace Diag {

	class Dpin96TimingTestBaseClass // : public  CSCDiagBaseClass
	    {
	    public:
		Dpin96TimingTestBaseClass(unsigned int slot);

		~Dpin96TimingTestBaseClass ( );

		unsigned int numberOfSignales ( ) { return m_numberOfSignals; }

		unsigned int numberOfInstruments ( ) { return m_allDpin96CardImps.size( ); }


		bool validOneChnlSignalNumber ( unsigned int signalNumber ) {
		    return signalNumber < numberOfSignales ( );
		}

		bool validSignalGroupNumber ( unsigned int signalNumber ) {
		    return std::find (c_validGroupSignalNumbers.begin ( ),
			c_validGroupSignalNumbers.end ( ) , signalNumber )
			!= c_validGroupSignalNumbers.end ( );
		}

		bool validSignalNumber ( unsigned int signalNumber ) {
		    return validOneChnlSignalNumber ( signalNumber ) ||
			validSignalGroupNumber ( signalNumber );
		}

		csc::UINT32 signalIdFor ( unsigned int signalNumber ) {
		    return m_cscSigGroup->signalIdFor ( signalNumber );
		}

		CSCDPIN96CardImp* dpinCardImpForSigId ( unsigned int signalId );

		CSCDPIN96CardImp* dpinCardImpForSignal ( unsigned int signalNumber ) ;

		unsigned int slotNumberForSignal ( unsigned int signalNumber );

		void loadPateDataByPin ( unsigned int pinNum, unsigned int pateOffset, unsigned int pateData);
		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
    private:
		void selectUtilityChnlToTestPoint ( unsigned int utilSignal,
						    unsigned int testPoint);
    public:

		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		void setVenusToPatternDriveMode ( unsigned int signalNumber );

		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		void setPeriod( unsigned int signalNumber,
				unsigned int offset,
				unsigned int periodInPecoSecond );

		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		void setTset(unsigned int signalNumber,
			     unsigned int offset,
			     unsigned int t0TimeInPecoSecond,
			     unsigned int t1TimeInPecoSecond,
			     unsigned int t2TimeInPecoSecond,
			     unsigned int t3TimeInPecoSecond );

		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		void setTset( unsigned int signalNumber,
			      unsigned int offset,
			      double        period,
			      double        t0TimeInSecond,
			      double        t1TimeInSecond,
			      double        t2TimeInSecond,
			      double        t3TimeInSecond );

		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		void setFset(unsigned int signalNumber,
			     unsigned int offset,
			     unsigned int fset0,
			     unsigned int fset1,
			     unsigned int fset2,
			     unsigned int fset3);
		//
		//--------------------------------------------------------------
		//
		// Name setUtilityTsetFsetTpt
		//
		// Discription
                // sets tset zero and fset zero for utility channel zero
                // and routs its output to the scope test point pin where
                // load boards are looking for it.
		//
		// args
		// ts: array of four Tset values in picoseconds.
                // fs: array of four formats
		//
		//--------------------------------------------------------------
		//
                void setUtilityTsetFsetTpt (unsigned int ts[], unsigned int fs[], CSCDPIN96CardImp &utImp);
		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		void setLevels( unsigned int signalNumber,
				double       range,
				double       vih,
				double       vil );


		//vi is for both VIH and VIL
		void levelsInit( double range, double vi );

		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		int setupUram( unsigned int              signalNumber,
			       unsigned int              uramaddr,
			       std::vector<std::string>& instructions);

		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		void loadUram ( unsigned int         signalNumber,
				unsigned int         uramaddr,
				const OmniUramImage& omniUramImage);

		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		void setOmniStartAddress ( unsigned int       signalNumber,
					   unsigned int  uramaddr );

		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		void setVectorMemoryStartAddress ( unsigned int signalNumber,
						   unsigned int startAddress );


		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		void startOmniPatternRun ( unsigned int startAddress );

		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		void stopOmniPatternRun ( );

		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		void writeDpinRegs ( unsigned int page,
				     unsigned int adrs,
				     unsigned int data );

		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		unsigned int readDpinReg ( unsigned int  page,
					   unsigned int  signalNumber,
					   unsigned int  regAdrs );

		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
        void selectSignalToDts ( unsigned int signalNumber );
        //
		// void setStartBitAndNoOfBits ( unsigned int signalNumber, unsigned int numberOfbitsPerBrd );
        //
		// void connectSignalforDriveDeskew( unsigned int signalNumber );
        //
		// void connectSignalforVernierCal( unsigned int signalNumber );
        //
		// void connectSignalforCompareDeskew ( unsigned int signalNumber );
        //
		// void connectSignalToSignalPlus16 ( unsigned int signalNumber );
        //
		// void connectSignalForTDR ( unsigned int signalNumber );
        //
		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		void clearCbitsForSignal ( unsigned int signalNumber );

		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		void turnOnLbSupply
            (int module, CSC::Services::Dibu::eDibuPowerSupply  ePowerSupply,
			CSC::DMD::CSCSupplyMode      supplyMode );

		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		void turnOffLbSupply
            (int module, CSC::Services::Dibu::eDibuPowerSupply ePowerSupply );

		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		CSC::Services::Dibu::DIBUCardImp* getSlot9Dibu ( ) { return  m_slot9Dibu; }

		//
		//--------------------------------------------------------------
		//
		// Name
		//
		// Discription
		//
		// args
		//
		//
		//--------------------------------------------------------------
		//
		unsigned int getSignalsAfailCnt ( unsigned int  signalNumber )  {
		    return getSignalsFailCnt ( signalNumber, A_TG_FP_FC_A );
		}

		unsigned int getSignalsBfailCnt ( unsigned int  signalNumber )   {
		    return getSignalsFailCnt ( signalNumber, A_TG_FP_FC_B );
		}

		unsigned int getSignalsFailCnt ( unsigned int  signalNumber,
						 unsigned int  regAdrs );
		void setVTTMode ( unsigned int signalNumber );

		void setHIZMode ( unsigned int signalNumber );
		//------------------------------------------------------------
		//

	    private:
		void createSgnalGroup ( bool initInstrument = true );

		void setupValidGroupSignalNumbers  ( );

		void setupSigUtilVpmapInOmni ( );

		void enableUtiltyChannelsTgs ( );

		void loadCalValues ( );

		void loadAcCalibration (CSCDpin96CompCalMode mode = CSCDpin96CompCalTerm2 );

		void initializeUtilityChannelsCalRAM ( );

		void initializeUtilityChannelsVernCalRAM ( );

		unsigned int toPicoSecond ( double time ) { return static_cast<unsigned int>(time * 1e12); }

		void getAllDpin96CardImps (  ) ;

		unsigned int trigCmdStackAdrsRegBaseAdrs ( unsigned int  triggerNumber );

		unsigned int trigCmdStackDataRegBaseAdrs ( unsigned int  triggerNumber );

		void setOmniPatternStartCmdStack ( );

		void setOmniPatternStopCmdStack ( );

		void preconditionOmniForApatternStart (  unsigned intstartAddress );

		void sendTrigger ( unsigned int triggerNumber );

		void setupDmdEventRouting ( );
		void setupPhxEventRouting ( );
                LTXC::Core::EventFolder *m_evFolder;

		void createSlot9Dibu ( );

		LTXC::Core::InstrumentInfo const * getInstrumentInfo ( CSCDPIN96CardImp* dpin96CardImp );

		void writeGroupId ( unsigned int groupId );

		//------------------------------------------------------------
		//

	    protected:
		CSCDPIN96Type*                    m_dpin96Type;

		CSCDiagSigGroup*                  m_cscSigGroup;

		CSC::Services::Dibu::DIBUCardImp* m_slot9Dibu;

		std::vector<CSCDPIN96CardImp*>    m_allDpin96CardImps;

		CSCDPIN96CardImp*                 m_trigMasterDpinCardImp;

		unsigned int                      m_slot;

		unsigned int                      m_numberOfSignals;

		unsigned int                      m_dibuSlot;

		static std::vector<unsigned int> c_validGroupSignalNumbers;

        unsigned int m_Period;

        void getParams (CTaskBase *tbase);
	    };

    } // namespace Diag
} // namespace CSC

#endif //__DPIN96_TIMING_BASE_CLASS_H__
