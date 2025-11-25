//-----------------------------------------------------------------------------
// configPhxSysLIB.cpp
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "loadboard/LoadBoard.h"
#include "SDUGlobals.h"

#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/hwaccess/HwStatus.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "registers/CPIN_ONLY.h"
#include "registers/PHX_XADAPTER.h"
#include "registers/PHX_DADAPTER.h"
#include "registers/MultiWave.h"
#include "registers/VIS16.h"
#include "registers/DPIN96.h"
#include "registers/HDVI.h"
#include "registers/DPS16.h"

// To be able to print SimRegtable structure.
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"

#include <vector>

#define DEBUG 1

using namespace LTXC;

namespace {

    char *dataSeqForceSim(getenv("DATA_SEQ_FORCE_SIM"));
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    bool isSim() {
	static bool isSim = dvrMgr->isSimulator();

	if(dataSeqForceSim != NULL) {
	    if (strcmp(dataSeqForceSim, "true") == 0)
		isSim = true;
	    else if (strcmp(dataSeqForceSim, "false") == 0)
		isSim = false;
	    else {
		std::cout << "Warning: Unexpected environment variable for DATA_SEQ_FORCE_SIM: " << dataSeqForceSim 
			  << " .Setting sim to true" << std::endl;
		isSim = true;
	    }
	}
	return isSim;
    }

    //------------------------------------------------
    // DataSeqCoordinator tests
    //------------------------------------------------
    Core::Resource allSystemResources("AllSystemResources");

    unsigned int wrConstVal0 = 0x010; // fixed values written at beginning of every test
    unsigned int wrConstVal1 = 0x020;

    unsigned int wrValBase0 = 0x120; // base of unique values written during a test
    unsigned int wrValBase1 = 0x340;
    unsigned int wrValBase2 = 0x560;
    unsigned int wrValBase3 = 0x780;

    unsigned int wrValInc   = 0x4; // increment value to create unique values per test

    // Each test requires 2 independent registers
    // with register specific conversion function.
    struct Test
    {
	unsigned int regBusIndex;

	bool autoInc0; // true=register auto-increments after each read
	unsigned int reg0;
	unsigned int (*convertExpected0)(unsigned int expected);

	bool autoInc1;
	unsigned int reg1;
	unsigned int (*convertExpected1)(unsigned int expected);

	void display(int test, string &instStr)
	{
	    std::cout << "Test::display(test = " << test 
		      << ", instStr = " << instStr 
		      << "): regBusIndex " << regBusIndex << std::endl;

	    std::cout << "  autoInc0 " << autoInc0 << std::endl;
	    std::cout << "  reg0 0x" << std::setfill ('0') 
		      << std::setw(8) << std::hex << reg0 
		      << std::dec << std::endl;

	    std::cout << "  autoInc1 " << autoInc1 << std::endl;
	    std::cout << "  reg1 0x" << std::setfill ('0') 
		      << std::setw(8) << std::hex 
		      << reg1 << std::dec << std::endl;
	}
    };

    unsigned int defaultConvertExpected(unsigned int expected) 
    {
	return expected;
    }

    unsigned int multiwaveConvertExpected(unsigned int expected) 
    {
	unsigned int converted(expected);
	converted = ~expected;
	return converted;
    }

    unsigned int vis16ConvertExpected0(unsigned int expected) 
    {
	unsigned int converted(expected);
	converted = ~expected;
	converted = converted & 0xffff;
	return converted;
    }

    unsigned int vis16ConvertExpected1(unsigned int expected) 
    {
	unsigned int converted(expected);
	converted = ~expected;
	return converted;
    }

    // These must be safe to write/read on real hardware
    const int MAX_NUM_TESTS = 3;
    Test SequencerTests[MAX_NUM_TESTS];

    //------------------------------------------------
    // Identify registers and conversions by instrument
    int NUM_TESTS = 0;
    void initSequencerRegisters(string &instStr)
    {
	if (instStr.substr(0,9) == "PHX_THCTL") {
	    NUM_TESTS = 1; // FIXME extend test cases to 2 regBusIndices on same instrument when hw capability is available
#if 1
	    SequencerTests[0].regBusIndex = 1;
	    SequencerTests[0].autoInc0 = true;
	    SequencerTests[0].reg0 = CPIN_ONLY::SEG1::CPIN::SEG_DIAG;
	    SequencerTests[0].convertExpected0 = defaultConvertExpected;
	    SequencerTests[0].autoInc1 = false;
	    SequencerTests[0].reg1 = CPIN_ONLY::SEG1::CPIN::JTAG_RD0;
	    SequencerTests[0].convertExpected1 = defaultConvertExpected;
#else
	    SequencerTests[0].regBusIndex = 2;
	    SequencerTests[0].autoInc0 = true;
	    SequencerTests[0].reg0 = CPIN_ONLY::SEG2::CPIN::SEG_DIAG;
	    SequencerTests[0].convertExpected0 = defaultConvertExpected;
	    SequencerTests[0].autoInc1 = false;
	    SequencerTests[0].reg1 = CPIN_ONLY::SEG2::CPIN::JTAG_RD0;
	    SequencerTests[0].convertExpected1 = defaultConvertExpected;
#endif
#if DEBUG
	    SequencerTests[0].display(0, instStr);
#endif
	}
	else if (instStr == "PHX_SDU") {
	    NUM_TESTS = 1; // FIXME extend test cases to 2 regBusIndices on same instrument when hw capability is available
#if 1
	    SequencerTests[0].regBusIndex = 1;
	    SequencerTests[0].autoInc0 = true;
	    SequencerTests[0].reg0 = CPIN_ONLY::SEG1::CPIN::SEG_DIAG;
	    SequencerTests[0].convertExpected0 = defaultConvertExpected;
	    SequencerTests[0].autoInc1 = false;
	    SequencerTests[0].reg1 = CPIN_ONLY::SEG1::CPIN::JTAG_RD0;
	    SequencerTests[0].convertExpected1 = defaultConvertExpected;
#else
	    SequencerTests[0].regBusIndex = 2;
	    SequencerTests[0].autoInc0 = true;
	    SequencerTests[0].reg0 = CPIN_ONLY::SEG2::CPIN::SEG_DIAG;
	    SequencerTests[0].convertExpected0 = defaultConvertExpected;
	    SequencerTests[0].autoInc1 = false;
	    SequencerTests[0].reg1 = CPIN_ONLY::SEG2::CPIN::JTAG_RD0;
	    SequencerTests[0].convertExpected1 = defaultConvertExpected;
#endif
#if DEBUG
	    SequencerTests[0].display(0, instStr);
#endif
	}
	else if (instStr == "PHX_MULTIWAVE") {
	    NUM_TESTS = 2;
	    SequencerTests[0].regBusIndex = 1;
	    SequencerTests[0].autoInc0 = true;
	    SequencerTests[0].reg0 = PHX_DADAPTER::SEG1::CPID::SEG_DIAG;
	    SequencerTests[0].convertExpected0 = defaultConvertExpected;
	    SequencerTests[0].autoInc1 = false;
	    SequencerTests[0].reg1 = PHX_DADAPTER::SEG1::CPID::JTAG_RD0;
	    SequencerTests[0].convertExpected1 = defaultConvertExpected;

	    SequencerTests[1].regBusIndex = 2;
	    SequencerTests[1].autoInc0 = false;
	    SequencerTests[1].reg0 = PHX_MULTIWAVE::DMD::MW_IC::IC_REG_TEST;
	    SequencerTests[1].convertExpected0 = multiwaveConvertExpected;
	    SequencerTests[1].autoInc1 = false;
	    SequencerTests[1].reg1 = PHX_MULTIWAVE::DMD::MW_BI::BI_REG_TEST;
	    SequencerTests[1].convertExpected1 = multiwaveConvertExpected;
#if DEBUG
	    SequencerTests[0].display(0, instStr);
	    SequencerTests[1].display(1, instStr);
#endif
	}
	else if (instStr == "PHX_VIS16") {
	    NUM_TESTS = 2;
	    SequencerTests[0].regBusIndex = 1;
	    SequencerTests[0].autoInc0 = true;
	    SequencerTests[0].reg0 = PHX_DADAPTER::SEG1::CPID::SEG_DIAG;
	    SequencerTests[0].convertExpected0 = defaultConvertExpected;
	    SequencerTests[0].autoInc1 = false;
	    SequencerTests[0].reg1 = PHX_DADAPTER::SEG1::CPID::JTAG_RD0;
	    SequencerTests[0].convertExpected1 = defaultConvertExpected;

	    SequencerTests[1].regBusIndex = 2;
	    SequencerTests[1].autoInc0 = false;
	    SequencerTests[1].reg0 = PHX_VIS16::DMD::VIS16_LS::LS_REG_TEST;
	    SequencerTests[1].convertExpected0 = vis16ConvertExpected0;
	    SequencerTests[1].autoInc1 = false;
	    SequencerTests[1].reg1 = PHX_VIS16::DMD::VIS16_BI::BI_REG_TEST;
	    SequencerTests[1].convertExpected1 = vis16ConvertExpected1;
#if DEBUG
	    SequencerTests[0].display(0, instStr);
	    SequencerTests[1].display(1, instStr);
#endif
	}
	else if (instStr == "PHX_DD1096") {
	    NUM_TESTS = 2;
	    SequencerTests[0].regBusIndex = 1;
	    SequencerTests[0].autoInc0 = true;
	    SequencerTests[0].reg0 = PHX_DADAPTER::SEG1::CPID::SEG_DIAG;
	    SequencerTests[0].convertExpected0 = defaultConvertExpected;
	    SequencerTests[0].autoInc1 = false;
	    SequencerTests[0].reg1 = PHX_DADAPTER::SEG1::CPID::JTAG_RD0;
	    SequencerTests[0].convertExpected1 = defaultConvertExpected;

	    SequencerTests[1].regBusIndex = 2;
	    SequencerTests[1].autoInc0 = false;
	    SequencerTests[1].reg0 = PHX_DPIN96::DMD::DPIN96_VMC::VMC_TEST_REG_0;
	    SequencerTests[1].convertExpected0 = defaultConvertExpected;
	    SequencerTests[1].autoInc1 = false;
	    SequencerTests[1].reg1 = PHX_DPIN96::DMD::DPIN96_VMC::VMC_TEST_REG_1;
	    SequencerTests[1].convertExpected1 = defaultConvertExpected;
#if DEBUG
	    SequencerTests[0].display(0, instStr);
	    SequencerTests[1].display(1, instStr);
#endif
	}
	else if (instStr == "PHX_HDVI") {
	    NUM_TESTS = 1; // FIXME
	    SequencerTests[0].regBusIndex = 1;
	    SequencerTests[0].autoInc0 = true;
	    SequencerTests[0].reg0 = PHX_DADAPTER::SEG1::CPID::SEG_DIAG;
	    SequencerTests[0].convertExpected0 = defaultConvertExpected;
	    SequencerTests[0].autoInc1 = false;
	    SequencerTests[0].reg1 = PHX_DADAPTER::SEG1::CPID::JTAG_RD0;
	    SequencerTests[0].convertExpected1 = defaultConvertExpected;

	    SequencerTests[1].regBusIndex = 2;
	    SequencerTests[1].autoInc0 = false; // FIXME
	    SequencerTests[1].reg0 = 0; // FIXME
	    SequencerTests[1].convertExpected0 = defaultConvertExpected; // FIXME
	    SequencerTests[1].autoInc1 = false; // FIXME
	    SequencerTests[1].reg1 = 0; // FIXME
	    SequencerTests[1].convertExpected1 = defaultConvertExpected; // FIXME
#if DEBUG
	    SequencerTests[0].display(0, instStr);
	    // FIXME SequencerTests[1].display(1, instStr);
#endif
	}
	else if (instStr == "PHX_DPS16") {
	    NUM_TESTS = 1; // FIXME
	    SequencerTests[0].regBusIndex = 1;
	    SequencerTests[0].autoInc0 = true;
	    SequencerTests[0].reg0 = PHX_DADAPTER::SEG1::CPID::SEG_DIAG;
	    SequencerTests[0].convertExpected0 = defaultConvertExpected;
	    SequencerTests[0].autoInc1 = false;
	    SequencerTests[0].reg1 = PHX_DADAPTER::SEG1::CPID::JTAG_RD0;
	    SequencerTests[0].convertExpected1 = defaultConvertExpected;

	    SequencerTests[1].regBusIndex = 2;
	    SequencerTests[1].autoInc0 = false; // FIXME
	    SequencerTests[1].reg0 = 0; // FIXME
	    SequencerTests[1].convertExpected0 = defaultConvertExpected; // FIXME
	    SequencerTests[1].autoInc1 = false; // FIXME
	    SequencerTests[1].reg1 = 0; // FIXME
	    SequencerTests[1].convertExpected1 = defaultConvertExpected; // FIXME
#if DEBUG
	    SequencerTests[0].display(0, instStr);
	    // FIXME SequencerTests[1].display(1, instStr);
#endif
	}
	// FIXME Add other instruments
	else
	    NUM_TESTS = 0; // bypass other instruments
    }

    //------------------------------------------------
    Core::Instrument& initSequencerTests(LTXC::Core::HWContext &hwc)
    {
	const LTXC::Core::Resource &rsrc(hwc.getResource());
	Core::Instrument &instrument(rsrc.getInstrument());
	string instStr = instrument.getName();
#if DEBUG
	std::cout << "initSequencerTests instStr: " << instStr 
		  << " " << instrument.getInstrInfo().getPathName() << std::endl;
#endif
	initSequencerRegisters(instStr);
	return instrument;
    }

    //------------------------------------------------
    // globals used by all tests
    int regBusIndex(0);

    bool autoInc0(true);
    unsigned int wrAdd0(0);
    unsigned int (*convertExpected0)(unsigned int expected) = NULL;

    bool autoInc1(true);
    unsigned int wrAdd1(0);
    unsigned int (*convertExpected1)(unsigned int expected) = NULL;

    //------------------------------------------------
    void displayResults(int testNum, const char *testName, unsigned int write, unsigned int read)
    {
	std::cout << "Test num = " << std::setfill ('0') << std::setw(2) << testNum
		  << " test name = " << testName
		  << " write = 0x" << std::setfill ('0') << std::setw(8) << std::hex << write
		  << " read  = 0x" << std::setfill ('0') << std::setw(8) << std::hex << read
		  << std::dec << std::endl; 
    }
}

//----------------------------------------------------------------------------
TEST(DataSeqCoordinator1)
{
    if(isSim())
	return;

    cout << "Running TestDataSeqCoordinator1" << endl;

    int numDataSeqTests(0);
    int wrValOffset(0); // Create unique write values for each test

    std::vector<unsigned int> wrVal0Vector;
    std::vector<unsigned int> wrVal1Vector;

    std::vector<unsigned int> rdVal0Vector; rdVal0Vector.resize(80); // max = 40 slots x 2 regBusIndices
    std::vector<unsigned int> rdVal1Vector; rdVal1Vector.resize(80);

    std::vector<unsigned int> wrConstVal0Vector;
    std::vector<unsigned int> wrConstVal1Vector;

    std::vector<unsigned int> rdConstVal0Vector; rdConstVal0Vector.resize(80);
    std::vector<unsigned int> rdConstVal1Vector; rdConstVal1Vector.resize(80);

    std::string dataSeqName(""); // unnamed sequence
    int dataSeqUsTimeoutHw  ( 524287); // used for hw timeouts.     max = 524287 usec
    int dataSeqUsTimeoutDone(2000000); // used for processing done. max = 120 sec

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher resourecPusherAll(hwc, allSystemResources);
    Core::DataSeqCoordinator dataSeqCoord(dataSeqName, dataSeqUsTimeoutHw);
    {
	Core::HWContext::RegisterPusher registerPusher(hwc, dataSeqCoord);
	for (Core::SlotRsrcIter rItr(allSystemResources); !rItr.atEnd(); ++rItr) {
	    Core::HWContext::ResourcePusher resourcePusherSlot(hwc, *rItr);
	    Core::Instrument &instrument = initSequencerTests(hwc);	
	    for (int test=0; test < NUM_TESTS; ++test, wrValOffset+=wrValInc) {

		// Setup test specific variables.
		regBusIndex 	 = SequencerTests[test].regBusIndex;

		autoInc0         = SequencerTests[test].autoInc0;
		wrAdd0 	         = SequencerTests[test].reg0;
		convertExpected0 = SequencerTests[test].convertExpected0;

		autoInc1         = SequencerTests[test].autoInc1;
		wrAdd1           = SequencerTests[test].reg1;
		convertExpected1 = SequencerTests[test].convertExpected1;

		unsigned int wrVal0 = wrValBase0 + wrValOffset;
		unsigned int wrVal1 = wrValBase1 + wrValOffset;

		wrVal0Vector.push_back(convertExpected0(wrVal0));
		wrVal1Vector.push_back(convertExpected1(wrVal1));

		rdVal0Vector[numDataSeqTests]=0;
		rdVal1Vector[numDataSeqTests]=0;

		wrConstVal0Vector.push_back(convertExpected0(wrConstVal0));
		wrConstVal1Vector.push_back(convertExpected1(wrConstVal1));

		rdConstVal0Vector[numDataSeqTests]=0;
		rdConstVal1Vector[numDataSeqTests]=0;

		// Setup DataSequencer for this test
		Core::RegisterBus &registerBus = instrument.getRegisterBus(regBusIndex);
		dataSeqCoord.setRegisterBus(registerBus);
		dataSeqCoord.initPostRead();

		// Record commands
		dataSeqCoord.write   (wrAdd0, wrConstVal0);
		dataSeqCoord.write   (wrAdd1, wrConstVal1);
		dataSeqCoord.postRead(wrAdd0, rdConstVal0Vector[numDataSeqTests]);
		dataSeqCoord.postRead(wrAdd1, rdConstVal1Vector[numDataSeqTests]);

		dataSeqCoord.addSync(); // All DataSequencers will stop and wait until all are ready

		dataSeqCoord.write   (wrAdd0, wrVal0);
		dataSeqCoord.write   (wrAdd1, wrVal1);
		dataSeqCoord.postRead(wrAdd0, rdVal0Vector[numDataSeqTests]);
		dataSeqCoord.postRead(wrAdd1, rdVal1Vector[numDataSeqTests]);

		// Test fails if we are not coordinating at least 2 regBusIndices
		numDataSeqTests++;

	    } // end for test
	} // end for slot
    } // pop DataSeqCoordinator from RegisterPusher

    dataSeqCoord.closeRecording(hwc);
    dataSeqCoord.loadSequence(hwc);
    Core::HwStatus::TagPtr activeTag = dataSeqCoord.startSequence(hwc);
    Core::HwStatus::TagPtr doneTag = dataSeqCoord.getSequenceDone(hwc, dataSeqUsTimeoutDone);
    dataSeqCoord.processResults(hwc);

#if DEBUG
    dataSeqCoord.display();
#endif

    CHECK(activeTag.get()->isDone()  == true);
    CHECK(doneTag.get()->isDone()    == true);
    CHECK(dataSeqCoord.isProcessed() == true);

    CHECK(numDataSeqTests >= 2); // variable number on a tester but min of 2 required

    //---------------------------------------------------
    if(numDataSeqTests >= 2) {

	for(int i=0; i<numDataSeqTests; ++i) {
#if DEBUG
	    displayResults(i, "ConstVal0", wrConstVal0Vector[i], rdConstVal0Vector[i]);
	    displayResults(i, "ConstVal1", wrConstVal1Vector[i], rdConstVal1Vector[i]);
	    displayResults(i, "Val0     ", wrVal0Vector[i], rdVal0Vector[i]);
	    displayResults(i, "Val1     ", wrVal1Vector[i], rdVal1Vector[i]);
	    cout << endl;
#endif
	    CHECK_EQUAL(wrConstVal0Vector[i], rdConstVal0Vector[i]);
	    CHECK_EQUAL(wrConstVal1Vector[i], rdConstVal1Vector[i]);
	    CHECK_EQUAL(wrVal0Vector[i], rdVal0Vector[i]);
	    CHECK_EQUAL(wrVal1Vector[i], rdVal1Vector[i]);
	}
    }
}

//----------------------------------------------------------------------------
