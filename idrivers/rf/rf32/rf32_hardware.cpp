//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_hardware.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-02-02 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32 
#include "rf32_hardware.h"
#include "rf32.h"

// common
#include "UTLRFConnectionMap.h"
#include "UTLRFCommon.h"

// math
#include "fftw/mathConstants.h"

// testerbus
#include "registers/PHX_XADAPTER.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"

// sti
#include <StepBusIo.h>

// sgma
#include "rssgs.h"

// UTL/LTXC namespace
using namespace UTL;
using namespace LTXC;
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf connection map to DIG/SWG
extern UTL_RF_CONNECTION_MAP *rfConnMap;

// evtc or utlrt?
extern int ev_i_am_utlrt;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DATA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// pointer to calibration object
UTL_RF_CAL_OBJECT* RF32CAL = NULL;

// blackman window
double RF32BlackmanWindow[2][RF32_FILTER_SAMPLES];


//#####################################################################################################################################################################################################
// CONTRUCTOR & DESTRUCTOR
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::RF32_HARDWARE()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF32_HARDWARE::RF32_HARDWARE() : 
    RFSystem::AreaHardware("RF32_HARDWARE"),
    NumGenerators(0), NumBricks(0), NumTestBricks(0), NumAWGs(0), NumDIGs(0), NumDIGChannels(0), 
    PhxTester(LTXC::Core::TesterBusIf().getSystemConfiguratorName()=="PHX"),
    BricksExist(false), KeepEnabled(false), DIGHSB(true), SBCClockEnabled(false), Waveform(NULL)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_HARDWARE::RF32_HARDWARE(phoenis=%c)", PhxTester ? 'T' : 'F');

	for (int g=0; g < RF32_GENERATORS; ++g)
		Generators[g] = 0;

	ClearInstalledBoardSlotMap();

	// resize internal data
	for ( int idx = 0; idx < RF32_SOURCE_GENERATORS; idx++ )
	{
		AWG[ idx ] = false;
	}

	// clear generators object pointers
	for (RF_GENERATOR generator = RF_GENERATOR_1 ; generator <= RF_GENERATOR_5 ; ++generator)
		SetGenerator(generator,NULL);

	// clear digitizer slot and time domain data
	for (short index = 0 ; index < RF32_DIG_BOARDS ; index++)
	{
		DIGSlots[ index ] = -1;
	}

	// clear awg slot data
	for (short index = 0 ; index < RF32_AWG_BOARDS ; index++)
	{
		AWGSlots[ index ] = -1;
	}

	// create blackman window arrays
	for (short complex_factor = 1 ; complex_factor <= 2 ; complex_factor++)
	{
		unsigned int length = RF32_FILTER_SAMPLES / complex_factor;
		double window[length];
		double sqrt_complex_factor = sqrt(complex_factor);
		double two_pi = 2.0 * MLIB_PI;
		double four_pi = 2.0 * two_pi;
		for (unsigned int i = 0; i < (length / 2) ; i++)
		{
			double j_lenght = (double)i / (double)length;
			RF32BlackmanWindow[complex_factor-1][i] = RF32BlackmanWindow[complex_factor-1][length-i-1] = (double)(0.42 + 0.5 * cos(two_pi * j_lenght) + 0.08 * cos(four_pi * j_lenght)) / sqrt_complex_factor;
		}

		// center the window function in the array
		ArrayShift (length, length / 2, RF32BlackmanWindow[complex_factor-1], RF32BlackmanWindow[complex_factor-1]);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::~RF32_HARDWARE()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF32_HARDWARE::~RF32_HARDWARE()
{
    // Cannot be deleted.  Lives till process dies.
}

RF32_HARDWARE *RF32_HARDWARE::get()	
{
    static RF32_HARDWARE *self(new RF32_HARDWARE()); // Compiler assures threadsafe one time instanciation.
    return self;
}

//#####################################################################################################################################################################################################
// POWER UP
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::AddHardware()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_HARDWARE::AddHardware(RFSystem::RfResourceType rsrcType, const Core::InstrumentInfo &iInfo, const RFSystem::RfConnection *rfCon)
{
	// debug
	if (RF32DebugActive)
        RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_HARDWARE::AddHardware(name=%s, slot=%d)", 
                   iInfo.getId().partName().c_str(), iInfo.getSlotId());

    RFSystem::HwConfigTable &rfCfg(RFSystem::HwConfigTable::get());
    RFSystem::HwConfigTable::InstrHelper *iHelper(rfCfg.getHelper(iInfo.getRsrcId()));
    if (!iHelper) return; // Should never happen, but crash protect.

    {
        std::string serNumKey(iInfo.getId().partName()+"-");
        if      (rsrcType == RFSystem::LoRsrcType)  serNumKey += "5";
        else if (rsrcType == RFSystem::GenRsrcType) serNumKey += std::to_string(iHelper->getConfigTypeId());
        else                                        serNumKey += std::to_string(iInfo.getSlotId());
        std::string boardPartNum(iInfo.getId().partNum()
                                 +"-"+iInfo.getId().variationId()+"-");

		// For RF32-Generators leave revisionId empty to match prior swHandling for cal compatibility.
		if ((rsrcType != RFSystem::GenRsrcType) &&
			(rsrcType != RFSystem::LoRsrcType)) boardPartNum+=iInfo.getId().revisionId();

        int serNum(atoi(iInfo.getId().serialNum().c_str()));
        AddBoardSlotToInstalledMap(serNumKey, boardPartNum, atoi(iInfo.getId().serialNum().c_str()));
    }

    if (rsrcType == RFSystem::BrickRsrcType) {
        if (RF32DebugActive)
            RF32_DEBUG(RF_DEBUG_HARDWARE, " %s %d\n", iInfo.getId().partName().c_str(), iInfo.getSlotId());

        RF_BRICK brick((RF_BRICK) (RF_BRICK_1 + iHelper->getConfigTypeId() -1));
        Xseries::RF_ModuleSupportBoard *msb(dynamic_cast<Xseries::RF_ModuleSupportBoard*>(iInfo.getInstr().findModule("RF32_BRICK")));
        if (msb && !GetBrick(brick)) { // create brick object (if not created already)
			if (brick <= RF_BRICK_2)
				NumBricks++;
            else 
				NumTestBricks++;
            setBrick(new RF32_BRICK(*msb, brick));
            if (RF32DebugActive)
                RF32_DEBUG(RF_DEBUG_HARDWARE, "  %s @ SLOT %d\n", iInfo.getId().partName().c_str(), iInfo.getSlotId());
        }
    }
    else if ((rsrcType == RFSystem::GenRsrcType) || (rsrcType == RFSystem::LoRsrcType)) {
        RF_GENERATOR generator(rsrcType == RFSystem::LoRsrcType ? RF_GENERATOR_5
                               : (RF_GENERATOR) (RF_GENERATOR_1 + iHelper->getConfigTypeId() -1));
        if ((generator >= RF_GENERATOR_1) && (generator <= RF_GENERATOR_5) && !GetGenerator(generator)) {
            int serialNum(atoi(iInfo.getId().serialNum().c_str()));
			ViSession handle = 0;

			if (!Core::HWContext::getCurrentThreadHWContext().isSimMode()) {
				std::string pci_id("PCIE::0x162F::0x132E::"+iInfo.getId().serialNum()+"::INSTR");
				ViStatus status(rssgs_init(const_cast<char*>(pci_id.c_str()), 1, 0, &handle));
				ViStatus status2(0);
				ViChar idn[1000] = {""};
				if (status == VI_SUCCESS)
					status2 = rssgs_IdentificationQuery(handle, idn);
				if (RF32DebugActive) 
					RF32_DEBUG(RF_DEBUG_INFO, "  SGS: SL=%d HD=%d ST=%08X/%08X ID=[%s] [%s]\n", generator, handle, status, status2, pci_id.c_str(), idn);
			}

            //  ConfigDriver checks for proper Generator and issues configErr if not correct.
            if (generator == RF_GENERATOR_5)  // RF32 LO generator.
                SetGenerator(generator, (RF32_GEN*)(new RF32_GEN_SGS100A_12G(handle, serialNum)));
            else {
                if (iInfo.getId().partName() == "RFE_GEN_SGMA_12G_ATN") // SourceMod 12G gen (no I/Q but ATN for ModTest)
                    SetGenerator(generator, (RF32_GEN*)(new RF32_GEN_SGS100A_12G_ATN(handle, serialNum)));
                else // default to RF32 version
                    SetGenerator(generator, (RF32_GEN*)(new RF32_GEN_SGS100A_6G_ATN_MOD(handle, serialNum)));
                NumGenerators++;
            }
            if (RF32DebugActive)
                RF32_DEBUG(RF_DEBUG_HARDWARE, "  %s @ SLOT %d :: handle %d\n", 
                           iInfo.getId().partName().c_str(), (int)generator, handle);
        }
    }
    else if (rsrcType == RFSystem::AwgRsrcType) {
        RF_GENERATOR generator(RF_GENERATOR_NONE);
        RFSystem::HwConfigTable::InstrHelper *genHelper(rfCon != 0 ? rfCfg.getHelper(rfCon->getDest()) : 0);
        if (genHelper) generator = (RF_GENERATOR) (RF_GENERATOR_1 + genHelper->getConfigTypeId() -1);
        if ((generator >= RF_GENERATOR_1) && (generator <= RF_GENERATOR_4) && GetGenerator(generator)) {
			AWG     [ generator - RF_GENERATOR_1 ] = true;
			AWGSlots[ generator - RF_GENERATOR_1 ] = iInfo.getSlotId();
			++NumAWGs;
            if (RF32DebugActive)
                RF32_DEBUG(RF_DEBUG_HARDWARE, "  %s @ SLOT %d (GENERATOR %d)\n",
                           iInfo.getId().partName().c_str(), iInfo.getSlotId(), (int)generator);
        }
    }
    else if (rsrcType == RFSystem::DigRsrcType) {
        int digIdx(iHelper->getConfigTypeId());
        DIGSlots[digIdx-1] = iInfo.getSlotId();
        NumDIGs++;
        if (iInfo.getId().partName().find("DIGHSB") != std::string::npos) {
			NumDIGChannels += 2;
			DIGHSB = true;
        }
        else {
			NumDIGChannels += 4; // Must be DIGHB or WDSP.
			DIGHSB = false;
        }
        if (RF32DebugActive)
            RF32_DEBUG(RF_DEBUG_HARDWARE, " %s @ slot %d\n", iInfo.getId().partName().c_str(), iInfo.getSlotId());
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::Initialize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_HARDWARE::Initialize(bool full)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_HARDWARE::Initialize(full=%c)", full ? 'T' : 'F');

	// only at power up
	if ((ev_i_am_utlrt && full) || LtxSoftwareUnitTest)
	{
		// special case for configuration 121 (2nd generator should be #3 instead of #2)
		if (NumBricks == 1 && NumGenerators == 2 && GetGenerator(RF_GENERATOR_2) && !GetGenerator(RF_GENERATOR_3))
		{
			SetGenerator(RF_GENERATOR_3, GetGenerator(RF_GENERATOR_2));
			SetGenerator(RF_GENERATOR_2, NULL);
		}

		// create run time version of the digititzer index table accounting for present boards
		BuildDIGTables(false);
		unsigned short option_index = 0;

		// build digitizer instances array
		rfConnMap->UpdateHSBResources();
		for (short i = 0; i < RF32_DIG_CHANNELS; i++) {
			DIGResource[i] = -1;
			int resource = rfConnMap->GetRF32DIGConnectionResource(i, DIGCoax[i]);
			// Ignore connections for the second brick of another RF option, e.g Raven:
			if (resource >= 0 && (GetBrick(RF_BRICK_2) || rfConnMap->GetDIGMSBNum(i) != 2))
				DIGResource[i] = resource;
			else {
				resource = rfConnMap->GetRF32DIGConnectionResource(i+8, DIGCoax[i]);   //if the resource number is -1 for sys_coax, try the user_coax in the same channel to get the resource number
				// Ignore connections for the second brick of another RF option, e.g Raven:
				if (resource >= 0 && (GetBrick(RF_BRICK_2) || rfConnMap->GetDIGMSBNum(i+8) != 2)) {
					bool resourceNotUsedAlready = true;
					for (int j = 0; j <  i ; j++)
						if (DIGResource[j] == resource) {
							resourceNotUsedAlready = false;
							break;
						}
					if (resourceNotUsedAlready)
						DIGResource[i] = resource;
				}
			}
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "  RES[%d]=%d (CONN MAP)\n", i+1, DIGResource[i]);
		}

        // Clear AWGs which don't match our generators.
        // If we don't do that, in a mixed-bick config where we have a non-modulated 
        // DragonRF generator as in the Raven test bay, and a modulated Raven generator,
        // we end up with an AWG here for the raven generator.
        	// clear awg slot data
        for (int index = RF_GENERATOR_1 - 1; index < RF_GENERATOR_4; ++index)
            if (AWG[index] && !Generators[index])
            {
                AWG[index] = false;
                AWGSlots[index] = -1;
            }

		// get cal object pointers
		RF32CAL = UTL_RF_CAL_OBJECT::GetRFCalObject(NumGenerators, NumBricks, NumAWGs, NumDIGChannels, GetLOGenerator() ? false : true, GetBrick(RF_BRICK_2) == NULL);

		if ( ! using_sim )
		{
			CompareCalBoardsToInstalledBoards();
		}

#if 0
		int numEntries = NumBoardSlotsInInstalledMap();
		printf( "\t Number of Boards Installed in Tester = %d\n", numEntries );
		for ( int idx = 0; idx < numEntries; idx++ )
		{
			string    bdName;
			string    partNum;
			unsigned int  serNum;
			GetInstalledBoardSlot( idx, bdName, partNum, serNum );
			printf( "\t %2d : %-20s  %-20s  %d\n", idx + 1, bdName.c_str(), partNum.c_str(), serNum );
		}
		printf( "\n" );

		numEntries = NumBoardSlotsInCalMap();
		printf( "\t Number of Boards in Calibration File = %d\n", numEntries );
		for ( int idx = 0; idx < numEntries; idx++ )
		{
			string    bdName;
			string    partNum;
			unsigned int  serNum;
			GetCalBoardSlot( idx, bdName, partNum, serNum );
			printf( "\t %2d : %-20s  %-20s  %d\n", idx + 1, bdName.c_str(), partNum.c_str(), serNum );
		}
		printf( "\n" );

#endif

		// debug
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "  BRICKS=%d GENS=%d AWGS=[%d%d%d%d] DIGS=%d\n", NumBricks, NumGenerators, AWG[0], AWG[1], AWG[2], AWG[3], NumDIGs);
	}

	EnableSBCClock();

	// initialize system bricks
	for (RF_BRICK brick = RF_BRICK_1 ; brick <= RF_BRICK_3 ; ++brick)
		if (GetBrick(brick))
			GetBrick(brick)->Reset(full);

	// initialize generators
	if (NumBricks)
	{
		for (RF_GENERATOR gen = RF_GENERATOR_1 ; gen <= RF_GENERATOR_4 ; ++gen)
			if (GetGenerator(gen))
				GetGenerator(gen)->Initialize(full, 1000e6, 1000e6);
		if (GetLOGenerator())
			GetLOGenerator()->Initialize(full, 10e6, 1000e6);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::ProbeTestModule()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_BRICK RF32_HARDWARE::ProbeTestModule()
{
	// look for test module in slot 4 first
	if (GetBrick(RF_BRICK_4))
		if (GetBrick(RF_BRICK_4)->ProbeModules())
			return RF_BRICK_4;

    // otherwise look for 'test' brick in slot 3.
	if (GetBrick(RF_BRICK_3)) 
		if (GetBrick(RF_BRICK_3)->ProbeModules())
			return RF_BRICK_3;

	// if no modules found
	return RF_BRICK_NONE;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::BuildDIGTables()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_HARDWARE::BuildDIGTables(bool check_licenses)
{

	// create run time version of the digititzer index table accounting for present boards
	for (RF_BRICK brick = RF_BRICK_1 ; brick <= RF_BRICK_2 ; ++brick)
		for (RF_MODULE module = RF_MODULE_1 ; module <= RF_MODULE_4 ; ++module)
		{
			DIGOptions[module-RF_MODULE_1] = 0;
			for (short option = 1 ; option <= RF32_DIG_OPTIONS ; option++)
			{
				unsigned short index = RF32_CONFIG::GetDIGIndex(brick, module, option);
				DIGIndex[brick-RF_BRICK_1][module-RF_MODULE_1][option-1] = (index <= NumDIGChannels ? index : 0);
				if (DIGIndex[brick-RF_BRICK_1][module-RF_MODULE_1][option-1])
					DIGOptions[module-RF_MODULE_1]++;
			}
		}
}

//#####################################################################################################################################################################################################
// CONFIGURATION
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::GetMuxInputValid()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RF32_HARDWARE::GetMuxInputValid(const RF_BRICK brick, const RF_MODULE module, const RF_MUX_MODE mode)
{
	// check for system brick only
	if (brick <= RF_BRICK_2)
	{
		// check for each mode
		switch (mode)
		{
			case RF_MUX_INPUT_A:
				return(!(NumGenerators == 1 && ((NumBricks == 2 && brick == RF_BRICK_2 && module == RF_MODULE_1) || (brick == RF_BRICK_1 && module == RF_MODULE_2))));

			case RF_MUX_INPUT_B:
				return(NumGenerators > 1 && (module == RF_MODULE_1 || (module == RF_MODULE_3 && !GetLOGenerator())));

			case RF_MUX_2TONE:
				return(module == RF_MODULE_1 && NumGenerators >= 2);

			case RF_MUX_OTHER_BRICK:
				return(NumBricks == 2 && module == RF_MODULE_1 && ((brick == RF_BRICK_1 && NumGenerators == 3) || (brick == RF_BRICK_2 && NumGenerators == 2) || (brick == RF_BRICK_1 && NumGenerators == 1)));

			case RF_MUX_LO_MUX:
				return(!GetLOGenerator() && module != RF_MODULE_3);

			case RF_MUX_OTHER_MUX:
				return(module == RF_MODULE_2 && NumGenerators >= 2);
		}
	}

	return false;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::GetDIGIndexR()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned short RF32_HARDWARE::GetDIGIndexR(int resource) 
{ 
	//if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_HARDWARE::GetDIGIndex");
	unsigned short index = 0;
	unsigned short result = 0;
	bool found = false;

	for (index = 1; index <= RF32_DIG_CHANNELS && !found; index++)
	{
		if (resource == DIGResource[index-1])
		{
			found = true;
			result = index;
		}
	}
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "  DIG: RESOURCE=%d INDEX=%d\n", resource, result);

	// return index (0 if not found)
	return result;
}

int RF32_HARDWARE::GetDIGResource(unsigned short index)
{
    return DIGResource[index-1]; 
}


// //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// // RF32_HARDWARE::GetDIGIndex()
// //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unsigned short RF32_HARDWARE::GetDIGIndex(const RF_BRICK brick, const RF_MODULE module, unsigned short option)
// {

//     //check if array keys are within bounds
//     if(brick - RF_BRICK_1 < RF32_SYSTEM_BRICKS && module - RF_MODULE_1 < RF32_PORT_MODULES && option - 1 < RF32_DIG_OPTIONS) 
//         return DIGIndex[brick - RF_BRICK_1][module - RF_MODULE_1][option - 1];
//     else 
//         return 0;
// }


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::GetDIGPath()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RF32_HARDWARE::GetDIGPath(unsigned short port, unsigned short index)
{
	bool path = true;
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_HARDWARE::GetDIGPath");
	// always use DIGHB C inputs (true) for HMM if there is more than one DIGHB
	// single DIGHB config EVEN RF Ports map to D path (false)
	// 
	// The port mapping scheme is changing to accomodate two port HB Dig licensing
	// New port mapping/path             return value
	// 			Single Dig	Dual Dig
	// 9		1C				             true
	// 11		2C				             true
	// 13		1D			1D	             false
	// 15		2D			2D	             false
	// 
	// 10		3C			                 true
	// 12		4C			                 true
	// 14		3D			3D               false
	// 16		4D			4D               false
        path = ((port % 2) == (index % 2));
        if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "  RF32_HARDWARE::GetDIGPath for DragonRF port %d, index %d, Path %s\n", port, index, path?"True":"False");

	return path;
}

//#####################################################################################################################################################################################################
// SYSTEM
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::EnableSBCClock()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// turns SBC clock on
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_HARDWARE::EnableSBCClock(const bool keep_enabled)
{
	// make it to keep enabled if requested
	if (!KeepEnabled && keep_enabled)
		KeepEnabled = true;

	// only if not enabled
	if (!SBCClockEnabled)
	{
		// X tester
		if (!PhxTester)
		WriteRegister(225, 0x9, 0x00);

		// Phoenix tester
		else if (!using_sim)
		{
			Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
			Core::Register  &reg(hwc.getRegister());
			Core::Resource  allXAdapters("PHX_RF32_ADAPTER");
			for (Core::SlotRsrcIter slotIter(allXAdapters); !slotIter.atEnd(); ++slotIter)
			{
				Core::HWContext::ResourcePusher stackit(hwc, *slotIter);
				using namespace LTXC::PHX_XADAPTER::SEG1::CPIX;										// Access Seg1 bus
				reg.setRegisterBus(slotIter.getInstrument().getRegisterBusByIndex(1));		// BusIndex 1 for Seg 1
				reg.write(XMISC, XMISC_ARST_WE | XMISC_CLKON_WE | XMISC_CLKON );
			}
		}

	// mark clock as enabled
	SBCClockEnabled = true;

		// real hardware
	BricksExist			= true;
}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::DisableSBCClock()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// turns SBC clock off
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_HARDWARE::DisableSBCClock(const bool keep_enabled)
{
	// only if enabled and not to keep enabled
	if (SBCClockEnabled && !keep_enabled)
	{
		// check if all bricks are ready
	if (GetBrick(RF_BRICK_1))
	{
			int timeout = 1;
                bool ready = false;
		bool ready1, ready2, ready3, ready4;
			while (!ready)
		{
		    ready1 = (GetBrick(RF_BRICK_1)) ? !(bool)(((GetBrick(RF_BRICK_1)->ReadReg16(0xD0, 0x00)) & 0x7F)) : true;
		    ready2 = (GetBrick(RF_BRICK_2)) ? !(bool)(((GetBrick(RF_BRICK_2)->ReadReg16(0xD0, 0x00)) & 0x7F)) : true;
		    ready3 = (GetBrick(RF_BRICK_3)) ? !(bool)(((GetBrick(RF_BRICK_3)->ReadReg16(0xD0, 0x00)) & 0x7F)) : true;
		    ready4 = (GetBrick(RF_BRICK_4)) ? !(bool)(((GetBrick(RF_BRICK_4)->ReadReg16(0xD0, 0x00)) & 0x7F)) : true;
		    ready = ready1 && ready2 && ready3 && ready4;
		    timeout++;
		    if (timeout > 10000)
			break;
		}

			// X tester
		if (!PhxTester)
			WriteRegister(225, 0x9, 0x0F);

			// Phoenix tester
			else if (!using_sim)
			{
                Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
				Core::Register& reg(hwc.getRegister());
				Core::Resource  allXAdapters("PHX_RF32_ADAPTER");
				for (Core::SlotRsrcIter slotIter(allXAdapters); !slotIter.atEnd(); ++slotIter)
				{
					Core::HWContext::ResourcePusher stackit(hwc, *slotIter);
					using namespace LTXC::PHX_XADAPTER::SEG1::CPIX;										// Access Seg1 bus
					reg.setRegisterBus(slotIter.getInstrument().getRegisterBusByIndex(1));		// BusIndex 1 for Seg 1
					reg.write(XMISC, XMISC_ARST_WE | XMISC_ARST | XMISC_CLKON_WE);
				}
			}
		}

		// mark clock as disabled
	SBCClockEnabled = false;
}

	// mark it to not keep enabled if requested
	if (KeepEnabled && !keep_enabled)
		KeepEnabled = false;
}


//#####################################################################################################################################################################################################
// GENERATORS
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::GetGeneratorMux()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns generator # (RF_GENERATOR_1..RF_GENERATOR_5) based on brick # (RF_BRICK_1..RF_BRICK_2), mux # (RF_MODULE_1..RF_MODULE_3) and mux input (RF_MUX_MODE)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_GENERATOR RF32_HARDWARE::GetGeneratorMux(const RF_BRICK brick, const RF_MODULE mux, const RF_MUX_MODE mode)
{
	// source generator
	RF_GENERATOR generator;
	if (mux != RF_MODULE_3)
	{
		RF_MODULE mux_gen = mux;
		if (mode == RF_MUX_INPUT_B)
			mux_gen = RF32_OTHER_MUX(mux_gen);
		generator = RF32_GEN_MUX(brick, mux_gen);
		if (!GetGenerator(generator))
		{
			generator = RF32_OTHER_GEN_MUX(brick, mux_gen);
			if (!GetGenerator(generator))
				generator = RF_GENERATOR_NONE;
		}
	}

	// lo generator
	else
	{
		if (GetLOGenerator())
			generator = (mode == RF_MUX_INPUT_A ? RF_GENERATOR_5 : RF_GENERATOR_NONE);
		else
		{
			generator = RF32_GEN_MUX(brick, mode == RF_MUX_INPUT_A ? RF_MODULE_2 : RF_MODULE_1);
			if (!GetGenerator(generator))
				generator = RF_GENERATOR_NONE;
		}
	}

	// return generator #
	return generator;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::SetupLOGenerator()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups the LO generator based on the RF frequency and the frequency offset
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF32_LO_DATA RF32_HARDWARE::SetupLOGenerator (const double offset, const double frequency, const bool fast_sync)
{
	// save LO IF frequency
	RF32_LO_DATA lo_data;
	lo_data.if_frequency = fabs(offset);

	// adjust frequency if applicable and calculate the actual LO frequency offset
	lo_data.offset = offset;
	if ((frequency + offset) > GetLOGenerator()->GetMaxFrequency() || (frequency + offset) < GetLOGenerator()->GetMinFrequency())
		lo_data.offset *= -1.0;

	// save LO frequecy
	lo_data.frequency = frequency + lo_data.offset;

	// get the LO level based on the RF frequency
	lo_data.level = RF32_DATA::GetLOLevel(frequency);

	// set LO generator frequency and level
	GetLOGenerator()->SetFrequencyAndLevel(lo_data.frequency, lo_data.level, fast_sync);

	// return LO data
	return lo_data;
}

// returns pointer to generator object by generator # (RF_GENERATOR_1 to RF_GENERATOR_5)
// Returns 0 (null ptr) for out of range generator index numbers.
RF32_GEN* RF32_HARDWARE::GetGenerator(const RF_GENERATOR g)
{
    int g1 = g - RF_GENERATOR_1;
    if ((g1 >= 0) && (g1 < RF32_GENERATORS))
        return Generators[g1];
    else
        return 0;
}

// sets pointer to generator object by generator # (RF_GENERATOR_1 to RF_GENERATOR_5 + RF_GENERTAOR_HMM)
// Silently ignores out of range generator index numbers.
void RF32_HARDWARE::SetGenerator(const RF_GENERATOR g, RF32_GEN* object)
{
    int g1 = g - RF_GENERATOR_1;
    if ((g1 >= 0) && (g1 < RF32_GENERATORS))
        Generators[g1] = object;
}

//#####################################################################################################################################################################################################
// OBJECT POINTERS
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::GetModule()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns a pointer to the module object by brick # (RF_BRICK_1..RF_BRICK_4) and module # (RF_MODULE_1..RF_MODULE_8)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF32_MODULE* RF32_HARDWARE::GetModule(const RF_BRICK brick, const RF_MODULE module)
{
	return GetBrick(brick) ? GetBrick(brick)->GetModule(module) : NULL;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::GetMuxModule()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns a pointer to the mux module object by brick # (RF_BRICK_1..RF_BRICK_4) and mux module # (RF_MODULE_1..RF_MODULE_3)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF32_MUX_MODULE* RF32_HARDWARE::GetMuxModule(const RF_BRICK brick, const RF_MODULE module)
{
	return GetBrick(brick) ? GetBrick(brick)->GetMuxModule(module) : NULL;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::GetPortModule()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns a pointer to the port module object by brick # (RF_BRICK_1..RF_BRICK_4) and module # (RF_MODULE_1..RF_MODULE_4)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF32_PORT_MODULE* RF32_HARDWARE::GetPortModule(const RF_BRICK brick, const RF_MODULE module)
{
	return GetBrick(brick) ? GetBrick(brick)->GetPortModule(module) : NULL;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::GetPortModule()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns a pointer to the port module object by port # (RF_PORT_1..RF_PORT_32)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF32_PORT_MODULE* RF32_HARDWARE::GetPortModule(const RF_PORT port)
{
	return GetBrick(RF32_BRICK_PORT(port)) ? GetBrick(RF32_BRICK_PORT(port))->GetPortModule(RF32_PORT_MOD_PORT(port)) : NULL;
}

//#####################################################################################################################################################################################################
// SUPPORT
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::Dump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_HARDWARE::Dump() 
{
    dump(Core::HWContext::getCurrentThreadHWContext(), std::cout);
}
