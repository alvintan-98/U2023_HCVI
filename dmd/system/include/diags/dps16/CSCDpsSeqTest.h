#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsSeqTest.h $
//
//----------------------------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2003
//
//    Version:    1.0
//
//    Author:     Belayneh Zawde
//
//    Description:
//---------------------------------------------------------------------------------------------------

#ifndef _CSCDPS_SEQ_TEST_H_
#define _CSCDPS_SEQ_TEST_H_


#include "CSCDpsDiagBaseClass.h"

namespace CSC {
    namespace Diag { 
	namespace Dps16 {

	    class CSCDpsSeqTest : public CSC::Diag::Dps16::CSCDpsDiagBaseClass 
		{                                                   
		public:
		    struct SeqInst {
			csc::UINT32   m_adrs;
			std::string   m_nimonic;
			csc::UINT32   m_opcode;
			csc::UINT32   m_argument;
		    };
		    
		    
		    struct DpsSeqInst {
			public :
			DpsSeqInst ( csc::UINT32 adrs,
				     const std::string& nimonic,
				     csc::UINT32 opcode,
				     csc::UINT32 argument )
			    : m_adrs ( adrs ), m_nimonic ( nimonic ),
			     m_opcode ( opcode ), m_argument ( argument )
			{ }
    
			DpsSeqInst ( const SeqInst& rhs )
			    : m_adrs ( rhs.m_adrs ), m_nimonic ( rhs.m_nimonic ),
			     m_opcode ( rhs.m_opcode ), m_argument ( rhs.m_argument )
			{}

			bool operator== ( const DpsSeqInst& rhs ) const {
			    bool equal =  m_adrs == rhs.m_adrs &&
				m_nimonic == rhs.m_nimonic &&
				m_opcode  == rhs.m_opcode ;
			    if ( !equal ) {
				std::cout << "Not equal " << std::endl;
			    }
			    return equal;
			}


			void print (  ) {
			    std::cout << std::hex << std::showbase 
				      << std::setw( 8 )  << m_adrs
				      << std::setw( 16 ) << m_nimonic
				      << std::setw( 11 ) << m_opcode
				      << std::setw( 11 ) << m_argument
				      << std::dec << std::noshowbase << std::endl;
			}

			public:
			csc::UINT32   m_adrs;
			std::string   m_nimonic;
			csc::UINT32   m_opcode;
			csc::UINT32   m_argument;
    
			private:
			DpsSeqInst ( );
		    };

		public:
		    typedef std::vector<double>* ptrDoubleVec;

		    CSCDpsSeqTest( const std::string &configuration,
				   int                slot,
				   CTaskBase         *dcInterface = 0 );

		    ~CSCDpsSeqTest();

		    teDiagResult  runTest();

		protected:

		    void initForAtestRun ( );

		private:

		    void runTest1 ( );
		    
		    int loadToSeqAllCommands ( );

		    int loadToSeqVforce3V ( );

		    int loadToSeqVforce4V ( );

		    bool checkBadInstructionLoad ( );

		    bool force1VandCheckLevel ( );

		    void measureVoltage ( double vForce,
					  dps16::MeasSource msrSource,
					  std::vector<double>& vmeasured );

 		    void displayMeasuredVoltage ( const std::vector<double>& vMeasure );

		    void displayMeasurementSetupHeader (  );

		    void displayMeasurementSetup ( int loc, 
						   int startDpsNum,
						   int endDpsNum );

		    void displaySeqMemory ( );

		    void displaySeqMemoryForCmdHandle (int cmdHandle );

		    int loadSeqCommands ( const dps16::SeqCommands& seqCmds );

		    bool checkAllSeqCommandsLoaded ( );

		    void readSeqMemory ( int m_allCmdsHandle, 
					 std::vector<DpsSeqInst>& loadedSeqCmds );

		private:

		    int m_allCmdsHandle;
		    int m_force3VCmdHandle;
		    int m_force4VCmdHandle;
		    
		private:
		    static const int NUM_OF_SEQ_INST = 32;
		    std::vector<DpsSeqInst> m_allExpectedSeqInstructions;
		    static SeqInst          m_allSeqInst[NUM_OF_SEQ_INST];
		};
	} // name space Dps
    } // name space Diag
} // namespace CSC

#endif //  _CSCDPS_CHARACTERISE_H 
