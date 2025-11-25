/***************************************************************************

	Copyright (C)  LTX 1988-2004. Allrights reserved.

	HWP - FX1 Hardware Primitives

	Created: Paul Tomashevskyi
      
 ***************************************************************************/

#include <stdio.h>
#include <assert.h>
#include <tr_typedefs.h>
#include <sys/types.h>
#include <unistd.h>
#include <FX1_RegHandler.hxx>
#include <tpa_test_context.h>
#if !defined(TESTER_CONFIG_H)
#endif

#ifndef FX1_EV_STORED_STATE_H
#include <FX1_ev_stored_state.h>
#endif

#ifndef ev_GetTime_hxx
#endif

#include <testerbus/resource/RsrcItemIter.h>
#include <testerbus/manager/TesterBusIf.h>        // for Core::TesterBusIf
#include <testerbus/manager/InstrumentTable.h>    // for Core::InstrumentTable
#include <instrument_generic/generic/Instrument.h>         // for Core::Instrument


#include <config/infrastructures/XseriesInfrastruc/databus/BusSM.h>   // for UTL_HWTYPE_HUGEBUS
// clude <xseries_hsio/HSIOGlobals.h>       // for UTL_HWTYPE_HSIO
#include <boost/lexical_cast.hpp>           // for lexical_cast<>()
#include <string>                           // for std::string
#include <stdexcept>                        // for std::out_of_range
#include <vector>                           // for std::vector
#include <map>                              // for std::map
#include <set>                              // for std::set
#include <config/infrastructures/PhxAdaptXInfra/XSysHugeReg.h>   // for XSysHugeReg
using namespace LTXC;
using namespace std;

/**********************************************************************************************/
// Testerbus interface.
/**********************************************************************************************/

// There are exactly 256 Envision Respources for HSIO on Xseries hardware
// (formerly #defined as hsiotx1p to hsiorx64n (in capital letters))
#define MAX_NUMBER_ENVISION_RESOURCES_ON_EX 256

#define ENABLE_HUGEBUS_DEBUG_MESSAGES 1

namespace /*static*/
{
	int      hwp_num_hsio_instances  = MAX_NUMBER_ENVISION_RESOURCES_ON_EX;
	bool     hwp_use_testerbus       = false;
	bool     hwp_use_testerbus_init  = false;

	const    Core::ResourceId *oneHugebusRsrcPerSlot = NULL;

	// formatTable[]
	//   contains the value to be put into bits 15..12 of the CPIX HugeTransfer address.
	//   It is pre-shifted to save time shifting a constant by a constant.
	//   Bit 11 (the big vs huge selection bit) is also set.
	unsigned int formatTable[] =
	{
    	/* EVt_INVALID_REG */ 0x00000800,
    	/* EVt_FMT0        */ 0x0000C800,
    	/* EVt_FMT1        */ 0x00000800,
    	/* EVt_FMT4        */ 0x00002800,
    	/* EVt_FMT8        */ 0x00003800,
    	/* EVt_FMT16       */ 0x00004800,
    	/* EVt_FMT32       */ 0x00005800,
    	/* EVt_FMT64       */ 0x00006800,
    	/* EVt_FMT128      */ 0x00007800,
    	/* EVt_FMT256      */ 0x00008800,
    	/* EVt_FMTTPA      */ 0x00000800, // What should this be?
    	/* EVt_FMTSWT      */ 0x00000800, // What should this be?
    	/* EVt_FMT2        */ 0x00001800,
    	/* EVt_FMT512      */ 0x00009800,
    	/* EVt_FMT1024     */ 0x0000A800,
    	/* EVt_FMT2048     */ 0x0000B800
	};


    class HugeBusRegMapper { // Create Core::RegisterBus compatible register map from RDBU table.
        XDB::RegisterTable regTable;
    public:
        HugeBusRegMapper(): regTable("XS-HugeBus") {
            int namColl(0);
            int addColl(0);
            for(int i(0);  reg_info[i].regformat >= 0; ++i) { // Last entry has -1 regformat.
                int regCode((reg_info[i].reg_base_addr >> 15) & 0x1ff);
                if (regCode != 0) { // Only map HugeBus items.
                    const XDB::RegisterInfo *rInfo(regTable.findReg(reg_info[i].reg_base_addr));
                    if (rInfo != 0) {
                        if (rInfo->getName() != reg_info[i].name) addColl++;
                    }
                    else if (regTable.findReg(reg_info[i].name)) namColl++;
                    else // Use XDB RegisterInfo.controlableBits() to contain the reg_info table index.
                        regTable.add(new XDB::RegisterInfo(reg_info[i].name, reg_info[i].reg_base_addr, 0, i));
                }
            }
            Cosmos::BitMask stuffedSlots;
            Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
            const Cosmos::BitMask &allSlots(iTbl.getAllSlots());
            const XDB::RegisterTable &nullTbl(XDB::RegisterTable::nullTable());
            for(Cosmos::BitMask::iterator sitr(allSlots.begin()); !sitr.atEnd(); ++sitr) {
                Core::Instrument *inst(iTbl.getInstrument(*sitr));
                if (inst) {
                    Core::RegisterBus *hbus(inst->getBus().findRegisterBus("HugeBus"));
                    if ((hbus != 0) && (&hbus->getRegisterTable() == &nullTbl)) {
                        hbus->updateRegTable(regTable); // Stuff table to any hugeBus with the null table.
                        stuffedSlots += *sitr;
                    }
                }
            }
        }
        ~HugeBusRegMapper() {}

    private: // Disallow copies of any kind.
        HugeBusRegMapper(const HugeBusRegMapper&);
        HugeBusRegMapper &operator=(const HugeBusRegMapper&);
    };
};

int32        hwp_first_hsio_instance = 0;
int32        hwp_last_hsio_instance  = hwp_num_hsio_instances - 1;
bool         hwp_hsio_do_slowdown    = false;
static std::vector<int> hwp_hsio_lookup;

/***********************************************************/

namespace /*static*/
{
	/***********************************************************/
	// normalizeHsioPinTBus()
	// Compute the normalized (0-based) Hugebus instance number for TesterBus.
	// Input could be either:
	//   a normalizedInstance, where (Pin HSIOTX1P is 0)
	//   an EnvisionInstance   (Pin HSIOTX1P is approximately 10996)
	//
	// Output:
	//   normalizedInstance

	static int normalizeHsioPinTBus(int32 instance)
	{
		int normalizedInstance = instance;
		if ((instance >= hwp_first_hsio_instance) && (instance <= hwp_last_hsio_instance))
		{
			// High numbers ... normalize by subtracting the HSIOTX1P offset
			// normalizes HSIO identifiers to start at zero as firmware requires
			normalizedInstance = instance - hwp_first_hsio_instance;   // First HSIO is 0
		}

		return normalizedInstance;

	} // end normalizeHsioPinTBus()

	/***********************************************************/
	// normalizeHsioPinXSeries()
	// Compute the normalized (0-based) Hugebus instance number.
	// Input could be either:
	//   a normalizedInstance, where (Pin HSIOTX1P is 0 for the first installed slot)
	//   an EnvisionInstance   (Pin HSIOTX1P is approximately 10996)
	//
	// Output:
	//   normalizedInstance

	static int normalizeHsioPinXSeries(int32 instance)
	{
		int normalizedInstance = instance;
		if ((instance >= hwp_first_hsio_instance) && (instance <= hwp_last_hsio_instance))
		{
			// High numbers ... normalize by subtracting the HSIOTX1P offset
			// normalizes HSIO identifiers to start at zero as firmware requires
			normalizedInstance = hwp_hsio_lookup[instance - hwp_first_hsio_instance];
		}
		else if ((instance >= 0) && (instance < hwp_num_hsio_instances))
			normalizedInstance = hwp_hsio_lookup[instance];

		return normalizedInstance;

	} // end normalizeHsioPinXSeries()


	/***********************************************************/

	// testerBusRsrcMap
	// This is the lookup table which converts Normalized (0-based) instance numbers
	// into the per-pin Testerbus Core::ResourceId object.
	// It is used when intercepting tr_write()./tr_read() to send to Testerbus.
	// Notes:
	// * There are 2 Resource managers, UTL and Core
	// * The UTL Resource manager has entries for all possible Envision channels,
	//   even if they are not installed. It contains EnvisionInstance numbers
	//   (aka UTL Digital pin numbers) which are assigned as follows:
	//     0-1023  ... 1024 FX1 pins, starting at 0
	// 10996-13555 ... 2560 HSIO pins, (actually starting at hwp_first_hsio_instance)
	// * By comparison, the testerbus Core::ResourceManager only has entries
	//   for resources which are actually installed. They are asigned dynamically
	//   and depend on which other boards are installed.
	// * This map has entries only for the resources which are actually installed,
	//   and use normalizedInstance's, not EnvisionInstances.
	// * Note that FX1 channel 0 and HSIO channel 0 are mutually exclusive,
	//   because 2 boards cannot physically be in the same slot,
	// * HSIO EnvisionInstance 10996 == normalizedInstance 0, = HSIOTX1P;
	//   which responses to Hugebus resource 0.

	std::map<unsigned int, const Core::ResourceId *> testerBusRsrcMap;

	// Keep track of which messages are printed, and only print one message
	// for each combination of function, register name, and instance
#ifdef ENABLE_HUGEBUS_DEBUG_MESSAGES
	std::map<std::string, std::set<int> > hugeBusMessagePrinted;
	bool enable_hugebus_debug_messages = false;
#endif /* ENABLE_HUGEBUS_DEBUG_MESSAGES */

	void build_hugebus_lookup_table()
	{
#if 1
		// setenv DEBUG_HUGEBUS_TESTERBUS_WAIT to wait here.
		// This occurs during driver initialization,
		// before the first hugebus read/write.
		char *waitHere = NULL;
		static bool alreadyCheckedEnv = false;
		if (!alreadyCheckedEnv) {
			waitHere = getenv("DEBUG_HUGEBUS_TESTERBUS_WAIT");
			alreadyCheckedEnv = true;
		}
		// In the debugger, set waitHere to 0 to exit the loop
		while (waitHere) {
			std::cout << "Waiting in build_hugebus_lookup_table() to attach debugger, PID = " << getpid() << std::endl;
			sleep(10);
		}
#endif /* debug */

		UTL_RESOURCE_MANAGER *UtlMgr = UTL_RESOURCE_MANAGER::GetResourceManager();
		int type = UtlMgr->GetResourceType("HSIO");
		UTL_RESOURCE_DESCRIPTOR *HSIO_Desc = (UTL_RESOURCE_DESCRIPTOR *) UtlMgr->GetDescriptorByIndex(type);

		// get the Testerbus Resource group for HugeSpace.

		Core::Resource allHugebusRsrces("XseriesHugeSpace");
		int itemCount = allHugebusRsrces.getNumResourceItems();

		Core::RsrcItemIter itr(allHugebusRsrces);
		int item = 0;
		for (itr.setBegin(); item < itemCount; ++item, ++itr)
		{
			const Core::ResourceId &pinId = itr.getFirstResourceItem();
			const std::string &pinName(pinId.getName());

			int envisionInstance = ((UTL_RESOURCE_DESCRIPTOR *)HSIO_Desc)->GetResource( pinName );
			int normalizedInstance = normalizeHsioPinTBus(envisionInstance);
			testerBusRsrcMap[normalizedInstance] = &pinId;

#if 0
			std::cout
				<< " pinName = " << pinName
				//	<< " busName = " << pinId.getRegisterBus().getName()
				<< " normalizedInstance = " << normalizedInstance
				<< std::endl;
#endif /* 0 */
		}

#ifdef ENABLE_HUGEBUS_DEBUG_MESSAGES
		static int print_resource_map = 0;
		if (print_resource_map)
		{

		if (testerBusRsrcMap.empty()) {
			std::cout << "No Hugebus resources" << std::endl;
		}
		else
		{
			std::cout << "Hugebus instance to TesterBus resource map:" << std::endl;
			map<unsigned int, const Core::ResourceId *> ::iterator busItr;
			busItr = testerBusRsrcMap.begin();

			while (busItr != testerBusRsrcMap.end())
			{
				int normalizedInstance((*busItr).first);
				const Core::ResourceId *pinId((*busItr).second);
				std::cout
					<< "  Instance[" << normalizedInstance
					<< "] = " << pinId->getName()
					<< std::endl;
				++busItr;
			}
			std::cout << std::endl;
		}

		} // print_resource_map
#endif /* ENABLE_HUGEBUS_DEBUG_MESSAGES */

	} // end build_hugebus_lookup_table()

	/***********************************************************/

	// Finds the Core::Resource for the specified zero-based instance, in the testerBusRsrcMap.
	// If it is not there, returns the NULL resource.
	//
	// Returns a pointer to a valid pin, or the NULL resource.
	// Instances are 0-based
	const Core::ResourceId &lookupTesterbusResource(const char *callerName, int instance, reg_names reg_name)
	{
		map<unsigned int, const Core::ResourceId *> ::iterator rsrcItr = testerBusRsrcMap.find(instance);
		if (rsrcItr != testerBusRsrcMap.end())
		{
			return *((*rsrcItr).second);
		}

#ifdef ENABLE_HUGEBUS_DEBUG_MESSAGES
		if (enable_hugebus_debug_messages)
		{
			std::string name_func_reg(callerName);
			name_func_reg += EV_NS(reg_info[reg_name].name);
			if ( !hugeBusMessagePrinted[name_func_reg].count(instance))
			{
				printf(
					"Error in %s(%s reg=%d fmt=%d) instance %d not found.\n",
					callerName,
					EV_NS(reg_info[reg_name].name),
					(int) reg_name,
					reg_info[reg_name].regformat,
					instance);

				hugeBusMessagePrinted[name_func_reg].insert(instance);
			}
		}
#endif /* ENABLE_HUGEBUS_DEBUG_MESSAGES */

		EV_BREAK(HWP_SOFTWARE, BIT_9, (fputs("hit return to continue ", stdout), getchar()));

		return Core::ResourceManager::Reference().getNullResourceItem();
	} // end lookupTesterbusResource(int instance);

	/***********************************************************/

	// use_testerbus()
	//   return TRUE if we are using testerbus.
	//
	// Algorithm:
	//   Use testerbus on phoenix.
	//   Also on Xseries if environment variable HSIO_USE_TESTERBUS is set
	//
	// Side effects:
	//   Sets "enable_hugebus_debug_messages" if setenv HSIO_USE_HUGEBUS != "0"
	//
	// Xseries does direct writes to Hugebus,
	// PHX writes are routed to Testerbus.

	bool use_testerbus()
	{
		if (hwp_use_testerbus_init) {
			return hwp_use_testerbus;
		}

		const std::string testerType(Core::TesterBusIf().getSystemConfiguratorName());
		bool        isPHX = !testerType.compare("PHX");
		const char *env   = getenv("HUGEBUS_USE_TESTERBUS");
		if (!env)   env   = getenv("HSIO_USE_TESTERBUS");
		hwp_use_testerbus = isPHX || (env != NULL);

#ifdef ENABLE_HUGEBUS_DEBUG_MESSAGES
		enable_hugebus_debug_messages = (env && strcmp(env, "0"));
		if (enable_hugebus_debug_messages)
		{
			std::cout
				<< "Hugebus debug messages are enabled: Each combination of missing instance, regname, and function will only be printed once"
				<< std::endl;
		}
#endif /* ENABLE_HUGEBUS_DEBUG_MESSAGES */

		if (hwp_use_testerbus) {
			build_hugebus_lookup_table();
			oneHugebusRsrcPerSlot = &Core::ResourceManager::Reference().getResourceId("XseriesHugeInstr");
		}
		hwp_use_testerbus_init = true;
		return hwp_use_testerbus;

	} // end use_testerbus()

	/***********************************************************/
	// normalizeHsioPin()
	// Compute the normalized (0-based) Hugebus instance number.
	// Input could be either:
	//   a normalizedInstance, where (Pin HSIOTX1P is 0)
	//   an EnvisionInstance   (Pin HSIOTX1P is approximately 10996)
	//
	// Output:
	//   normalizedInstance

	static int normalizeHsioPin(int32 instance)
	{
		if (use_testerbus())
		  return normalizeHsioPinTBus(instance);

		return normalizeHsioPinXSeries(instance);

	} // end normalizeHsioPin()


} // end unnamed namespace

/***********************************************************/

int evH_reghandler_get_sim()
{
    return (Core::TesterBusIf().isSimMode()) ? 1 : 0;
}

/**********************************************************************************************/
// tr_write_testerbus()
//   This is a private version lf "tr_write()" for testerbus writes,
//   which is called from the public tr_write, tr_write_hsio, tr_write_SS, etc.
//   It is the lowest-level "tr_write()" function for testerbus writes,
//
//   This is currently used on Phoenix only (hardware or simulated).
//
// It has one additional parameter so that the trace and error messages
// will report the correct function name.

static void tr_write_testerbus (const char *functionName, reg_names reg_name, int32 normalizedInstance, int32 value)
{
    static HugeBusRegMapper *regMapper(new HugeBusRegMapper); // trigger mapper creation on first hw access.

	EVt_reg_type_enum fmt = reg_info[reg_name].format;
	if ((fmt == EVt_FMT0) || ev_conf.GetAllPinWrite())
	{
        Phoenix::XSysHugeReg::setResourceId(*oneHugebusRsrcPerSlot);
	}
	else {
        Phoenix::XSysHugeReg::setResourceId(lookupTesterbusResource(functionName, normalizedInstance, reg_name));
	}

	// Compute the address in CpiX register format.
	// The resource will be added by write()

	unsigned int cpix_addr = (reg_info[reg_name].reg_base_addr & 0x00FF8000) >> 13; // 0-0xEFC
	cpix_addr |= formatTable[fmt];

    Phoenix::XSysHugeReg::write(cpix_addr, value);
}

/**********************************************************************************************/
// tr_write_hssBus()
//   This is a private version lf "tr_write()" for hssBox writes,
//   which is called from the public tr_write, tr_write_hsio, tr_write_SS, etc.
//   It is the lowest-level "tr_write()" function for HssBox writes,
//
//   This is for Xseries only (hardware or simulated).
//
// Purpose: Enum + instance to register address expansion and main tester register
//
// Parameters:
//   normalizedInstance is 0 for both HSIO pin 0 and FX1 pin 0 (which are mutually exclusive in hardware)
//   functionName is used so the trace and error messages report the correct function name.

static void tr_write_hssBus(const char *functionName, reg_names reg_name, int32 normalizedInstance, int32 value)
{
    static HugeBusRegMapper *regMapper(new HugeBusRegMapper); // trigger mapper creation on first hw access.

	// HSS bus hardware supports up to 4096 instances max
	tr_assert(normalizedInstance < 4096);
	unsigned32 reg_addr = reg_info[reg_name].reg_base_addr & 0xFFFFFFFC;
	if (normalizedInstance) {
		reg_addr += ((normalizedInstance & reg_info[reg_name].addr_mask) << reg_info[reg_name].addr_shift);
	}

	RTTS_TRACE4(TR_WRITE,"        %s(%s 0x%08X, 0x%08X)",
			functionName, EV_NS(reg_info[reg_name].name), reg_addr, value); 

	if (!reg_addr) {
		// send error message
		//Change requested by sharma for FX1 bring up
		printf ("********%s(reg_name = %d (%s) ,************\n ",
			functionName, reg_name, EV_NS(reg_info[reg_name].name));
		return;
	}

	// If we are on actual Xseries hardware, write to it
	if (!evH_reghandler_get_sim()) {
		ev_HssBox->poke(reg_addr, (unsigned int) value);
	}

} // end tr_write_hssBus ()


/**********************************************************************************************/
// tr_write()
//   bottom level write primitive for FX1/FX2 digital.
//   Also hooks to register simulator and verilog simulator.
//
// This function accepts the normalized resource,
// Also see tr_write_hsio().

void tr_write(reg_names reg_name, int32 normalizedInstance, int32 value)
{
	if (use_testerbus())
	{
		tr_write_testerbus("tr_write", reg_name, normalizedInstance, value);
	}
	else // This is an Xseries
	{
		tr_write_hssBus("tr_write", reg_name, normalizedInstance, value);
	}

	// If we are under simulator, do write to the simulator register cache
	if (tr_sp->hwp_to_reg_sim) {
		write_sim_reg((int32)reg_name, normalizedInstance, value);
	}

} // end tr_write ()

/***********************************************************/

void tr_set_hsio_resource_offset(int32 offset, int32 num_resources)
{
    hwp_first_hsio_instance = offset;
    hwp_last_hsio_instance = offset + (num_resources - 1);
    hwp_num_hsio_instances = num_resources;
    hwp_hsio_lookup.clear();
    hwp_hsio_lookup.resize(num_resources, -1);
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::GetResourceManager();
    struct xs_slot_instance_t {
        int slot;
        int inst;
    };
    static xs_slot_instance_t XS_Slots[] = { { 13, 0 }, { 21, 32 }, { 45, 64 }, { 53, 96 }, { 77, 128 }, { 85, 160 }, { 109, 192 }, { 117, 224 } };
    std::map<int, int> slot_lu;
    int ii;
    for (ii = 0; ii < sizeof(XS_Slots)/sizeof(XS_Slots[0]); ii++)
        slot_lu[XS_Slots[ii].slot] = XS_Slots[ii].inst;
    for (ii = 0; ii < num_resources; ii++) {
        int slot, chan;
        RM -> GetSlotAndChannel(offset + ii, slot, chan);
        std::map<int, int>::iterator it1 = slot_lu.find(slot);
        if (it1 != slot_lu.end())
            hwp_hsio_lookup[ii] = it1 -> second + (ii & 0x1F); 
    }
}

/***********************************************************/

void tr_write_hsio (reg_names reg_name, int32 instance, int32 value)
{
	int normalizedInstance = normalizeHsioPin(instance);

	if (use_testerbus())
	{
		tr_write_testerbus("tr_write_hsio", reg_name, normalizedInstance, value);
	}
	else // This is an Xseries
	{
		tr_write_hssBus("tr_write_hsio", reg_name, normalizedInstance, value);
	}

	// If we are under simulator, do write to the simulator register cache
	if (tr_sp->hwp_to_reg_sim) {
		write_sim_reg((int32)reg_name, normalizedInstance, value);
	}

	if (hwp_hsio_do_slowdown) {
		double start_time = ev_GetTime();
		while ((ev_GetTime() - start_time) < 2e-6);
	}

} // end tr_write_hsio()

/***********************************************************/

// This function writes to two instances of boards for the Delta STE (512 pins) or it writes to
//   four board instances for the Fusion HF (1024 pins). The Delta STE has two TPATs to interface
//   to 512 tester pins while The Fusion HF has a single TPAT to interface to 1024 tester pins.
//   The Fusion HF TSINT boards need the multiple writes when not in "all pin write" mode.

void tr_write_2TP (reg_names reg_name, int32 instance, int32 value)
{
    tr_write (reg_name, instance, value);
}

/* ************************************************************************* */
// This function must not be called for HSIO.  See tr_write_SS_hsio().

void tr_write_SS (reg_names reg_name, int32 normalizedInstance, int32 value)
{
	if (use_testerbus())
	{
		tr_write_testerbus("tr_write_SS", reg_name, normalizedInstance, value);
	}
	else // This is an Xseries
	{
		tr_write_hssBus("tr_write_SS", reg_name, normalizedInstance, value);
	}

	// If we are under simulator, do write to the simulator register cache
	if (tr_sp->hwp_to_reg_sim) {
		write_sim_reg((int32)reg_name, normalizedInstance, value);
	}

	if (evReg.CheckFlag(reg_name, EV_REGFLAG_DIGSS))
	{
		Current_SS_Open->WriteDigSS (reg_name, normalizedInstance, value);
		return;
	}

	unsigned32 reg_addr = reg_info[reg_name].reg_base_addr & 0xFFFFFFFC;
	if (normalizedInstance) {
		reg_addr += ((normalizedInstance & reg_info[reg_name].addr_mask) << reg_info[reg_name].addr_shift);
	}

	Current_SS_Open->Write(ev_sb_blk::LTX_AddrDataPair, reg_addr, value);

} // tr_write_SS ()

/* ************************************************************************* */

void tr_write_SS_hsio(reg_names reg_name, int32 instance, int32 value)
{
	int normalizedInstance = normalizeHsioPin(instance);

	tr_write_SS (reg_name, normalizedInstance, value);
} // end tr_write_SS_hsio()

/* ************************************************************************* */

// This function writes to two instances of boards for the Delta STE (512 pins) or it writes to

void tr_write_2TP_SS (reg_names reg, int32 instance, int32 value)
{
    tr_write_SS (reg, instance, value);
}
/* ************************************************************************* */

static int tr_read_testerbus(const char *functionName, reg_names reg_name, int32 normalizedInstance)
{
	bool allPinWasSet = ev_conf.GetAllPinWrite();
	if (allPinWasSet) {
		// Switch off the AllPinWrite bit, (restore before returning)
		evReg.Write (CBALL, 0, BIT_1);
	}

    Phoenix::XSysHugeReg::setResourceId(lookupTesterbusResource(functionName, normalizedInstance, reg_name));

	// Compute the address in CpiX register format.
	// The resource will be added by read()

	EVt_reg_type_enum fmt = reg_info[reg_name].format;
	unsigned int cpix_addr = (reg_info[reg_name].reg_base_addr & 0x00FF8000) >> 13; // 0-0xEFC
	cpix_addr |= formatTable[fmt];

	unsigned int result = Phoenix::XSysHugeReg::read(cpix_addr);

	if (allPinWasSet) {
		evReg.Write (CBALL, 0, BIT_1 | BIT_0);
	}
	return result;

} // end tr_read_testerbus()

/* ************************************************************************* */

static int tr_read_hssBus(const char *functionName, reg_names reg_name, int32 normalizedInstance)
{
	tr_assert(normalizedInstance <= 4096);
	unsigned32 reg_addr = reg_info[reg_name].reg_base_addr;
	if (normalizedInstance) {
		reg_addr += ((normalizedInstance & reg_info[reg_name].addr_mask) << reg_info[reg_name].addr_shift);
	}

	EV_ASSERT4(!(reg_addr & 0x2),
		"%s( %d, %d ) illegal address 0x%08X for a long word read", 
		functionName, reg_name, normalizedInstance, reg_addr);			/* should be word address only */
	RTTS_TRACE2(TR_READ,"        %s(0x%08X)", functionName, reg_addr);

	if (!reg_addr) {
		// send error message
		//Change requested by sharma for FX1 bring up
		printf ("********%s(reg_name = %d (%s) ,************\n",
			functionName, reg_name, EV_NS(reg_info[reg_name].name));
		
		return 0;
	}  

	unsigned int result;
	if (tr_sp->hwp_to_reg_sim) {
		result = read_sim_reg((int32)reg_name,normalizedInstance);
	}
	else {

		if (evH_reghandler_get_sim()) {
			return 0;
		}

		if (tr_sp->hwp_to_hw)
		{
			if (ev_conf.GetAllPinWrite() == TRUE) {
				evReg.Write (CBALL, 0, BIT_1);	// Switch off the AllPinWrite bit
				ev_HssBox->peek(reg_addr, result);
				evReg.Write (CBALL, 0, BIT_1 | BIT_0);
			}
			else {
				ev_HssBox->peek(reg_addr, result);
			}
		}
	}
	RTTS_TRACE3(TR_READ,"                  %s (0x%08X) = 0x%08X",
		functionName, reg_addr, result);
	return(result);

} // end tr_read_hssBus()

/* *****************************************************************************
   Routine: tr_read (bottom level read primitive)
   Purpose: Enum + instance to register address expansion and main tester register
	    read driver. Also hooks to register simulator and verilog simulator.
   ***************************************************************************** */

int32 tr_read(reg_names reg_name, int32 normalizedInstance)
{
	unsigned int result;

	if (use_testerbus())
	{
		result = tr_read_testerbus("tr_read", reg_name, normalizedInstance);

		if (tr_sp->hwp_to_reg_sim) {
			result = read_sim_reg((int32)reg_name, normalizedInstance);
		}

	} else {
		result = tr_read_hssBus   ("tr_read", reg_name, normalizedInstance);
	}

	return(result);

} // tr_read ()

/* ************************************************************************* */

int32 tr_read_hsio(reg_names reg_name, int32 instance)
{
	int normalizedInstance = normalizeHsioPin(instance);
	unsigned int result;

	if (use_testerbus())
	{
		result = tr_read_testerbus("tr_read_hsio", reg_name, normalizedInstance);

		if (tr_sp->hwp_to_reg_sim) {
			result = read_sim_reg((int32)reg_name,normalizedInstance);
		}

	} else {
		result = tr_read_hssBus   ("tr_read_hsio", reg_name, normalizedInstance);
	}

	return(result);

} // tr_read_hsio ()

/* ************************************************************************* */

// This function writes to two instances of boards for the Delta STE (512 pins) or it writes to

/* *****************************************************************************
   Routine: tr_read_busy_poll (to tr_read with busy polling on busy_bit)
   Purpose: do tr_read and verify that the busy bit on FX1 is not set.
            If the busy is set, keep polling until busy goes away, reset is 
            encountered, or timeout occurs.
   ***************************************************************************** */

int32 tr_read_busy_poll(reg_names reg_name, int32 instance)
{
    int32 value = 0;
    int32 tmout = 0;
    while(((value = tr_read (reg_name, instance)) & EVr_LEVEL_BUSY_BIT ) && (tmout <= TR_READ_BUSY_TIMEOUT_LOOP)) {
      if (ev_tpa_pause_flag || (tmout == TR_READ_BUSY_TIMEOUT_LOOP)) // reset has been executed or timeout occurred
	return 0x7FFFFFFF;
      ev_delay (20e-6);
      tmout++;
    }
    return value;
}

/* ****************************************************************************/

// Following externs are defined in FX1_RegHandler.cxx
extern ev_GlobalAllPinReadStruct *ev_GlobalRegReadLookup;
extern void InitializeGlobalRegReadLookup ();

/* ****************************************************************************
   Routine: tr_read_FirstInstancePerSystem (bottom level read primitive)
   Purpose: This premitive is used for reading global registers (Fmt == FMT000).
            It would read only first instance of local register (per active segment),
	    as its expected that all the local instance of this register (per active
	    segment) would have same value.
   **************************************************************************** */

int32 tr_read_FirstInstancePerSystem (reg_names reg_name, int32 /* instance */)
{
    int32 reg_value = 0;
    if (ev_GlobalRegReadLookup == NULL) {
	InitializeGlobalRegReadLookup ();
    }
    if ((reg_name > FIRST_REG) && (reg_name < LAST_REG)) {
	reg_value = ev_conf.ReadFirstInstancePerSystem (ev_GlobalRegReadLookup[reg_name]);
    }
    return (reg_value);
}

/* ****************************************************************************
   Routine: tr_read_FirstInstancePerBoard (bottom level read primitive)
   Purpose: This premitive is used for reading global registers (Fmt == FMT000).
            It would read first instance of local register (per active segment) per
	    board, as its expected that all the local instance of this register
	    (per active segment) per board would have same value but potentially
	    could have different value per board.
   **************************************************************************** */

int32 tr_read_FirstInstancePerBoard (reg_names reg_name, int32 /* instance */)
{
    int32 reg_value = 0;
    if (ev_GlobalRegReadLookup == NULL) {
	InitializeGlobalRegReadLookup ();
    }
    if ((reg_name > FIRST_REG) && (reg_name < LAST_REG)) {
	reg_value = ev_conf.ReadFirstInstancePerBoard (ev_GlobalRegReadLookup[reg_name]);
    }
    return (reg_value);
}

/* ****************************************************************************
   Routine: tr_read_AllInstancePerSystem (bottom level read primitive)
   Purpose: This premitive is used for reading global registers (Fmt == FMT000).
            It would read all instances of local register(s) (per active segment),
	    as its expected that one or more of the local instance of this register
	    (per active segment) could have different value.
   **************************************************************************** */

int32 tr_read_AllInstancePerSystem (reg_names reg_name, int32 /* instance */)
{
    int32 reg_value = 0;
    if (ev_GlobalRegReadLookup == NULL) {
	InitializeGlobalRegReadLookup ();
    }
    if ((reg_name > FIRST_REG) && (reg_name < LAST_REG)) {
	reg_value = ev_conf.ReadAllInstancePerSystem (ev_GlobalRegReadLookup[reg_name]);
    }
    return (reg_value);
}

/* ****************************************************************************
   Routine: tr_read_AllPinRead (bottom level read primitive)
   Purpose: This premitive is used for reading non-global registers (Fmt != FMT000)
            under AllPinRead mode.
            It would read all instance(s) of give register for active segment.
	    The returned value is OR of values read from differnt local register(s).
   **************************************************************************** */

int32 tr_read_AllPinRead (reg_names reg_name, int32 /* instance */)
{
    int32 reg_value = 0;
    if ((reg_name > FIRST_REG) && (reg_name < LAST_REG)) {
	reg_value = ev_conf.AllPinRead (reg_name);
	RTTS_TRACE1(TR_READ,"        tr_read_AllPinRead (%s)" , EV_NS(reg_info[reg_name].name));
    }
    return (reg_value);
}

int32 tr_read_AllPinRead_hsio (reg_names reg_name, int32 /* instance */)
{
    int32 reg_value = 0;
    if ((reg_name > FIRST_REG) && (reg_name < LAST_REG))
	reg_value = ev_conf.AllHsioRead(reg_name);
    return reg_value;
}

/* *****************************************************************************/

const int FX1_MAX_SYNC_BUS_RESOURCES = MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE;

struct FX1_TGData_Registers {
    reg_names	TGDataReg;
    unsigned32	TGDataRegWPBits;
};

FX1_TGData_Registers TGData_Regs[] = {
    { TGD1   , 0x00000000 },
    { TGD2   , 0x00000000 },
    { TGD3   , 0x00000000 },
    { TGD4   , 0x00000000 },
    { TGD12EV, 0x00A000A0 },
    { TGD34EV, 0x00A000A0 },
    { TGR1   , 0x00000000 },
    { TGR2   , 0x00000000 },
    { TGR3   , 0x00000000 },
    { TGR4   , 0x00000000 },
    { TGR12EV, 0x00A000A0 },
    { TGR34EV, 0x00A000A0 }
};

const int NUM_TG_DATA_REGS = sizeof (TGData_Regs) / sizeof (FX1_TGData_Registers);

FX1_TGData_Registers TGDnCTC_Regs[] = {
    { TGD1CTC   , 0x00000000 },
    { TGD2CTC   , 0x00000000 },
    { TGD3CTC   , 0x00000000 },
    { TGD4CTC   , 0x00000000 },
    { TGD12EVCTC, 0x00A000A0 },
    { TGD34EVCTC, 0x00A000A0 }
};

const int NUM_TGDnCTC_DATA_REGS = sizeof (TGDnCTC_Regs) / sizeof (FX1_TGData_Registers);
const int NUM_SYNC_BUS_TGDnCTC_WS = 2;

struct FX1_Timing_SS_SyncBus_struct {
    unsigned32 VXSCMDCT_data;
    unsigned32 VXMSBCPER_data;
    unsigned32 TGDnCTC_data [NUM_SYNC_BUS_TGDnCTC_WS][NUM_TGDnCTC_DATA_REGS];
    unsigned32 FAFMTMDCTC_data;
};

class FX1_Timing_SS_Cache {
private:
    EV_Pgid	Pgid;
    int		StartMarkerWS;
    int		EndMarkerWS;
    int		StartPeriodWS;
    int		EndPeriodWS;
    int		NumSyncBusResources;
    int		SyncBusResources [FX1_MAX_SYNC_BUS_RESOURCES];
    boolean	Tch_1_Used [MAX_TESTER_PINS_ARRAYSIZE];
    boolean	Tch_4_Used [MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PATI];
    boolean	SoftwareTGStoredState;

    unsigned32	BASE_PER_data;
//     unsigned32	BASE_PER_2_data;
    unsigned32	TG_data [MAX_TESTER_PINS_ARRAYSIZE][TOTAL_WAVEFORM_SETS][NUM_TG_DATA_REGS];
    unsigned32	TSPER_data [TOTAL_GLOBAL_PERIODS];
    unsigned32	FASCPER_data [MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PATI][TOTAL_GLOBAL_PERIODS];
    FX1_Timing_SS_SyncBus_struct SyncBusRecords [FX1_MAX_SYNC_BUS_RESOURCES];

public:
    FX1_Timing_SS_Cache (EV_Pgid Pgid, int StartMarkerWS, int EndMarkerWS, int StartPeriodWS, int EndPeriodWS, int *SyncBusResources, int NumSyncBusResources);
    ~FX1_Timing_SS_Cache ();
    void DebugDump (FILE *fp = stderr, int indent = 1) const;
};

FX1_Timing_SS_Cache::
FX1_Timing_SS_Cache (EV_Pgid pgid, int start_marker_ws, int end_marker_ws, int start_period_ws, int end_period_ws, int *sync_bus_resources, int num_sync_bus_resources) :
    Pgid (pgid),
    StartMarkerWS (start_marker_ws),
    EndMarkerWS (end_marker_ws),
    StartPeriodWS (start_period_ws),
    EndPeriodWS (end_period_ws)
{
    // Preset/clear the cache arrays
    memset ((void *) Tch_1_Used, FALSE, sizeof (Tch_1_Used));
    memset ((void *) Tch_4_Used, FALSE, sizeof (Tch_4_Used));
    memset ((void *) TG_data,        0, sizeof (TG_data));
    memset ((void *) TSPER_data,     0, sizeof (TSPER_data));
    memset ((void *) FASCPER_data,   0, sizeof (FASCPER_data));

    // Update the Tch_1_Used and Tch_4_Used for given Pgid
    int t_pin = 0;
    int last_pin = 0;
    TPAChannelIterator ch_iter (Pgid);
    int pin_count = 0;
    while (((last_pin = ch_iter.Next ()) != TR_NULL_PIN) && (pin_count < 2)) {
	pin_count++;
	t_pin = last_pin;
    }
 
    int NumTCh_1 = 0;
    if (pin_count == 1) {
	if ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS)) {
	    NumTCh_1++;
	    Tch_1_Used[t_pin                ] = TRUE;
	    Tch_4_Used[t_pin / PINS_PER_PATI] = TRUE;
	}
    }
    else if (pin_count > 1) {
	EV_HWP_PIN_LOOP (Pgid, site, tch_1, TRUE,
			 {
			     if ((tch_1 >= 0) && (tch_1 < MAX_TESTER_PINS)) {
				 NumTCh_1++;
				 Tch_1_Used[tch_1                ] = TRUE;
				 Tch_4_Used[tch_1 / PINS_PER_PATI] = TRUE;
			     }
			 }
			 );
    }

    // Update the SyncBus Resources (by copying directly from what user supplies)
    if ((num_sync_bus_resources > 0) && (num_sync_bus_resources < FX1_MAX_SYNC_BUS_RESOURCES) && (sync_bus_resources != NULL)) {
	NumSyncBusResources = num_sync_bus_resources;
	memcpy (SyncBusResources, sync_bus_resources, sizeof (int) * num_sync_bus_resources);
    }
    else {	// Invalid NumSyncBusResources results in no SyncBus save/restore
	NumSyncBusResources = 0;
    }
    SoftwareTGStoredState = ev_FX1_DPM_SS::GenerateSoftwareTGStoredState (EndMarkerWS - StartMarkerWS + 1, NumTCh_1);
}

extern int32 FATSPTR_MSD_Convert (int32 fatsptr_value);		// Defined in $ms/hw_primitives/tpa_primitives/reg_exception/FX1/ex_SWFFX.cxx

FX1_Timing_SS_Cache::
~FX1_Timing_SS_Cache ()
{
    // Nothing to do at present
}

void FX1_Timing_SS_Cache::
DebugDump (FILE *fp, int indent) const
{
    if (fp == NULL) {
	fp = stderr;
    }
    if (fp != NULL) {
	fprintf (fp, "%sDebugDump of FX1_Timing_SS_Cache:\n", ev_Indent (indent));
	fprintf (fp, "%sStartMarkerWS = %3d, EndMarkerWS = %3d, StartPeriodWS = %2d, EndPeriodWS = %2d\n", ev_Indent (indent + 1), StartMarkerWS, EndMarkerWS, StartPeriodWS, EndPeriodWS);

	// Step 1 : Dump BasePeriod related variables/registers
	fprintf (fp, "%sBASE_PER_data = %u (0x%08x)", ev_Indent (indent + 1), BASE_PER_data, BASE_PER_data);
	// fprintf (fp, "%sBASE_PER_2_data = %u (0x%08x)", BASE_PER_2_data, BASE_PER_2_data);

	// Step 2 : Dump Marker events and timings (TGD[1..4], TGD[12,34]EV, TGR[1..4], TGR[12,34]EV)
	for (int tch_1 = 0; tch_1 < MAX_TESTER_PINS; tch_1++) {
	    if (Tch_1_Used[tch_1] == TRUE) {
		for (int marker_ws = StartMarkerWS; marker_ws <= EndMarkerWS; marker_ws++) {
		    fprintf (fp, "%stch_1 = %4d, MarkerWS = %d (0x%02x)\n", ev_Indent (indent + 2), tch_1, marker_ws, marker_ws);
		    for (int reg_index = 0; reg_index < NUM_TG_DATA_REGS; reg_index++) {
			unsigned32 TG_value = TG_data [tch_1][marker_ws][reg_index];
			fprintf (fp, "%s%s = %d (0x%02x)\n", ev_Indent (indent + 3), EV_NS(reg_info[TGData_Regs[reg_index].TGDataReg].name), TG_value, TG_value);
		    }
		}
	    }
	}

	// Step 3 : Dump TSPER and FASCPER data
	for (int period_ws = StartPeriodWS; period_ws <= EndPeriodWS; period_ws++) {
	    unsigned32 TSPER_value = TSPER_data [period_ws];
	    fprintf (fp, "%sPeriodWS = %2d (0x%02x), TSPER_value = %u (0x%08x)\n", ev_Indent (indent + 2), period_ws, period_ws, TSPER_value, TSPER_value);
	    for (int tch_4 = 0; tch_4 < MAX_TESTER_PINS; tch_4 += PINS_PER_PATI) {
		if (Tch_4_Used[tch_4 / PINS_PER_PATI] == TRUE) {
		    unsigned32 FASCPER_value = FASCPER_data [tch_4 / PINS_PER_PATI][period_ws];
		    fprintf (fp, "%sPeriodWS = %2d (0x%02x), tch_4 = %4d, FASCPER_value = %u (0x%08x)\n", ev_Indent (indent + 3), period_ws, period_ws, tch_4, FASCPER_value, FASCPER_value);
		}
	    }
	}

	// Step 4 : Dump VXSCMDCT, VXMSBCPER, TGD[1-4]CTC, TGD[12-34]EVCTC, FAFMTMDCTC
	for (int sync_resource_index = 0; sync_resource_index < NumSyncBusResources; sync_resource_index++) {
	    int sync_t_pin = SyncBusResources[sync_resource_index];
	    if ((sync_t_pin >= 0) && (sync_t_pin < MAX_TESTER_PINS)) {
		unsigned32 VXSCMDCT_value   = SyncBusRecords [sync_resource_index].VXSCMDCT_data;
		unsigned32 VXMSBCPER_value  = SyncBusRecords [sync_resource_index].VXMSBCPER_data;
		unsigned32 FAFMTMDCTC_value = SyncBusRecords [sync_resource_index].FAFMTMDCTC_data;
		fprintf (fp, "%sSyncBusResources [%d] : sync_t_pin = %4d, VXSCMDCT_value = %u (0x%08x), VXMSBCPER_value = %u (0x%08x), FAFMTMDCTC_value = %u (0x%08x)\n", ev_Indent (indent + 2), sync_resource_index, sync_t_pin, VXSCMDCT_value, VXSCMDCT_value, VXMSBCPER_value, VXMSBCPER_value, FAFMTMDCTC_value, FAFMTMDCTC_value);
		for (int sync_bus_ws = 0; sync_bus_ws < NUM_SYNC_BUS_TGDnCTC_WS; sync_bus_ws++) {
		    fprintf (fp, "%sSyncBusWS = %2d (0x%02x)\n", ev_Indent (indent + 2), sync_bus_ws, sync_bus_ws);
		    for (int reg_index = 0; reg_index < NUM_TGDnCTC_DATA_REGS; reg_index++) {
			unsigned32 TG_value = SyncBusRecords [sync_resource_index].TGDnCTC_data [sync_bus_ws][reg_index];
			fprintf (fp, "%s%s = %d (0x%02x)\n", ev_Indent (indent + 3), EV_NS(reg_info[TGDnCTC_Regs [reg_index].TGDataReg].name), TG_value, TG_value);
		    }
		}
	    }
	}
    }
}

/* ***************************************************************************** */

/* ***************************************************************************** */

class FX1_LowSpeed_SS_Cache {
private:
    EV_Pgid	Pgid;
    int		SitePerTCh   [MAX_TESTER_PINS_ARRAYSIZE];
    boolean	Tch_1_Used   [MAX_TESTER_PINS_ARRAYSIZE];
    boolean	Tch_4_Used   [MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PATI];
    boolean	Tch_16_Used  [MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE];

    unsigned32	TGMODE_data  [MAX_TESTER_PINS_ARRAYSIZE];
    unsigned32	FAFMTMD_data [MAX_TESTER_PINS_ARRAYSIZE];
    unsigned32	DCLCR_data   [MAX_TESTER_PINS_ARRAYSIZE];
    unsigned32	MSFMM_data   [MAX_TESTER_PINS_ARRAYSIZE];
    unsigned32	VXSCMD_data  [MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PATI];
    unsigned32	PSTMUX_data  [MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PATI];
    unsigned32	FAPFM_data   [MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE];
    unsigned32	TMUSEL_data  [MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE];

public:
    FX1_LowSpeed_SS_Cache (EV_Pgid Pgid);
    ~FX1_LowSpeed_SS_Cache ();
    void DebugDump (FILE *fp = stderr, int indent = 1) const;
};

FX1_LowSpeed_SS_Cache::
FX1_LowSpeed_SS_Cache (EV_Pgid pgid) :
    Pgid (pgid)
{
    memset (SitePerTCh, ev_NoSite, sizeof (SitePerTCh));
    memset (Tch_1_Used,     FALSE, sizeof (Tch_1_Used));
    memset (Tch_4_Used,     FALSE, sizeof (Tch_4_Used));
    memset (Tch_16_Used,    FALSE, sizeof (Tch_16_Used));
    memset (TGMODE_data,        0, sizeof (TGMODE_data));
    memset (FAFMTMD_data,       0, sizeof (FAFMTMD_data));
    memset (DCLCR_data,         0, sizeof (DCLCR_data));
    memset (MSFMM_data,         0, sizeof (MSFMM_data));
    memset (VXSCMD_data,        0, sizeof (VXSCMD_data));
    memset (PSTMUX_data,        0, sizeof (PSTMUX_data));
    memset (FAPFM_data,         0, sizeof (FAPFM_data));
    memset (TMUSEL_data,        0, sizeof (TMUSEL_data));

    // Update the Tch_1_Used and Tch_4_Used for given Pgid
    int t_pin = 0;
    int last_pin = 0;
    int t_site = ev_NoSite;
    TPAChannelIterator ch_iter (Pgid);
    int pin_count = 0;
    while (((last_pin = ch_iter.Next ()) != TR_NULL_PIN) && (pin_count < 2)) {
	pin_count++;
	t_pin = last_pin;
	t_site = ch_iter.Site ();
    }
 
    if (pin_count == 1) {
	if ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS)) {
	    SitePerTCh [t_pin                ] = t_site;
	    Tch_1_Used [t_pin                ] = TRUE;
	    Tch_4_Used [t_pin / PINS_PER_PATI] = TRUE;
	    Tch_16_Used[t_pin / PINS_PER_PE  ] = TRUE;
	}
    }
    else if (pin_count > 1) {
	EV_HWP_PIN_LOOP (Pgid, site, tch_1, TRUE,
			 {
			     if ((tch_1 >= 0) && (tch_1 < MAX_TESTER_PINS)) {
				 SitePerTCh [tch_1                ] = site;
				 Tch_1_Used [tch_1                ] = TRUE;
				 Tch_4_Used [tch_1 / PINS_PER_PATI] = TRUE;
				 Tch_16_Used[tch_1 / PINS_PER_PE  ] = TRUE;
			     }
			 }
			 );
    }
}

FX1_LowSpeed_SS_Cache::
~FX1_LowSpeed_SS_Cache ()
{
    // Nothing to do at present
}

#define PSTMUX_WP_BITS 0x8000
#define TMUSEL_WP_BITS 0x8124

void FX1_LowSpeed_SS_Cache::
DebugDump (FILE *fp, int indent) const
{
    if (fp == NULL) {
	fp = stderr;
    }
    if (fp != NULL) {
	fprintf (fp, "%sDebugDump of FX1_LowSpeed_SS_Cache:\n", ev_Indent (indent));
	fprintf (fp, "%sPgid = %d\n", ev_Indent (indent + 1), (int) Pgid);

	// Step 1 : Dump FMT001 registers (TGMODE, FAFMTMD, DCLCR, MSFMM)
	fprintf (fp, "%sDump FMT001 registers (TGMODE, FAFMTMD, DCLCR, MSFMM)\n", ev_Indent (indent + 1));
	for (int tch_1 = 0; tch_1 < MAX_TESTER_PINS; tch_1++) {
	    if (Tch_1_Used[tch_1] == TRUE) {
		fprintf (fp, "%sSitePerTCh[%4d] = %2d, TGMODE = 0x%08x, FAFMTMD = 0x%08x, DCLCR = 0x%08x, MSFMM = 0x%08x\n", ev_Indent (indent + 2), tch_1, SitePerTCh[tch_1], TGMODE_data [tch_1], FAFMTMD_data [tch_1], DCLCR_data [tch_1], MSFMM_data [tch_1]);
	    }
	}

	// Step 2 : Dump FMT004 registers (VXSCMD)
	fprintf (fp, "%sDump FMT004 registers (VXSCMD)\n", ev_Indent (indent + 1));
	for (int tch_4 = 0; tch_4 < MAX_TESTER_PINS; tch_4 += PINS_PER_PATI) {
	    if (Tch_4_Used[tch_4 / PINS_PER_PATI] == TRUE) {
		fprintf (fp, "%sVXSCMD[%4d] = 0x%08x\n", ev_Indent (indent + 2), tch_4, VXSCMD_data [tch_4]);
		fprintf (fp, "%sPSTMUX[%4d] = 0x%08x\n", ev_Indent (indent + 2), tch_4, PSTMUX_data [tch_4]);
	    }
	}

	// Step 3 : Dump FMT016 registers (FAPFM)
	fprintf (fp, "%sDump FMT016 registers (FAPFM)\n", ev_Indent (indent + 1));
	for (int tch_16 = 0; tch_16 < MAX_TESTER_PINS; tch_16 += PINS_PER_PE) {
	    if (Tch_16_Used[tch_16 / PINS_PER_PE] == TRUE) {
		fprintf (fp, "%sFAPFM [%4d] = 0x%08x\n", ev_Indent (indent + 2), tch_16, FAPFM_data  [tch_16]);
		fprintf (fp, "%sTMUSEL[%4d] = 0x%08x\n", ev_Indent (indent + 2), tch_16, TMUSEL_data [tch_16]);
	    }
	}
    }
}

/* ***************************************************************************** */

#if defined(PHASE_TPA)

// EVr_PT_CALC_ADDR_HSIO()
// Compute the PeekPoke register and instance to generate a combined register address.
// Instance Input could be either:
//   a normalizedInstance, where (Pin HSIOTX1P is 0)
//   an EnvisionInstance   (Pin HSIOTX1P is approximately 10996)
//   RegisterName.
// Output:
//   register pointer of a computed normalized instance and register address.

void EVr_PT_CALC_ADDR_HSIO(unsigned32 &addressReg, reg_names reg_name, int32 instance)
{
  int32  normalizedInstance= normalizeHsioPin( instance);

  EVr_PT_CALC_ADDR(addressReg,reg_name,normalizedInstance);
  
} // end getRegPtr()


void EVr_PT_WRITE (reg_names xreg, int pin, int32 xaddr, int32 xdata)
{
#if !defined(NO_TPAT)
	if (use_testerbus())
	{
		tr_write_testerbus("EVr_PT_WRITE", xreg, /*normalizedInstance*/ pin, xdata);
	}
	else if (!evH_reghandler_get_sim())
	{
		ev_HssBox -> poke ((unsigned32)xaddr, (unsigned int) xdata);
	}
	else if (tr_sp->hwp_to_reg_sim)
	{
		write_sim_reg((int32)xreg, pin, xdata);
	}
#endif
}

/* ***************************************************************************** */

int32 EVr_PT_READ (reg_names xreg, int pin, int32 xaddr)
{
	unsigned int result = 0;
#if !defined(NO_TPAT)
	if (!evH_reghandler_get_sim() && use_testerbus())
	{
		result = tr_read_testerbus("EVr_PT_READ", xreg, /*normalizedInstance*/ pin);
	}
	else if (tr_sp->hwp_to_reg_sim)
	{
		result = read_sim_reg((int32)xreg, pin);
	}
	else if (!evH_reghandler_get_sim())
	{
		ev_HssBox -> peek((unsigned32)xaddr, result);
	}
#endif
	return (result);
}

/* ***************************************************************************** */

void EVr_PT_ALL_REG_WRITE (reg_names xreg, int pin, int32 xaddr, int32 xdata)
{
#if !defined(NO_TPAT)
	if (evH_reghandler_get_sim())
	{
		return;
	}
	if (use_testerbus())
	{
		tr_write_testerbus("EVr_PT_ALL_REG_WRITE", xreg, /*normalizedInstance*/ pin, xdata);
	}
	else
	{
		ev_HssBox -> poke ((unsigned32)xaddr, (unsigned int) xdata);
	}
#endif
}

#endif	// of #if defined(PHASE_TPA)

/* ***************************************************************************** */

boolean
ev_VLSI_clear_upper_timesets ()
{
    boolean return_status = TRUE;
    TR_DEBUG0 (EV_STORED_STATE, BIT_23, 0, "Enter ev_VLSI_clear_upper_timesets ()");
    evReg.Write( CBALL, 0, 3);
    for (int ts = TOTAL_TIMING_SETS; ts < TOTAL_WAVEFORM_SETS; ts++) {
	evReg.Write (FATSPTR, 0, ts | EVr_FATSPTR_WP);
	tr_write(TGD1, 0, 0);
	evReg.Write (TGD12EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker
	evReg.Write (TGD34EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker       
	evReg.Write (TGR12EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker
	evReg.Write (TGR34EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker
    }
    evReg.Write( CBALL, 0, 2);
    TR_DEBUG1 (EV_STORED_STATE, BIT_23, 0, "Exit  ev_VLSI_clear_upper_timesets () = %d", return_status);
    return (return_status);
}

/* ***************************************************************************** */


static int32 SQST_value_cache [ev_MaxSegment];
static boolean NeedToRestoreSEGEN = FALSE;
static int32 SEGEN_value_for_SQST = 0;

// This function is used to Save/Restore the SQST per segments.
// It saves the values in global variables defined above and uses the same
// to restore them. Hence its non-recursive /non-nested in nature.
void SaveRestoreSQSTPerSegment (boolean SaveOrRestore)
{
    if (SaveOrRestore == 0) {	// Save the SQST across active segments
	SEGEN_value_for_SQST = evReg.Read (SEGEN, 0);
	for (int segment = 0; segment < ev_MaxSegment; segment++) {
	    int32 segment_mask = 0x1 << segment;
	    if (SEGEN_value_for_SQST & segment_mask) {
		if (SEGEN_value_for_SQST != segment_mask) {	// No need to write SEGEN, if only single segment is enabled
		    NeedToRestoreSEGEN = TRUE;
		    evReg.Write (SEGEN, 0, EVr_SEGEN_WRITE_BIT | segment_mask);
		}
		SQST_value_cache [segment] = evReg.Read (SQST, 0);
	    }
	}	// of for (int segment = 0; ...)
	if (NeedToRestoreSEGEN == TRUE) {
	    evReg.Write (SEGEN, 0, EVr_SEGEN_WRITE_BIT | SEGEN_value_for_SQST);
	}
    }	// of (SaveOrRestore == 0)
    else if (SaveOrRestore == 1) {	// Restore the (last saved) SQST across active segments
	// restore SQST register with saved value
	for (int segment = 0; segment < ev_MaxSegment; segment++) {
	    int32 segment_mask = 0x1 << segment;
	    if (SEGEN_value_for_SQST & segment_mask) {
		if (SEGEN_value_for_SQST != segment_mask) {	// No need to write SEGEN, if only single segment is enabled
		    evReg.Write (SEGEN, 0, EVr_SEGEN_WRITE_BIT | segment_mask);
		}
		evReg.Write (SQST, 0, SQST_value_cache [segment]);
	    }
	}	// of for (int segment = 0; ...)
	if (NeedToRestoreSEGEN == TRUE) {
	    evReg.Write (SEGEN, 0, EVr_SEGEN_WRITE_BIT | SEGEN_value_for_SQST);
	}
    }	// of (SaveOrRestore == 1)
}

