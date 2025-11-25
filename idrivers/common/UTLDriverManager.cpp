////////////////////////////////////////////////////////////////////////////////
//
//  UTLDriverManager.cxx
//
//  Created by Andy Day, March 2, 2007
//
////////////////////////////////////////////////////////////////////////////////
 
#include <algorithm>
#include <memory>
#include <sstream>

// TODO must include lc-comp incs before the rest or cannot compile
// lc-comp/cosmos/cosmlib
#include "cosmlib/autolog/AutoLog.h"
#include <vector>
#include <string>
#include "cosmlib/silo/Silo.h"
#include "testerbus/instrument/InstrConfigurator.h"
#include "testerbus/manager/InstanceTable.h"
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "stgcore/licensing/client/Licensing.h"
#include "stgcore/licensing/server/InstanceContext.h"

#include "cap/worker/server/CapServer.h"
#include "cap/worker/capconnect/RootNavigator.h"
#include "cap/worker/capconnect/SysMutex.h"

// lc-comp/cap/
// lc-comp/core/instrument_generic
// lc-comp/core/testerbus
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
// source/include
#include "UTL_CosmosExceptions.h"

#include "config/infrastructures/InfrastrucSupport/configuration/ConfigParser.h"
#include "instrument_generic/caldata/CalDataCharacterizer.h"
#include "instrument_generic/fpga/FpgaLoader.h"
#include "instrument_generic/generic/InstrumentModule.h"
#include "dev/ini.h"
#include "dev/UTLPropertyManager.h"
#include "dev/UTLWaveformManager.h"
#include "dev/UTLDCTestSetupManager.h"
#include "dev/UTLRFSetupManager.h"
#include "support_lib/rf_config/RFConfigManager.h" // For RF Config errors to show in errorTool.
#include "UnisonPlugin.h"
#include "UnisonRev.h"

#include "tc_wrappers.hxx"
#include "shmem_struct.h"
// TODO for U1709 #include "ShmemMutex.h"

#include "include/tester_board_database.hxx"
#include "stdlib.h"
#include "mtplib/generate_notification.hxx"
#include "dev/PersistentDB.h"
#include "CalExpiredOptions.h"
#include <iomanip>

#include "stgcore/licensing/server/InstanceContext.h"

#include "instancing_utilities/SlotsAndSegments.h"

//	#define SHOW_DEBUG
//	#define SHOW_SETUP
//	#define SHOW_CONFIG_SETUP
//	#define SHOW_DRIVER_LOAD
//	#define SHOW_DRIVER_START
//	#define SHOW_BOARDS
//	#define SHOW_EXCHANGE
//	#define SHOW_EXCHANGE_1
//	#define SHOW_EXCHANGE_2
//	#define SHOW_EXCHANGE_FINAL
//	#define SHOW_VALIDATION
//  #define CAL_EXP_DEBUG

using namespace LTXC;

UTL_DRIVER_MANAGER	*UTL_DRIVER_MANAGER::PtrUTLDriverManager	= NULL;	//	where DriverManager is at
bool				 UTL_DRIVER_MANAGER::Simulator				= true;	//	simulator or tester?
bool				 UTL_DRIVER_MANAGER::VirtualTest		= false; // vt enable/disable
bool				 UTL_DRIVER_MANAGER::VirtualTestSuspended		= false; // vt suspend/resume
bool				 UTL_DRIVER_MANAGER::DriverSelfSufficiency	= true;	//	are physical driver self sufficient
bool				 UTL_DRIVER_MANAGER::ExtendedValidation	= false;	//	is Extended Validation enabled.

extern	int  ev_i_am_utlrt;
extern  int  ev_i_am_evtc;
extern	bool LtxSoftwareUnitTest;

#define BOOT_TP_HANDLE_EXCEPTIONS() \
		catch (LTXC::Exception::ResetExecution &exc) { \
			throw;  \
		} \
		catch (LTXC::Cosmos::AbortException const &exc) { \
			ReportError(UTL_ERR_INTERNAL,         /* error code */ \
											exc.what(),               /* message */ \
											UTL::NO_SITES, UTL::UTL_VOID, \
											__FILE__, __LINE__);      /* file name , line number */ \
		} \
		catch (LTXC::Cosmos::DpsAlarmException const &exc) { \
			ReportError(UTL_ERR_INTERNAL,         /* error code */ \
											exc.what(),               /* message */ \
											UTL::NO_SITES, UTL::UTL_VOID, \
											__FILE__, __LINE__);      /* file name , line number */ \
		} \
		catch (LTXC::Cosmos::SysMonitorAlarmException const &exc) { \
			ReportError(UTL_ERR_INTERNAL,         /* error code */ \
											exc.what(),               /* message */ \
											UTL::NO_SITES, UTL::UTL_VOID, \
											__FILE__, __LINE__);      /* file name , line number */ \
		} \
		catch (LTXC::Cosmos::OutOfBounds const &exc) { \
			ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, /* error code */ \
											exc.what(),               /* message */ \
											UTL::NO_SITES, UTL::UTL_VOID, \
											__FILE__, __LINE__);      /* file name , line number */ \
		} \
		catch (LTXC::Cosmos::OutOfMemory const &exc) { \
			ReportError(UTL_ERR_INSUFFICIENT_CRITICAL_MEMORY, /* error code */ \
											exc.what(),               /* message */ \
											UTL::NO_SITES, UTL::UTL_VOID, \
											__FILE__, __LINE__);      /* file name , line number */ \
		} \
		catch (LTXC::Cosmos::ValueSyntax const &exc) { \
			ReportError(UTL_ERR_INVALID_PARAMETER, /* error code */ \
											exc.what(),               /* message */ \
											UTL::NO_SITES, UTL::UTL_VOID, \
											__FILE__, __LINE__);      /* file name , line number */ \
		} \
		catch (LTXC::Cosmos::BaseException const &exc) { \
			ReportError(UTL_ERR_GENERIC_CRITICAL, /* error code */ \
											exc.what(),               /* message */ \
											UTL::NO_SITES, UTL::UTL_VOID, \
											__FILE__, __LINE__);      /* file name , line number */ \
		} \
		catch (std::exception const &exc) { \
			ReportError(UTL_ERR_INTERNAL,         /* error code */ \
											exc.what(),               /* message */ \
											UTL::NO_SITES, UTL::UTL_VOID, \
											__FILE__, __LINE__);      /* file name , line number */ \
		} \
		catch (...) { \
			ReportError(UTL_ERR_INTERNAL,         /* error code */ \
											"unknown exception", /* message */ \
											UTL::NO_SITES, UTL::UTL_VOID, \
											__FILE__, __LINE__);      /* file name , line number */ \
		}


namespace {

	class UnloadedDriversChecker
	{
	public:
		UnloadedDriversChecker( const std::vector<UTL_DRIVER_MANAGER::UTL_DRIVER_ACCESS*> &checkCont ) : _checkCont( checkCont )
		{
		}
		
		~UnloadedDriversChecker()
		{
			_checkCont.clear();
		}

		bool operator() ( UTL_DRIVER_MANAGER::UTL_DRIVER_ACCESS* pElem )
		{
			return (std::find( _checkCont.begin(), _checkCont.end(), pElem ) != _checkCont.end());
		}

	private:
		std::vector<UTL_DRIVER_MANAGER::UTL_DRIVER_ACCESS*> _checkCont;
	};

#if defined(SHOW_DEBUG)
	int show_debug(1);
#else
	int show_debug(0);
#endif

#if defined(SHOW_EXCHANGE_1)
	int show_exchange_1(1);
#else
	int show_exchange_1(0);
#endif

#if defined(SHOW_EXCHANGE_2)
	int show_exchange_2(1);
#else
	int show_exchange_2(0);
#endif

  char	msgBuff[ 512 ];

    class FpgaInfoTransfer : public Core::FpgaLoader {
        Cosmos::CapArea::Pointer _fpgaCap;
        Cosmos::Token _tSlot;
        Cosmos::Token _tMod;
        Cosmos::Token _tName;
        Cosmos::Token _tIPath;
        Cosmos::Token _tIFeat;
        Cosmos::Token _tBldId;
        Cosmos::Token _tEUCod;
        Cosmos::Token _tEDRev;
    public:
        FpgaInfoTransfer(Cosmos::CapArea::Pointer &cap):
            _tSlot("Slot"), _tMod("Module"), _tName("Name"), _tIPath("ImagePath"), 
            _tIFeat("ImageFeatures"), _tBldId("BuildId"), _tEUCod("ExpUserCode"), _tEDRev("ExpDesignRev") {
            _fpgaCap = cap->getArea("CAP.InstrGeneric.Fpga");
        }
        ~FpgaInfoTransfer() {}

        void setSlot(int sid) {
            _fpgaCap->cacheI(_tSlot, sid);
        }
        void setMod(const std::string &n) {
            _fpgaCap->cacheS(_tMod, n);
        }
        void doUpdate(Core::Fpga &fpga) {
            _fpgaCap->cacheS(_tName, fpga.getName()); 
            auto iPath(_fpgaCap->requestS(_tIPath));
            auto iFeat(_fpgaCap->requestS(_tIFeat));
            auto iBdId(_fpgaCap->requestS(_tBldId));
            auto iEcod(_fpgaCap->requestI(_tEUCod));
            auto iErev(_fpgaCap->requestI(_tEDRev));
            std::string sval;
            _fpgaCap->retrieveS(iPath, sval);
            if (!sval.empty()) setFpgaImagePath(fpga, sval);
            _fpgaCap->retrieveS(iFeat, sval);
            if (!sval.empty()) setFpgaImageFeat(fpga, sval);
            _fpgaCap->retrieveS(iBdId, sval);
            if (!sval.empty()) setFpgaImageBldId(fpga, sval);
            int ival;
            _fpgaCap->retrieveI(iEcod, ival);            
            setFpgaExpJTagUCd(fpga, ival);
            _fpgaCap->retrieveI(iErev, ival);            
            setFpgaExpDesRev(fpga, ival);
        }

        FpgaInfoTransfer(const FpgaInfoTransfer&) = delete;
        FpgaInfoTransfer &operator=(const FpgaInfoTransfer&) = delete;
    };

//UTL_STORED_STATES_MANAGER	UTLStoredStatesManager;


void DebuggerDelay(const char *match)
{
    if ((match != NULL) && ev_i_am_utlrt) {
	const char *loop_ena = getenv("UTLRT_LOOP_POINT");
	const char *loop_str = getenv("UTLRT_LOOP_NUMBER");
	if ((loop_ena != NULL) && (loop_str != NULL)) {
	    if (strcmp(match, loop_ena) == 0) {
		int loop_secs = atoi(loop_str);
		for (int ii = 0; ii < loop_secs; ii++)
		    sleep(1);
	    }
	}
    }
}

//	list of generic std::drivers and their directories
//	saved from LoadDrivers( type ) to find XML files such as under system
//	
std::map< std::string, std::string > GenInstrPathsMap;

//	list of physical std::drivers and their directories
//	saved from LoadDrivers( type ) for validation use and to find XML files
//	
std::map< std::string, std::string > ValidatePhysInstrMap;

//	list of physical drivers loaded for validation
//	maintain this here in case it is desired to work on just 
//	the set of drivers that were loaded for validation only
//	
std::map< std::string, UTL_DRIVER * > ValidationDrivers;

//	
//	pointer to the share memory area for crates and boards
//	
utl_SharedCrateData	*pSCD = NULL;

//
//	when loading physical drivers need to know whether generic apps or generic diag was loaded 
//	ahead of it so keep track here
//	
int	GenericTypeLoaded = -1;

std::list< std::string > physInstrInventoryList;		//	list of physical drivers with inventory files 
std::list< std::string > localDriverLoadMessages;	//	list of driver status messages

UTL_DRIVER::UTL_BOARD_ENTRY_LIST newBoards;	//	vector of boards returned by GetBoardIDs() 

    // This utility function reports error messages in a manner appropriate for
	// the current Unison process.  In particular, ErrorTool is not up when
	// utlinv is running, so error messages are directed to an alternate
	// location:  a GTK popup dialog box.
	void ReportError(UTL_ERR_CODE    error_code,
								   const char * message,
								   UTL::SITE  site,
							     const UTL::BasicVar& value,
								   const char *file_name,
								   int         line_number)
	{
		  // ev_i_am_evtc:  current process is utlinv
		  // ev_i_am_utlrt:  current process is utlrt
			if (ev_i_am_evtc) {
				std::ostringstream buff;
				buff << "zenity --info --title=\"Restart Tester Error\" ";
				buff << " --text=\"" << message << "\" ";
				system(buff.str().c_str());
			}
			else
				UTL_ReportError(error_code,
												message,
												site,
												value,
												file_name,
												line_number);
	}

    char const VENDOR_NAME[] = "LTXC";
    CommonSys::ConfigParser unisonConfig;

    Cosmos::CapArea::Pointer getCmiServerCap() {
        static Cosmos::CapArea::Pointer instanceSvrCap;
        if (!instanceSvrCap.valid()) {
            Cosmos::ThreadTagger tagit;
            Cosmos::CapArea::Pointer sesCap(Cosmos::CapConnect::RootNavigator::accessSessionLeader());
            bool needsLeader(true);
            std::string pname;
            { // Temporary hack until cmiServer becomes part of restartTester process sequence.
                if (sesCap.valid()) { // Till then need to handle original cmiServer -service possibility as server.
                    sesCap->getS("CAP.RootNavigator.Server.Name", pname);
                    if (pname.substr(0,7) != "cmiServ")
                        sesCap = 0; // Not the correct leader, do local lookup for cmiServer/cmiService
                    else needsLeader = false;
                    if (tagit)
                        tagit.addTag()<<"UTLDvrMgr::SessLeader procName="<<pname<<std::endl;
                }
                if (!sesCap.valid())
                    sesCap = Cosmos::CapArea::rootArea("cmiServer","",false);
                if (!sesCap.valid())
                    sesCap = Cosmos::CapArea::rootArea("cmiService","",false);

                if (sesCap.valid())
                    instanceSvrCap = sesCap;
            }
            if (instanceSvrCap.valid()) {
                if (needsLeader) { // Set our process session leader to the Cap.
                    std::string ldrAddr;
                    instanceSvrCap->getS("CAP.RootNavigator.Server.Address", ldrAddr);
                    Cosmos::CapConnect::RootNavigator::establishSessionLeader(ldrAddr);
                }
            }
            else { // No Server with instancing.  Throw error here so it gets captured and displayed in errorTool.
                if (tagit) tagit.addTag()<<"UTLDvrMgr::BootTP No Instancing Server - EXCEPTION: "<<pname<<std::endl;
                COSMOS_THROW(Cosmos::RuntimeError, "UTL_DRIVER_MANAGER:BootTP No Instancing Server", "cannot find cmiServer process");
                // If not handled here, the RemoteEventHandler will throw an exception when it starts up.
                // This occurs before the execThread is fully setup and causes utlrt to abort without any error.
            }
        }
        return instanceSvrCap;
    }

    void setupInstanceConfig() // setup Instance Config for this process, Do nothing if not instancing.
    {
        int instanceId = tr_sp->getInstanceIndex();
        // instanceId will be -1 when not in instancing mode
        if (instanceId < 0)
            return;

        // Build our instancing slot/bus tables.  Tbl[idx==slot] = segBus (PCI barSpace0-5) bitmask.
        Core::TesterBus::InstanceTable::SlotBusTable activeTbl, shareTbl;
        // IMPORTANT distinction between active / shared slots and buss's.
        //  ActiveTable buss;s are allowed to use the status poller since they are uniquely owned by this process.
        //  ShareTable buss's, StatusPoller is not activated.  getTag/waitForTag are emulated.
        //   Using emulated polling/tagging access is usable across all processes sharing the instrument.
        //   NOTE: cmiServer uses emulated polling/tagging even on the active segments owned by the utlrt processes.
        
        // Get global control slots from cmiServer, incase they are referenced by our drivers at runtime.
        //  REMEMBER: If we do not insert them here, their PCIe interface will be hidden.
        Cosmos::CapArea::Pointer cmiCap(getCmiServerCap());
        if (cmiCap.valid()) { // Find non-adapterBoard GLOBAL_CONTROL instruments.
            cmiCap->cacheS("TesterBus.Resource.FindName", "GLOBAL_CONTROL"); // May or may not exist.
            Cosmos::ArrayOfInt iarr;                                         // We will get an empty list if it does not exist.
            cmiCap->getIarray("TesterBus.Resource.ListSlots", iarr, 0, 0);
            for(unsigned i(0); i < iarr.size(); ++i) {
                int slot(iarr[i]); // Insert global control slot to share table.
                if ((slot < 0) || (slot >= 256)) continue;
                while(shareTbl.size() <= slot) shareTbl.push_back(0); // Make entry for this slot.
                shareTbl[slot] = 0xff; // Mark all buss used on globalControl slot.
            }
        }
        // get the instancing table.
        auto instanceActiveSharedSlotsSegmentsData = stgcore::InstancingUtilities::GetGlobalInstanceActiveSharedSegmentData();
        // Fill in shared slots.
        for(auto slot : instanceActiveSharedSlotsSegmentsData.sharedSlots) {
            if ((slot < 0) || (slot >= 256)) continue;
            while(shareTbl.size() <= slot) shareTbl.push_back(0); // Make entry for this slot.
            shareTbl[slot] = 0xff; // Mark all buss shared on slot.
        }
        // Fill active bus-segment table for whole instruments
        for(auto slot : instanceActiveSharedSlotsSegmentsData.activeSlots) {
            if ((slot < 0) || (slot >= 256)) continue;
            while(activeTbl.size() <= slot) activeTbl.push_back(0); // Make entry for this slot.
            activeTbl[slot] = 0xff; // Mark all buss used on active slot.
        }
        // Add in segmented instrument buss's
        for(auto const &slotSeg : instanceActiveSharedSlotsSegmentsData.slotSegments) {
            if ((slotSeg.slot < 0) || (slotSeg.slot >= 256)) continue;
            while(activeTbl.size() <= slotSeg.slot) activeTbl.push_back(0); // Make entry for this slot.
            activeTbl[slotSeg.slot] |= 1 << slotSeg.segment; // Or in the busID into the mask.
        }
        Core::TesterBus::InstanceTable::Reference().defineSetup(instanceId, activeTbl, shareTbl);
        Cosmos::ProcessInfo::setProcessNameExtension("." + std::to_string(instanceId));
    }
    
    void fillUnsionConfigFromBoardIds(UTL_DRIVER::UTL_BOARD_ENTRY_LIST const &boardIDs) {
        Core::TesterBusIf testerBusIf;
        Core::TesterBus::UserSystemTranslator const &rackTranslator(testerBusIf.getUserSystemTranslator("RACK"));
        for (UTL_DRIVER::UTL_BOARD_ENTRY_LIST::const_iterator btr(boardIDs.begin()), bEnd(boardIDs.end()); btr != bEnd; ++btr) {
            int slotUTL(btr->slot);
            if ((btr->crate == 100)		// RFE and DMM - X series or DMDx
                || (btr->crate == 104)) // RFE and DMM - DMD or DMDx only
                slotUTL = rackTranslator.user2systemSlot(slotUTL); // = slotTB starting at 32 * 6: RF support boards stored in virtual bucket 6; UTL 1 based, TB 0 based
            else if (btr->crate == 68) // hack for FACFX in Xseries
                slotUTL = 255; // = 32 * 8 - 1: last slot

            std::string const rev(reinterpret_cast<char const *>(&(btr->rev)));
            std::ostringstream partNum, serialNum, varId;
            partNum << std::setfill('0') << std::setw(3) << btr->pfx << "-" << std::setw(4) << btr->id << std::setfill(' ');
            varId   << std::setfill('0') << std::setw(2) << btr->var << std::setfill(' ');
            serialNum << btr->snum;
            Core::InstrumentId hintId(VENDOR_NAME, btr->brd_name, varId.str(), partNum.str(), serialNum.str(), rev);
            unisonConfig.insertId(slotUTL, hintId);
            if (show_exchange_1)
                std::cout <<" Slot"<<btr->slot<<"::UTLSlot"<<slotUTL<<": "<<hintId<<std::endl;
        }
    }

    void fillNewBoardArrayFromTesterBusInstrTbl(UTL_DRIVER::UTL_BOARD_ENTRY_LIST const &origBrds,
                                                UTL_DRIVER::UTL_BOARD_ENTRY_LIST &newBrds) {
        Core::TesterBusIf testerBusIf;
        Core::TesterBus::UserSystemTranslator const &systemTranslator(testerBusIf.getUserSystemTranslator());
        Core::TesterBus::UserSystemTranslator const &rackTranslator(testerBusIf.getUserSystemTranslator("RACK"));
        Core::TesterBus::InstrumentTable &instTable(Core::TesterBus::InstrumentTable::getInstrumentTable());
        bool isXtester(!testerBusIf.getSystemConfiguratorName().compare("Xseries")); // available only after testerBusIf.probeBus()
        Cosmos::BitMask const &rackSlots(instTable.getLabeledSlots("RACK")); // available only after testerBusIf.initBus()
        if (show_debug) std::cout << "rackSlots:  " << rackSlots << std::endl;
        int rackCrate = 0;
        for(auto btr(origBrds.begin()), bEnd(origBrds.end()); btr != bEnd; ++btr) 
            if ((btr->crate == 100) || (btr->crate == 104)) rackCrate = btr->crate;
        if (!rackCrate) rackCrate = (isXtester) ? 100 : 104;

        // In Sim and real, fill in newBoards which was filled in with GetBoardIDs(), in such case GetBoardIDs() are noop
        int const UTL_FACFX_SLOT(32 * 8 - 1);
        int	prevCrateNum = -1;
        Core::TesterBus::InstrumentTable::InstrBaseList const &instruments(instTable.getInstruments());
        for(auto itr(instruments.begin()), iEnd(instruments.end()); itr != iEnd; ++itr) {
            Core::InstrumentBase const *const instBase(*itr);
            int slotTB(instBase->getSlotId());
            int slotUTL(((rackSlots[slotTB]) ? rackTranslator : systemTranslator).system2userSlot(slotTB));
            bool isCrate68(slotUTL == UTL_FACFX_SLOT);
            if (isCrate68) // hack for FACFX in Xseries
                slotUTL = 17;

            if (slotUTL < 0)
                continue; // unsupported board in UTL (backplane, loadboard): skip

            // valid board detected in TesterBus: fill in board info
            // reconstruct crateUTL#:
            //  crate  68: TH_FACFX   // HACK
            //  crate 100: RFE generators
            //  crate 101: all X tester boards except RFE generators and TH_FACFX
            //  crate 104: RFE generators on DMDx
            //  crate 105: all boards on DMD or PHX testers
            int crateUTL((isCrate68) ? 68 : (rackSlots[slotTB]) ? rackCrate : (isXtester) ? 101 : 105);
            // part number as ppp-nnnn-vvv
            Core::InstrumentId const &instID(instBase->getId());
            std::string const &partNumber(instID.partNum());
            //TesterBus InstrumentId carries partnum   as: xxx-yyyy
            //TesterBus InstrumentId carries variation as:         ZZ
            //TesterBus InstrumentId carries revision  as:            AA
            // SPR188781 and SPR188783
            unsigned short PNprefix(0); // Default to 0 if exception translating part number
            unsigned short PNnumber(0); // Default to 0 if exception translating part number
            try {
                std::string::size_type sz;
                PNprefix = std::stoi (partNumber,&sz);
                PNnumber = std::stoi(partNumber.substr(sz+1,std::string::npos));
            }
            catch (...) {}
            unsigned short const PNvariation(atoi(instID.variationId().c_str()));
            std::string const &revision(instID.revisionId());
            // revision as RR or R<subR> (first character only)
            unsigned short PNrevision((revision.empty()) ? ' ' : toupper(revision.at(0)));
            ((char *)&PNrevision)[ 0 ] = (revision.empty()) ? ' ' : toupper(revision.at(0));
            ((char *)&PNrevision)[ 1 ] = toupper((revision.size() > 1) ? revision.at(1) : ' ');
            unsigned int serial(atol(instID.serialNum().c_str()));

            if (show_exchange_1) {
                std::cout <<crateUTL<<"-"<<slotUTL<<" <- "<<slotTB<<": "<<instID<<"\t"<<PNprefix<<"-"<<PNnumber<<"-"<<PNvariation<<"-"<<PNrevision;
                printf("    ====>>>> Rev Level  %4c%c  :: size %zd\n", ((char *)&PNrevision)[0], ((char *)&PNrevision)[1], revision.size());		// 32_to_64_porting
            }

            UTL_DRIVER::UTL_BOARD_ENTRY board = {
                //       system               =>     user
                // c++0x and higher disallow narrowing conversions inside {}
                // so explicitly convert:
                (unsigned short)crateUTL,               // chassis/module 0           => crate     100, 101, 104, or 105
                (unsigned short)slotUTL,                // slot          system slot  => slot      slotUTL
                PNprefix,               // part number   PPP-nnnn-vvr => prefix    PPP
                PNnumber,               // part number   ppp-NNNN-vvr => number ID NNNN
                PNvariation,            // part number   ppp-nnnn-VVr => variation VV
                PNrevision,             // part number   ppp-nnnn-vvR => revision  RR
                0,                      // bank ?
                0,                      // padding
                serial,                 // serial number    sn        =>           sn
                0,                      // hss_ptr N/A
                0,                      // hss offset N/A
                {0},                    // padding[]
                '\0'};                  // name  warning: must be literal C-String (no variable) in initialisation of char[]
            std::string const &boardName(instID.getName());
            strcpy(board.brd_name, boardName.c_str());
            newBoards.push_back(board);
        }
    }

    void writeSimConfigFile(UTL_DRIVER::UTL_BOARD_ENTRY_LIST const &origBrds) {
        //////////////////////////////////////////////////////////////////
        //
        //	SPR 142448 : unison_config is mainly optional on testers
        //				 now making creating a simulator difficult.
        //				 create a file during restart_tester suitable
        //				 to use for a simulator
        //
        //////////////////////////////////////////////////////////////////
        //
        char	nameBuff[ 1024 ];
        char *simFile = getenv( "TESTER_SIM_CONFIG_FILE" );	//	provide for an user override
        if ( simFile == NULL ) {							//	if absolute path not given, file is in /tmp
            char	*customerDir	= getenv( "CUSTOMER_DIR" );
            char	*testerVar  	= getenv( "LTX_TESTER" );
            const char *pwrupDir   	= "/pwrup/unison_config.actual";
            
            if ( (testerVar != NULL) && (strlen( testerVar ) > 0) ) {		//	should always be true on testers
                memset( nameBuff, '\0', sizeof( nameBuff ) );
                simFile = nameBuff;
                strcpy( simFile, customerDir );
                strcat( simFile, "/testers/" );
                strcat( simFile, testerVar );
                strcat( simFile, "/pwrup/unison_config.actual" );
            }
        }
        Core::TesterBusIf testerBusIf;
        std::string const &testerType(testerBusIf.getSystemConfiguratorName());
        bool	createSimConfig = false;
        FILE *fSimConfig = NULL;
        std::vector< std::string > instrRackSlots;
        std::vector< std::string > testHeadSlots;
        if (simFile != NULL) {
            std::string systemTypeName( testerBusIf.getSystemTypeName().c_str() );
            if ( systemTypeName.compare( "PHX" ) == 0 ) {
                systemTypeName = "DMDx";
            }
                
            //	tag the end of the filename with the system type - EX, MX, DMD, DMDx, etc.
            //
            strcat( simFile, "_" );
            strcat( simFile, systemTypeName.c_str() );
                
            //	if ( access( simFile, 0 ) )		//	provides up-to-date configuration
            {
                fSimConfig = fopen( simFile, "w" );
                if ( fSimConfig != NULL ) {
                    createSimConfig = true;
                    snprintf( msgBuff, sizeof(msgBuff), "[Infrastructure]" );
                    fprintf( fSimConfig, "\n    %s\n", msgBuff );
                    int	digBaseLine = 0;
                    if ( "DMD" == testerType ) {
                        snprintf( msgBuff, sizeof(msgBuff), "type = DMD" );
                    }
                    else if ( "PHX" == testerType ) {
                        snprintf( msgBuff, sizeof(msgBuff), "type = DMDx" );
                    }
                    else if ( "Xseries" == testerType ) {
                        snprintf( msgBuff, sizeof(msgBuff), "type = XS" );
                        digBaseLine = 4;
                    }
                    fprintf( fSimConfig, "\t %s\n", msgBuff );
                    snprintf( msgBuff, sizeof(msgBuff), "variation = %s", systemTypeName.c_str() );
                    fprintf( fSimConfig, "\t %s\n", msgBuff );
                            
                    snprintf( msgBuff, sizeof(msgBuff), "[Baselines]" );
                    fprintf( fSimConfig, "\n    %s\n", msgBuff );
                    snprintf( msgBuff, sizeof(msgBuff), "DigitalBaseline=%d", digBaseLine );
                    fprintf( fSimConfig, "\t %s\n", msgBuff );
                }
            }
        }
        Core::TesterBus::UserSystemTranslator const &systemTranslator(testerBusIf.getUserSystemTranslator());
        Core::TesterBus::UserSystemTranslator const &rackTranslator(testerBusIf.getUserSystemTranslator("RACK"));
        Core::TesterBus::InstrumentTable &instTable(Core::TesterBus::InstrumentTable::getInstrumentTable());
        Core::TesterBus::InstrumentTable::InstrBaseList const &instruments(instTable.getInstruments());
        bool isXtester(!testerBusIf.getSystemConfiguratorName().compare("Xseries")); // available only after testerBusIf.probeBus()
        Cosmos::BitMask const &rackSlots(instTable.getLabeledSlots("RACK")); // available only after testerBusIf.initBus()
        int rackCrate = 0;
        for(auto btr(origBrds.begin()), bEnd(origBrds.end()); btr != bEnd; ++btr) 
            if ((btr->crate == 100) || (btr->crate == 104)) rackCrate = btr->crate;
        if (!rackCrate) rackCrate = (isXtester) ? 100 : 104;
        int const UTL_FACFX_SLOT(32 * 8 - 1);
        for(auto itr(instruments.begin()), iEnd(instruments.end()); itr != iEnd; ++itr) {
            Core::InstrumentBase const *const instBase(*itr);
            int slotTB(instBase->getSlotId());
            int slotUTL(((rackSlots[slotTB]) ? rackTranslator : systemTranslator).system2userSlot(slotTB));
            bool isCrate68(slotUTL == UTL_FACFX_SLOT);
            if (isCrate68) // hack for FACFX in Xseries
                slotUTL = 17;

            if (slotUTL < 0)
                continue; // unsupported board in UTL (backplane, loadboard): skip

            // valid board detected in TesterBus: fill in board info
            // reconstruct crateUTL#:
            //  crate  68: TH_FACFX   // HACK
            //  crate 100: RFE generators
            //  crate 101: all X tester boards except RFE generators and TH_FACFX
            //  crate 104: RFE generators on DMDx
            //  crate 105: all boards on DMD or PHX testers
            int crateUTL((isCrate68) ? 68 : (rackSlots[slotTB]) ? rackCrate : (isXtester) ? 101 : 105);
            // part number as ppp-nnnn-vvv
            Core::InstrumentId const &instID(instBase->getId());
            std::string const &partNumber(instID.partNum());
            unsigned short const PNvariation(atoi(instID.variationId().c_str()));
            std::string const &revision(instID.revisionId());
            std::string 	rev( revision );
            if ( rev.empty() ) { rev = "?"; }
            snprintf( msgBuff, sizeof(msgBuff), "\t S%-4d = %-24s, %-8s-%02d-%s-?,\tn/a",
                      slotUTL, instID.getName().c_str(), partNumber.c_str(), PNvariation, rev.c_str() );
            switch( crateUTL ) {
            case 100:
            case 104:
                if ( ! partNumber.empty() ) instrRackSlots.push_back( msgBuff );
                break;
            case 101:
            case 105:
                if ( ! partNumber.empty() ) testHeadSlots.push_back( msgBuff ); //	guard against LoadBoardHandler
                break;
            default:
                continue;			//	do not log this entry into any config file
            }
        }
        std::vector< std::string >::iterator  strIter;
        snprintf( msgBuff, sizeof(msgBuff), "[RackInventory]" );
        fprintf( fSimConfig, "\n    %s\n", msgBuff );
        for ( strIter = instrRackSlots.begin(); strIter != instrRackSlots.end(); ++strIter ) {
            fprintf( fSimConfig, "  %s\n", (*strIter).c_str() );
        }

        snprintf( msgBuff, sizeof(msgBuff), "[TestHeadInventory]" );
        fprintf( fSimConfig, "\n    %s\n", msgBuff );
        for ( strIter = testHeadSlots.begin(); strIter != testHeadSlots.end(); ++strIter ) {
            fprintf( fSimConfig, "  %s\n", (*strIter).c_str() );
        }
        snprintf( msgBuff, sizeof(msgBuff), "\n" );
        fprintf( fSimConfig, "  %s\n", msgBuff );
        fclose( fSimConfig );
        chmod( simFile, 0666 );
    }

// BootTP: initialize TesterBus
    void bootTP(UTL_DRIVER::UTL_BOARD_ENTRY_LIST const &boardIDs, const int ImaSlotOrigin) {
        Core::TesterBusIf testerBusIf;
        Cosmos::ThreadTagger tagit;
        std::string testerName;
        if (tr_sp)
            testerName = tr_sp->tester_name;
        if (testerName.empty())
            Cosmos::EnvAccess::getStr(testerName, "LTX_TESTER");
        testerBusIf.setTesterName(testerName);
        std::unique_ptr<GenerateStateNotification> _snotify;
        STS sts;
        if (!LtxSoftwareUnitTest) {
            _snotify = std::make_unique<GenerateStateNotification>(testerName.c_str(), 1, sts);
        }

        // setup Instance Config for this process, Do nothing if not instancing.
        //  With instancing we hide instruments at the PCIe level so this instance
        //  only see's instruments it will be talking to.
        // This must happen prior to starting testerBus config bootTp sequence.
        setupInstanceConfig(); 

        Core::TesterBus::InstanceTable &instanceTbl(Core::TesterBus::InstanceTable::Reference());
        std::string instanceName("InstancingActive.Id_");
        if (instanceTbl.isActive()) instanceName += std::to_string(instanceTbl.getInstanceId());
        else instanceName = "SingleInstanceMode";
        Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString(("UTLDriverManager."+instanceName).c_str()));
        if (tagit)
            instanceTbl.displayConfig(tagit.addTag());

        Cosmos::CapArea::Pointer localCap(Cosmos::CapArea::rootArea(""));
        Cosmos::CapArea::Pointer cmiServerCap; 
        if (!LtxSoftwareUnitTest) // cmiServer is alway running in sim/real mode utlrt usage.
            cmiServerCap = getCmiServerCap();
            
        static Cosmos::SysMutex bootTpMutex("UTLDvrMgr::BootTP", (instanceTbl.isActive() ? cmiServerCap.get() : 0));
        Cosmos::SysMutex::Lock lockForHwInit(bootTpMutex, instanceTbl.isActive()); // Wait for exclusive access to HW.
        bool checkForCmiErrors(true);
        
        Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());
        Core::TesterBus::InstrumentTable &instTable(Core::TesterBus::InstrumentTable::getInstrumentTable());
        try {
            // ** Env setup done in utlrt_main.cxx
            // Step1: Bus detect: now done earlier
            bool isUtlinv(Cosmos::CapServer::getServerMode() & Cosmos::CapServer::SessLeader);
            if (tagit) tagit.addTag()<<"UTLDvrMgr::BootTP probe: "<<isUtlinv<<std::endl;
            
            // Clear out prior info (incase of restart).
            rsrcMgr.clear();
            instTable.clear();

            // First load all config required plugins.
            Cosmos::Silo::Manager::loadAllPlugins("config/required", false, true);
            if (!testerBusIf.isSimMode())
                unisonConfig.clear();	// In real mode, clear-out config and run with HW detect image.

            // retrieve boards info from crate_board_info to populate instrtbl (sim and real).
            //  In sim mode this will overwrite crate information parsed directly from config-file.
            fillUnsionConfigFromBoardIds(boardIDs);
        
            if (tagit) tagit.addTag()<<"UTLDvrMgr::BootTP Step2: probeBus:"<<std::endl;
            // Step2: Probe and Instantiate instruments
            testerBusIf.probeBus(unisonConfig.getInstrIDs());
            
            std::string const &testerType(testerBusIf.getSystemConfiguratorName());
            if (testerType.empty()) {
                std::ostringstream msg;
                msg << "Unable to determine the system Tester Type: aborting.\nPlease verify the configuration of the ";
                if (testerBusIf.isSimMode()) 
                    msg << "simulator's " << pwrup_config_file() << " file.";
                else
                    msg << "tester.";
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str());
                return; // unsupported tester, nothing more to do 
            }
        }
        BOOT_TP_HANDLE_EXCEPTIONS()
            ;
        
        // bootTP is written with two 'try' blocks, so that cmiService can still
        // run, even if tester inventory errors occur in the first try block.
        try {
            if (tagit) tagit.addTag()<<"UTLDvrMgr:BootTP Step3: InstrumentTable config:"<<std::endl;
            // Step3: InstrumentTable config
            //  Just do InstrumentConfig::Update.  cmiServer does the full power-on reset / bus-bootstrap / fpga loading
            testerBusIf.configBus(Core::InstrumentConfig::Update, unisonConfig.getInstrIDs());
            testerBusIf.initBus();
                
            // Once we have probed/config/init the system Bus interface, we know the system type see all the instruments.
            //  Thought the instrument are not usable yet.  They still need internal module probed / configured / reset.
            // In simulation mode, do a check to make sure that list of simulated instruments all made it into the instrument table
            if (testerBusIf.isSimMode()) {
                Core::TesterBus::UserSystemTranslator const &systemTranslator(testerBusIf.getUserSystemTranslator()); 
                for(auto str(unisonConfig.getInstrIDs().begin()), sEnd(unisonConfig.getInstrIDs().end()); str != sEnd; ++str) {
                    int slot(systemTranslator.user2systemSlot(str->first));
                    if (slot >= 0 && !instTable.getInstrument(slot))
                        std::cout << "Instrument " << str->second.getFullName() << " Slot" << str->first << " specified in simulation was not instantiated." << std::endl;
                }
            }
            
            // Step4: Probe instruments (for each detected slot).
            Core::HWContext context;
            const Cosmos::BitMask &allSlots(instTable.getAllSlots());
            for(Cosmos::BitMask::iterator slot(allSlots.begin()); !slot.atEnd(); ++slot) {
                Core::Instrument *instr(instTable.getInstrument(*slot));
#ifdef	SHOW_EXCHANGE
                std::cout << "   Probing: " << *instr << std::endl;
#endif
                instr->probeConfig(context);
            }
            
            // Step5: Configure ResourceManager
            rsrcMgr.initialize();
            
            if (!testerBusIf.isSimMode() && cmiServerCap.valid()) {
                cmiServerCap->setS("TesterBus.ContextName", ("utlrt"+std::to_string(instanceTbl.getInstanceId())+"-BootTP"));
                FpgaInfoTransfer infoTransfer(cmiServerCap);
                const Cosmos::BitMask &allSlots(instTable.getAllSlots());
                for(Cosmos::BitMask::iterator slot(allSlots.begin()); !slot.atEnd(); ++slot) {
                    Core::Instrument *instr(instTable.getInstrument(*slot));
                    if (!instr) continue;
                    infoTransfer.setSlot(*slot);
                    for(auto mod : instr->listModules(true)) {
                        infoTransfer.setMod(mod->getName());                      
                        for(auto fpga : mod->getFpgaList()) 
                            infoTransfer.doUpdate(*fpga);
                    }
                }
            } // This should have all FPGA revision info updated.
            
            if (_snotify)
                _snotify->programChange(EVX_PROGRAM_LOAD_CONT, "15; Configuring instruments", sts);
            // Step6: Configure instruments by type.
            Core::Resource allRsrcs("AllSystemResources");
            for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
                Core::HWContext::ResourcePusher push(context, *rItr);
                Core::Instrument &instr(rItr.getInstrument());
#ifdef	SHOW_EXCHANGE
                std::cout << "   Config Type: " << std::setw(15) << instr.getName() << "  " << (*rItr) << std::endl;
#endif
                instr.hwConfig(context, Core::InstrumentConfig::Update);
            }
            
            // This is utlrt-startup so register drivers and initialize system.
            if (tagit) tagit.addTag()<<"UTLDvrMgr:BootTP-step7:InstrTable.registerDrivers"<<std::endl;
            // Step7: Initialize instrument and register drivers
            if (_snotify)
                _snotify->programChange(EVX_PROGRAM_LOAD_CONT, "20; Registering hardware drivers", sts);
            instTable.registerDrivers();
            
            if (tagit) tagit.addTag()<<"UTLDvrMgr::BootTP-step8:SystemInit"<<std::endl;
            // Step8: Reset the system using local(self) cap server.
            if (_snotify)
                _snotify->programChange(EVX_PROGRAM_LOAD_CONT, "25; Initializing tester hardware", sts);

            localCap->setS("TesterBus.ContextName", "utlrt-BootTP");
            localCap->setS("Config.Reset", "SystemInitialize");

            // Execute system reset on SYSTRIG Resources if in Instancing mode, but only on 1 instance.
            if (instanceTbl.isActive() && cmiServerCap.valid()) { // Wait for all active instances to reach this point.
                int paraLoadState(Cosmos::EnvAccess::getInt("MIUSERVER_PARALLEL_LOAD",2));
                bool disabled(paraLoadState < 2);
                Cosmos::SysMutex::Lock::WaitForSingleExecute waitForIt(lockForHwInit,"System-ConfigReset(SYSTRIG Rsrcs)", disabled);
                if (waitForIt.selfExecute()) { // We have been selected to perform the single execution.
                    cmiServerCap->setS("TesterBus.Resource.Name","SYSTRIG"); // Point to system trigger resources. 
                    cmiServerCap->invoke("ITA.Config.Reset"); // Reset at server level to restore system event setup.
                    cmiServerCap->setS("TesterBus.ContextName", ("utlrt"+std::to_string(instanceTbl.getInstanceId())+"-ConfigDone"));
                }
                else checkForCmiErrors = false; // Only check for cmiErrors on first to execute in Instancing mode.
            }
        }
        BOOT_TP_HANDLE_EXCEPTIONS()
            ;
        lockForHwInit.unlock(); // Done with initialization, release exclusive lock.
        
        try {
            // In Sim and real, fill in newBoards which was filled in with GetBoardIDs(), in such case GetBoardIDs() are noop
            fillNewBoardArrayFromTesterBusInstrTbl(boardIDs, newBoards);

            bool createSimConfig(false);
            if (createSimConfig) writeSimConfigFile(boardIDs);
            
            // ENABLE HW config errors for all systems.  
            bool hideErrs(testerBusIf.isSimMode()); // SimMode Default is to ignore, all system types.
            if (!LtxSoftwareUnitTest)  // Let env force / hide error check even in simulation.
                hideErrs = Cosmos::EnvAccess::getInt("UNISON_HIDE_CONFIG_ERRORS", hideErrs);

            if (!hideErrs) {
                if (!cmiServerCap.valid()) // Should not happen, not possible to check cmiServer errors if no cmiCap exists.
                    checkForCmiErrors = false;
                // Report detected errors. 
                // This is done from utlrt so it shows up in ErrorTool as a hard record with other TP errors.
                // It is expected some of the TP errors could be due to the system config errors.
                //  We use cmiServer(session server) for the information since it has system level errors not visible in utlrt.
                Cosmos::ArrayOfString ucfgMods, icfgErrs;
                if (checkForCmiErrors) {  // Check for cmiServer config errors.
                    cmiServerCap->setS     ("InstrGeneric.Configurator.Name","*");            // Select all configurators.
                    cmiServerCap->getSarray("InstrGeneric.Configurator.Errors",ucfgMods,0,0);  // Get all unconfigured modules.
                    cmiServerCap->setS     ("TesterBus.Resource.Name","AllSystemResources");  // Select all instruments.
                    cmiServerCap->getSarray("TesterBus.Instrument.ConfigErrors",icfgErrs,0,0); // Get all config errors.
                }
                std::string errStat; // Get and log local startup errors.
                localCap->getS("TesterBus.ErrorStatus", errStat);

                std::string rfCfgErrs; // Get any RFConfigErrors.
                RFSystem::HwConfigTable::get().isConfigValid(&rfCfgErrs);

                if ((ucfgMods.size()>0) || (icfgErrs.size()>0) || !rfCfgErrs.empty()) { // Some kind of config error detected.
                    std::ostringstream msg;
                    msg<<"UTLDriverManager::bootTP system config errors detected on ";
                    const char *pre="";
                    if (icfgErrs.size()>0) {
                        msg<<icfgErrs.size()<<" instrument"<<((icfgErrs.size()>1)?"s":"");
                        pre = " and ";
                    }
                    if (ucfgMods.size()>0) msg<<pre<<ucfgMods.size()<<" unconfigured module"<<((ucfgMods.size()>1)?"s":"");
                    msg<<"::"<<std::endl;
                    for(int i(0); i<icfgErrs.size(); ++i) 
                        msg<<icfgErrs[i];
                    if (ucfgMods.size()!=0) {
                        const char *sep((icfgErrs.size()>0)?"Unconfigured modules: ":"");
                        for(int i(0); i<ucfgMods.size(); ++i, sep=", ") 
                            msg<<sep<<ucfgMods[i];
                        msg<<std::endl;
                    }
                    //Skip for now.
                    //if (!errStat.empty())
                    //msg<<"Initial system errorStatus:"<<std::endl<<errStat;
                    if (!rfCfgErrs.empty()) {
                        msg<<rfCfgErrs
                           <<std::endl;
                    }
                    if (tagit) tagit.addTag()<<"UTLDvrMgr::BootTP configErrors:\n"<<msg.str();
                    // SPR 158512. Require user intervention if FPGA mismatch detected
                    ReportError(UTL_ERR_GENERIC_OK_DIALOG, msg.str().c_str(),
                                UTL::NO_SITES, UTL::UTL_VOID, __FILE__, __LINE__);
                }
            }
        }
        BOOT_TP_HANDLE_EXCEPTIONS()
            ;
    }  // bootTP

  // SPR181573
  // This doer helper function was created so that it could be added to valgrind_suppressions.
  // We only want to suppress this one call to SetBoardIDs and not UTL_DRIVER_MANAGER::ExchangeInventory()
  // It replaces this direct call: pDrvr->SetBoardIDs( newBoards, OkayToUnload );
  void doDriverSetBoardIDs(UTL_DRIVER *pDrvr, UTL_DRIVER::UTL_BOARD_ENTRY_LIST &boards, bool &okayToUnload)
  {
    pDrvr->SetBoardIDs( boards, okayToUnload );
  }

}  // un-named namespace

static std::multimap< signed int, std::string > GlobalPIStartMap;		//	ordered list of physical drivers for exchange inventory
static	std::vector	 <UTL_DRIVER *>			PIUnloadVector;			//	vector of drivers to be unloaded


//-----------------------------------------------------------------------------
//
// If a shared library has a valgrind issue such as a memory leak, but the
// library is unloaded before the process ends, then valgrind is not able to
// translate stack addresses to function names and line numbers.
//
// By re-running the process with valgrind and setting this environment
// variable, information about the addresses will be printed. E.g:
//
//     LTXC_DEBUG_DUMP_ADDRESS 0x12345678 0x98765432 <etc>
//
//-----------------------------------------------------------------------------

static void debugDumpDriverAddresses()
{
	char *env = getenv("LTXC_DEBUG_DUMP_ADDRESS");

	while (env && *env)
	{
		char *next;
		uintptr_t address = strtol(env, &next, 0);

		if (address)
		{
			std::cout << std::hex;
			std::cout << "Address: " << address << std::endl;

			Dl_info info;
			if (dladdr((void*)address, &info))
			{
				std::cout << "Fname:   " << info.dli_fname << std::endl;
				std::cout << "Fbase:   " << info.dli_fbase << std::endl;
				std::cout << "Sname:   " << (info.dli_sname ? info.dli_sname : "") << std::endl;
				std::cout << "Saddr:   " << info.dli_saddr << std::endl;

				std::cout << "Offset:  " << address << " - " << info.dli_fbase << " = " << (address - (uintptr_t)info.dli_fbase) << std::endl;
				if (info.dli_saddr)
					std::cout << "Offset:  " << info.dli_saddr << " - " << info.dli_fbase << " = " << ((uintptr_t)info.dli_saddr - (uintptr_t)info.dli_fbase) << std::endl;
			}

			std::cout << std::dec;
			env = next;
		}
		else
			env = 0;
	}
}


//
//////////////////////////////////////////////////////////////////////
//
// loads generic or physical drivers
//	
void UTL_DRIVER_MANAGER::LoadDrivers ( UTL_DRIVER_TYPE driver_type )
{
	LoadDrivers( driver_type, NULL );

	debugDumpDriverAddresses();
}

//
//////////////////////////////////////////////////////////////////////
//
// load a physical driver for unit test
//
void UTL_DRIVER_MANAGER::LoadDriver ( const char *driver_name )		//	only meant to load physical drivers for unit testing
{
	LoadDrivers( UTL_DRIVER_TYPE_PHYSICAL, driver_name );
}

namespace {
    std::string findConfigFilePath(const char *customerDir) {
        //
        //	get the LTX_TESTER environment variable 
        //
        const char *testerDir	= "/testers/";	
        char	*testerVar  	= getenv( "LTX_TESTER" );
        const char *pwrupDir   	= "/pwrup/unison_config";

#ifdef	SHOW_SETUP
        if ( testerVar != NULL )
            printf( "    LTX_TESTER : %s\n", testerVar );
#endif

        char	configPath[ 1024 ];
        configPath[0] = '\0';

        if (customerDir != NULL)
            strcpy( configPath, customerDir );
        strcat( configPath, testerDir );
        if ( (testerVar == NULL) || (strlen( testerVar ) < 1) ) {
            if (LtxSoftwareUnitTest)
                strcpy(configPath, "unison_config");
            else
                strcat(configPath, " : LTX_TESTER NOT SET");
        }
        else {
            strcat( configPath, testerVar );
            strcat( configPath, pwrupDir );
        }

#ifdef	SHOW_SETUP
        snprintf( msgBuff, sizeof(msgBuff), "\n    Currently running on Tester '%s'\n\n    Pwrup path '%s'\n", 
                  ( testerVar == NULL ) ? "NO TESTER" : testerVar, configPath );
        localDriverLoadMessages.push_back( msgBuff );
#endif

        Cosmos::FileUtil::NameParts configFile(unisonConfig.findBuildConfigFile(configPath));
        std::string parPath(configFile.parentDir());
        if (parPath.back() == configFile.fullPath().seperator()) parPath.pop_back();
        Cosmos::FileUtil::NameParts configParent(parPath);
        bool detectNeeded(true);
        if (configParent.fileName() == "pwrup" &&  // If we are within the unison tester structure,
            Cosmos::FileUtil::fileExists(configParent.parentDir())) { // Look for ports/cmiServer file.
            Cosmos::FileUtil::PathName cmiPort(configParent.parentDir()+"/ports/cmiServer",true,true);
            if (Cosmos::FileUtil::fileExists(cmiPort)) {
                std::ifstream cmiIn(cmiPort.c_str());
                std::string cmiAddr;
                cmiIn>>cmiAddr;
                Cosmos::CapConnect::RootNavigator::establishSessionLeader(cmiAddr);
                detectNeeded = false; // detection not needed. 
            }
        }
        if (detectNeeded)
            Cosmos::CapConnect::RootNavigator::detectSessionLeader();

        return configFile.fullPath();
    }
}

//
//////////////////////////////////////////////////////////////////////
//
// loads generic or physical drivers
//	
void UTL_DRIVER_MANAGER::LoadDrivers( UTL_DRIVER_TYPE driver_type, const char *physDrvr )
{
    const char *customerDir = getenv( "CUSTOMER_DIR" );	
    static std::string configFile(findConfigFilePath(customerDir));
    Cosmos::ThreadTagger tagit;
    
    if (!(ev_i_am_utlrt || LtxSoftwareUnitTest)) {
        if (tagit) tagit.addTag()<<"UTLDvrMgr: Skipping LoadDrivers:"<<driver_type<<std::endl;
        return;
    }
    if (tagit) tagit.addTag()<<"UTLDvrMgr: Starting LoadDrivers:"<<driver_type<<std::endl;

	using namespace std;

#ifdef	SHOW_DRIVER_LOAD
	printf( "\n\t\t###########  Calling LoadDrivers( %d, %p )\n\n", driver_type, physDrvr );
#endif

	//
	//	so the UTL_DRIVER base class can register correctly
	//	this is the default mode
	//
	SetDriverLoadMode( UTL_DRIVER_MODE_RUNTIME );
	switch ( driver_type )
	{
		case	UTL_DRIVER_TYPE_GENERIC_APPS :
		{
			if (tagit) tagit.addTag()<<"UTLDvrMgr: LoadDrivers: GenericApps: "<<driver_type<<std::endl;

#ifdef	SHOW_SETUP
			localDriverLoadMessages.push_back( "\n\n    LoadDrivers( GENERIC APPS )\n" );
			printf( "\n\n    LoadDrivers( GENERIC APPS )\n" );
#endif
			if ( UTL_DRIVER_TYPE_GENERIC_DIAG == GenericTypeLoaded )
			{
				snprintf( msgBuff, sizeof(msgBuff), 
					"Need to unload Diag drivers before loading Apps drivers : aborting Load" );
				UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
				return;
			}
			GenericTypeLoaded = driver_type;
			break;
		}

		case	UTL_DRIVER_TYPE_GENERIC_DIAG :
		{
			if (tagit) 
				tagit.addTag()<<"UTLDvrMgr::LoadDrivers: GenericDiag: "<<driver_type<<std::endl;
#ifdef	SHOW_SETUP
			localDriverLoadMessages.push_back( "\n\n    LoadDrivers( GENERIC DIAG )\n" );
			printf( "\n\n    LoadDrivers( GENERIC DIAG )\n" );
#endif
			if ( UTL_DRIVER_TYPE_GENERIC_APPS == GenericTypeLoaded )
			{
				snprintf( msgBuff, sizeof(msgBuff), 
					"Need to unload Apps drivers before loading Diag drivers : aborting Load" );
				UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
				return;
			}
			GenericTypeLoaded = driver_type;
			break;
		}

		case	UTL_DRIVER_TYPE_VIRTUAL_TEST :
		case	UTL_DRIVER_TYPE_PHYSICAL :
		{
			if (tagit) 
				tagit.addTag()<<"UTLDvrMgr::LoadDrivers: Physical: "<<driver_type<<std::endl;
#ifdef	SHOW_SETUP
			localDriverLoadMessages.push_back( "\n\n    LoadDrivers( PHYSICAL )\n" );
			printf( "\n\n    LoadDrivers( PHYSICAL )\n" );
#endif
			if ( (UTL_DRIVER_TYPE_GENERIC_APPS != GenericTypeLoaded) 
					&& (UTL_DRIVER_TYPE_GENERIC_DIAG != GenericTypeLoaded) )
			{
				snprintf( msgBuff, sizeof(msgBuff), 
					"Need to load either Apps drivers or Diag drivers before loading Physical drivers : aborting Load" );
				UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
				return;
			}
			break;
		}
		default :
		{
			snprintf( msgBuff, sizeof(msgBuff), "Request to load unknown driver type : aborting" );
			UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
			return;
		}
	}
	

	//////////////////////////////////////////////////////////////////////////////
	//
	//	INSTRUMENT MAPS
	//
	//////////////////////////////////////////////////////////////////////////////
	//
	//	map iterators for instrument information
	//
	typedef map< string, string >::const_iterator SSIter;
	typedef map< string, signed int >::const_iterator SLIter;
	typedef map< signed int, string >::const_iterator LSIter;
	//
	//////////////////////////////////////////////////////////////////////////////
	//
	//	map to accumulate a list of drivers to be ignored
	//
	map< string, signed int > IgnoreInstrMap;
	//
	//	map to accumulate a list of driver priorities
	//
	map< string, signed int > PriorityInstrMap;	//	driver - priority
	//
	//	map to accumulate a list of drivers
	//	list will be unique and include the driver priority
	//
	map< string, string > GenInstrMap;		//	list of generic drivers with its directory
	map< string, string > PhysInstrMap;		//	list of physical drivers with its directory
	map< string, string > PhysGenericMap;	//	list of physical drivers with its generic driver
	//
	//	setup the priority start order for generic instruments
	//	and the priority start order for physical instruments
	//
	multimap< signed int, string > GIStartMap;		//	startup ordered list of generic drivers
	multimap< signed int, string > PIStartMap;		//	startup ordered list of physical drivers

	//
	//////////////////////////////////////////////////////////////////////////////
	//

	//////////////////////////////////////////////////////////////////////////////
	//
	//	PROCESS IGNORED DRIVERS
	//
	//////////////////////////////////////////////////////////////////////////////
	//

	int	ignoredInstr = 0;
    INI_FILE  configIni( configFile.c_str(), INI_READ_ONLY );
	if ( configIni.Error() == INI_RET_OK )
	{
		try {
        unisonConfig.setConfigFile(configFile); // Always set path to config for all process to see.
        if (tagit) 
            tagit.addTag()<<"UTLDvrMgr::setup ConfigLoadDrivers: "<<driver_type
                          <<" numInstrIds="<<unisonConfig.getInstrIDs().size()
                          <<" configFile="<<configFile
                          <<std::endl;

		// if utlinv or unit test, Parse config for InstrID info, including generic 3rd party ID formats.
		// else (utlrt), retrieve list of config InstrID info from utlinv; (Error or bypass if empty list?).
        if ((Cosmos::CapServer::getServerMode() & Cosmos::CapServer::SessLeader) || LtxSoftwareUnitTest) {
			if (unisonConfig.getInstrIDs().empty())  // Only do one time.
				unisonConfig.parseConfig(configFile);
		}
		else if (unisonConfig.getInstrIDs().empty()) { // Only do one time (in this function called at least twice).
            // runtime process, ask our server for the config so we are in sync.
            Cosmos::CapArea::Pointer ssrv(Cosmos::CapConnect::RootNavigator::accessSessionLeader(true));
            if (tagit) tagit.addTag()<<"UTLDvrMgr::LoadDriver:query CAP sessionLeader for inventory."<<std::endl;
            bool isEmpty(true);
			if (ssrv.valid()) { // use FindName instead of Name to avoid exception throw if resource is not found
				ssrv->cacheS("TesterBus.Resource.FindName", "AllSystemResources"); // Select all instruments.
				ssrv->getB("TesterBus.Resource.Empty", isEmpty);
                if (isEmpty) {
                    ssrv = Cosmos::CapArea::rootArea("cmiService","",false); // Ask for a matching cmiService process.
                    if (ssrv.valid()) {
                        ssrv->cacheS("TesterBus.Resource.FindName", "AllSystemResources"); // Select all instruments.
                        ssrv->getB("TesterBus.Resource.Empty", isEmpty);
                    }
                }
            }
            if (isEmpty) {
				unisonConfig.parseConfig(configFile); // Parse config directly, Server does not have any config.
            }
            else { // Use server for config so we all match.
                Cosmos::CapArea::Pointer ritr(ssrv->getArea("TesterBus.Resource.SlotRsrcIter"));
				for(ritr->getB("Empty", isEmpty); !isEmpty; ) {
					Cosmos::CapArea::Pointer iinfo(ritr->getArea("InstrInfo"));
					int slot;
					ritr->getI("SlotId", slot);

					Cosmos::CapArea::Pointer instId(iinfo->getArea("InstrId"));
					int reqVname(instId->requestS("VendorName"));
					int reqPname(instId->requestS("PartName"));
					int reqPnum (instId->requestS("PartNum"));
					int reqSnum (instId->requestS("SerialNum"));
					int reqVarId(instId->requestS("VariationId"));
					int reqRevId(instId->requestS("RevisionId"));
					int reqSwDrv(instId->requestS("SwDriver"));
					int reqComnt(instId->requestS("Comment"));
					int reqNext (ritr->requestB("IncNext"));

					std::string vendor, boardName, varId, partNum, serialNum, revId, swDriver, comment;
					instId->retrieveS(reqVname, vendor);
					instId->retrieveS(reqPname, boardName);
					instId->retrieveS(reqPnum,  partNum);
					instId->retrieveS(reqSnum,  serialNum);
					instId->retrieveS(reqVarId, varId);
					instId->retrieveS(reqRevId, revId);
					instId->retrieveS(reqSwDrv, swDriver);
					instId->retrieveS(reqComnt, comment);

					Core::InstrumentId instrID(vendor, boardName, varId, partNum, serialNum, revId);
					if (!swDriver.empty())
						Core::InstrumentId::Updater(instrID).setSwDriver(swDriver);
					if (!comment.empty())
						Core::InstrumentId::Updater(instrID).setComment(comment);
                        std::cout<<slot<<": "<<instrID<<std::endl;
					unisonConfig.insertId(slot, instrID);

					bool hasMore;
					ritr->retrieveB(reqNext, hasMore);
					isEmpty = !hasMore;
				}
			}
        }
		configIni.Seek( "idriver", "ignore" );			//	only relevant section 
		char	*section  = configIni.ReadSection();
		char	*variable = configIni.ReadVariable();

		while ( (*section != '\0') && (*variable != '\0') )
		{
			if ( (strcmp( section, "idriver" ) == 0) && (strcmp( variable, "ignore" ) == 0) )
			{
				char	*instrStr = configIni.ReadString();
				while ( configIni.Error() == 0 )
				{
					IgnoreInstrMap[ instrStr ] = ++ignoredInstr;
					instrStr = configIni.ReadString();
				}
			}
			configIni.Seek( NULL, NULL, INI_LOAD );			//	next variable in section
			if ( configIni.Error() == INI_RET_NOVARIABLE )
			{
				configIni.Seek( NULL, NULL, INI_NEXT );		//	next section
			}

			section  = configIni.ReadSection();
			variable = configIni.ReadVariable();

			if ( configIni.Error() == INI_RET_NOSECTION )
				break;
		}
		configIni.Close();
	}
		UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
	}
    if (tagit) 
        tagit.addTag()<<"UTLDvrMgr::setup ConfigLoadDriversC:"
                      <<" numInstrIds="<<unisonConfig.getInstrIDs().size()
                      <<std::endl;

#ifdef	SHOW_CONFIG_SETUP
	localDriverLoadMessages.push_back( "\n\tList of Drivers to Ignore : " );
	printf( "\n\tList of Drivers to Ignore : " );
	for ( SLIter loop = IgnoreInstrMap.begin(); loop != IgnoreInstrMap.end(); ++loop )
	{
		snprintf( msgBuff, sizeof(msgBuff), " %s ", loop->first.c_str() );
		localDriverLoadMessages.push_back( msgBuff );
		printf( "%s", msgBuff );
	}
	localDriverLoadMessages.push_back( "\n\n" ); 
	printf( "\n\n" ); 
#endif


	//////////////////////////////////////////////////////////////////////////////
	//
	//	PROCESS DRIVER PRIORITIES
	//
	//////////////////////////////////////////////////////////////////////////////
	//

	char	drvrPrtyFile[ 1024 ];
        drvrPrtyFile[0] = '\0';

        if (customerDir != NULL)
            strcpy( drvrPrtyFile, customerDir );

	strcat( drvrPrtyFile, "/plugins/idrivers/required/idriver_config" );			//	 create default file

#ifdef	SHOW_CONFIG_SETUP
	snprintf( msgBuff, sizeof(msgBuff), "    Driver Priority file '%s'\n\n", drvrPrtyFile );
	localDriverLoadMessages.push_back( msgBuff );
#endif

	//
	INI_FILE  *pDrvrPrtyIni = new INI_FILE ( drvrPrtyFile, INI_READ_ONLY );			//	also opens the file
	if ( pDrvrPrtyIni != NULL )
	{
		if ( pDrvrPrtyIni->Error() == INI_RET_OK )
		{
			pDrvrPrtyIni->Seek( "idriver_priority", NULL, INI_LOAD );		//	only relevant section 
			char	*section  = pDrvrPrtyIni->ReadSection();
			char	*instr;
			signed int	priority;

			while ( pDrvrPrtyIni->Error() == 0 )
			{
				instr = pDrvrPrtyIni->ReadVariable();
				if ( pDrvrPrtyIni->Error() == INI_RET_OK )
				{
					priority  = pDrvrPrtyIni->ReadUnsigned();
					if ( pDrvrPrtyIni->Error() == INI_RET_OK )
					{
						PriorityInstrMap[ instr ] = priority;
					}
				}
				pDrvrPrtyIni->Seek( NULL, NULL, INI_LOAD );
			}
		}
		delete pDrvrPrtyIni;		// includes the Close()
		pDrvrPrtyIni = NULL;
	}

	//
	//	get the IDRIVER environment variable 
	//
	const char *idriverEnv  = "UNISON_ADDON_DEV";
	char	*drvEnvVar 	= getenv( idriverEnv );
	char 	drvrPath[ 16384 ];

	if ( drvEnvVar != 0 )						//	process additional files potentionally
	{
		strcpy( drvrPath, drvEnvVar );			//	create a safe buffer to maybe wreak havoc in
		// strcat( drvrPath, ":" );				//	to satisfy strtok

		char 	*filePtr = drvrPath;
		char 	*nextTok;
		char 	*pNDP = NULL;

		//
		//	look through each directory listed if it is a directory
		//
		while ( ( pNDP = strtok_r( filePtr, ":", &nextTok ) ) )		//	reentrant version needed
		{
			struct stat dirBuff;

			filePtr = NULL;

			char  idConfigFile[ 1024 ];

			strcpy( idConfigFile, pNDP );
			strcat( idConfigFile, "/idriver_config" );

			//
			pDrvrPrtyIni = new INI_FILE( idConfigFile, INI_READ_ONLY );			//	also opens the file
			if ( pDrvrPrtyIni != NULL )
			{
				if (pDrvrPrtyIni->Error() == INI_RET_OK )
				{
					pDrvrPrtyIni->Seek( "idriver_priority", NULL, INI_LOAD );		//	only relevant section 
					char	*section  = pDrvrPrtyIni->ReadSection();
					char	*instr;
					signed int	priority;

					while ( pDrvrPrtyIni->Error() == 0 )
					{
						instr = pDrvrPrtyIni->ReadVariable();
						if ( pDrvrPrtyIni->Error() == INI_RET_OK )
						{
							priority  = pDrvrPrtyIni->ReadUnsigned();
							if ( pDrvrPrtyIni->Error() == INI_RET_OK )
							{
								SLIter elem = PriorityInstrMap.find( instr );
								//
								//	test to make sure it is not already here
								//	not allowed to overwrite from these files
								//
								if ( elem == PriorityInstrMap.end() )
								{
									PriorityInstrMap[ instr ] = priority;
								}
								else
								{
									snprintf( msgBuff, sizeof(msgBuff), 
											"Attempt to change priority of '%s' from %d to %d rejected",
										instr, PriorityInstrMap[ instr ], priority );	// 32_to_64_porting
									UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
								}
							}
						}
						pDrvrPrtyIni->Seek( NULL, NULL, INI_LOAD );
					}
				}
				delete pDrvrPrtyIni;		// includes the Close()
				pDrvrPrtyIni = NULL;
			}
		}
	}


if (show_debug) {
	snprintf( msgBuff, sizeof(msgBuff), "\n    Priority path '%s' and '%s'\n", drvrPrtyFile, drvEnvVar );
	localDriverLoadMessages.push_back( msgBuff );
	printf( "%s", msgBuff );

	localDriverLoadMessages.push_back( "\n\tList of Driver Priorities :\n" );
	printf( "\n\tList of Driver Priorities :\n" );
	for ( SLIter loop = PriorityInstrMap.begin(); loop != PriorityInstrMap.end(); ++loop )
	{
		snprintf( msgBuff, sizeof(msgBuff), "\t\t%-16s / %6d\n", loop->first.c_str(), loop->second );	// 32_to_64_porting
		localDriverLoadMessages.push_back( msgBuff );
		printf( "%s", msgBuff );
	}
	localDriverLoadMessages.push_back( "\n" );
	printf( "\n" );
}


	//////////////////////////////////////////////////////////////////////////////
	//
	//	PROCESS REQUIRED GENERIC AND PHYSICAL DRIVERS
	//
	//////////////////////////////////////////////////////////////////////////////
    std::vector<UTL::Plugin::PathInfo> pluginInfo = UTL::Plugin::GetRequiredInstrumentDriverPaths();	
    std::set<std::string> families;
    for(int index = 0; index < pluginInfo.size(); index++)
    {
        families.insert(pluginInfo[index].family);
    }
	int		genCount = 0;
	int		physCount = 0;
	std::set<std::string>::iterator it;
    for (it = families.begin(); it != families.end(); ++it)
    {
        std::string familyName = *it;
        std::vector<UTL::Plugin::PathInfo> familyInfo = UTL::Plugin::GetRequiredInstrumentDriverPaths(familyName);
					//
					//	not interested in the directories called 'support_lib' and 'config'
					//
		if(familyName == "support_lib" ||
	       familyName == "config" ||
		   familyName == "XDB")
					{
						continue;
					}
        std::vector<UTL::Plugin::PathInfo> genericDriver;
					switch ( GenericTypeLoaded )
					{
						case UTL_DRIVER_TYPE_GENERIC_DIAG :
						{
                genericDriver = UTL::Plugin::GetRequiredInstrumentDriverPaths(familyName,"diag");
                if(genericDriver.size())
								break;
							//else	diag dir does not exist so no Generic Diag driver present; try loading Apps
						}
						case UTL_DRIVER_TYPE_GENERIC_APPS :
						{
                genericDriver = UTL::Plugin::GetRequiredInstrumentDriverPaths(familyName,"apps");
                if (genericDriver.size())
                    break;
                //else  apps dir does not exist so no Generic Apps driver present; ignore
                continue;
			}
			    default : continue;		// Try next family
		}
        std::string genericDriverPath = genericDriver[0].libPath;

					genCount++;
        SSIter elem = GenInstrMap.find(familyName);
					if ( elem != GenInstrMap.end() )
					{
						//
						//	convert to proper log event later
						//
						switch ( GenericTypeLoaded )
						{
							case UTL_DRIVER_TYPE_GENERIC_APPS :
							case UTL_DRIVER_TYPE_GENERIC_DIAG :
								snprintf( msgBuff, sizeof(msgBuff), "Generic Driver '%s' not loaded from path '%s'.", 
                            familyName.c_str(), genericDriverPath.c_str() );
                UTL_ReportError( UTL_ERR_GENERIC_ADVISORY, msgBuff );
                snprintf( msgBuff, sizeof(msgBuff), "Already loaded from path '%s'.", 
                            GenInstrMap[familyName].c_str() );
                            UTL_ReportError( UTL_ERR_GENERIC_ADVISORY, msgBuff );
				break;
                default :
                break;
            }
            continue;		//	driver was already found
        }
        SLIter ignElem = IgnoreInstrMap.find(familyName);
        if(ignElem != IgnoreInstrMap.end())
        {
            //
            //	convert to proper log event later
            //
            switch ( GenericTypeLoaded )
            {
                case UTL_DRIVER_TYPE_GENERIC_APPS :
                case UTL_DRIVER_TYPE_GENERIC_DIAG :
								snprintf( msgBuff, sizeof(msgBuff), "Generic Driver '%s' not loaded due to entry in file '%s'",
                                          familyName.c_str(), configFile.c_str());
                UTL_ReportError( UTL_ERR_GENERIC_ADVISORY, msgBuff );
                break;
                default :
                break;
            }
                continue;		//	driver is to be ignored
        }

        GenInstrMap[familyName] = genericDriverPath;
        SLIter  prtyElem = PriorityInstrMap.find(familyName);
        if (prtyElem != PriorityInstrMap.end())
					{
						//	set priority for generic driver
            GIStartMap.insert(make_pair(prtyElem->second, familyName));	
					}
					else
					{
						//	set default priority for generic driver
            if (familyName == "cpmu" ||familyName == "dc_test")
                GIStartMap.insert(make_pair(65000, familyName));
            else
                GIStartMap.insert(make_pair(64000, familyName));
        }
					//
					//	now go search for the physical drivers
					//

        for(int index = 0; index < familyInfo.size(); index++)
					{
            std::string instrument = familyInfo[index].instrument;
                    std::string driverDir = familyInfo[index].libPath;
                    std::vector<std::string> temp = UTL::Plugin::GetPathFiles(driverDir,".so");
                    std::string driverName;
                    if(temp.size() == 1)
                    {
                        driverName = temp[0];
                        std::size_t lib = driverName.find_last_of("/");             //<path>/lib<driverName>.so
                        driverName = driverName.substr(lib+4);    //remove "lib" and ".so"
                        driverName = driverName.substr(0,driverName.size()-3);
                    }
            
            if(instrument == "apps" || instrument == "diag")	//	ignore Generic apps and diag dir
			    continue;

							physCount++;
            SSIter piElem = PhysInstrMap.find(driverName);
            if (piElem != PhysInstrMap.end())
            {
                //
                //	convert to proper log event later
                //
                switch ( driver_type )
                {
                    case UTL_DRIVER_TYPE_PHYSICAL :
                    case UTL_DRIVER_TYPE_VIRTUAL_TEST :
										snprintf( msgBuff, sizeof(msgBuff), "Physical Driver '%s' not loaded from path '%s'.", 
                                    driverName.c_str(), driverDir.c_str());
                        UTL_ReportError( UTL_ERR_GENERIC_ADVISORY, msgBuff );
                        snprintf( msgBuff, sizeof(msgBuff), "Already loaded from path '%s'.",
                                    PhysInstrMap[driverName].c_str() );
                        UTL_ReportError( UTL_ERR_GENERIC_ADVISORY, msgBuff );
                        break;
                    default:
                        break;
                }
                continue;   //	driver was already found
            }

            SLIter ignElem = IgnoreInstrMap.find(driverName);
            if ( ignElem != IgnoreInstrMap.end())
            {
                //
                //	convert to proper log event later
                //
                switch ( driver_type )
                {
                    case UTL_DRIVER_TYPE_PHYSICAL :
                    case UTL_DRIVER_TYPE_VIRTUAL_TEST :
										{
											snprintf( msgBuff, sizeof(msgBuff), "Physical Driver '%s' not loaded due to entry in file '%s'",
                                        driverName.c_str(), driverDir.c_str() );
											UTL_ReportError( UTL_ERR_GENERIC_ADVISORY, msgBuff );
                        break;
                    }
                    default:
                         break;
                }
                continue;   //driver is to be ignored
            }
            //Add library 
            PhysInstrMap[driverName]   = driverDir;
            PhysGenericMap[driverName] = familyName;
        }
	}

        map< string, string >::iterator iter;
    for ( iter  = PhysGenericMap.begin(); iter != PhysGenericMap.end(); ++iter) 
    {
                SLIter  prtyElem = PriorityInstrMap.find( iter->first ); 
                if ( prtyElem != PriorityInstrMap.end() ) 
                { 
            //
				//  set priority for physical driver
				//
                        PIStartMap.insert( make_pair( prtyElem->second, iter->first ) );
							}
							else
							{
								//	set default priority for physical driver
                // 
                //      NOTE :   any physical system driver is loaded ahead of other physical drivers 
                //                      for initialization purposes. 
                //                      at this time, this would be system_x and dmd_system (SPR 130393) 
                // 
				PIStartMap.insert( make_pair( ( strstr(iter->first.c_str(), "system") != NULL ) ? 32768 : 64000, iter->first ) );
        }
     }

	//////////////////////////////////////////////////////////////////////////////
	//
	//	SHOW THE PROCESSED DRIVERS
	//
	//////////////////////////////////////////////////////////////////////////////
	//

if (show_debug) {
	localDriverLoadMessages.push_back( "\n\t\tList of Generic Instruments\n\n" );
	printf( "\n\t\tList of Generic Instruments\n\n" );
	for ( SSIter loop = GenInstrMap.begin(); loop != GenInstrMap.end(); ++loop )
	{
		snprintf( msgBuff, sizeof(msgBuff), "\t%-16s : %s\n", loop->first.c_str(), loop->second.c_str() );
		localDriverLoadMessages.push_back( msgBuff );
		printf( "%s", msgBuff );
	}
	localDriverLoadMessages.push_back( "\n\t\tList of Physical Instruments\n\n" );
	printf( "\n\t\tList of Physical Instruments\n\n" );
	for ( SSIter loop = PhysInstrMap.begin(); loop != PhysInstrMap.end(); ++loop )
	{
		snprintf( msgBuff, sizeof(msgBuff), "\t%-16s : %s\n", loop->first.c_str(), loop->second.c_str() );
		localDriverLoadMessages.push_back( msgBuff );
		printf( "%s", msgBuff );
	}
	localDriverLoadMessages.push_back( "\n\n      Generic Instrument Start Order :\n\n" );
	printf( "\n\n      Generic Instrument Start Order :\n\n" );
	for ( LSIter loop = GIStartMap.begin(); loop != GIStartMap.end(); ++loop )
	{
		snprintf( msgBuff, sizeof(msgBuff), "      %8d : %-16s : %s\n", 
				loop->first, loop->second.c_str(), GenInstrMap[ loop->second ].c_str() );	// 32_to_64_porting
		localDriverLoadMessages.push_back( msgBuff );
		printf( "%s", msgBuff );
	}
	localDriverLoadMessages.push_back( "\n      Physical Instrument Start Order :\n\n" );
	printf( "\n      Physical Instrument Start Order :\n\n" );
	for ( LSIter loop = PIStartMap.begin(); loop != PIStartMap.end(); ++loop )
	{
		snprintf( msgBuff, sizeof(msgBuff), "      %8d : %-16s : %-16s : %s\n", loop->first, loop->second.c_str(), 
				PhysGenericMap[ loop->second ].c_str(), PhysInstrMap[ loop->second ].c_str() );	// 32_to_64_porting
		localDriverLoadMessages.push_back( msgBuff );
		printf( "%s", msgBuff );
	}
	localDriverLoadMessages.push_back( "\n\n" );
	printf( "\n\n" );
}


	//////////////////////////////////////////////////////////////////////////////
	//
	//	PROCESS THE PROPER CLASS OF DRIVERS
	//
	//////////////////////////////////////////////////////////////////////////////
	//

	char	drvrLib[ 1024 ];
	char	drvrInst[ 64 ];
	drvrLib[0] = 0;
	drvrInst[0] = 0;
	//
	//	now that all sorts of set up has been done, do the main work
	//	load the generic or physical drivers
	//
	enum { LoadOK, NoLib, NoDvrSym, NoDvr, NoGeneric, WrongType } loadState(LoadOK);

	switch( driver_type )
	{
		case UTL_DRIVER_TYPE_GENERIC_APPS :
		case UTL_DRIVER_TYPE_GENERIC_DIAG :
		{
			drvrLib[0] = 0;
			loadState = LoadOK;
			for ( LSIter loop = GIStartMap.begin(); loop != GIStartMap.end(); ++loop )
			{
				if (tagit && (loadState != LoadOK) && (drvrLib[0] != 0)) 
					tagit<<tagit.tagLine()<<"UTLDvrMgr-load: Generic"<<(driver_type==UTL_DRIVER_TYPE_GENERIC_APPS?"Apps ":"Diag ")
						 <<(loadState==NoLib?"Error-NoLib":
							loadState==NoDvrSym?"Error-NoInstanceMethod":
							loadState==NoDvr?"Error-NoDriverCreated":
							loadState==WrongType?"Error-WrongType":"Error-Undefined")
						 <<", drvrLib="<<drvrLib<<std::endl;

				string genInstr( loop->second );
				// load apps or diag library
				UTL_DRIVER_TYPE drvType = (GenInstrMap[genInstr].find("/diag/") != std::string::npos)?UTL_DRIVER_TYPE_GENERIC_DIAG:UTL_DRIVER_TYPE_GENERIC_APPS;
			    sprintf(drvrLib, "%s/lib%s.so", GenInstrMap[genInstr].c_str(), genInstr.c_str());

				loadState = NoLib;
				if ( access( drvrLib, F_OK ) != 0 )
				{
					char errMsg[ 128 ];
					LoadErrorHappened = true;
#ifdef _GNU_SOURCE
					char *errCode = strerror_r(errno, errMsg, sizeof(errMsg));
					snprintf( msgBuff, sizeof(msgBuff), "Error opening driver library %s\n\t%s", drvrLib, errCode );
#else
					strerror_r( errno, errMsg, sizeof( errMsg ) );
					snprintf( msgBuff, sizeof(msgBuff), "Error opening driver library %s\n\t%s", drvrLib, errMsg );
#endif
					localDriverLoadMessages.push_back( msgBuff );
					UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
					continue;
				}

				void   *drvrHdl = dlopen( drvrLib, RTLD_NOW | RTLD_GLOBAL ); //	 | RTLD_DEEPBIND );
				if ( !drvrHdl)
				{
					char *dlError = dlerror();
					LoadErrorHappened = true;
					snprintf( msgBuff, sizeof(msgBuff), "Error opening driver library %s\n\t%s", drvrLib, dlError );
					localDriverLoadMessages.push_back( msgBuff );
					UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
					continue;
				}

				strcpy( drvrInst, "get_" );
				strcat( drvrInst, genInstr.c_str() );
				strcat( drvrInst, "_driver_instance" );

				loadState = NoDvrSym;
				UTL_DRIVER *(*get_driver_instance)() = (UTL_DRIVER *(*)())dlsym( drvrHdl, drvrInst );
				if ( !get_driver_instance)
				{
					char *dlError = dlerror();
					LoadErrorHappened = true;
					snprintf( msgBuff, sizeof(msgBuff), "Error getting driver entry point %s\n\t%s", drvrInst, dlError );
					localDriverLoadMessages.push_back( msgBuff );
					UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
					dlclose( drvrHdl );		//	clean up
					continue;
				}

				loadState = NoDvr;
				UTL_DRIVER *myDrvr = (UTL_DRIVER *)get_driver_instance();
				if ( myDrvr != NULL )
				{
					loadState = WrongType;
					if ( myDrvr->GetDriverType() != drvType )
					{
						LoadErrorHappened = true;
						snprintf( msgBuff, sizeof(msgBuff), "Error : %s returned wrong driver type : wanted 'Generic %s' but got '%s'",
								drvrInst, ( drvType != UTL_DRIVER_TYPE_GENERIC_APPS ) ? "diag" : "apps",
								( myDrvr->GetDriverType() == UTL_DRIVER_TYPE_GENERIC_APPS ) ? "Generic apps" 
									: ( myDrvr->GetDriverType() == UTL_DRIVER_TYPE_GENERIC_DIAG ) ? "Generic diag" : "Unknown Type"  );
						UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
						//	clean up
						delete myDrvr;
						myDrvr = NULL;
						dlclose( drvrHdl );
						continue;
					}

					//
					//	store the new driver info
					//
					UTL_DRIVER_ACCESS *pUDA = new UTL_DRIVER_ACCESS( myDrvr, drvrHdl );
					if ( pUDA != NULL )
					{
						loadState = LoadOK;
						Drivers.push_back( pUDA );

						if (tagit)
							tagit<<tagit.tagLine()<<"UTLDvrMgr-load: Generic"
								 <<(drvType==UTL_DRIVER_TYPE_GENERIC_APPS?"Apps ":"Diag ")
								 <<myDrvr<<" : "<<myDrvr->GetDriverName()<<" "<<myDrvr->GetDriverVersion()
								 <<drvrHdl<<" drvrLib="<<drvrLib
								 <<std::endl;

#ifdef	SHOW_DRIVER_START
						snprintf( msgBuff, sizeof(msgBuff), "     Started generic  driver %-16s : driver #%lu\n", genInstr.c_str(), Drivers.size() );
						localDriverLoadMessages.push_back( msgBuff );
#endif

					}
					else
					{
						LoadErrorHappened = true;
						snprintf( msgBuff, sizeof(msgBuff), "Error adding generic %s driver %s to Driver Manager", 
							( drvType != UTL_DRIVER_TYPE_GENERIC_APPS ) ? "diag" : "apps", genInstr.c_str() );
						localDriverLoadMessages.push_back( msgBuff );
						UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
					}
				}
				else
				{
					LoadErrorHappened = true;
					snprintf( msgBuff, sizeof(msgBuff), "Error invoking generic %s driver %s", 
							( drvType != UTL_DRIVER_TYPE_GENERIC_APPS ) ? "diag" : "apps", drvrLib );
					localDriverLoadMessages.push_back( msgBuff );
					UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
				}
			}
                        GenInstrPathsMap     = GenInstrMap;		//	save list of generic drivers and their directory
			break;
		}

		case UTL_DRIVER_TYPE_VIRTUAL_TEST :
		case UTL_DRIVER_TYPE_PHYSICAL :
		{
			physInstrInventoryList.clear();

			drvrLib[0] = 0;
			loadState = LoadOK;
			for ( LSIter loop = PIStartMap.begin(); loop != PIStartMap.end(); ++loop )
			{
				if (tagit && (loadState != LoadOK) && (drvrLib[0] != 0))
					tagit<<tagit.tagLine()<<"UTLDvrMgr-load: Physical "
						 <<(loadState==NoLib?"Error-NoLib":
							loadState==NoDvrSym?"Error-NoInstanceMethod":
							loadState==NoDvr?"Error-NoDriverCreated":
							loadState==NoGeneric?"Error-NoGeneric":
							loadState==WrongType?"Error-WrongType":"Error-Undefined")
						 <<", drvrLib="<<drvrLib<<std::endl;

				string physInstr( loop->second );

				if ( (physDrvr != NULL) && (physInstr.compare( physDrvr )) )
				{
					continue; 
				}
				sprintf( drvrLib, "%s/lib%s.so", PhysInstrMap[ physInstr ].c_str(), physInstr.c_str() );
				loadState = NoLib;
				void   *drvrHdl = dlopen( drvrLib, RTLD_NOW | RTLD_LOCAL );
				if ( !drvrHdl)
				{
					char *dlError = dlerror();
					LoadErrorHappened = true;
					snprintf( msgBuff, sizeof(msgBuff), "Error opening driver library %s\n\t%s", drvrLib, dlError );
					localDriverLoadMessages.push_back( msgBuff );
					UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
					continue;
				}

				strcpy( drvrInst, "get_" );
				strcat( drvrInst, physInstr.c_str() );
				strcat( drvrInst, "_driver_instance" );

				loadState = NoDvrSym;
				UTL_DRIVER *(*get_driver_instance)() = (UTL_DRIVER *(*)())dlsym( drvrHdl, drvrInst );
				if ( !get_driver_instance)
				{
					char *dlError = dlerror();
					LoadErrorHappened = true;
					snprintf( msgBuff, sizeof(msgBuff), "Error getting driver entry point %s\n\t%s", drvrInst, dlError );
					localDriverLoadMessages.push_back( msgBuff );
					UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
					dlclose( drvrHdl );		//	clean up
					continue;
				}

				loadState = NoDvr;
				UTL_DRIVER *myDrvr = (UTL_DRIVER *)get_driver_instance();
				if ( myDrvr != NULL )
				{

					loadState = NoGeneric;
					if ( NULL == myDrvr->GetPropertyManager() )
					{
						LoadErrorHappened = true;
						snprintf( msgBuff, sizeof(msgBuff), "Error : Physical driver %s not loaded : its Generic driver %s was not found\n", 
								myDrvr->GetDriverName(), myDrvr->GetGenericName() ); 
						UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
						//	clean up
						delete myDrvr;
						myDrvr = NULL;
						dlclose( drvrHdl );	
						continue;
					}

					loadState = WrongType;
					if ( myDrvr->GetDriverType() != UTL_DRIVER_TYPE_PHYSICAL &&
					     myDrvr->GetDriverType() != UTL_DRIVER_TYPE_GLOBAL_PHYSICAL &&
					     myDrvr->GetDriverType() != UTL_DRIVER_TYPE_VIRTUAL_TEST)
					{
						LoadErrorHappened = true;
						snprintf( msgBuff, sizeof(msgBuff), "Error : %s returned wrong driver type : wanted 'Physical' but got '%s'", drvrInst, 
								( myDrvr->GetDriverType() == UTL_DRIVER_TYPE_GENERIC_APPS ) ? "Generic apps" 
									: ( myDrvr->GetDriverType() == UTL_DRIVER_TYPE_GENERIC_DIAG ) ? "Generic diag" : "Unknown Type"  );
						UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
						//	clean up
						delete myDrvr;
						myDrvr = NULL;
						dlclose( drvrHdl );	
						continue;
					}

					//
					//	store the new driver info
					//
					UTL_DRIVER_ACCESS *pUDA = new UTL_DRIVER_ACCESS( myDrvr, drvrHdl );
					if ( pUDA != NULL )
					{
						loadState = LoadOK;
						Drivers.push_back( pUDA );

						if (tagit) 
							tagit<<tagit.tagLine()<<"UTLDvrMgr-load: Physical "
								 <<myDrvr<<" : "<<myDrvr->GetDriverName()<<" "<<myDrvr->GetDriverVersion()
								 <<drvrHdl<<" drvrLib="<<drvrLib
								 <<std::endl;

#ifdef	SHOW_DRIVER_START
						snprintf( msgBuff, sizeof(msgBuff), "     Started physical driver %-16s : driver #%lu\n", physInstr.c_str(), Drivers.size() );
						localDriverLoadMessages.push_back( msgBuff );
#endif

					}
					else
					{
						LoadErrorHappened = true;
						snprintf( msgBuff, sizeof(msgBuff), "Error adding physical driver %s to Driver Manager", physInstr.c_str() );
						localDriverLoadMessages.push_back( msgBuff );
						UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
					}

					char nameFltrFile[ 1024 ];
					char invRulesFile[ 1024 ];

					sprintf( nameFltrFile,	"%s/NameFilterBin", 		PhysInstrMap[ physInstr ].c_str() );
					sprintf( invRulesFile,	"%s/ConfiguratorRulesBin", 	PhysInstrMap[ physInstr ].c_str() );

					if ( (access( nameFltrFile, F_OK ) == 0) && (access( invRulesFile, F_OK ) == 0) )
					{
						physInstrInventoryList.push_back( PhysInstrMap[ physInstr ] );
					}
	
				}
				else
				{
					LoadErrorHappened = true;
					snprintf( msgBuff, sizeof(msgBuff), "Error invoking physical driver %s", drvrLib );
					localDriverLoadMessages.push_back( msgBuff );
					UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
				}
			}
                        ValidatePhysInstrMap = PhysInstrMap;	//	save list of physical drivers and their directory
																//	used later for loading validation drivers
			break;
		}

		case UTL_DRIVER_TYPE_OEM :

			break;
	}
	NumberOfDrivers = Drivers.size();		//	less error prone
    GlobalPIStartMap = PIStartMap;
#ifdef	SHOW_DRIVER_START
	localDriverLoadMessages.push_back( "\n\n    End of LoadDrivers\n" );
	snprintf( msgBuff, sizeof(msgBuff),  "             Total of %d drivers are loaded now. <%d>\n", NumberOfDrivers, GetDriversNum() );
	localDriverLoadMessages.push_back( msgBuff );
#endif

	//
	///////////////////////////////////////
	//	clear up the maps now 
	//	may be redundant but let's be safe
	///////////////////////////////////////
	//
	IgnoreInstrMap.clear();
	PriorityInstrMap.clear();
	GenInstrMap.clear();
	PhysInstrMap.clear();
	PhysGenericMap.clear();
	GIStartMap.clear();
	PIStartMap.clear();
    if (tagit) tagit.addTag()<<"UTLDvrMgr: Endof LoadDrivers:"<<driver_type<<std::endl;
}

//
//////////////////////////////////////////////////////////////////////
//
// unload drivers
//
void UTL_DRIVER_MANAGER::UnloadDrivers ( UTL_DRIVER_TYPE driver_type )
{
	typedef std::vector <UTL_DRIVER_ACCESS *>::iterator UDAIter;

	std::vector <UTL_DRIVER_ACCESS *> unloadedDriversCont;
	Cosmos::ThreadTagger tagit;

	switch ( driver_type )
	{
		case	UTL_DRIVER_TYPE_GENERIC_APPS :
		case	UTL_DRIVER_TYPE_GENERIC_DIAG :
		{
			if ( GenericTypeLoaded == driver_type )
			{
				GenericTypeLoaded = -1;		//	reset
			}
		}
	}

	if (tagit)
		tagit<<tagit.tagLine()<<"UTLDvrMgr-unloadDrivers "<<driver_type
			 <<(driver_type == UTL_DRIVER_TYPE_GENERIC_APPS? "=GenericApps":
				driver_type == UTL_DRIVER_TYPE_GENERIC_DIAG? "=GenericDiag":
				driver_type == UTL_DRIVER_TYPE_PHYSICAL? "=Physical":"")
			 <<std::endl;

	for ( UDAIter drvrLoop = Drivers.begin(); drvrLoop != Drivers.end(); )
	{
		if ( *drvrLoop != NULL )
		{
			UTL_DRIVER *pDrvr = (*drvrLoop)->GetDriverPtr();
			if ( pDrvr->GetDriverType() == driver_type ||
			     (pDrvr->GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL && driver_type == UTL_DRIVER_TYPE_PHYSICAL) ||
			     (pDrvr->GetDriverType() == UTL_DRIVER_TYPE_VIRTUAL_TEST && driver_type == UTL_DRIVER_TYPE_PHYSICAL) )
			{
#if 0
				for ( UHTIter hwtLoop = HardwareTypes.begin(); hwtLoop != HardwareTypes.end(); ++hwtLoop )
				{
					UTL_HARDWARE_TYPE *pHWT = *hwtLoop;
					if ( pHWT->driver == pDrvr )
					{
						if ( driver_type == UTL_DRIVER_TYPE_PHYSICAL )
						{
							pHWT->driver = NULL;		//	clear driver pointer - it's going away soon anyway
							delete pHWT->PtrGDTInstrument;
							pHWT->GDTPanels.clear();	//	panels are cleared by GDT core
						}
						else
						{
							pHWT->driver = NULL;		//	clear driver pointer - it's going away soon anyway
						}
					}
				}
#endif
				unloadedDriversCont.push_back( *drvrLoop );
			}
		}
		//	if we increment when we delete a record, we skip records
		//	so only increment when an entry was not deleted
		++drvrLoop;		
	}

	// Remove drivers from UTL_DRIVERS container.
	Drivers.erase( std::remove_if( Drivers.begin(),
				   Drivers.end(),
				   UnloadedDriversChecker( unloadedDriversCont ) ),
				   Drivers.end() );
	UDAIter it = unloadedDriversCont.begin();
	UDAIter itEnd = unloadedDriversCont.end();
	for( ; it != itEnd; ++it )
	{
		UTL_DRIVER *pDrvr = (*it)->GetDriverPtr();
		std::string dName(pDrvr?pDrvr->GetDriverName():"");
		if ( pDrvr )
			delete pDrvr;					//	delete the UTL_DRIVER record
		if ( (*it)->GetLibraryHandle() != NULL )
			dlclose ( (*it)->GetLibraryHandle() );

		if (tagit && pDrvr) 
			tagit<<tagit.tagLine()<<"UTLDvrMgr-unloaded driver: "
				 <<pDrvr<<" : "<<dName
				 <<", DrvrLibHandle:"<<(*it)->GetLibraryHandle()
				 <<std::endl;

		delete *it;					//	delete the UTL_DRIVER_ACCESS record
		*it = NULL;
	}
	unloadedDriversCont.clear();

	NumberOfDrivers = Drivers.size();		//	less error prone

}

//
//////////////////////////////////////////////////////////////////////
//
// unload a physical driver
//
void UTL_DRIVER_MANAGER::UnloadDriver ( UTL_DRIVER  *driver_ptr )
{
	typedef std::vector <UTL_DRIVER_ACCESS *>::iterator UDAIter;
	Cosmos::ThreadTagger tagit;

	for ( UDAIter drvrLoop = Drivers.begin(); drvrLoop != Drivers.end(); ++drvrLoop )
	{
		if ( *drvrLoop != NULL )
		{
			UTL_DRIVER *pDrvr = (*drvrLoop)->GetDriverPtr();
			if ( pDrvr == driver_ptr )
			{
#if 0
				for ( UHTIter hwtLoop = HardwareTypes.begin(); hwtLoop != HardwareTypes.end(); ++hwtLoop )
				{
					UTL_HARDWARE_TYPE *pHWT = *hwtLoop;
					if ( pHWT->driver == pDrvr )
					{
				if ( pDrvr->GetDriverType() == UTL_DRIVER_TYPE_PHYSICAL ||
				     pDrvr->GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL)
				{
							pHWT->driver = NULL;		//	clear driver pointer - it's going away soon anyway
							delete pHWT->PtrGDTInstrument;
							pHWT->GDTPanels.clear();	//	panels are cleared by GDT core
						}
						else
						{
							pHWT->driver = NULL;		//	clear driver pointer - it's going away soon anyway
						}
					}
				}
#endif
				char  driverName[ 128 ];
				strcpy( driverName, pDrvr->GetDriverName() );

				if ( pDrvr )			
					delete pDrvr;					//	delete the UTL_DRIVER record
				if ( (*drvrLoop)->GetLibraryHandle() != NULL )
					dlclose ( (*drvrLoop)->GetLibraryHandle() );

				if (tagit && pDrvr) 
					tagit<<tagit.tagLine()<<"UTLDvrMgr-unloaded single driver: "
						 <<pDrvr<<" : "<<driverName
						 <<", DrvrLibHandle:"<<(*drvrLoop)->GetLibraryHandle()
						 <<std::endl;

				delete *drvrLoop;					//	delete the UTL_DRIVER_ACCESS record
				*drvrLoop = NULL;

				Drivers.erase( drvrLoop );

#ifdef	SHOW_DRIVER_START
				snprintf( msgBuff, sizeof(msgBuff),  "     Unloaded driver '%s'\n", driverName );
				localDriverLoadMessages.push_back( msgBuff );
#endif
				break;
			}
		}
	}

	NumberOfDrivers = Drivers.size();		//	less error prone
}

//
//////////////////////////////////////////////////////////////////////
//
//	allocate the Driver Manager first time it is called only
//	everyone can find the DriverManager from this call
//
UTL_DRIVER_MANAGER * UTL_DRIVER_MANAGER::GetDriverManager( void )
{
	if ( PtrUTLDriverManager == NULL )
	{
		PtrUTLDriverManager = new UTL_DRIVER_MANAGER();

if (show_debug) {
		snprintf( msgBuff, sizeof(msgBuff), "     ======>>>  Created the DriverManager : %p\n", PtrUTLDriverManager );
		localDriverLoadMessages.push_back( msgBuff );
}

		ValidatePhysInstrMap.clear();	//	clear list of physical drivers with its directory
	}
	return PtrUTLDriverManager;
}

//
//////////////////////////////////////////////////////////////////////
//
//	constructor
//
UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER( void )
	: 	PMID( 0 ), 
		CurrDriverLoadMode( UTL_DRIVER_MODE_RUNTIME ), 
		NumberOfHardwareTypes( 0 ),
		NumberOfDrivers( 0 ),
		LoadErrorHappened( false ),
        PhysicalSystemDriver (NULL),
        last_event(static_cast<UTL_DRIVER_EVENT>(-1))
{

	//	set up the sim flags
	//
	Simulator = using_sim;
	UTL_PROPERTY_MANAGER::SetSimulation( using_sim );

#if 0
	printf( "\n\t\t===>>> Created Driver manager : DM sim flag %d : PM sim flag %d\n", 	
			isSimulator(), UTL_PROPERTY_MANAGER::GetSimulation() );
#endif

	DriverSelfSufficiency = true;

    if (getenv("LTXC_VIRTUAL_TEST")) //if Virtual Test is enabled in the Launcher
    {
        stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
        if (stgcore::Licensing::TestAndCheckout("VirtualTest", 1, true))
            VirtualTest = true;
        else
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Failed to checkout VirtualTest licensing feature.");
    }
}

//
//////////////////////////////////////////////////////////////////////
//
//	destructor
//
UTL_DRIVER_MANAGER::~UTL_DRIVER_MANAGER( void )
{
	//	cleanup 
	UnloadDrivers( UTL_DRIVER_TYPE_PHYSICAL     );	//	DebugDump();
	UnloadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );	//	DebugDump();
	UnloadDrivers( UTL_DRIVER_TYPE_GENERIC_DIAG );	//	DebugDump();

	//	need to remove any Drivers still remaining on vector
	//
	std::vector<UTL_DRIVER_ACCESS *>::iterator it1;
	for (it1 = Drivers.begin(); it1 != Drivers.end(); ++it1)
	{
		UTL_DRIVER	*pDrvr = (*it1)->GetDriverPtr();

//	#define	SHOW_DTOR
#ifdef	SHOW_DTOR
		fprintf( stderr, "\t  Remove driver %10p :: %s\n", (*it1)->GetDriverPtr(), (*it1)->GetDriverPtr()->GetDriverName() );
#endif

		if ( pDrvr != NULL )
		{
			delete pDrvr;
			pDrvr = NULL;
		}
		delete *it1;
	}
	Drivers.clear();

	//	need to remove any HardwareTypes still remaining on vector as well
	//
	std::vector <UTL_HARDWARE_TYPE *>::iterator it2;
	for (it2 = HardwareTypes.begin(); it2 != HardwareTypes.end(); ++it2) 
	{

#ifdef	SHOW_DTOR
		fprintf( stderr, "\t  Remove hardware type %-20s :: driver  %-20s\n", 
				(*it2)->hardware_type.c_str(), (*it2)->driver_name.c_str() );
#endif

		if ( (*it2)->PtrGDTInstrument != NULL )
		{
			delete (*it2)->PtrGDTInstrument;
			(*it2)->PtrGDTInstrument = NULL;
		}
		(*it2)->GDTPanels.clear();			//	panels are cleared by GDT core
		delete *it2;
	}

	HardwareTypes.clear();
	NumberOfHardwareTypes = 0;

	delete UTL_DCTEST_SETUP_MANAGER::GetInstance();
#if 1
	delete UTL_WAVEFORM_MANAGER::GetDSPInstance();
	delete UTL_WAVEFORM_MANAGER::GetVIInstance();
		delete 	UTL_WAVEFORM_MANAGER::GetSERDESInstance();
#endif
	UTL_DIGITAL_SEND_WAVEFORM_MANAGER::DeleteAllInstances();
	UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::DeleteAllInstances();
	PtrUTLDriverManager	= NULL;
}

//
//////////////////////////////////////////////////////////////////////
//
// resolve inventory information
//

#define CHARS_IN_REV            2
#define SERIAL_MASK             0x00FFFFFFL
#define SERIAL_SHIFT            24

void	DisplayBoard( const char *driverName, UTL_DRIVER::UTL_BOARD_ENTRY pBoardData )
{
	char	locBuff[ 64 ];

	if ( ((char *)(pBoardData.brd_name) == NULL) || ((char)(pBoardData.brd_name[0]) == '\0') )
	{
		return;
	}
	snprintf( msgBuff, sizeof(msgBuff), "  ====>   Driver : %-8s :", driverName );

	sprintf( locBuff, " crate : %4d : ", 			 pBoardData.crate );
	strcat( msgBuff, locBuff );

	sprintf( locBuff, " slot : %4d : ", 			 pBoardData.slot );
	strcat( msgBuff, locBuff );

	sprintf( locBuff, " board name  : %-16s",	 (char *)(pBoardData.brd_name) ? (char *)(pBoardData.brd_name) : "n/a" );
	//	snprintf( msgBuff, sizeof(msgBuff), " driver name : %-8s",	 (char *)(pBoardData.extm_drvr_name) ? (char *)(pBoardData.extm_drvr_name) : "n/a" );
	strcat( msgBuff, locBuff );
	strcat( msgBuff, "\n" );

	localDriverLoadMessages.push_back( msgBuff );
	printf( "%s", msgBuff );

	LWORD	snum_num;
    char	rev[ CHARS_IN_REV + 1 ];
    char	snum_char;

	//print data
	snprintf( msgBuff, sizeof(msgBuff), "\t\tprf %7d",	pBoardData.pfx );

	sprintf( locBuff, " : id %9d",	pBoardData.id );
	strcat( msgBuff, locBuff );

	sprintf( locBuff, " :  var %7d",	pBoardData.var);
	strcat( msgBuff, locBuff );

	strncpy ( rev, (char *)&( pBoardData.rev), CHARS_IN_REV );
	rev [ CHARS_IN_REV ] = '\0';
	sprintf( locBuff, " :  rev   %-2s   ", rev );
	strcat( msgBuff, locBuff );

	snum_num  = (signed int) ( pBoardData.snum &  SERIAL_MASK  );
	if ( SERIAL_MASK == snum_num )  snum_num = 0L;
	snum_char = (char) ( pBoardData.snum >> SERIAL_SHIFT );
	if ( ! isalpha ( snum_char ) )    snum_char = ' ';

	sprintf( locBuff, " : S/N %1c%-8.8d\n", snum_char, snum_num );
	strcat( msgBuff, locBuff );

	localDriverLoadMessages.push_back( msgBuff );
	printf( "%s", msgBuff );

}

//
//////////////////////////////////////////////////////////////////////
//
// create the new inventory structure from the old inventory structure
//

static	void TransformInventory( CRATE_DATA *pCrateData, SLOT_DATA *pSlotData, UTL_DRIVER::UTL_BOARD_ENTRY &newBoardEntry, int slotOrigin)
{
	memset( &newBoardEntry, 0, sizeof( newBoardEntry ) );		//	clear it all out

	//	copy old contents to new as appropriate
	//
	newBoardEntry.crate			= pCrateData->num;
	if ( newBoardEntry.crate == GENERIC_TESTHEAD_CRATE_NUM )
	{
		newBoardEntry.slot		= pSlotData->slot; //  - ((slotUTL >= 192) ? 0 : slotOrigin);
	}
	else
	{
		newBoardEntry.slot		= pSlotData->slot;
	}
	// snprintf( msgBuff, sizeof(msgBuff),  "\tTransformInventory: newslot=%d origslot=%d\n", newBoardEntry.slot, pSlotData->slot );
	// localDriverLoadMessages.push_back( msgBuff );

	newBoardEntry.pfx			= pSlotData->data.pn_pfx;
	newBoardEntry.id			= pSlotData->data.id;
	newBoardEntry.var			= pSlotData->data.variation;
	newBoardEntry.rev			= pSlotData->data.rev_level;

	newBoardEntry.snum			= pSlotData->data.snum;
	newBoardEntry.hss_ptr		= pSlotData->data.hss_ptr;
	newBoardEntry.hss_offset	= pSlotData->data.hss_offset;

	strcpy( (char *)(newBoardEntry.brd_name), (char *)(pSlotData->brd_name) );
}

//	to retrieve the slot and serial number of a given board in a given crate
//	from the user_config file
//
struct	SlotSnumStruct {
	COUNT	slot_num;
	WORD	prefix;
	WORD	part_num;
	WORD	variation;
	WORD	rev_level;
	LWORD	ser_num;
};

VOID read_user_config(const char	*tester_name,
                      const char	*board_name,
                      int			crate_num,
                      int			&numSlots,
					  SlotSnumStruct slot_snum[],
                      STS			*sts);

// For each installed instrument, check to see if cal data are present, and if
// calibration has been run within the required interval.  Calibration
// intervals are defined in the diag XML files
// (/vobs/diags/instruments/*/*.xml).  Last-calibrated time-stamps are stored
// in the PDB (/opt/ltx_nic/user_data/slot*xml).
static void checkCalExpiration()
{
  using namespace LTXC::DCV::PDB;
  using namespace std;
  bool warningDisplayed      = false;
  std::string enableCalVersionCheckStr;
  bool enableCalVersionCheck(CalExpiredOptions::getCalExpiredOptions("enable_cal_version_check", enableCalVersionCheckStr));
  // if this flag is not set, default enableCalVersionCheck to true
  if (!enableCalVersionCheck && enableCalVersionCheckStr.empty())
    enableCalVersionCheck = true;

#if 0
  // Many unit tests (e.g. EUTs) run in an environment where there are no
  // calfiles.  To prevent spurious cal expired messages (and unit test
  // failures), cal expired checking is disabled when a unit test is running.
  // If you want cal expired checking in unit tests, you can set
  // LtxSoftwareUnitTest to zero here for debug purposes.
  LtxSoftwareUnitTest = 0;
#endif

  // Don't do any checking when running in simulation.  AUTs will fail.
  std::string enableCheckInSimStr; // Use this to force execution in simulations for unit tests
  bool enableCheckInSim(CalExpiredOptions::getCalExpiredOptions("enable_check_in_sim", enableCheckInSimStr));
  Core::TesterBusIf testerBusIf;
  if (testerBusIf.isSimMode() && !enableCheckInSim) 
    return;
  // Don't do any checking when running unit tests (e.g. EUTs).  Cal files
  // will generally not be present in the unit test environment.
  if (LtxSoftwareUnitTest)
    return;

  // TODO:  call PDB directly, not via CAP.
  LTXC::Cosmos::CapArea::Pointer pdbArea(Cosmos::CapArea::rootArea("utlrt.DCV.PDB"));
#ifdef CAL_EXP_DEBUG
//cout<<" Cap created: area = "<< pdbArea->getAreaName().c_str()<<endl;
//cout<<" Help out:"<< pdbArea->help("*")<<endl;
#endif

  // Identify slots that are in the active adapterboard, and iterate only
  // through those slots.
  PinML const &activePins(TestProg.GetActiveAdapterboard().GetPinList());
  if (activePins.Valid()) {
    utl_IPinML iPins = UTL_GetInternalPinML(activePins);
    // DisableInvalidPins may be the thing that removes THCTL slot 62 from the
    // pin list.
    iPins.DisableInvalidPins();
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    rsrc |= Core::Resource("UTL_CAL_EXPIRE_FORCE_CHECK");
    // This is also the location where UTL_CAL_EXPIRE_SKIP_CHECK will be handled, when we add support for that.

    Core::TesterBus::InstrumentTable &instTable = Core::TesterBus::InstrumentTable::getInstrumentTable();
    for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
      int slotTB = slotItr.getSlotId();
      Core::InstrumentBase const *const instBase(instTable.getInstrument(slotTB));
      Core::InstrumentInfo const &info = instBase->getInstrInfo();

      // Skip loadboards
      Core::Resource const lbrdRsrc("LoadBoard");
      std::ostringstream slotBuff;
      slotBuff << "Slot" << slotTB;
      Core::Resource slotRsrc(slotBuff.str().c_str());
      if (lbrdRsrc.hasIntersect(slotRsrc) && !lbrdRsrc.hasIntersect(Core::Resource("UTL_CAL_EXPIRE_FORCE_CHECK"))) {
        // Instrument is a loadboard.
#ifdef CAL_EXP_DEBUG
        cout << "skipping loadboard " << slotTB << endl;
#endif
        continue;
      }

      // There should be a InstrCal class defined for all Unison instruments
      // that require cal expiration checking.  If there is no caldata object,
      // do not check for cal expiration.
      Core::InstrCal *caldata = Core::InstrCal::findCalTable(slotTB);
      if (caldata == 0) {
#ifdef CAL_EXP_DEBUG
      cout << "no Core::InstrCal found for slot " << slotTB << endl;
#endif
        // This is valid for instruments such as DVM_CHCD and RF32 Adapter,
        // which have no cal, and therefore no cal expiration date.
        continue;
      }
#ifdef CAL_EXP_DEBUG
      cout << "checking cal for slot " << slotTB << endl;
#endif

      // First check for cal file present.
      bool valid = caldata->isValid();
      if (!valid) {
        std::ostringstream msg;
        msg << "No cal data found for instrument " << info.getName()
          << " in slot " << slotTB;
        UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                        msg.str().c_str(),
                        UTL_VOID,
                        NO_SITES,
                        UTL_VOID,
                        __FILE__,
                        __LINE__);
        warningDisplayed = true;
      }
      // Next check for calibration expired.
      if (valid) {
        int const numSlots = 1;
        int slots[numSlots] = { slotTB };
        Cosmos::ArrayOfInt slotsArr(slots, 1, false);

        Cosmos::ArrayOfInt loadSlots(numSlots+1);
        loadSlots[0] = -1;

        for(int i=0; i < numSlots; i++)
          loadSlots[i+1] = slotTB;

        pdbArea->setIarray("SelectedSlots", 0, loadSlots);
        pdbArea->invoke("LoadPdb");
        for (int i = 0; true; i++) {
          bool bLoadDone=false;
          pdbArea->getB("LoadPdbDone", bLoadDone);
          if (bLoadDone) {
#if 0
            cerr << "PDB load done." << endl;
#endif
            break;
          } else {
#if 0
            cerr << "PDB loading..." << endl;
#endif
            Cosmos::MicroSecDelay::wait(100);
          }
        }

        pdbArea->setIarray("SelectedSlots", 0, slotsArr);
        pdbArea->invoke("CheckCalExpired");


        bool calExpired = false;
        pdbArea->getB("CalExpiredStatus", calExpired);
        if (calExpired) {
          std::ostringstream msg;
          msg << "Calibration data are past expiration date for instrument "
            << info.getName() << " in slot " << slotTB;
          UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                          msg.str().c_str(),
                          UTL_VOID,
                          NO_SITES,
                          UTL_VOID,
                          __FILE__,
                          __LINE__);
          warningDisplayed = true;
        }

        int calInt=0;
        std::string calRelease;
        bool calFail(false);
        pdbArea->setI("SlotNum", slotTB);
        pdbArea->getB("GetCalFailStatus", calFail);
        pdbArea->getI("GetCalIntPerSlot", calInt);
        pdbArea->getS("GetSlotReleaseName", calRelease);

        if (calFail) {
          std::ostringstream msg;
          msg << "Calibration failed for instrument "
            << info.getName() << " in slot " << slotTB;
          UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                          msg.str().c_str(),
                          UTL_VOID,
                          NO_SITES,
                          UTL_VOID,
                          __FILE__,
                          __LINE__);
          warningDisplayed = true;
        }
        if (enableCalVersionCheck && calInt < 0) {
          std::ostringstream msg;
          msg << "Calibration interval is undefined for instrument "
            << info.getName() << " in slot " << slotTB;
          UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                          msg.str().c_str(),
                          UTL_VOID,
                          NO_SITES,
                          UTL_VOID,
                          __FILE__,
                          __LINE__);
          warningDisplayed = true;
        }

        if (enableCalVersionCheck && UnisonRev(UTL_UNISON_RELEASE) > UnisonRev(calRelease.c_str())) {
          std::ostringstream msg;
          msg << "Instrument " << info.getName() << " in slot "
            << slotTB << " was calibrated in a previous release." ;
          UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                          msg.str().c_str(),
                          UTL_VOID,
                          NO_SITES,
                          UTL_VOID,
                          __FILE__,
                          __LINE__);
          warningDisplayed = true;
        }

      }  // if valid
    }  // for slotItr

    // Loop for slot-to-slot cal separately, since all slots must be checked
    // at once.
    // First, build the slot array (only slots in active adapterboard).
    Cosmos::ArrayOfInt slots(2);
    // TODO:  find out why PDB reserves slots[0] for something weird.
    slots[0] = -1;
    int numSlots=0;
    for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr, ++numSlots) {
      int slotTB = slotItr.getSlotId();
      slots.resize(numSlots+1);
      slots[numSlots] = slotTB;
    }  // for slotItr

    bool slotCalFlag(false);
    pdbArea->setIarray("SelectedSlots", 0, slots);
    pdbArea->getB("Slot2SlotCalStatus", slotCalFlag);
    if (slotCalFlag != true) {
      std::ostringstream msg;
      msg << "Slot-to-slot cal is not valid for all digital slots."
      "  Consult last-run timestamps in SMC+ for details.";
      UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                      msg.str().c_str(),
                      UTL_VOID,
                      NO_SITES,
                      UTL_VOID,
                      __FILE__,
                      __LINE__);
      warningDisplayed = true;
    }

  }  // if activePins.Valid()

  std::string treatWarningsAsErrorsStr;
  bool const treatWarningsAsErrors(CalExpiredOptions::getCalExpiredOptions("treat_cal_expired_warnings_as_errors", treatWarningsAsErrorsStr));
  if (warningDisplayed && treatWarningsAsErrors) {
    std::ostringstream msg;
    msg << "Calibration data are invalid or expired.  ";
    msg << "Program execution cannot proceed.  ";
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                    msg.str().c_str(),
                    UTL_VOID,
                    NO_SITES,
                    0,
                    __FILE__,
                    __LINE__);
  }
}

void UTL_DRIVER_MANAGER::ExchangeInventory( void )
{
    Cosmos::ThreadTagger tagit;
    if (!(ev_i_am_utlrt || LtxSoftwareUnitTest)) {
        if (tagit) tagit.addTag()<<"UTLDvrMgr: Skipping exchangeInventory"<<std::endl;
        return;
    }
    if (tagit) tagit.addTag()<<"UTLDvrMgr: Starting exchangeInventory"<<std::endl;
	Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("UTLDriverManager.startExchangeInventory"));
    // Debug
    bool pwrUpDebug = (getenv("DCTM_DEBUG_TRMD")!=NULL);
    FILE *fp = NULL;
    if( pwrUpDebug )
    {
        fp = fopen("/tmp/Dctm_debug.txt", "a");
        fprintf(fp, "UTL_DRIVER_MANAGER::ExchangeInventory:  ENTERING\n");
        fflush(fp);
    }
  	
	//	get inventory

#ifdef	SHOW_EXCHANGE
	printf( "\n\t\t###########  Calling ExchangeInventory()\n\n" );
#endif

	DebuggerDelay("BeforeExchangeInventory");
	using namespace std;

	multimap< string, UTL_DRIVER::UTL_BOARD_ENTRY > 	UtlDrvrBoardMap;


	GetInventoryFromSharedMem ( &pSCD
								);

	char *tester_name = getenv("LTX_TESTER");
	std::unique_ptr<GenerateStateNotification> _snotify;
	STS sts;
	if (!LtxSoftwareUnitTest) {
        _snotify = std::make_unique<GenerateStateNotification>(tester_name, 1, sts);
    }
  
  	// Check for ima.cfg and open the file
	bool IsIma = false;
	bool IsImaHost = false;
	bool IsImaTesthead = false;
	int ImaTesthead = -1;
	int ImaTestheadCount = 0;

    // set the newest version paths to silo manager before busDetect()
    Cosmos::Silo::Manager::setPluginPaths("config/required", UTL::Plugin::GetSystemConfiguratorPaths());
    Core::TesterBusIf testerBusIf;
    if (_snotify)
        _snotify->programChange(EVX_PROGRAM_LOAD_CONT, "10; Initializing tester bus", sts);
    // Step1: Bus detect
    testerBusIf.busDetect();
  
    Core::TesterBus::UserSystemTranslator const &translator(testerBusIf.getUserSystemTranslator());
 
	
	int	slotOrigin	= 0;
	int	firstSlot	= slotOrigin;
	int	lastSlot	= 999;

	// BootTP: initialize TesterBus
	UTL_DRIVER::UTL_BOARD_ENTRY_LIST boardIDs;

	if ( pSCD != NULL )
	{
		//	pSCD->DebugDump();

		for ( int ncrate = 0; ncrate < CRATE_DATA_TBL_SIZE; ++ncrate )
		{
			CRATE_DATA *pCrateData = pSCD->GetCrate( ncrate );
			if ( pCrateData != NULL )
			{
				int numBoards = pSCD->GetNumCrateBoards( ncrate );
				for ( int nboard = 0; nboard < numBoards; ++nboard )
				{
					SLOT_DATA *pBoardData = pSCD->GetBoard( ncrate, nboard ); 
					if ( pBoardData != NULL )
					{
						if(	(ncrate==CX_CRATE_NUM || ncrate==GENERIC_CRATE_NUM) && pBoardData->slot==0 
							              || ncrate==GENERIC_TESTHEAD_CRATE_NUM && pBoardData->slot==GENERIC_TESTHEAD_BP_SLOT_NUM )
							continue;

						BD_STS  bd_sts = pSCD->GetBoardStatus( ncrate, pBoardData );
						if ( bd_sts == BD_LAST_STS )
						{
							continue;
						}

						if ( bd_sts == BD_MISSING )
						{
#ifdef SHOW_BOARDS
							snprintf( msgBuff, sizeof(msgBuff), "MISSING  Crate %d board %d", pCrateData->num, nboard );
							UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );

							snprintf( msgBuff, sizeof(msgBuff), "status : %s", get_board_status_txt( bd_sts ) );
							UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
#endif
							continue;
						}

						if ((pBoardData->slot >= firstSlot && pBoardData->slot <= lastSlot) || pBoardData->slot >= 192)
						{
							UTL_DRIVER::UTL_BOARD_ENTRY UtlBrdData;
							TransformInventory( pCrateData, pBoardData, UtlBrdData, slotOrigin );

#if 0		//	SPR 161481 - don't worry about extm_drvr_name because these are obsolete now anyway and cause errors for awghsb for some reason
			//
							if ( strlen( (const char *)(pBoardData->extm_drvr_name) ) > 0 )
							{
								UtlDrvrBoardMap.insert( make_pair( (const char *)(pBoardData->extm_drvr_name), UtlBrdData ) );
							}
							else
#endif
							UtlDrvrBoardMap.insert( make_pair( (const char *)("n/a"), UtlBrdData ) );
						}
					}
				}
			}
		}
	}

#if 0
	if ( pShrRsrc != NULL )
	{
		pShrRsrc->DebugDump();
	}
#endif

	typedef multimap< string, UTL_DRIVER::UTL_BOARD_ENTRY >::const_iterator BoardMapIter;

#ifdef SHOW_BOARDS

	string PrevDrvr( " " );

	extern int	CX_TH_TYPE;

#if 0
	snprintf( msgBuff, sizeof(msgBuff),  "\n     ==========>>> HEAD TYPE : %d  : CX_TH_TYPE : %d\n\n", evx_get_head_type(), CX_TH_TYPE );
	localDriverLoadMessages.push_back( msgBuff );
	printf( "%s", msgBuff );
#endif

	localDriverLoadMessages.push_back( "    Dump list of Drivers and their boards\n" );
	printf( "    Dump list of Drivers and their boards\n" );
	int	nBrds = 0; 
	for ( BoardMapIter loop = UtlDrvrBoardMap.begin(); loop != UtlDrvrBoardMap.end();  ++loop, ++nBrds )
	{
		if ( PrevDrvr != loop->first )  
		{
			localDriverLoadMessages.push_back( "\n" );
			localDriverLoadMessages.push_back( "******************************************************************************\n" );
			localDriverLoadMessages.push_back( "\n" );
			printf( "\n" );
			printf( "******************************************************************************\n" );
			printf( "\n" );
			PrevDrvr = loop->first;
		}
		DisplayBoard( loop->first.c_str(), loop->second );
	}
	if ( 0 == nBrds )
	{
		printf( "\t\t ===>>> No boards were found\n" );
	}

#endif

	if ( ! testerBusIf.isSimMode() ) 
	{
		SlotSnumStruct	slot_info[ 10 ];
		int				num_slots = 0;
		STS				status;

		// look for PCIe generators and DMMs
		//
		const char *rack_instruments[] = { "RFE_GEN_SGMA_6G", "RFE_GEN_SGMA_12G", "RFE_GEN_SGMA_12G_ATN", "RFE_GEN_SGMA_12G_ATN_MOD", "RFE_GEN_SGMA_20G_ATN_MOD", "RFE_GEN_SGMA_40G_ATN_MOD", "HP34401A", "HP3458A", "HP34461A" };
		int	numGens = sizeof( rack_instruments ) / sizeof( rack_instruments[ 0 ] );

		std::string const &testerType(testerBusIf.getSystemConfiguratorName());
		// crate 100 can be for  X series only
		if ( testerType == "Xseries")
		{
			for (short model = 0 ; model < numGens ; model++)
			{
				// get slots and serial numbers from user_config file
				//
				num_slots = 0;
				memset(slot_info, 0, sizeof(slot_info));
				read_user_config(getenv("LTX_TESTER"), rack_instruments[model], 100, num_slots, slot_info, &status);
	
	#if 0
				printf( "\t ##### %-20s num slots for 100 : %d\n", rack_instruments[ model ], num_slots );
	#endif
		
				if ( status.ok() )
				{
					// process each slot found
					//
					for (short index = 0 ; index < num_slots ; index++)
					{
						// define pcie string (based on serial #)
						// create empty board structure
						UTL_DRIVER::UTL_BOARD_ENTRY board;
						board.crate		= 100;
						board.var		= slot_info[index].variation;
						board.rev		= slot_info[index].rev_level;
						board.snum		= slot_info[index].ser_num;
						board.bank		= 0;
						board.spare		= 0;
						board.hss_offset= 0;
						board.slot		= slot_info[index].slot_num;;
						board.pfx		= slot_info[index].prefix;
						board.id		= slot_info[index].part_num;
						strncpy(board.brd_name, rack_instruments[model], MAX_BRD_NAME_LEN);
	
						// complete board structure and add it to return list
						boardIDs.push_back(board);
	
						//	printf( "  cr %3d sl %3d : generator %s \n", board.crate, board.slot, board.brd_name );
					}
				}
			}
		}
	// get slots and serial numbers from user_config file
		//
		num_slots = 0;
		memset(slot_info, 0, sizeof(slot_info));
		read_user_config(getenv("LTX_TESTER"), "PHX_RF32_ADAPTER", 105, num_slots, slot_info, &status);	// if PHX_RF32_ADAPTER found, this is a DMDx with RF32
		if ( num_slots < 1 )
		{
			read_user_config(getenv("LTX_TESTER"), "PHX_VIPER", 105, num_slots, slot_info, &status);	// if PHX_VIPER found, this is a DMDx with RF32
		}

#if 0
		printf( "\t ##### PHX_RF32_ADAPTER slots : %d\n", num_slots );
#endif
	
		if ( (testerType != "Xseries") || (num_slots > 0) )
		{
			for (short model = 0 ; model < numGens ; model++)
			{
				// get slots and serial numbers from user_config file	- crate 104 can be for non-Xseries testers
				//
				num_slots = 0;
				memset(slot_info, 0, sizeof(slot_info));
				read_user_config(getenv("LTX_TESTER"), rack_instruments[model], 104, num_slots, slot_info, &status);
	
#if 0
				printf( "\t ##### %-20s num slots for 104 : %d\n", rack_instruments[ model ], num_slots );
#endif
	
				if ( status.ok() )
				{
					// process each slot found
					for (short index = 0 ; index < num_slots ; index++)
					{
						// define pcie string (based on serial #)
						// create empty board structure
						UTL_DRIVER::UTL_BOARD_ENTRY board;
						board.crate		= 104;
						board.var		= slot_info[index].variation;
						board.rev		= slot_info[index].rev_level;
						board.snum		= slot_info[index].ser_num;
						board.bank		= 0;
						board.spare		= 0;
						board.hss_offset= 0;
						board.slot		= slot_info[index].slot_num;
						board.pfx		= slot_info[index].prefix;
						board.id		= slot_info[index].part_num;
						strncpy(board.brd_name, rack_instruments[model], MAX_BRD_NAME_LEN);
	
						// complete board structure and add it to return list
						boardIDs.push_back(board);
	
						//	printf( "  cr %3d sl %3d : generator %s \n", board.crate, board.slot, board.brd_name );
					}
				}
	}
  }
  }
  // second, retrieve all named board entries
  for (BoardMapIter btr(UtlDrvrBoardMap.begin()), bEnd(UtlDrvrBoardMap.end()); btr != bEnd;  ++btr) {
    UTL_DRIVER::UTL_BOARD_ENTRY const &board(btr->second);
    std::string const boardName(board.brd_name);
    // Hack: do not insert DMMs, will be auto-probed
    if (!boardName.empty() && boardName != "HP34401A" && boardName != "HP34461A" && boardName != "HP3458A")
      boardIDs.push_back(board);
  }

	Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("UTLDriverManager.startBootTP"));
	newBoards.clear();
	bootTP(boardIDs, slotOrigin);
	Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("UTLDriverManager.endBootTP"));

	typedef  multimap< string, UTL_DRIVER::UTL_BOARD_ENTRY >::const_iterator  SUDIter;
	vector <UTL_DRIVER_ACCESS *>::iterator DrvrIter;

	UTL_DRIVER 	*pDrvr;
	int idx = 0;

  typedef map< signed int, string >::const_iterator iter;
  for ( iter loop = GlobalPIStartMap.begin(); loop != GlobalPIStartMap.end(); ++loop )
	{
		pDrvr = GetDriver((*loop).second.c_str());
		if ( pDrvr == NULL )
		{
			snprintf( msgBuff, sizeof(msgBuff), "  Could not find a driver called '%s'\n", (*loop).second.c_str() );
			localDriverLoadMessages.push_back( msgBuff );
			printf( "%s", msgBuff );
		}
		else
		{
			int numBoards = 0;

			string	currDrvr( pDrvr->GetDriverName() );

#ifdef	SHOW_EXCHANGE
			localDriverLoadMessages.push_back( "\n#################################################\n" );
			snprintf( msgBuff, sizeof(msgBuff),  "    Looking for boards for physical driver '%s'\n", currDrvr.c_str() );
			localDriverLoadMessages.push_back( msgBuff );
			printf( "\n#################################################\n" );
			printf( "%s", msgBuff );

#endif

			//	get the hardware types supported and find these
			//	in the inventory (iu) database

			// do the exchange stuff with the physical driver

			pair< SUDIter, SUDIter > drvrBds = UtlDrvrBoardMap.equal_range( currDrvr );
			for ( SUDIter drvr = drvrBds.first; drvr != drvrBds.second;  ++drvr )
			{
				++numBoards;
if (show_exchange_1) {
				if ( drvr->first.compare("n/a") != 0 )
				{
				snprintf( msgBuff, sizeof(msgBuff), "   Board # %3d for %s found\n", numBoards, drvr->first.c_str() );
				localDriverLoadMessages.push_back( msgBuff );
				printf( "%s", msgBuff );
				DisplayBoard( drvr->first.c_str(), drvr->second );
				}
}
			}

			bool	OkayToUnload = true;
			if ( numBoards > 0 )
			{
#ifdef	SHOW_EXCHANGE
				snprintf( msgBuff, sizeof(msgBuff), "    Found %d boards for physical driver '%s'\n\n", numBoards, currDrvr.c_str() );
				localDriverLoadMessages.push_back( msgBuff );
				printf( "%s", msgBuff );
#endif

				//
				//	allocate a vector to hold the board array
				//
				vector< UTL_DRIVER::UTL_BOARD_ENTRY > testerBoards;

				//	fill in the array
				int idx = 0;
				for ( SUDIter drvr = drvrBds.first; drvr != drvrBds.second;  ++drvr )
				{
					testerBoards.push_back( drvr->second );
				}

				//			
				//	these drivers stay loaded since they have boards
				//
				OkayToUnload = false;
				//
				//	ship it off to the driver
				//
                Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString(("UTLDriverManager:SetBoardIDs"+std::string(pDrvr->GetDriverName())).c_str()));
				pDrvr->SetBoardIDs( testerBoards, OkayToUnload );
			}
			else
			{
				//			
				//	these drivers need to be explicit about staying loaded since they may or may not have usable boards
				//
				OkayToUnload = true;
				numBoards = UtlDrvrBoardMap.size();
				if ( numBoards > 0 )
				{
					//
					//	allocate a vector to hold the board array
					//
					vector< UTL_DRIVER::UTL_BOARD_ENTRY >testerBoards;

					//	fill in the array
					int idx = 0;
					for ( SUDIter drvr = UtlDrvrBoardMap.begin(); drvr != UtlDrvrBoardMap.end();  ++drvr )
					{
						testerBoards.push_back( drvr->second );

if (show_exchange_1) {
					if ( drvr->first.compare("n/a") != 0 )
					{
						snprintf( msgBuff, sizeof(msgBuff),  "   Board # %3d for %s found\n", numBoards, drvr->first.c_str() );
						localDriverLoadMessages.push_back( msgBuff );
						printf( "%s", msgBuff );
						DisplayBoard( drvr->first.c_str(), drvr->second );
}
					  }
					}

#ifdef	SHOW_EXCHANGE
					sprintf ( msgBuff,  "    +++++++++++++ Passing all %d boards to driver %s\n", numBoards, currDrvr.c_str() );
					localDriverLoadMessages.push_back( msgBuff );
					printf( "%s", msgBuff );
#endif
					//
					//	ship it off to the driver
					//
                    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString(("UTLDriverManager:SetBoardIDs"+std::string(pDrvr->GetDriverName())).c_str()));
					pDrvr->SetBoardIDs( testerBoards, OkayToUnload );
				}
				if ( OkayToUnload && (newBoards.size() > 0) )
				{
					//
					//	ship it off to the driver
					//
                    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString(("UTLDriverManager:SetBoardIDs"+std::string(pDrvr->GetDriverName())).c_str()));
					doDriverSetBoardIDs(pDrvr, newBoards, OkayToUnload ); // use this doer helper for valgrind_suppressions
				}
			}

			bool	NoNewBoards = true;		//	equates to OkayToUnload for GetBoardIDs
			//
			//	always call GetBoardIDs to find out what the board knows
			//	all of the above was what the driver and tester knows
			//
			vector< UTL_DRIVER::UTL_BOARD_ENTRY >& myNewBoards = pDrvr->GetBoardIDs( NoNewBoards );

if (show_exchange_2) {
					snprintf( msgBuff, sizeof(msgBuff),  "   ===========>>>>>>>>>>>>  Calling GetBoardIDs() for driver `%s`\n",  pDrvr->GetDriverName() );
					localDriverLoadMessages.push_back( msgBuff );
					printf( "%s", msgBuff );
}
					//
					//	unload the contents of the board vector into a common vector so it 
					//	can be shipped off to the inventory system
					//
					//	Note : do not clear the driver's vector as it may be used by the driver internally
					//
if (show_exchange_1) {
					if ( ! NoNewBoards )
					{
						snprintf( msgBuff, sizeof(msgBuff), "    ====>>> Driver %-16s : NoNewBoards : %d :: newBoards size %zd  :: myNewBoards size %zd \n", 
										currDrvr.c_str(), NoNewBoards, newBoards.size(), myNewBoards.size() );		// 32_to_64_porting
						localDriverLoadMessages.push_back( msgBuff );
						printf( "%s", msgBuff );
					}
}

					vector< UTL_DRIVER::UTL_BOARD_ENTRY >::iterator NBIter;
					for ( NBIter = myNewBoards.begin(); NBIter != myNewBoards.end(); NBIter++ )
					{
if (show_exchange_1) {
						snprintf( msgBuff, sizeof(msgBuff), "       ==>>>>Adding crate %4d and  slot %4d. Board id : %04d-%05d\n", 
								NBIter->crate, NBIter->slot, NBIter->pfx, NBIter->id); 
						localDriverLoadMessages.push_back( msgBuff );
						printf( "%s", msgBuff );
}

                                                if (NBIter->id != 0) // Don't bother if there is no ID since later it may overwrite a valid entry created by the testerbus
						  newBoards.push_back( *NBIter );
					}

			if ( OkayToUnload && NoNewBoards )		//	this driver goes away - last chance blown
				{
if (show_exchange_2) {

					snprintf( msgBuff, sizeof(msgBuff),  "   ===========>>>>>>>>>>>>  UNLOAD DRIVER '%s' : no boards\n", currDrvr.c_str() );
					localDriverLoadMessages.push_back( msgBuff );
					printf( "%s", msgBuff );
}

					//	unload extraneous system drivers - only one of dmd, xs or phx allowed
					if (strcmp(pDrvr->GetGenericName(), "system") == 0)
					{
#ifdef	 SHOW_DRIVER_LOAD
						printf( "\t  Unloading Driver %s\n", pDrvr->GetDriverName() );
#endif
						UnloadDriver ( pDrvr );
						continue;		//	don't increment if the driver was deleted
					}
#ifdef	 SHOW_DRIVER_LOAD
					printf( "\t  Add Driver %s to Unloading vector \n", pDrvr->GetDriverName() );
#endif
				//	this vector needs to be maintained so PreInitialize works as expected
				//
					PIUnloadVector.push_back( pDrvr );
			}
		}
	}
#ifdef	SHOW_EXCHANGE
	localDriverLoadMessages.push_back( "\n" );
	printf( "\n" );

	printf( "     Number of Drivers : %d / %d\n", NumberOfDrivers, Drivers.size() );
#endif

	UTL_RESOURCE_MANAGER::instance()->CreateBoardSlotsInfo(); 	//	populate the UTL resource manager slot map with the board info

	for ( DrvrIter = Drivers.begin(); DrvrIter != Drivers.end(); ++DrvrIter )
	{
		UTL_DRIVER *pDrvr = (*DrvrIter)->GetDriverPtr();
		if ( pDrvr != NULL )
		{
			snprintf( msgBuff, sizeof(msgBuff), "  Loaded %s driver '%s'\n", 
				( (pDrvr->GetDriverType() == UTL_DRIVER_TYPE_PHYSICAL)
			   || (pDrvr->GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL)
			   || (pDrvr->GetDriverType() == UTL_DRIVER_TYPE_VIRTUAL_TEST)) ? "physical" : "generic ",
					pDrvr->GetDriverName() );
#ifdef	SHOW_EXCHANGE_FINAL
			localDriverLoadMessages.push_back( msgBuff );
			printf( "%s", msgBuff );
#endif
		}
	}
	DebuggerDelay("AfterExchangeInventory");

#ifdef	SHOW_EXCHANGE
	localDriverLoadMessages.push_back( "\n\n" );
	printf( "\n\n" );
#endif
	
    if( pwrUpDebug )
    {
        fprintf(fp, "UTL_DRIVER_MANAGER::ExchangeInventory:  EXITING\n");
        fclose(fp);
        fflush(fp);
    }
	Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("UTLDriverManager.endOfExchangeInventory"));
    if (tagit) tagit.addTag()<<"UTLDvrMgr: endOf ExchangeInventory"<<std::endl;
}

//
//////////////////////////////////////////////////////////////////////
//
// load drivers for validation (physical ones)
//
void UTL_DRIVER_MANAGER::LoadDriversForValidation( std::vector<std::string> &hardware_types )
{
	using namespace std;

#ifdef	SHOW_VALIDATION
	localDriverLoadMessages.push_back( "\n#################################################\n" );
	localDriverLoadMessages.push_back( "    Looking for physical drivers to load for validation\n\n" );
	printf( "\n#################################################\n" );
	printf( "    Looking for physical drivers to load for validation\n\n" );
#endif

	//
	//	so the UTL_DRIVER base class can register correctly
	//
	SetDriverLoadMode( UTL_DRIVER_MODE_VALIDATION );
	Cosmos::ThreadTagger tagit;
	char	drvrLib[ 1024 ];
	char	drvrInst[ 64 ];
	drvrLib[0] = 0;
	drvrInst[0] = 0;
	enum { LoadOK, NoLib, NoDvrSym, NoDvr, NoGeneric, WrongType } loadState(LoadOK);
	
	ValidationDrivers.clear();
	for ( int idx = 0; idx < hardware_types.size(); idx++ )
	{
		if (tagit && (loadState != LoadOK) && (drvrLib[0] != 0))
			tagit<<tagit.tagLine()<<"UTLDvrMgr-validateLoadPhysical "
				 <<(loadState==NoLib?"Error-NoLib":
					loadState==NoDvrSym?"Error-NoInstanceMethod":
					loadState==NoDvr?"Error-NoDriverCreated":
					loadState==NoGeneric?"Error-NoGeneric":
					loadState==WrongType?"Error-WrongType":"Error-Undefined")
				 <<", drvrLib="<<drvrLib<<std::endl;

		bool	foundDriver = false;
		drvrLib[0] = 0;
		for ( int hwtype = 0; hwtype < GetHardwareTypeNum(); hwtype++ )
		{
			loadState = LoadOK;
			if ( hardware_types[ idx ] == HardwareTypes[ hwtype ]->hardware_type )
			{
				foundDriver = true;

				// If the driver is loaded, continue looking for 
				// other drivers for this HW type:	
				if (HardwareTypes[ hwtype ]->driver)
					continue;  

				string physInstr = HardwareTypes[ hwtype ]->driver_name;
				sprintf( drvrLib, "%s/lib%s.so", 
						ValidatePhysInstrMap[ physInstr ].c_str(), physInstr.c_str() );
				
				loadState = NoLib;
				void   *drvrHdl = dlopen( drvrLib, RTLD_NOW | RTLD_LOCAL );
				if ( !drvrHdl)
				{
					char *dlError = dlerror();
					snprintf( msgBuff, sizeof(msgBuff), "Error opening driver library %s\n\t%s", drvrLib, dlError );
					UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );

					break;		//	returns to the idx outer loop
				}

				strcpy( drvrInst, "get_" );
				strcat( drvrInst, physInstr.c_str() );
				strcat( drvrInst, "_driver_instance" );

				loadState = NoDvrSym;
				UTL_DRIVER *(*get_driver_instance)() = (UTL_DRIVER *(*)())dlsym( drvrHdl, drvrInst );
				if ( !get_driver_instance)
				{
					char *dlError = dlerror();
					snprintf( msgBuff, sizeof(msgBuff), "Error getting driver entry point %s\n\t%s", drvrInst, dlError );
					UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );

					dlclose( drvrHdl );		//	clean up
					break;					//	returns to the idx outer loop
				}

				loadState = NoDvr;
				UTL_DRIVER *myDrvr = ( UTL_DRIVER *)get_driver_instance();
				if ( myDrvr != NULL )
				{
					//
					//	store the new driver info
					//
					UTL_DRIVER_ACCESS *pUDA = new UTL_DRIVER_ACCESS(myDrvr, drvrHdl);
					if ( pUDA != NULL )
					{
						loadState = LoadOK;
						Drivers.push_back( pUDA );

						if (tagit)
							tagit<<tagit.tagLine()<<"UTLDvrMgr-ValidationLoadPhysical "
								 <<myDrvr<<" : "<<myDrvr->GetDriverName()<<" "<<myDrvr->GetDriverVersion()
								 <<drvrHdl<<" drvrLib="<<drvrLib
								 <<std::endl;

					}
					else
					{
						snprintf( msgBuff, sizeof(msgBuff), "Error adding physical driver %s to Driver Manager", 
								physInstr.c_str() );
						UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );

						dlclose( drvrHdl );		//	clean up
						delete myDrvr;

						break;		//	returns to the idx outer loop
					}
				}
				else
				{
					snprintf( msgBuff, sizeof(msgBuff), "Error invoking physical driver %s", drvrLib );
					UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );

					dlclose( drvrHdl );		//	clean up
				}

				//	store away the driver pointer for initialization of Property Manager
				ValidationDrivers[ physInstr ] = myDrvr;

#ifdef	SHOW_VALIDATION
				snprintf( msgBuff, sizeof(msgBuff),  "        Loaded %s driver for validation\n", physInstr.c_str() );
				localDriverLoadMessages.push_back( msgBuff );
#endif

				break;
			}
		}
		if ( ! foundDriver )
		{
			snprintf( msgBuff, sizeof(msgBuff), "Could not find physical driver for hardware type '%s'", 
					hardware_types[ idx ].c_str() );
			UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
		}
	}

#ifdef	SHOW_VALIDATION
	localDriverLoadMessages.push_back( "\n\n\n" );
	printf( "\n\n\n" );
#endif

	//	initialize Property Manager for all drivers just loaded for validation
	typedef map< string, UTL_DRIVER * >::const_iterator SPIter;
	for ( SPIter loop = ValidationDrivers.begin(); loop != ValidationDrivers.end(); ++loop )
	{
		loop->second->GetPropertyManager()->Initialize();
	}

	//	initialize all drivers just loaded for validation
	//	this means no resource descriptors are to be registered for these drivers
	//	only properties
	typedef map< string, UTL_DRIVER * >::const_iterator SPIter;
	for ( SPIter loop = ValidationDrivers.begin(); loop != ValidationDrivers.end(); ++loop )
	{
		loop->second->Initialize ( UTL_DRIVER_MODE_VALIDATION );
	}

	//
	//	restore default setting before leaving
	//
	SetDriverLoadMode( UTL_DRIVER_MODE_RUNTIME );
	
}

//
//////////////////////////////////////////////////////////////////////
//
// Initialize runtime drivers
//
void UTL_DRIVER_MANAGER::Initialize ( void )
{
    Cosmos::ThreadTagger tagit;
    if (tagit) tagit.addTag()<<"UTLDvrMgr: Initialize"<<std::endl;
    DebuggerDelay("BeforeDriverInitialize");

	std::vector <UTL_DRIVER_ACCESS *>::iterator DrvrIter;

	//	update share memory for drivers so configured
	//
	for ( DrvrIter = Drivers.begin(); DrvrIter != Drivers.end(); ++DrvrIter)
	{
		UTL_DRIVER *pDrvr = (*DrvrIter)->GetDriverPtr();
		if ( pDrvr != NULL )
		{
#ifdef	 SHOW_DRIVER_START
			printf( "\t  Calling PreInitialize for Driver %s\n", pDrvr->GetDriverName() );
#endif
			pDrvr->PreInitialize();
		}
	}

	//	unload all drivers on the PIUnloadVector
	//
	std::vector <UTL_DRIVER *>::iterator UnloadDrvrIter;
	for ( UnloadDrvrIter = PIUnloadVector.begin(); UnloadDrvrIter != PIUnloadVector.end(); ++UnloadDrvrIter)
	{
#ifdef	 SHOW_DRIVER_START
		printf( "\t  Unloading Driver %s\n", (*UnloadDrvrIter)->GetDriverName() );
#endif
		UnloadDriver( *UnloadDrvrIter );
	}
	PIUnloadVector.clear();

	//	initialize property managers
	//
	for ( DrvrIter = Drivers.begin(); DrvrIter != Drivers.end(); ++DrvrIter)
	{
		UTL_DRIVER *pDrvr = (*DrvrIter)->GetDriverPtr();
		if ((pDrvr->GetDriverType()) == UTL_DRIVER_TYPE_GENERIC_APPS || (pDrvr->GetDriverType()) == UTL_DRIVER_TYPE_GENERIC_DIAG)
		{
			pDrvr->GetPropertyManager()->Initialize();
		}
		else 
		{
			if (!PhysicalSystemDriver && !strcmp(pDrvr->GetGenericName(), "system"))
			{
                 PhysicalSystemDriver = pDrvr;
			}
		}
	}
	localDriverLoadMessages.push_back( "\n" );

	//	initialize all remaining drivers 
	//
	UTL_DRIVER_MANAGER::DriverSelfSufficiency = true;
	for ( DrvrIter = Drivers.begin(); DrvrIter != Drivers.end(); ++DrvrIter )
	{
		UTL_DRIVER *pDrvr = (*DrvrIter)->GetDriverPtr();
		if ( pDrvr != NULL )
		{
#ifdef	 SHOW_DRIVER_START
			printf( "\t  Initializing Driver %s\n", pDrvr->GetDriverName() );
#endif
			pDrvr->Initialize( UTL_DRIVER_MODE_RUNTIME );
			if ( pDrvr->DriverSelfSufficient() == UTL_DRIVER::UTL_DRIVER_NOT_SELF_SUFFICIENT )
			{
				UTL_DRIVER_MANAGER::DriverSelfSufficiency = false;
			}
			snprintf( msgBuff, sizeof(msgBuff), "  Initialized %s driver '%s'\n", 
				( (pDrvr->GetDriverType() == UTL_DRIVER_TYPE_PHYSICAL)
			   || (pDrvr->GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL)
			   || (pDrvr->GetDriverType() == UTL_DRIVER_TYPE_VIRTUAL_TEST) ) ? "physical" : "generic ",
					pDrvr->GetDriverName() );
			localDriverLoadMessages.push_back( msgBuff );
		}
	}
	localDriverLoadMessages.push_back( "\n" );

	DebuggerDelay("AfterDriverInitialize");

	//	send post initialize event to all drivers
	//
	ProcessEvent( UTL_DRIVER_EVENT_POST_INITIALIZE );
	DebuggerDelay("AfterPostInitializeEvent");
    if (tagit) tagit.addTag()<<"UTLDvrMgr: endOf Initialize"<<std::endl;
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns a pointer to the driver by name and optionally version
//
UTL_DRIVER * UTL_DRIVER_MANAGER::GetDriver( const char *driver_name, const char *driver_version ) const
{
	std::string  driverWanted( driver_name );
	UTL_DRIVER *curDrvr = NULL;

	std::string  versionWanted;
	int		majorRev = 0;
	int		minorRev = 0;
	int		maintRev = 0;

	//
	//	needs to start with R to be valid at the present time
	//
	if ( (driver_version != NULL) && (driver_version[ 0 ] == 'R') )
	{
		char	*endPtr;
		char	*nextChar;

		versionWanted = driver_version;
		majorRev = strtol( driver_version + 1, &endPtr, 10 );
		if ( (endPtr != NULL) && ('.' == *endPtr) )
		{
			minorRev = strtol( endPtr + 1, &endPtr, 10 );
			if ( (endPtr != NULL) && ('.' == *endPtr) )
			{
				maintRev = strtol( endPtr + 1, &endPtr, 10 );
			}
			else
			{
				maintRev = 0;
			}
		}
		else
		{
			minorRev = 0;
		}
	}

	typedef std::vector <UTL_DRIVER_ACCESS *>::const_iterator UDAIter;
	for ( UDAIter loop = Drivers.begin(); loop != Drivers.end(); ++loop )
	{
		UTL_DRIVER *pDrvr = (*loop)->GetDriverPtr();
		if ( ( pDrvr != NULL ) && (driverWanted.compare( pDrvr->GetDriverName() ) == 0 ) )
		{
			//
			//		Return driver if no specific version is requested,
			//		or the version is not of the form Rxx.x.x (PMOS, UTL, etc drivers)
			//
			if ( versionWanted.empty() || (pDrvr->GetDriverVersion()[ 0 ] != 'R') )
			{
				curDrvr = pDrvr;
				break;
			}

			//
			//		Compare the versions and only return driver is revision is exact or newer
			//
			const char *currVersion = pDrvr->GetDriverVersion();
			int		thisMajorRev = 0;
			int		thisMinorRev = 0;
			int		thisMaintRev = 0;

			char	*endPtr;
			char	*nextChar;

			thisMajorRev = strtol( currVersion + 1, &endPtr, 10 );
			if ( (endPtr != NULL) && ('.' == *endPtr) )
			{
				thisMinorRev = strtol( endPtr + 1, &endPtr, 10 );
				if ( (endPtr != NULL) && ('.' == *endPtr) )
				{
					thisMaintRev = strtol( endPtr + 1, &endPtr, 10 );
				}
				else
				{
					thisMaintRev = 0;
				}
			}
			else
			{
				minorRev = 0;
			}

			if ( thisMajorRev > majorRev )
			{
				curDrvr = pDrvr;
				break;
			}
			if ( (thisMajorRev == majorRev) && (thisMinorRev >= minorRev) )
			{
				curDrvr = pDrvr;
				break;
			}
			if ( (thisMajorRev == majorRev) && (thisMinorRev == minorRev) && (thisMaintRev >= maintRev) )
			{
				curDrvr = pDrvr;
				break;
			}
		}
	}
	return  curDrvr;
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns a pointer to the driver by index
//
UTL_DRIVER * UTL_DRIVER_MANAGER::GetDriver( int index ) const
{
	UTL_DRIVER *drvrPtr;
	try
	{
		drvrPtr = Drivers.at( index )->GetDriverPtr();
	}
	catch (std::out_of_range const&)
	{
		drvrPtr = (UTL_DRIVER *)NULL;
	}
	return  drvrPtr;
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns the driver type by name
//
UTL_DRIVER_TYPE UTL_DRIVER_MANAGER::GetDriverType ( const char *driver_name ) const
{
	UTL_DRIVER *pDrvr = GetDriver( driver_name );
	if ( pDrvr != NULL )
	{
		return pDrvr->GetDriverType();
	}
	return  (UTL_DRIVER_TYPE)(-1);
}



//
//////////////////////////////////////////////////////////////////////
//
// Returns a pointer to the property manager object
//
UTL_PROPERTY_MANAGER *UTL_DRIVER_MANAGER::GetPropertyManager( const char *driver_name ) const
{
	UTL_DRIVER *pDrvr = GetDriver( driver_name );
	if ( pDrvr != NULL )
	{
		return pDrvr->GetPropertyManager();
	}
	return  (UTL_PROPERTY_MANAGER *)NULL;
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns the property type
//
UTL_PROPERTY_TYPE UTL_DRIVER_MANAGER::GetPropertyType( const char *driver_name, int property_id ) const
{
	UTL_PROPERTY_MANAGER *pUPM = GetPropertyManager( driver_name );
	UTL_PROPERTY_TYPE propType = UTL_PROPERTY_TYPE_INVALID;

	if ( pUPM )
	{
		propType = pUPM->GetPropertyType( property_id );
	}

	return propType;
}

UTL_PROPERTY_TYPE UTL_DRIVER_MANAGER::GetPropertyType( UTL_DRIVER *driver_ptr, int property_id ) const
{
	UTL_PROPERTY_TYPE propType = UTL_PROPERTY_TYPE_INVALID;

	if ( driver_ptr )
	{
		UTL_PROPERTY_MANAGER *pUPM = driver_ptr->GetPropertyManager();
		if ( pUPM )
		{
			propType = pUPM->GetPropertyType( property_id );
		}
	}

	return propType;
}

//
//////////////////////////////////////////////////////////////////////
//
//	Register a hardware type
//
void UTL_DRIVER_MANAGER::RegisterHardwareType( 
		int hardware_type_id, const char *hardware_type, UTL_DRIVER *driver, bool pinless )
{
	//	first check to see if hardware type already registered
	//	this can happen if the driver was unloaded due to no hardware and
	//	then it was reloaded for validation
	//	Keep in mind that there can be multiple drivers for a given HW type.

	typedef std::vector <UTL_HARDWARE_TYPE *>::iterator UHTIter;
	for ( UHTIter loop = HardwareTypes.begin(); loop != HardwareTypes.end(); ++loop )
	{
		UTL_HARDWARE_TYPE *pHWT = *loop;
		if ( ! pHWT->hardware_type.compare( hardware_type ) &&
		     ! pHWT->driver_name.compare( driver->GetDriverName() ))
		{
			pHWT->driver = driver;		//	update the driver pointer

			return;
		}
	}

	UTL_HARDWARE_TYPE *pHWT = new UTL_HARDWARE_TYPE;
	if ( pHWT != NULL )
	{
		pHWT->hardware_type_id = hardware_type_id;
		pHWT->hardware_type	   = hardware_type;
		pHWT->driver_name	   = driver->GetDriverName();
		pHWT->driver		   = driver;
		pHWT->pinless		   = pinless;

		//	prep the GDT info which registers with RegisterGDTPanel call
		//
		pHWT->PtrGDTInstrument = NULL;
		pHWT->GDTPanels.clear();

		HardwareTypes.push_back( pHWT );
		NumberOfHardwareTypes = HardwareTypes.size();	//	less error prone
	}
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns a hardware type data structure by index
//
UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE * UTL_DRIVER_MANAGER::GetHardwareType( int hardware_type_index ) const
{
	UTL_HARDWARE_TYPE *hwtPtr;
	try
	{
		hwtPtr = HardwareTypes.at( hardware_type_index );
	}
	catch (std::out_of_range const&)
	{
		hwtPtr = (UTL_HARDWARE_TYPE *)NULL;
	}
	return  hwtPtr;
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns a hardware type data structure by hardware type name and optionally driver name 
//
//	NOTE :  Need to return a vector of UTL_GDT_INSTRUMENTs (after vacation)
//			pass vector back through a reference argument : std::vector<UTL_GDT_INSTRUMENT *> &gdtInstrArray
//
//			return value becomes int and is the number of drivers found supporting hardware type
//
//
int	UTL_DRIVER_MANAGER::GetHardwareType( const char *hwTypeName, const char *driverName )
{
	UTL_HARDWARE_TYPE *PtrHwType = NULL;

	typedef std::vector <UTL_HARDWARE_TYPE *>::iterator UHTIter;
	for ( UHTIter hwtLoop = HardwareTypes.begin(); hwtLoop != HardwareTypes.end(); ++hwtLoop )
	{
		if ( (driverName != NULL) && (strlen( driverName ) > 0) )
		{
			if ( strcmp( driverName, (*hwtLoop)->driver_name.c_str() ) == 0  )
			{
				continue;				//	looking for driver name too and this was not it
			}
		}
		if ( strcmp( hwTypeName, (*hwtLoop)->hardware_type.c_str() ) == 0  ) //	got the hardware type name
		{
			PtrHwType = *hwtLoop;
			break;
		}
	}
	int  hwTypeId = ( PtrHwType != NULL ) ? PtrHwType->hardware_type_id : -1;

	return  hwTypeId;
}

//
//////////////////////////////////////////////////////////////////////
//
// Returns a hardware type data structure by hardware type id and gdt instrument pointer
//
//
//
UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE	*UTL_DRIVER_MANAGER::GetHardwareType( int hwTypeId, UTL_GDT_INSTRUMENT *pGdt )
{
	UTL_HARDWARE_TYPE *PtrHwType = NULL;

	typedef std::vector <UTL_HARDWARE_TYPE *>::iterator UHTIter;
	for ( UHTIter hwtLoop = HardwareTypes.begin(); hwtLoop != HardwareTypes.end(); ++hwtLoop )
	{
		if ( ((*hwtLoop)->hardware_type_id == hwTypeId) && ( (*hwtLoop)->PtrGDTInstrument == pGdt ) )
		{
			 PtrHwType = *hwtLoop;
			 break;
		}
	}
	return  PtrHwType;
}

//
//////////////////////////////////////////////////////////////////////
//
// Return the path to a driver directory (useful to find XML files)
//
// Returns the path to the driver directory
//
const char *UTL_DRIVER_MANAGER::GetDriverDirectoryPath ( const char *driverName ) const
{
	UTL_DRIVER *pDrvr = GetDriver( driverName );
	if ( pDrvr != NULL )
	{
		if ( ( (pDrvr->GetDriverType()) == UTL_DRIVER_TYPE_GENERIC_APPS ) 
		  || ( (pDrvr->GetDriverType()) == UTL_DRIVER_TYPE_GENERIC_DIAG) )
		{
			return GenInstrPathsMap[ driverName ].c_str();
		}
	}
	return ValidatePhysInstrMap[ driverName ].c_str();
}

//
//////////////////////////////////////////////////////////////////////
//
// Register a GDT instrument for the hardware type
//
void UTL_DRIVER_MANAGER::RegisterGDTInstrument( UTL_GDT_INSTRUMENT *gdt_instrument, UTL_DRIVER *ptrDrvr )
{
#if 0
	printf( " *****     Registering GDT Instrument : hwtype %d : %p\n", gdt_instrument->GetHardwareType(), gdt_instrument );
#endif

	if ( gdt_instrument == NULL )
	{
		snprintf( msgBuff, sizeof(msgBuff), "Unable to register GDT instrument  : GDT instrument pointer is NULL\n" ); 
		UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
		return;
	}

	int hwType = gdt_instrument->GetHardwareType();

	UTL_HARDWARE_TYPE *PtrHwType = NULL;
	typedef std::vector <UTL_HARDWARE_TYPE *>::iterator UHTIter;
	for ( UHTIter hwtLoop = HardwareTypes.begin(); hwtLoop != HardwareTypes.end(); ++hwtLoop )
	{
		if ( ((*hwtLoop)->hardware_type_id == hwType) && ((*hwtLoop)->driver == ptrDrvr) )
		{
			PtrHwType = *hwtLoop;
			break;
		}
	}

	if ( PtrHwType != NULL )
	{
		PtrHwType->PtrGDTInstrument = gdt_instrument;
	}
	else
	{
		snprintf( msgBuff, sizeof(msgBuff), "Unable to register GDT XML instrument for Hardware Type %d : type not found\n", hwType ); 
		UTL_ReportError( UTL_ERR_GENERIC_WARNING, msgBuff );
	}
}

//
//////////////////////////////////////////////////////////////////////
//
//	1)	Get the GDT Instrument by hardware type
//	2)	Populate the panels
//	3)	return the GDT Instrument
//
//
//	NOTE :  Return a vector of UTL_GDT_INSTRUMENTs
//			pass vector back through a reference argument : std::vector<UTL_GDT_INSTRUMENT *> &gdtInstrArray
//
//			return value becomes int and is the number of drivers found supporting hardware type
//
//
bool	UTL_DRIVER_MANAGER::GetGDTInstrument( int hwType, std::vector<UTL_GDT_INSTRUMENT *> & GDTInstrArray )
{
	UTL_HARDWARE_TYPE	*PtrHwType = NULL;
	typedef std::vector <UTL_HARDWARE_TYPE *>::iterator UHTIter;

	GDTInstrArray.clear();
	for ( UHTIter hwtLoop = HardwareTypes.begin(); hwtLoop != HardwareTypes.end(); ++hwtLoop )
	{
		if ( ((*hwtLoop)->hardware_type_id == hwType) )
		{
			PtrHwType = *hwtLoop;

			if ( (PtrHwType != NULL ) && (PtrHwType->PtrGDTInstrument != NULL) )
			{
				GDTInstrArray.push_back( PtrHwType->PtrGDTInstrument );
			}
		}
	}

#if 0
	if ( GDTInstrArray.size() > 0 )
	{
		printf( "\t\tGetGDTInstrument( hwtype %d ) : GDTInstrArray size %d\n", hwType, GDTInstrArray.size() );
	}
#endif

	return ( GDTInstrArray.size() > 0 ) ? true : false;
}


namespace {
    const char *getEventName(int evnum) {
        switch(evnum) {
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD : return "UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD";
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP   : return "UTL_DRIVER_EVENT_PROGRAM_PINMAP";
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD: return "UTL_DRIVER_EVENT_PROGRAM_POST_LOAD";
        case UTL_DRIVER_EVENT_PROGRAM_START    : return "UTL_DRIVER_EVENT_PROGRAM_START";
        case UTL_DRIVER_EVENT_END_OF_TEST      : return "UTL_DRIVER_EVENT_END_OF_TEST";
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD: return "UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD";
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD: return "UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD";
        case UTL_DRIVER_EVENT_POWER_CYCLED     : return "UTL_DRIVER_EVENT_POWER_CYCLED";
        case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED: return "UTL_DRIVER_GLOBAL_STORED_STATE_OPENED";
        case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED: return "UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED";
        case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED: return "UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED";
        case UTL_DRIVER_MESSAGE_SYNCBUS_FREE   : return "UTL_DRIVER_MESSAGE_SYNCBUS_FREE";
        case UTL_DRIVER_EVENT_POST_INITIALIZE  : return "UTL_DRIVER_EVENT_POST_INITIALIZE";
        default: return "Unknown_UTL_PROCESS_EVENT_TYPE";
        }
    }
};
//
//////////////////////////////////////////////////////////////////////
//
// Process system events (driver related only)
//
void UTL_DRIVER_MANAGER::ProcessEvent( UTL_DRIVER_EVENT driver_event )
{
    static Cosmos::ThreadTagger::TagFile *traceLog(Cosmos::FutureData::ThreadPool::Reference().traceLog());
    if (traceLog) {
        Cosmos::ThreadTagger tagger(*traceLog);
        tagger<<"UTLDvrMgr::ProcessEvent: "<<driver_event<<" "<<getEventName(driver_event)<<std::endl;
    }
    Cosmos::ThreadTagger() // Do general tagging if enabled.
        <<1<<"UTLDvrMgr::ProcessEvent: "<<driver_event<<" "<<getEventName(driver_event)<<std::endl;
        
    if (driver_event == UTL_DRIVER_EVENT_VT_SUSPEND) 
        VirtualTestSuspended = true;
    else if (driver_event == UTL_DRIVER_EVENT_VT_RESUME) 
        VirtualTestSuspended = false;

	typedef std::vector <UTL_DRIVER_ACCESS *>::const_iterator UDAIter;
	for ( UDAIter loop = Drivers.begin(); loop != Drivers.end(); ++loop )
	{
		UTL_DRIVER *pDrvr = (*loop)->GetDriverPtr();
		if ( pDrvr != NULL )
		{
			pDrvr->ProcessEvent( driver_event );
		}
	}

    if (driver_event == UTL_DRIVER_EVENT_START_LOT) {
      std::string enableCalExpiredCheckStr;
      if (CalExpiredOptions::getCalExpiredOptions("enable_cal_expired_check", enableCalExpiredCheckStr))
        checkCalExpiration();
    }

    last_event = driver_event;
}

//
//////////////////////////////////////////////////////////////////////
//
// Get the last event sent out with ProcessEvent
//
UTL_DRIVER_EVENT UTL_DRIVER_MANAGER::GetLastEvent()
{
    return last_event;
}

//
//////////////////////////////////////////////////////////////////////
//
// broadcast a message
//
void UTL_DRIVER_MANAGER::BroadcastMessage( const UTL_DRIVER_MESSAGE& message ) const
{
	typedef std::vector <UTL_DRIVER_ACCESS *>::const_iterator UDAIter;
	for ( UDAIter loop = Drivers.begin(); loop != Drivers.end(); ++loop )
	{
		UTL_DRIVER *pDrvr = (*loop)->GetDriverPtr();
		if ( pDrvr != NULL )
		{
			pDrvr->ReceiveMessage( message );
		}
	}
}
//////////////////////////////////////////////////////////////////////
//
// Instance support
//
//

int UTL_DRIVER_MANAGER::GetNumberOfInstances() {
  // handle utlinv where tr_sp = 0
  return (!tr_sp) ? 0 : tr_sp->getInstanceCount();
}

int UTL_DRIVER_MANAGER::GetInstanceNumber() {
  // handle utlinv where tr_sp = 0
  return (!tr_sp) ? -1 : tr_sp->getInstanceIndex();
}

//
//////////////////////////////////////////////////////////////////////
//
// Module IMA support
//
//

bool UTL_DRIVER_MANAGER::InMIMAMode()
{
	// handle utlinv where tr_sp = 0
	return (!tr_sp) ? false : tr_sp -> isInstanced();
}

bool UTL_DRIVER_MANAGER::IsMIMAHost()
{
	// handle utlinv where tr_sp = 0
	return false;
}

int UTL_DRIVER_MANAGER::GetNumberOfIMAModules()
{
	// handle utlinv where tr_sp = 0
	return (!tr_sp) ? 0 : tr_sp -> getInstanceCount();
}

int  UTL_DRIVER_MANAGER::GetIMAModuleNumber()
{
	// handle utlinv where tr_sp = 0
	return (!tr_sp) ? 0 : tr_sp -> getInstanceIndex();
}

bool UTL_DRIVER_MANAGER::IsUDSProgram()
{
 	return (!tr_sp) ? false : tr_sp -> IsUDSProgram();
}

bool UTL_DRIVER_MANAGER::NotInReset()
{
	return (!tr_sp) ? true : tr_sp->reset_flag == EVs_RUN_MODE;
}

bool UTL_DRIVER_MANAGER::IsExtendedValidation()
{
    return (ExtendedValidation);
}

void UTL_DRIVER_MANAGER::SetExtendedValidation(bool mode)
{
    ExtendedValidation = mode;
}

//////////////////////////////////////////////////////////////////////
//
// dump out the class
//
void UTL_DRIVER_MANAGER::DebugDump( int mode )
{
	int	idx;

	printf( "\n\tUTL_DRIVER_MANAGER::DebugDump() :\n" );
	if ( mode & 1 )		// Dump the Driver vector		
	{
		printf( "\tThere are a total of %d drivers\n\n", GetDriversNum() );
		for ( idx = 0; idx < GetDriversNum(); ++idx )
		{
			if ( GetDriver( idx ) != NULL )
			{
				printf(	"\tIndex %3d driver : %p : %-6s  %-16s : %-6s  : type %2d\n", 
					idx, GetDriver( idx ), GetDriver( idx )->GetDriverName(), 
					GetDriver( idx )->GetDriverVersion(), 
					GetDriver( idx )->GetGenericName(),
					GetDriver( idx )->GetDriverType());
				GetDriver( idx )->DebugDump();
			}
		}
		if ( idx > 0 ) printf( "\n" );
	}

	if ( mode & 2 )		// Dump the HardwareTypes vector	or whatever
	{
		printf( "\tThere are a total of %d hardware types\n", GetHardwareTypeNum() );
		for ( idx = 0; idx < GetHardwareTypeNum(); ++idx )
		{
			if ( GetHardwareType( idx ) != NULL )
			{
				printf(	"\t\tIndex %3d hardware type : %p : %-4d  %-16s : %-16s driver %p\n", 
					idx, GetHardwareType( idx ), 
					GetHardwareType( idx )->hardware_type_id, 
					GetHardwareType( idx )->hardware_type.c_str(), 
					GetHardwareType( idx )->driver_name.c_str(), 
					GetHardwareType( idx )->driver );
			}
		}
		if ( idx > 0 ) printf( "\n" );
	}
	printf( "\n" );

}

////////////////////////////////////////////////////////////////////////////
//
//	Called from mtplib/tc_wrappers.cxx
//

BOOL	LoadUTLDrivers( std::list< std::string > &driverLoadMessages, bool  loadDiagDrivers )
{
    Cosmos::ThreadTagger()<<0<<"UTLDvrMgr::LoadUTLDrivers "<<(loadDiagDrivers?"DiagMode":"AppsMode")<<std::endl;
	DebuggerDelay("BeforeLoadUTLDrivers");
	BOOL	status = TRUE;

	localDriverLoadMessages.clear();

	//	create the Driver Manager which will also create the Resource Manager
	UTL_DRIVER_MANAGER *pUDM = UTL_DRIVER_MANAGER::GetDriverManager();

	if ( pUDM != NULL )
	{
		//	localDriverLoadMessages.push_back( "    =====>>>>> Created UTL_DRIVER_MANAGER\n" );

		if ( loadDiagDrivers )
		{
			pUDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_DIAG );
		}
		else
		{
			pUDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
		}
		pUDM->LoadDrivers( UTL_DRIVER_TYPE_PHYSICAL );


		//	localDriverLoadMessages.push_back( "    =====>>>>> Exchange Inventory with System\n" );
		//	pUDM->ExchangeInventory();
	}
	else
	{
		UTL_ReportError( UTL_ERR_GENERIC_WARNING,  "FAILED : Creating UTL_DRIVER_MANAGER\n" );
		status = false;
	}

	driverLoadMessages = localDriverLoadMessages;
	DebuggerDelay("AfterLoadUTLDrivers");

	return status;
}

//
////////////////////////////////////////////////////////////////////////////
//
void	DeleteDriverManager( void )
{
	UTL_DRIVER_MANAGER *pUDM = UTL_DRIVER_MANAGER::GetDriverManager();
	if ( pUDM != NULL )
	{
		delete pUDM;
	}
}

//
////////////////////////////////////////////////////////////////////////////
//
BOOL	ExchangeUTLDriverInv( std::list< std::string > &driverInvMessages )
{
    Cosmos::ThreadTagger()<<0<<"UTLDvrMgr::ExchangeUTLDriverInv"<<std::endl;
	BOOL	status = TRUE;

	//	localDriverLoadMessages.clear();

	//	create the Driver Manager which will also create the Resource Manager
	UTL_DRIVER_MANAGER *pUDM = UTL_DRIVER_MANAGER::GetDriverManager();

	if ( pUDM != NULL )
	{
		//	localDriverLoadMessages.push_back( "    =====>>>>> Exchange Inventory with System\n" );

		pUDM->ExchangeInventory();
	}

	driverInvMessages = localDriverLoadMessages;

	return status;

}

//
////////////////////////////////////////////////////////////////////////////
//
BOOL	InitializeUTLDrivers( void )
{
    Cosmos::ThreadTagger()<<0<<"UTLDvrMgr::InitializeUTLDriverInv"<<std::endl;
	BOOL	status = TRUE;

	//	localDriverLoadMessages.clear();

	//	create the Driver Manager which will also create the Resource Manager
	UTL_DRIVER_MANAGER *pUDM = UTL_DRIVER_MANAGER::GetDriverManager();

	if ( pUDM != NULL )
	{
		pUDM->Initialize();
	}
	else
	{
		UTL_ReportError( UTL_ERR_GENERIC_WARNING,  "FAILED : Creating UTL_DRIVER_MANAGER\n" );
		status = false;
	}

	std::list< std::string >::iterator msgIter;
	for ( msgIter = localDriverLoadMessages.begin(); msgIter != localDriverLoadMessages.end(); msgIter++ )
	{
		fprintf( stdout, "%s", msgIter->c_str() );
	}
	fflush( stdout );

	Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("UTLDriverManager.EndDriverInit"));

	localDriverLoadMessages.clear();

	return status;
}

//
////////////////////////////////////////////////////////////////////////////
//
BOOL	GetInvUTLDrivers( std::list< std::string > &driverInvList )
{
	BOOL	status = TRUE;

	driverInvList = physInstrInventoryList;

	return status;
}

//
////////////////////////////////////////////////////////////////////////////
//
BOOL	GetUTLInvBoards( std::vector< NEW_BOARD_ENTRY >& refNewBoards )
{
	refNewBoards = (std::vector< NEW_BOARD_ENTRY >&)newBoards;

	return ( newBoards.size() > 0 ) ? TRUE : FALSE;
}
//-------------------------------------------------------------------
UTL_DRIVER_MANAGER::UTL_DRIVER_ACCESS::UTL_DRIVER_ACCESS(UTL_DRIVER *d, void *h):
    driver_ptr(d), library_handle(h), pluginPtr(0)
{
}

UTL_DRIVER_MANAGER::UTL_DRIVER_ACCESS::UTL_DRIVER_ACCESS(UTL_DRIVER_MANAGER::PluginItf *p):
    driver_ptr(p->getDriver()), library_handle(0), pluginPtr(p)
{
}

UTL_DRIVER_MANAGER::UTL_DRIVER_ACCESS::~UTL_DRIVER_ACCESS()
{
    driver_ptr     = 0;
    library_handle = 0;
    pluginPtr      = 0;
}

//-------------------------------------------------------------------
// Config driver loaded Plugin interface.
namespace {
	Cosmos::PooledString _siloName("UtlDriverPluginFactory");
}

Cosmos::Silo &UTL_DRIVER_MANAGER::PluginItf::getSilo() 
{
	return Cosmos::Silo::Manager::getSilo(_siloName);
}

UTL_DRIVER_MANAGER::PluginItf::PluginItf(const char *n):
    SiloFactoryInterface(Cosmos::PooledString(n), getSilo()),
    _dvr(0), _propMgr(0)
{
}

UTL_DRIVER_MANAGER::PluginItf::~PluginItf()
{
}

void UTL_DRIVER_MANAGER::PluginItf::registerDriver(UTL_DRIVER *d)
{
    _dvr     = d;
    _propMgr = d->GetPropertyManager();
    if (!_propMgr) {
        std::stringstream detail;
        detail<<"Generic Driver "<<d->GetGenericName()<<" was not found for plugin: "<<d->GetDriverName();
		COSMOS_THROW(Cosmos::RuntimeError, "UTL_DRIVER::Plugin not loaded.", detail.str());
    }
    GetDriverManager()->Drivers.push_back(new UTL_DRIVER_ACCESS(this));

    std::string installDir;
	if (!pluginPath().empty()) {
        const std::string path(pluginPath());
        std::string::size_type x(path.find_last_of('/'));
        std::string::size_type y(path.find("lib",x));
        std::string::size_type z(path.find(".so",y));
        if ((x > 0) && (z != std::string::npos)) 
            installDir = path.substr(0, x);
	}
    if (installDir.empty())
        installDir  = Cosmos::FileUtil::getArchPath();

    ValidatePhysInstrMap [d->GetDriverName()] = installDir; 

	Cosmos::ThreadTagger tagit;
    if (tagit) 
        tagit<<tagit.tagLine()<<"UTLDvrMgr::registerDriver-plugin: Physical "
             <<d<<" : "<<d->GetDriverName()<<" "<<d->GetDriverVersion()
             <<" plugin="<<pluginPath()
             <<std::endl;
}

//-------------------------------------------------------------------


