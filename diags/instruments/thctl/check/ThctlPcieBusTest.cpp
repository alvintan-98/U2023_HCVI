//*************************************************************************************
//*
//*          Confidential and Proprietary.  Copyright 2010 by LTXC,
//*                         Milpitas, California.
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
//*                         All Rights Reserved.
//*
//*    LTXC reserves all rights, title and interest with respect to copying,
//*    modification or the distribution of such software programs and associated
//*    documentation.
//*
//*************************************************************************************
//*
//* Module:  ThctlPcieBusTest.cxx
//*
//* Purpose: Check the connectivity of PCIe bus on THCTL
//*
//* History:
//*          11/02/2010 - Created.
//*
//*************************************************************************************

#include "ThctlPcieBusTest.h"
#include "SYSTEMDiag.h"
#include "XDB/Phoenix/derived/registers/THCTL.h"
#include "TestIDRegistry.h"			// for localRegistry[]

//*****************************************************************************
//*  Start of Bill Fritzsche's code
//*****************************************************************************
#include "cosmlib/unit_test/UnitTest.h"
#include "cap/area/CapArea.h"

#include "core/instrument_generic/generic/Instrument.h"
#include "core/instrument_generic/generic/InstrumentBusSM.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/resource/InstrTypeRsrcIter.h"

#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"

#include <sstream>
#include <fstream>
#include <iomanip>


#define SHOW_STEP_ENABLE		0
#define DISPLAY_MESSAGE_ENABLE	0

using namespace LTXC;
//*****************************************************************************
//*  End of Bill Fritzsche's code
//*****************************************************************************

using namespace DCV;
using namespace UTL; // For Unison data type
using namespace LTXC;
using namespace LTXC::THCTL::SEG2::THC;

const unsigned int	MEM_PIO_TEST 		=	0x01;
const unsigned int	MEM_DMA_TEST 		=	0x02;
const unsigned int	REG_PIO_TEST 		=	0x04;

static unsigned int	sync_sig        	= 0;
static unsigned int	thread_count    	= 0;
static bool			pre_test_done		= false;
static bool			sem					= false;
static int			pio_reg_err_count	= 0;
static int			pio_mem_err_count	= 0;
static int			dma_mem_err_count	= 0;

//*****************************************************************************
//*  Start of Bill Fritzsche's code
//*****************************************************************************
class StartupHarness : public Cosmos::UnitTest
{
public:
	StartupHarness(unsigned int test_select, int slot);
	~StartupHarness() {};
	void Run();
	void Reset();

	void checkBusStatus(const std::string&);

private:
	//bool processInput(int argc, char *argv[]);
	//void printHelp();

	Cosmos::CapArea::Pointer cap;
	bool displayAll;
	bool displayRsrc;
	bool mem_pio_test;
	bool mem_dma_test;
	bool reg_pio_test;
	int  m_slot;

};

class BusSmashExample {
	Cosmos::CapArea::Pointer capRoot;
	bool displayAll;
	bool m_pio_test;
	bool m_dma_test;
	bool r_pio_test;
	int  smash_slot;
public:
	BusSmashExample(bool dAll, int slot, bool mem_pio_test, bool mem_dma_test, bool reg_pio_test):
		capRoot(Cosmos::CapArea::rootArea("")), displayAll(dAll), m_pio_test(mem_pio_test),
		m_dma_test(mem_dma_test), r_pio_test(reg_pio_test), smash_slot(slot) {}
	~BusSmashExample() {}

	void checkBusStatus(const std::string &name);
	void Run_RegTest(const std::string &rsrcName);
	void Run_HydTest(const std::string &rsrcName, const std::string &hydName, int testSize);

private:
};

//----------------------------------------------------------------------------------
StartupHarness::StartupHarness(unsigned int test_select, int slot):
	displayAll(0), displayRsrc(0)
{

	if      (test_select & MEM_PIO_TEST)	mem_pio_test = true;
	else if (test_select & MEM_DMA_TEST)	mem_dma_test = true;
	else if (test_select & REG_PIO_TEST)	reg_pio_test = true;

	m_slot = slot;
}
namespace {
	Core::InstrumentId _simThctlId("LTXC", "PHX_THCTL", "A.0");
	Core::InstrumentId _simSduId("LTXC", "PHX_SDU", "B.0");
}

void StartupHarness::Reset()
{
	Core::TesterBusIf().busDetect();

	Core::TesterBusIf::InstrumentIDMap simTbl; // Assure a THCTL is instantiated even in sim Mode.
	simTbl.insert(Core::TesterBusIf::InstrumentIDMap::value_type(-1, _simThctlId));
	simTbl.insert(Core::TesterBusIf::InstrumentIDMap::value_type(-1, _simSduId));
	Core::TesterBusIf().probeBus(simTbl);
	Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());

	Core::InstrumentConfig::ConfigMode cfgMode =
		Core::InstrumentConfig::Update; // Full mode will do bootstrap / fpga loading

	Core::TesterBusIf().configBus(cfgMode);
	Core::TesterBusIf().initBus();

	Core::HWContext context;
	Cosmos::BitMask allSlots(iTbl.getAllSlots());
	for(Cosmos::BitMask::iterator slot(allSlots.begin()); !slot.atEnd(); ++slot) {
		Core::Instrument *instr(iTbl.getInstrument(*slot));
		instr->probeConfig(context);
	}
	Core::ResourceManager::Reference().initialize();

	Core::Resource allRsrcs("AllSystemResources");
	for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher push(context, *rItr);
		Core::Instrument &instr(rItr.getInstrument());
		instr.hwConfig(context, cfgMode);
	}

	for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher push(context, *rItr);
		Core::Instrument &instr(rItr.getInstrument());
		instr.initialize(context);
	}

}

void StartupHarness::Run()
{
#if (0) // CWLEE1

#	if (SHOW_STEP_ENABLE)
	std::cout<<" Step1: BusDetect"<<std::endl;
#	endif
	Core::TesterBusIf().busDetect();

#	if (SHOW_STEP_ENABLE)
	std::cout<<" Step2: Instantiate available instruments"<<std::endl;
#	endif
	Core::TesterBusIf::InstrumentIDMap simTbl; // Assure a THCTL is instantiated even in sim Mode.
	simTbl.insert(Core::TesterBusIf::InstrumentIDMap::value_type(-1, _simThctlId));
	simTbl.insert(Core::TesterBusIf::InstrumentIDMap::value_type(-1, _simSduId));
	Core::TesterBusIf().probeBus(simTbl);
	Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());

	Core::InstrumentConfig::ConfigMode cfgMode =
		Core::InstrumentConfig::Update; // Full mode will do bootstrap / fpga loading

#	if (SHOW_STEP_ENABLE)
	std::cout<<" Step3: InstrumentTable config"<<std::endl;
#	endif
	Core::TesterBusIf().configBus(cfgMode);
	Core::TesterBusIf().initBus();

#	if (SHOW_STEP_ENABLE)
	std::cout<<" Step4: Probe instruments"<<std::endl;
#	endif
	Core::HWContext context;
	Cosmos::BitMask allSlots(iTbl.getAllSlots());
	for(Cosmos::BitMask::iterator slot(allSlots.begin()); !slot.atEnd(); ++slot) {
		Core::Instrument *instr(iTbl.getInstrument(*slot));
#		if (DISPLAY_MESSAGE_ENABLE && SHOW_STEP_ENABLE)
		std::cout<<"   Probing: "<<*instr<<std::endl;
#		endif
		instr->probeConfig(context);
	}
#	if (SHOW_STEP_ENABLE)
	std::cout<<" Step5: Configure ResourceManager"<<std::endl;
#	endif
	Core::ResourceManager::Reference().initialize();

#	if (SHOW_STEP_ENABLE)
	std::cout<<" Step6: Configure instruments"<<std::endl;
#	endif
	Core::Resource allRsrcs("AllSystemResources");
	for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher push(context, *rItr);
		Core::Instrument &instr(rItr.getInstrument());
#		if (DISPLAY_MESSAGE_ENABLE && SHOW_STEP_ENABLE)
		std::cout<<"   Config:  "<<instr<<std::endl;
#		endif
		instr.hwConfig(context, cfgMode);
	}

#	if (SHOW_STEP_ENABLE)
	std::cout<<" Step7: Initialize instrument and register drivers"<<std::endl;

	std::cout<<" Step8: Reset the system"<<std::endl;
#	endif
	for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher push(context, *rItr);
		Core::Instrument &instr(rItr.getInstrument());
#		if (DISPLAY_MESSAGE_ENABLE && SHOW_STEP_ENABLE)
		std::cout<<"   Initing: "<<instr<<std::endl;
#		endif
		instr.initialize(context);
	}

	if (displayRsrc) {
#		if (DISPLAY_MESSAGE_ENABLE && SHOW_STEP_ENABLE)
		std::cout<<std::endl;
#		endif
		Core::ResourceManager::Reference().displayConfig(std::cout, Core::ConfigDisplay::AllInfo);
	}

#endif // CWLEE1

	BusSmashExample smasher(displayAll, m_slot, mem_pio_test, mem_dma_test, reg_pio_test);

#	if (DISPLAY_MESSAGE_ENABLE && SHOW_STEP_ENABLE)
	std::cout<<std::endl;
#	endif

	if (pre_test_done == false)
	{
		sem = true;
		pre_test_done = true;
		smasher.checkBusStatus("PreTest");
		sem = false;
	}

	while (sem == true) ;

	if (reg_pio_test)
	{
#		if (0) // CWLEE
		if (m_slot == FIRST_THCTL_SLOT)
		{
    		smasher.Run_RegTest("Slot30_THC");
		}
		else
		{
    		smasher.Run_RegTest("Slot62_THC");
		}
#		else
		smasher.Run_RegTest("AllSystemResources");
#		endif

#		if (DISPLAY_MESSAGE_ENABLE && SHOW_STEP_ENABLE)
		std::cout<<std::endl;
#		endif

		smasher.checkBusStatus("PostRegTest");
	}

    if (mem_pio_test || mem_dma_test)
	{
		if (mem_pio_test)
		{
			if (m_slot == FIRST_THCTL_SLOT)
			{
				smasher.Run_HydTest("Slot30_EVS","EVS_LSFR",16384);
				smasher.Run_HydTest("Slot30_THC","THC_LSFR",16384);
			}
			else
			{
				smasher.Run_HydTest("Slot62_EVS","EVS_LSFR",16384);
				smasher.Run_HydTest("Slot62_THC","THC_LSFR",16384);
			}
		}
		else
		{
			if (m_slot == FIRST_THCTL_SLOT)
			{
				smasher.Run_HydTest("Slot30_EVS","EVS_LSFR",32768);
				smasher.Run_HydTest("Slot30_THC","THC_LSFR",32768);
			}
			else
			{
				smasher.Run_HydTest("Slot62_EVS","EVS_LSFR",32768);
				smasher.Run_HydTest("Slot62_THC","THC_LSFR",32768);
			}
		}
#		if (DISPLAY_MESSAGE_ENABLE && SHOW_STEP_ENABLE)
		std::cout<<std::endl;
#		endif

		smasher.checkBusStatus("PostHydTest");
	}
}

void BusSmashExample::checkBusStatus(const std::string &name)
{
	capRoot->setS("TesterBus.ContextName",("SmasherExample:"+name));
	capRoot->setS("TesterBus.ErrorStatus",""); // Trigger log to stdout.
}

void BusSmashExample::Run_RegTest(const std::string &rsrcName)
{

	//int		log_size;

    while (sync_sig == 0) ;	// Sync the thread

	// Should run in a thread for isolated execution.
	Cosmos::CapArea::Pointer cap;
	cap = capRoot->getArea("DiagSupport.RegisterTest");
	cap->setS("TestFlags","TestByPairs,CheckXTalk");
	cap->setS("Resource",rsrcName); // Test given resource,
	cap->setS("OutputLog","-");
	cap->setS("Select.Modules","*"); // all modules.
	if (displayAll) cap->setB("DatalogAll",1); // Enable all datalog.

	cap->invoke("Run"); // Run the test output goes to stdout (std::cout).

	int failCount;
	std::string testOutput;
	cap->getI("FailCount", failCount);
	cap->getS("OutputLog",testOutput);
	pio_reg_err_count += failCount;
	//log_size = testOutput.size();
#	if (DISPLAY_MESSAGE_ENABLE)
	if (log_size > 0)
	{
		std::cout<<"TestLog=="<<std::endl<<testOutput<<std::endl;
	}
#	endif
}

void BusSmashExample::Run_HydTest(const std::string &rsrcName, const std::string &hydName, int testSize)
{
    while (sync_sig == 0) ;	// Sync the thread

	// Should run in a thread for isolated execution.
	Cosmos::CapArea::Pointer cap;
	cap = capRoot->getArea("DiagSupport.HydrantTest");
	cap->setS("Resource",rsrcName); // Test given resource,
	cap->setI("Select.TestSize",testSize);
	cap->setS("Select.Hydrant",hydName);
	cap->setS("OutputLog","-");

	if (m_pio_test) {
		cap->setS("TestFlags", "");
	}

	if (displayAll) cap->setB("DatalogAll",1); // Enable all datalog.

	cap->invoke("Run"); // Run the test output goes to stdout (std::cout).

	int failCount;
	cap->getI("FailCount", failCount);
	if (m_pio_test)
	{
		pio_mem_err_count	+= failCount;
	}
	else
	{
		dma_mem_err_count	+= failCount;
	}
}
//*****************************************************************************
//*  End of Bill Fritzsche's code
//*****************************************************************************


void *
ThPcieBusTask::PioRegProc(void *arg)
{
    int     		slot;
	unsigned int	test_select = REG_PIO_TEST;

	try
	{
    	slot = *((int *)arg);

		StartupHarness	harness(test_select, slot);

		while (sem == true);
		sem = true;
		std::cout << "@ ";
    	thread_count++;
		sem = false;

    	while (sync_sig == 0) ;

//    	std::cout << "PioRegProc start, slot=" << slot << endl;

		harness.DoRun();

		while (sem == true);
		sem = true;
		std::cout << "-@ ";
    	thread_count--;
		sem = false;
	}
	catch (std::exception &err) {
		while (sem == true);
		sem = true;
		std::cout << "^@ ";
    	thread_count--;
		sem = false;
		throw err;
	}

    return arg;

}

//*****************************************************************************
//*
//*****************************************************************************
void *
ThPcieBusTask::DmaMemProc(void *arg)
{

    int     		slot;
	unsigned int	test_select = MEM_DMA_TEST;

	try
	{
    	slot = *((int *)arg);

		StartupHarness	harness(test_select, slot);

		while (sem == true);
		sem = true;
		std::cout << "# ";
    	thread_count++;
		sem = false;

    	while (sync_sig == 0) ;

//    	std::cout << "DmaMemProc start, slot=" << slot << endl;

		harness.DoRun();

		while (sem == true);
		sem = true;
		std::cout << "-# ";
    	thread_count--;
		sem = false;
	}
	catch (std::exception &err) {
		while (sem == true);
		sem = true;
		std::cout << "^# ";
    	thread_count--;
		sem = false;
		throw err;
	}

    return arg;

}

//*****************************************************************************
//*
//*****************************************************************************
void *
ThPcieBusTask::PioMemProc(void *arg)
{
    int     		slot;
	unsigned int	test_select = MEM_PIO_TEST;


	try
	{
    	slot = *((int *)arg);

		StartupHarness	harness(test_select, slot);

		while (sem == true);
		sem = true;
		std::cout << "$ ";
    	thread_count++;
		sem = false;

    	while (sync_sig == 0) ;

//    	std::cout << "PioMemProc start, slot=" << slot << endl;

		harness.DoRun();

		while (sem == true);
		sem = true;
		std::cout << "-$ ";
    	thread_count--;
		sem = false;
	}
	catch (std::exception &err) {
		while (sem == true);
		sem = true;
		std::cout << "^$ ";
    	thread_count--;
		sem = false;

		throw err;
	}

    return arg;

}


//*****************************************************************************
//*
//*****************************************************************************
void
ThPcieBusTask::DCVTaskExecute()        // Used to execute a Task
{

	int			index;
    int         test_id;
	int			chan 		= 0;
    pthread_t   pio_reg_thrd;
    pthread_t   pio_mem_thrd;
    pthread_t   dma_mem_thrd;

	unsigned int	test_select = REG_PIO_TEST;

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());
        Core::Resource thcRsrc("_PHX_THCTL");

	m_dlog->useRegistry(localRegistry);
	m_dlog->DLogTestTitle("PCIe Bus Test");

	for (int bucket = 0; bucket < MAX_BUCKET; bucket++)
	{
		int 	slot;

		if (bucket == 0)
		{
			slot	= FIRST_THCTL_SLOT;
		}
		else
		{
			slot	= SECOND_THCTL_SLOT;
		}

                if (!thcRsrc.constructMask(false)[slot]) continue;

		StartupHarness	harness(test_select, slot);

		Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		const unsigned int segment = 2;  // THC FPGA is in bus seg 2
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment)); // need to get the regBus for the current slot

           test_id = 0;

    	thread_count		= 0;
		pio_reg_err_count	= 0;
		pio_mem_err_count	= 0;
		dma_mem_err_count	= 0;
		pre_test_done		= false;

        if (pthread_create(&pio_reg_thrd, NULL, PioRegProc, &slot) != 0)
        {
            printf("Thread pio_reg failed.\n");
        }
        if (pthread_create(&pio_mem_thrd, NULL, PioMemProc, &slot) != 0)
        {
            printf("Thread dma_reg failed.\n");
        }
        if (pthread_create(&dma_mem_thrd, NULL, DmaMemProc, &slot) != 0)
        {
            printf("Thread dma_mem failed.\n");
        }

        while (thread_count < 3)	;

        reg.setRegisterBus( regBus );
        hwc.usDelay() |= reg.getTag(100).get();
        hwc.usDelay().wait();  // wait for delay to complete

        sync_sig = 1;

		index = 0;
        while (thread_count != 0)
        {
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(200 * 1000).get();// 200 msec
			hwc.usDelay().wait();  // wait for delay to complete
            
			index++;
			if (index % 10 == 0)
			{
				std::cout << "." << thread_count;
			}
			if (index > 100)
			{
				std::cout << "Time out!!" << std::endl;
				break;
			}
        }


		if (index <= 100)
		{
			m_dlog->DLog(test_id, slot, chan, pio_reg_err_count,
								0, 0, 10, DLOG_SCALE_NONE, DLOG_UNIT_INT, "PIO Register Test", 4);
			m_dlog->DLog(test_id + 10, slot, chan, pio_mem_err_count,
								0, 0, 10, DLOG_SCALE_NONE, DLOG_UNIT_INT, "PIO Memory Test", 4);
			m_dlog->DLog(test_id + 20, slot, chan, dma_mem_err_count,
								0, 0, 10, DLOG_SCALE_NONE, DLOG_UNIT_INT, "DMA Memory Test", 4);
		}

		harness.Reset();

    }

    printf("Point 6\n");

} // end ThFanSpeedTask DCVTaskExecute
