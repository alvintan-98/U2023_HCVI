////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  
// Module:  EmulateUtlrt.cpp
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//
////////////////////////////////////////////////////////////////////////////////

#include <boost/filesystem.hpp>
#include <RunTimeData.hxx>
#include <dlfcn.h>
#include <UTL_ModelInterface.h>
#include <unit_test/LtxSutMacros.h>
#include "cosmlib/string_util/EnvAccess.h"
#include "ProgramEventsUtDump.h"
#include "EmulateUtlrtUtils.h"
#include "ProgramEvents.h"
#include <condition_variable>
#include <mutex>

#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <ifaddrs.h>
#include <netdb.h>
#include <net/if.h>

std::mutex mtx;
std::condition_variable messageReceived;
bool go = false;

// ***************************************************************************** 

static const std::string ARCH_NAME = getenv("ARCH_NAME") ? : "x86_64_linux_unknown";
static const std::string UT_DIR = "../";
static const std::string UT_ARCH_DIR = UT_DIR + ARCH_NAME + "_64/";
static const std::string DFLT_FILES_DIR = UT_ARCH_DIR + "dlogfiles/";
static const std::string DLOG_FILES_DIR = LTXC::Cosmos::EnvAccess::getStr("ExecEmulateLogDir", DFLT_FILES_DIR.c_str());
static LTXC::Uipc::LocalServer callbackServer;
static LTXC::Uipc::LocalServer* utlProgramServer;
static LTXC::Uipc::RemoteServer* programServer;
static LTXC::Uxi::ProgramEventsPublisher* tcsPublisher;
static const char * programName = "../UtProgram/Program/program.una";

extern const char *tr_gettime();

/**
 * Set the go variable used to synchronize 
 */
void setNoGo()
{
    std::unique_lock<std::mutex> lock(mtx);
    go = false;
}

/**
 * Get IP address on local Linux PC.
 * This function is duplicate the same in ProgramEvents.cpp
 * TODO: move it to some external library
 */
static string getIpAddress()
{
    struct ifaddrs *ifaddr, *ifa;
    int s;
    char host[NI_MAXHOST];
 
    if (getifaddrs(&ifaddr))
    {
         return "";
    }

    for (ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next)
    {
        if (ifa->ifa_addr == NULL)
            continue;

        s = getnameinfo(ifa->ifa_addr, sizeof(struct sockaddr_in), host, NI_MAXHOST, NULL, 0, NI_NUMERICHOST);

        if ((strcmp(ifa->ifa_name, "lo") != 0) &&(ifa->ifa_addr->sa_family==AF_INET))
        {
            freeifaddrs(ifaddr);
            return (s != 0) ? "" : host;
        }
    }
    freeifaddrs(ifaddr);
    return "";
}

/**
 * Get MAC address on local Linux PC.
 * This function is duplicate the same in ProgramEvents.cpp
 * TODO: move it to some external library
 */
static string getMacAddress()
{
    char macAddress[24];
    struct ifconf ifc;
    struct ifreq ifr;
    int sockfd;
    u_char mac[6];
    char buf[1024];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0)
    {
         return "";
    }
    ifc.ifc_len = sizeof(buf);
    ifc.ifc_buf = buf;
    if (ioctl(sockfd, SIOCGIFCONF, &ifc) == -1)
    {
         close(sockfd);
         return "";
    }

    struct ifreq* it = ifc.ifc_req;
    const struct ifreq* const end = it + (ifc.ifc_len / sizeof(struct ifreq));

    for (;it != end; ++it)
    {
        strcpy(ifr.ifr_name, it->ifr_name);
        if ((ioctl(sockfd, SIOCGIFFLAGS, &ifr) == 0) &&
            !(ifr.ifr_flags & IFF_LOOPBACK))
        {
            if (ioctl(sockfd, SIOCGIFHWADDR, &ifr) == 0)
            {
                memcpy(mac, ifr.ifr_hwaddr.sa_data, 6);
                sprintf(macAddress,"%02X:%02X:%02X:%02X:%02X:%02X",
                        mac[0],mac[1],mac[2],mac[3],mac[4],mac[5]);
                break;
            }
        }
    }
    close(sockfd);

    return macAddress;
}
/**
 * Setup for running the tests. Creates necessary Uipc servers to catch events and
 * sets some sample Lot information.
 */
bool SetupForTests()
{
    {
        SharedMemory::lock shmLock;
        EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
        UTL_GateModelDriverCalls(true);
        Loadboard* lb = (Loadboard *)TR_FindSymbol("Sites128", EV_LOADBOARD);
        if (lb != NULL)
            EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

        EVO_PatSetup::CheckAndBindPatterns(TRUE);
        EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol("Setup1");
        if (setup != NULL) {
            setup->ClearPatterns(); // causes PatternTranslate to happen
            ((BaseSymbol *)setup)->ExecPrep();
            setup->RegisterPatSetup();
            int cid = ev_RunTime.GetLastSpecCxt();
            setup->LoadTiming();
            setup->EvaluatePatternExecs();
        }

        EV_CURTP -> SetShift("1");
        EV_CURTP -> SetUser("build_user");
        EV_CURTP -> SetLotDesc("TEMS initial lot");
        EV_CURTP -> SetProdId("TEMS_dut");
        EV_CURTP -> SetFabId("FID1");
        EV_CURTP -> SetLotId("8675309");
        EV_CURTP -> SetSublotId("1");
        EV_CURTP -> SetPHId("1");
        strcpy(tr_sp->envif_filename, programName);
        tr_sp->load_executed = (tr_sp->reset_flag == EVs_RUN_MODE);
    }

    utlProgramServer = new LTXC::Uipc::LocalServer;
    utlProgramServer->serve(LTXC::Uxi::getProgramEventsPublisher(), "Uxi::ProgramEventsPublisher");
    utlProgramServer->publishService("UxiProgramSession");

    std::string testerName = (getenv("LTX_TESTER") ? getenv("LTX_TESTER") : "");
    programServer = new LTXC::Uipc::RemoteServer(testerName, "UxiProgramSession");
    tcsPublisher  = new LTXC::Uxi::ProgramEventsPublisher(*programServer, "Uxi::ProgramEventsPublisher");
    // now create the uxi callbacks
    callbackServer.serve(ProgramEventsUtDump::instance());

    {
        // Clean up old dlog files
        namespace fs = boost::filesystem;
        fs::path dlogDir = DLOG_FILES_DIR;
        if (fs::exists(dlogDir))
            fs::remove_all(dlogDir);
        fs::create_directories(dlogDir);
    }

    const char *load_time = tr_gettime();
    EV_CURTP -> SetOpTime(load_time);
    return true;
}

auto & eventsObj = *ProgramEventsUtDump::instance();
namespace
{
    /**
     * Get an event data from the event queue
     */
    template<class T>
    T getEvent()
    {
        auto var = eventsObj.waitAndPop();
        return std::move(boost::get<T>(var));
    }
}

//Clear vectors that are used continuously
void clearEOTAndBins(vector<vector<UTL::EndOfTestStruct>> &EOTs, vector<UTL::BinInfoArrayStruct> &binInfo, vector<UTL::BinCountStruct> &Passes,
                vector<UTL::BinCountStruct> &Fails, vector<UTL::HWBinInfoArrayStruct> &hwBinInfo)
{
    for(unsigned int i = 0; i < EOTs.size(); ++i)
        EOTs[i].clear();
    EOTs.clear();

    binInfo.clear();
    Passes.clear();
    Fails.clear();
    hwBinInfo.clear();
}

/**
 * Test the program load events
 */
TEST(ProgramLoad)
{
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::TestProgramLoad, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::TesterOs, *ProgramEventsUtDump::instance());
    int num_td = 2;

    std::cout << "Start of Test ProgramLoad" << std::endl;
    double run_time = EmulateProgramLoadEvent(true, true, true);
    std::cout << "End   of Test ProgramLoad - Took " << local_feng(run_time) << "s to run " << num_td << " passes with events subscribed." << std::endl;
    {
        auto data = getEvent<LTXC::Uxi::TestProgramLoadData>();
        CHECK(data.testProgramFile == "../UtProgram/Program/program.una");
        CHECK(data.startEnd == LTXC::Uxi::StartEnd::Start);
        CHECK(data.loadEvent == LTXC::Uxi::LoadEvent::Load);
        CHECK(data.loadStatus == LTXC::Uxi::LoadStatus::LoadSuccess);
        CHECK(data.jobName == "");
        CHECK(data.jobVersion == "");
        CHECK(data.testSpecificationName == "");
        CHECK(data.testSpecificationVersion == "");
    }

    run_time = EmulateProgramLoadEvent(false, true, false);
    std::cout << "End   of Test ProgramLoad - Took " << local_feng(run_time) << "s to run " << num_td << " passes with events subscribed." << std::endl;
    std::cout << "End of Test ProgramLoad" << std::endl << std::endl;
    {
        auto data = getEvent<LTXC::Uxi::TestProgramLoadData>();
        CHECK(data.testProgramFile == "../UtProgram/Program/program.una");
        CHECK(data.startEnd == LTXC::Uxi::StartEnd::End);
        CHECK(data.loadEvent == LTXC::Uxi::LoadEvent::Load);
        CHECK(data.loadStatus == LTXC::Uxi::LoadStatus::LoadSuccess);
        CHECK(data.jobName == "TemsVerify");
        CHECK(data.jobVersion == "");
        CHECK(data.testSpecificationName == "");
        CHECK(data.testSpecificationVersion == "");
    }
}

/**
 * Test simulated lots comprised of singulated parts (units), updating subscriptions and checking event content
 */
TEST(UnitLot)
{
    // note, unit lots will not get a RunStart because those are auto-generated in faproc, not utlrt since runs are wafer events
    //
    // Also, note that TestData events are not tested in this SUT. They are already covered in /vobs/objects/datalog/unit_test/emulate
    // Duplicating the code here would be wasteful as it's already covered there.
    //
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::StartOfTest, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::EndOfTest, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::LotStart, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::Configuration, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::RunSummary, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::FileChange, *ProgramEventsUtDump::instance());
    std::cout << "Start of Test UnitLot" << std::endl;
    int slot = 1, num_td = 6;
    //                                                slot, method, format, buf, AppendPinName, UnitAutoscaling, PerSiteSummary, EnableVerbose, EnableScan2007, ASCIISummaryOnly, FailOnlyMode
    std::vector<slot_attr_type> slots { slot_attr_type { slot, "UnisonDatalog", "ASCII", true, true, true, true, false, false, false, false } ,
                                        slot_attr_type { slot+1, "UnisonDatalog", "STDFV4", true, true, true, true, false, false, false, false } };
    //                                                                             lotid, sublotid, phid, enable tsr, num func fails, num scan fails, wafer_id
    std::vector<std::pair<std::string, std::string> > filenames = SetupDlog(slots, "1234567", "subLot1", "Imm", true, 1, 1);

    EV_CURTP -> SetNextSerial(1);
    vector<UTL::EndOfTestStruct> EOTs;
    UTL::BinInfoArrayStruct binInfo;
    UTL::BinCountStruct Passes;
    UTL::BinCountStruct Fails;
    UTL::HWBinInfoArrayStruct hwBinInfo;
    double run_time = EmulateLot(num_td, EOTs, binInfo, Passes, Fails, hwBinInfo);

    unsigned int unloaded1 = 121;
    {
        {
            auto configuration = getEvent<LTXC::Uxi::ConfigurationData>();
            CHECK(configuration.cellId == "CurrentNode_Xcerra_mil");
            CHECK(configuration.cellName == "");
            CHECK(configuration.cellType == "TEST_CELL");
            CHECK(configuration.cellConfiguration[0].id == "CurrentNode_Xcerra_mil");
            CHECK(configuration.cellConfiguration[0].hostname == "");
            CHECK(configuration.cellConfiguration[0].ipAddress == getIpAddress());
            CHECK(configuration.cellConfiguration[0].macAddress[0] == getMacAddress());
            CHECK(configuration.cellConfiguration[0].partNumber == "");
            CHECK(configuration.cellConfiguration[0].idClass == LTXC::Uxi::HwIdClass::Tester);
            CHECK(configuration.cellConfiguration[0].invType == "TesterTypeVal");
            CHECK(configuration.cellConfiguration[0].serialId == "");
            CHECK(configuration.cellConfiguration[1].id == "Imm");
            CHECK(configuration.cellConfiguration[1].hostname == "");
            CHECK(configuration.cellConfiguration[1].ipAddress == "");
            CHECK(configuration.cellConfiguration[1].partNumber == "");
            CHECK(configuration.cellConfiguration[1].idClass == LTXC::Uxi::HwIdClass::Handler);
            CHECK(configuration.cellConfiguration[1].invType == "HandlerTypeVal");
            CHECK(configuration.cellConfiguration[1].serialId == "");
            CHECK(configuration.cellConfiguration[2].id == "Sites128");
            CHECK(configuration.cellConfiguration[2].hostname == "");
            CHECK(configuration.cellConfiguration[2].ipAddress == "");
            CHECK(configuration.cellConfiguration[2].partNumber == "");
            CHECK(configuration.cellConfiguration[2].idClass == LTXC::Uxi::HwIdClass::DIB);
            CHECK(configuration.cellConfiguration[2].invType == "DibTypeVal");
            CHECK(configuration.cellConfiguration[2].serialId == "");
        }
        {
            auto lotStart = getEvent<LTXC::Uxi::LotStartData>();

            CHECK(lotStart.runType == LTXC::Uxi::RunType::Unit);
            CHECK(lotStart.lotInfo.lotId == "1234567");
            CHECK(lotStart.lotInfo.lotStatusTest == 'N');
            CHECK(lotStart.lotInfo.testPassName == "FinalTest");
            CHECK(lotStart.lotInfo.productId == "TemsDut");
            CHECK(lotStart.lotInfo.operatorId == "SUT_Ooperator");
            CHECK(lotStart.lotInfo.testFacilityId == "Xcerra");
            CHECK(lotStart.lotInfo.testFloorId == "mil");
            CHECK(lotStart.lotInfo.operationFrequency == "OpFr01");
            CHECK(lotStart.lotInfo.engineeringLotId == "EngLot123");
            CHECK(lotStart.lotInfo.supervisorId == "SupId");
            CHECK(lotStart.lotInfo.testModeCode == 'P');
            CHECK(lotStart.lotInfo.burninTime == 1234);
            CHECK(lotStart.lotInfo.packageType == "QuadP");
            CHECK(lotStart.lotInfo.commandModeCode == "ModeC");
            CHECK(lotStart.lotInfo.testTemperature == "27C");
            CHECK(lotStart.lotInfo.userText == "Emulation unit test");
            CHECK(lotStart.lotInfo.auxDataFile == "DataFile1");
            CHECK(lotStart.lotInfo.productFamilyId == "TEMS_dut");
            CHECK(lotStart.lotInfo.dateCode == "L");
            CHECK(lotStart.lotInfo.fabProcessId == "FID1");
            CHECK(lotStart.lotInfo.testSpecName == "time_specs");
            CHECK(lotStart.lotInfo.testSpecVersion == "Ts7.24");
            CHECK(lotStart.lotInfo.flowId == "FlowNorm");
            CHECK(lotStart.lotInfo.designVersion == "DR7.32");
            CHECK(lotStart.lotInfo.romCode == "204");
        }
        
        //variables to keep track of de-activated sites in lot run
        unsigned int false1 = 2;
        unsigned int false2 = 34;
        unsigned int false3 = 66;
        unsigned int false4 = 98;

        unsigned int serialCounter = 0;
        for(size_t it = 0; it < num_td; ++it)
        {
            unsigned int arrSize = 0;
            {
                auto startOfTest = getEvent<LTXC::Uxi::StartOfTestData>();
                arrSize = startOfTest.isSiteLoaded.size();
                for(unsigned int i = 1; i < arrSize; ++i)
                {
                    if (i == unloaded1)
                        CHECK(startOfTest.isSiteLoaded[i] == false);
                    else
                        CHECK(startOfTest.isSiteLoaded[i] == true);
                }

                for(unsigned int i = 1; i < arrSize; ++i)
                {
                    if(i == unloaded1 || (it != 0 && (i == false1 || i == false2 || i == false3 || i == false4)))
                        CHECK(startOfTest.isSiteSelected[i] == false);
                    else 
                        CHECK(startOfTest.isSiteSelected[i] == true);
                }

                for(unsigned int i = 1; i < arrSize; ++i)
                {
                    if(i == unloaded1 || (it != 0 && (i == false1 || i == false2 || i == false3 || i == false4)))
                        CHECK(startOfTest.isSiteActive[i] == false);
                    else 
                        CHECK(startOfTest.isSiteActive[i] == true);
                }

                CHECK(startOfTest.xCoords.size() == 0);
                CHECK(startOfTest.yCoords.size() == 0);
            }
            
            if (it == 0)
            {
                {
                    auto txtFileOpened = getEvent<LTXC::Uxi::FileChangeData>();
                    CHECK(txtFileOpened.event == LTXC::Uxi::FileEvent::Opened);
                    CHECK(txtFileOpened.fileType == "DATALOG");
                    CHECK(txtFileOpened.fileFormat == "ASCII");
                    CHECK(txtFileOpened.specVersion == "");
                    CHECK(txtFileOpened.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_1234567_subLot1_Imm_tsr_1_1_tttfff.txt_open");
                    CHECK(txtFileOpened.newFilepath == "");
                }

                {
                    auto stdFileOpened = getEvent<LTXC::Uxi::FileChangeData>();
                    CHECK(stdFileOpened.event == LTXC::Uxi::FileEvent::Opened);
                    CHECK(stdFileOpened.fileType == "DATALOG");
                    CHECK(stdFileOpened.fileFormat == "STDFV4");
                    CHECK(stdFileOpened.specVersion == "STDFv4");
                    CHECK(stdFileOpened.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot2_1234567_subLot1_Imm_tsr_1_1_tttfff.std_open");
                    CHECK(stdFileOpened.newFilepath == "");
                }
            }

            {
                auto endOfTest = getEvent<LTXC::Uxi::EndOfTestData>();

                UTL::EndOfTestStruct EOT = EOTs[it];
                
                for(unsigned int i = 1; i < arrSize; ++i)
                {
                    UTL::SITE site = (UTL::SITE)i;
                    if(i == unloaded1 || (it != 0 && (i == false1 || i == false2 || i == false3 || i == false4)))
                    {
                        CHECK(endOfTest.siteResults[i].site == 0);
                        CHECK(endOfTest.siteResults[i].serial == -1);
                        CHECK(endOfTest.siteResults[i].softBin == -1);
                        CHECK(endOfTest.siteResults[i].hardBin == -1);
                        CHECK(endOfTest.siteResults[i].pass == -1);
                    }
                    else {
                        CHECK(endOfTest.siteResults[i].site == 1);
                        CHECK(endOfTest.siteResults[i].serial == EOTs[it].SerialNumbers[site]);
                        CHECK(endOfTest.siteResults[i].softBin == EOTs[it].SoftwareBinNumbers[site]);
                        CHECK(endOfTest.siteResults[i].hardBin == EOTs[it].HardwareBinNumbers[site]);
                        CHECK(endOfTest.siteResults[i].pass == static_cast<int32_t>(EOTs[it].Results[site]));
                    }
                }
            }

            //increment untested site counters
            if(it != 0 && (it != num_td - 1))
            {
                ++false1;
                ++false2;
                ++false3;
                ++false4;
                // do not incr unloaded1
            }
        }

        {

            auto runEnd = getEvent<LTXC::Uxi::RunSummaryData>();
            CHECK(runEnd.isPartialRunSummary == false);
            int nsites = 0;
            const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
            for(unsigned int i = 0; i < runEnd.softBinInfo.size(); ++i)
            {
                CHECK(runEnd.softBinInfo[i].id == binInfo.SWBinNumber[i]);
                CHECK(runEnd.softBinInfo[i].name == (string)binInfo.BinName[i]);
                CHECK(runEnd.softBinInfo[i].passFail == (binInfo.Description[i] == "PASS" ? LTXC::Uxi::BinPassFail::Pass : LTXC::Uxi::BinPassFail::Fail));
                CHECK(runEnd.softBinInfo[i].totals[0] == binInfo.Count[i]);
                int si = 0; // Site index will not incr over an unloaded site;
                for (int pesi = 1; pesi < nsites+2; ++pesi) // PE has hidden 'site' 0 that isn't in regular and nsites doesn't account for unloaded1
                {
                    if (pesi != unloaded1)
                    {
                        if (runEnd.softBinInfo[i].totals[pesi] != binInfo.SiteCount[sites[si]][i])
                        {
                            std::cout << "Failed softbin totals check for Site " << pesi << " runEnd = ";
                            std::cout << runEnd.softBinInfo[i].totals[pesi] << "; UTLRT = " << binInfo.SiteCount[sites[si]][i] << std::endl;
                        }
                        CHECK(runEnd.softBinInfo[i].totals[pesi] == binInfo.SiteCount[sites[si]][i]);
                        ++si;
                    }
                    else
                        CHECK(runEnd.softBinInfo[i].totals[pesi] == 0);
                }
            }
            
            for(unsigned int i = 0; i < runEnd.hardBinInfo.size(); ++i)
            {
                CHECK(runEnd.hardBinInfo[i].id == hwBinInfo.BinNumber[i]);
                CHECK(runEnd.hardBinInfo[i].name == (string)hwBinInfo.BinName[i]);
                CHECK(runEnd.hardBinInfo[i].passFail == (hwBinInfo.Description[i] == "PASS" ? LTXC::Uxi::BinPassFail::Pass : LTXC::Uxi::BinPassFail::Fail));
                CHECK(runEnd.hardBinInfo[i].totals[0] == hwBinInfo.Count[i]);
                int si = 0; // Site index will not incr over an unloaded site;
                for (int pesi = 1; pesi < nsites+2; ++pesi) // PE has hidden 'site' 0 that isn't in regular and nsites doesn't account for unloaded1
                {                
                    if (pesi != unloaded1)
                    {
                        CHECK(runEnd.hardBinInfo[i].totals[pesi] == hwBinInfo.SiteCount[sites[si]][i]);
                        ++si;
                    }
                    else
                        CHECK(runEnd.hardBinInfo[i].totals[pesi] == 0);
                }
            }

            for(unsigned int i = 1; i < runEnd.siteSummary.size(); ++i)
            {
                CHECK(runEnd.siteSummary[i].siteId == i);
                if (i != unloaded1)
                {
                //if i is between these sets of numbers, they have only been tested num_td(6) times rather than num_td - 1(5)
                if((i >= 2 && i <= 6) || (i >= 34 && i <= 38) || (i >= 66 && i <= 70) || (i >= 98 && i <= 102))
                    CHECK(runEnd.siteSummary[i].partCount == (num_td - 1));
                else
                    CHECK(runEnd.siteSummary[i].partCount == num_td);
                UTL::SITE site = (UTL::SITE)i;
                CHECK(runEnd.siteSummary[i].totalPass == Passes.SiteCount[site]);
            }
                else
                {
                    CHECK(runEnd.siteSummary[i].partCount == 0);
                }
            }

            CHECK(runEnd.totalPartsTested == Passes.Count + Fails.Count);
            CHECK(runEnd.totalPartsPassed == Passes.Count);
        }
        
        {
            auto txtFileClosed = getEvent<LTXC::Uxi::FileChangeData>();
            CHECK(txtFileClosed.event == LTXC::Uxi::FileEvent::ClosedAndRenamed);
            CHECK(txtFileClosed.fileType == "DATALOG");
            CHECK(txtFileClosed.fileFormat == "ASCII");
            CHECK(txtFileClosed.specVersion == "");
            CHECK(txtFileClosed.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_1234567_subLot1_Imm_tsr_1_1_tttfff.txt_open");
            CHECK(txtFileClosed.newFilepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_1234567_subLot1_Imm_tsr_1_1_tttfff.txt");
        }
        
        {
            auto stdFileClosed = getEvent<LTXC::Uxi::FileChangeData>();
            CHECK(stdFileClosed.event == LTXC::Uxi::FileEvent::ClosedAndRenamed);
            CHECK(stdFileClosed.fileType == "DATALOG");
            CHECK(stdFileClosed.fileFormat == "STDFV4");
            CHECK(stdFileClosed.specVersion == "STDFv4");
            CHECK(stdFileClosed.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot2_1234567_subLot1_Imm_tsr_1_1_tttfff.std_open");
            CHECK(stdFileClosed.newFilepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot2_1234567_subLot1_Imm_tsr_1_1_tttfff.std");
        }
        
    }

    std::cout << "End   of Test UnitLot - Took " << local_feng(run_time) << "s to run " << num_td << " passes with events subscribed." << std::endl;

    // now unsubscribe from all except LotStart/RunSummary (for counter verification on run end stuff) and run a 'lot' of 1 to make sure we can unsub
    tcsPublisher->unsubscribe(LTXC::Uxi::ProgramEventType::StartOfTest, *ProgramEventsUtDump::instance());
    tcsPublisher->unsubscribe(LTXC::Uxi::ProgramEventType::EndOfTest, *ProgramEventsUtDump::instance());
    tcsPublisher->unsubscribe(LTXC::Uxi::ProgramEventType::Configuration, *ProgramEventsUtDump::instance());
    
    EV_CURTP -> SetNextSerial(1);
    num_td = 1;
    //clear global EOTs before emulating lot
    EOTs.clear();
    run_time = EmulateLot(num_td, EOTs, binInfo, Passes, Fails, hwBinInfo);

    {
        {
            auto lotStart = getEvent<LTXC::Uxi::LotStartData>();

            CHECK(lotStart.runType == LTXC::Uxi::RunType::Unit);
            CHECK(lotStart.lotInfo.lotId == "1234567");
            CHECK(lotStart.lotInfo.lotStatusTest == 'N');
            CHECK(lotStart.lotInfo.testPassName == "FinalTest");
            CHECK(lotStart.lotInfo.productId == "TemsDut");
            CHECK(lotStart.lotInfo.operatorId == "SUT_Ooperator");
            CHECK(lotStart.lotInfo.testFacilityId == "Xcerra");
            CHECK(lotStart.lotInfo.testFloorId == "mil");
            CHECK(lotStart.lotInfo.operationFrequency == "OpFr01");
            CHECK(lotStart.lotInfo.engineeringLotId == "EngLot123");
            CHECK(lotStart.lotInfo.supervisorId == "SupId");
            CHECK(lotStart.lotInfo.testModeCode == 'P');
            CHECK(lotStart.lotInfo.burninTime == 1234);
            CHECK(lotStart.lotInfo.packageType == "QuadP");
            CHECK(lotStart.lotInfo.commandModeCode == "ModeC");
            CHECK(lotStart.lotInfo.testTemperature == "27C");
            CHECK(lotStart.lotInfo.userText == "Emulation unit test");
            CHECK(lotStart.lotInfo.auxDataFile == "DataFile1");
            CHECK(lotStart.lotInfo.productFamilyId == "TEMS_dut");
            CHECK(lotStart.lotInfo.dateCode == "L");
            CHECK(lotStart.lotInfo.fabProcessId == "FID1");
            CHECK(lotStart.lotInfo.testSpecName == "time_specs");
            CHECK(lotStart.lotInfo.testSpecVersion == "Ts7.24");
            CHECK(lotStart.lotInfo.flowId == "FlowNorm");
            CHECK(lotStart.lotInfo.designVersion == "DR7.32");
            CHECK(lotStart.lotInfo.romCode == "204");
        }

        {
            auto txtFileOpened = getEvent<LTXC::Uxi::FileChangeData>();
            CHECK(txtFileOpened.event == LTXC::Uxi::FileEvent::Opened);
            CHECK(txtFileOpened.fileType == "DATALOG");
            CHECK(txtFileOpened.fileFormat == "ASCII");
            CHECK(txtFileOpened.specVersion == "");
            CHECK(txtFileOpened.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_1234567_subLot1_Imm_tsr_1_1_tttfff.txt_open");
            CHECK(txtFileOpened.newFilepath == "");
        }
        {
            auto stdFileOpened = getEvent<LTXC::Uxi::FileChangeData>();
            CHECK(stdFileOpened.event == LTXC::Uxi::FileEvent::Opened);
            CHECK(stdFileOpened.fileType == "DATALOG");
            CHECK(stdFileOpened.fileFormat == "STDFV4");
            CHECK(stdFileOpened.specVersion == "STDFv4");
            CHECK(stdFileOpened.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot2_1234567_subLot1_Imm_tsr_1_1_tttfff.std_open");
            CHECK(stdFileOpened.newFilepath == "");
        }

        {
            auto runEnd = getEvent<LTXC::Uxi::RunSummaryData>();
            CHECK(runEnd.isPartialRunSummary == false);
            int nsites = 0;
            const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);

            for(unsigned int i = 0; i < runEnd.softBinInfo.size(); ++i)
            {
                CHECK(runEnd.softBinInfo[i].id == binInfo.SWBinNumber[i]);
                CHECK(runEnd.softBinInfo[i].name == (string)binInfo.BinName[i]);
                CHECK(runEnd.softBinInfo[i].passFail == (binInfo.Description[i] == "PASS" ? LTXC::Uxi::BinPassFail::Pass : LTXC::Uxi::BinPassFail::Fail));
                CHECK(runEnd.softBinInfo[i].totals[0] == binInfo.Count[i]);
                int si = 0; // Site index will not incr over an unloaded site;
                for (int pesi = 1; pesi < nsites+2; ++pesi) // PE has hidden 'site' 0 that isn't in regular and nsites doesn't account for unloaded1
                {
                    if (pesi != unloaded1)
                    {
                        CHECK(runEnd.softBinInfo[i].totals[pesi] == binInfo.SiteCount[sites[si]][i]);
                        ++si;
                    }
                    else
                        CHECK(runEnd.softBinInfo[i].totals[pesi] == 0);
                }
            }
            
            for(unsigned int i = 0; i < runEnd.hardBinInfo.size(); ++i)
            {
                CHECK(runEnd.hardBinInfo[i].id == hwBinInfo.BinNumber[i]);
                CHECK(runEnd.hardBinInfo[i].name == (string)hwBinInfo.BinName[i]);
                CHECK(runEnd.hardBinInfo[i].passFail == (hwBinInfo.Description[i] == "PASS" ? LTXC::Uxi::BinPassFail::Pass : LTXC::Uxi::BinPassFail::Fail));
                CHECK(runEnd.hardBinInfo[i].totals[0] == hwBinInfo.Count[i]);
                int si = 0; // Site index will not incr over an unloaded site;
                for (int pesi = 1; pesi < nsites+2; ++pesi) // PE has hidden 'site' 0 that isn't in regular and nsites doesn't account for unloaded1
                {
                    if (pesi != unloaded1)
                    {
                        CHECK(runEnd.hardBinInfo[i].totals[pesi] == hwBinInfo.SiteCount[sites[si]][i]);
                        ++si;
                    }
                    else
                        CHECK(runEnd.hardBinInfo[i].totals[pesi] == 0);
                }
            }

            for(unsigned int i = 1; i < runEnd.siteSummary.size(); ++i)
            {
                CHECK(runEnd.siteSummary[i].siteId == i);
                if (i != unloaded1)
                {
                    CHECK(runEnd.siteSummary[i].partCount == num_td);
                    UTL::SITE site = (UTL::SITE)i;
                    CHECK(runEnd.siteSummary[i].totalPass == Passes.SiteCount[site]);
                }
                else
                {
                    CHECK(runEnd.siteSummary[i].partCount == 0);
                }
            }

            CHECK(runEnd.totalPartsTested == Passes.Count + Fails.Count);
            CHECK(runEnd.totalPartsPassed == Passes.Count);
        }

        {
            auto txtFileRenamed = getEvent<LTXC::Uxi::FileChangeData>();
            CHECK(txtFileRenamed.event == LTXC::Uxi::FileEvent::Renamed);
            CHECK(txtFileRenamed.fileType == "UNKNOWN");
            CHECK(txtFileRenamed.fileFormat == "UNKNOWN");
            CHECK(txtFileRenamed.specVersion == "");
            CHECK(txtFileRenamed.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_1234567_subLot1_Imm_tsr_1_1_tttfff.txt");
            CHECK(txtFileRenamed.newFilepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_1234567_subLot1_Imm_tsr_1_1_tttfff.txt.bak.01");
        }
        
        {
            auto txtFileClosed = getEvent<LTXC::Uxi::FileChangeData>();
            CHECK(txtFileClosed.event == LTXC::Uxi::FileEvent::ClosedAndRenamed);
            CHECK(txtFileClosed.fileType == "DATALOG");
            CHECK(txtFileClosed.fileFormat == "ASCII");
            CHECK(txtFileClosed.specVersion == "");
            CHECK(txtFileClosed.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_1234567_subLot1_Imm_tsr_1_1_tttfff.txt_open");
            CHECK(txtFileClosed.newFilepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_1234567_subLot1_Imm_tsr_1_1_tttfff.txt");
        }
        
        {
            auto stdFileRenamed = getEvent<LTXC::Uxi::FileChangeData>();
            CHECK(stdFileRenamed.event == LTXC::Uxi::FileEvent::Renamed);
            CHECK(stdFileRenamed.fileType == "UNKNOWN");
            CHECK(stdFileRenamed.fileFormat == "UNKNOWN");
            CHECK(stdFileRenamed.specVersion == "");
            CHECK(stdFileRenamed.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot2_1234567_subLot1_Imm_tsr_1_1_tttfff.std");
            CHECK(stdFileRenamed.newFilepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot2_1234567_subLot1_Imm_tsr_1_1_tttfff.std.bak.01");
        }
        
        {
            auto stdFileClosed = getEvent<LTXC::Uxi::FileChangeData>();
            CHECK(stdFileClosed.event == LTXC::Uxi::FileEvent::ClosedAndRenamed);
            CHECK(stdFileClosed.fileType == "DATALOG");
            CHECK(stdFileClosed.fileFormat == "STDFV4");
            CHECK(stdFileClosed.specVersion == "STDFv4");
            CHECK(stdFileClosed.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot2_1234567_subLot1_Imm_tsr_1_1_tttfff.std_open");
            CHECK(stdFileClosed.newFilepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot2_1234567_subLot1_Imm_tsr_1_1_tttfff.std");
        }
    }

    std::cout << "End   of Test UnitLot - Took " << local_feng(run_time) << "s to run " << num_td << " passes with only LotStart subscribed." << std::endl;

    // now unsubscribe from all and run a 'lot' of 1 to make sure we can unsub
    tcsPublisher->unsubscribe(LTXC::Uxi::ProgramEventType::LotStart, *ProgramEventsUtDump::instance());
    tcsPublisher->unsubscribe(LTXC::Uxi::ProgramEventType::RunSummary, *ProgramEventsUtDump::instance());
    EV_CURTP -> SetNextSerial(1);
    num_td = 1;
    //clear global EOTs before emulating lot
    EOTs.clear();
    run_time = EmulateLot(num_td, EOTs, binInfo, Passes, Fails, hwBinInfo);

    {
        auto txtFileOpened = getEvent<LTXC::Uxi::FileChangeData>();
        CHECK(txtFileOpened.event == LTXC::Uxi::FileEvent::Opened);
        CHECK(txtFileOpened.fileType == "DATALOG");
        CHECK(txtFileOpened.fileFormat == "ASCII");
        CHECK(txtFileOpened.specVersion == "");
        CHECK(txtFileOpened.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_1234567_subLot1_Imm_tsr_1_1_tttfff.txt_open");
        CHECK(txtFileOpened.newFilepath == "");

        auto stdFileOpened = getEvent<LTXC::Uxi::FileChangeData>();
        CHECK(stdFileOpened.event == LTXC::Uxi::FileEvent::Opened);
        CHECK(stdFileOpened.fileType == "DATALOG");
        CHECK(stdFileOpened.fileFormat == "STDFV4");
        CHECK(stdFileOpened.specVersion == "STDFv4");
        CHECK(stdFileOpened.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot2_1234567_subLot1_Imm_tsr_1_1_tttfff.std_open");
        CHECK(stdFileOpened.newFilepath == "");

        auto txtFileRenamed = getEvent<LTXC::Uxi::FileChangeData>();
        CHECK(txtFileRenamed.event == LTXC::Uxi::FileEvent::Renamed);
        CHECK(txtFileRenamed.fileType == "UNKNOWN");
        CHECK(txtFileRenamed.fileFormat == "UNKNOWN");
        CHECK(txtFileRenamed.specVersion == "");
        CHECK(txtFileRenamed.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_1234567_subLot1_Imm_tsr_1_1_tttfff.txt");
        CHECK(txtFileRenamed.newFilepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_1234567_subLot1_Imm_tsr_1_1_tttfff.txt.bak.02");

        auto txtFileClosed = getEvent<LTXC::Uxi::FileChangeData>();
        CHECK(txtFileClosed.event == LTXC::Uxi::FileEvent::ClosedAndRenamed);
        CHECK(txtFileClosed.fileType == "DATALOG");
        CHECK(txtFileClosed.fileFormat == "ASCII");
        CHECK(txtFileClosed.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_1234567_subLot1_Imm_tsr_1_1_tttfff.txt_open");
        CHECK(txtFileClosed.newFilepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_1234567_subLot1_Imm_tsr_1_1_tttfff.txt");

        auto stdFileRenamed = getEvent<LTXC::Uxi::FileChangeData>();
        CHECK(stdFileRenamed.event == LTXC::Uxi::FileEvent::Renamed);
        CHECK(stdFileRenamed.fileType == "UNKNOWN");
        CHECK(stdFileRenamed.fileFormat == "UNKNOWN");
        CHECK(stdFileRenamed.specVersion == "");
        CHECK(stdFileRenamed.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot2_1234567_subLot1_Imm_tsr_1_1_tttfff.std");
        CHECK(stdFileRenamed.newFilepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot2_1234567_subLot1_Imm_tsr_1_1_tttfff.std.bak.02");

        auto stdFileClosed = getEvent<LTXC::Uxi::FileChangeData>();
        CHECK(stdFileClosed.event == LTXC::Uxi::FileEvent::ClosedAndRenamed);
        CHECK(stdFileClosed.fileType == "DATALOG");
        CHECK(stdFileClosed.fileFormat == "STDFV4");
        CHECK(stdFileClosed.specVersion == "STDFv4");
        CHECK(stdFileClosed.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot2_1234567_subLot1_Imm_tsr_1_1_tttfff.std_open");
        CHECK(stdFileClosed.newFilepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot2_1234567_subLot1_Imm_tsr_1_1_tttfff.std");
    }

    std::cout << "EVENTS#: " << eventsObj.size() << "\n";
    std::cout << "End   of Test UnitLot - Took " << local_feng(run_time) << "s to run " << num_td << " passes with nothing subscribed." << std::endl << std::endl;

}
// ***************************************************************************** 

/**
 * Test simulated lots comprised of wafers, updating subscriptions and checking events.
 */
TEST(WaferLot)
{
    // Note that TestData events are not tested in this SUT. They are already covered in /vobs/objects/datalog/unit_test/emulate
    // Duplicating the code here would be wasteful as it's already covered there.
    //
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::LotStart, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::RunStart, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::StartOfTest, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::Configuration, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::EndOfTest, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::RunSummary, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::FileChange, *ProgramEventsUtDump::instance()); 
    std::cout << "Start of Test WaferLot" << std::endl;
    int slot = 1, num_wf = 2, num_td = 4;
    //                                                slot, method, format, buf, AppendPinName, UnitAutoscaling, PerSiteSummary, EnableVerbose, EnableScan2007, ASCIISummaryOnly, FailOnlyMode
    std::vector<slot_attr_type> slots { slot_attr_type { slot, "UnisonDatalog", "ASCII", true, true, true, true, false, false, false, false } };
    //                                                                             id, sublot id, phid, enable tsr, num func fails, num scan fails, wafer id
    std::vector<std::pair<std::string, std::string> > filenames = SetupDlog(slots, "7654321", "subLotWaf", "Mix", true, 1, 1, "A20");
    EV_CURTP -> SetNextSerial(1);
    std::cout << "EVENTS#: " << eventsObj.size() << "\n";
    int wfPartialSumm = 1, tdPartialSumm = 0; // partial summary on 2nd wafer, after first touch (0-based)
    vector<vector<UTL::EndOfTestStruct>> EOTs;
    vector<UTL::BinInfoArrayStruct> binInfo;
    vector<UTL::BinCountStruct> Passes;
    vector<UTL::BinCountStruct> Fails; 
    vector<UTL::HWBinInfoArrayStruct> hwBinInfo;
    EOTs.resize(num_wf);
    double run_time = EmulateSubstrateLot(EOTs, binInfo, Passes, Fails, hwBinInfo, false, num_wf, num_td, 1, true, wfPartialSumm, tdPartialSumm, false);
    
    unsigned int unloaded1 = 121;
    {
        {
            auto configuration = getEvent<LTXC::Uxi::ConfigurationData>();
            CHECK(configuration.cellId == "CurrentNode_Xcerra_mil");
            CHECK(configuration.cellName == "");
            CHECK(configuration.cellType == "TEST_CELL");
            CHECK(configuration.cellConfiguration[0].id == "CurrentNode_Xcerra_mil");
            CHECK(configuration.cellConfiguration[0].hostname == "");
            CHECK(configuration.cellConfiguration[0].ipAddress == getIpAddress());//"10.11.12.13");
            CHECK(configuration.cellConfiguration[0].macAddress[0] == getMacAddress());//"10:e7:c6:b8:d7:a5");
            CHECK(configuration.cellConfiguration[0].partNumber == "");
            CHECK(configuration.cellConfiguration[0].idClass == LTXC::Uxi::HwIdClass::Tester);
            CHECK(configuration.cellConfiguration[0].invType == "TesterTypeVal");
            CHECK(configuration.cellConfiguration[0].serialId == "");
            CHECK(configuration.cellConfiguration[1].id == "Mix");
            CHECK(configuration.cellConfiguration[1].hostname == "");
            CHECK(configuration.cellConfiguration[1].ipAddress == "");
//            CHECK(configuration.cellConfiguration[1].macAddress[0] == "");
            CHECK(configuration.cellConfiguration[1].partNumber == "");
            CHECK(configuration.cellConfiguration[1].idClass == LTXC::Uxi::HwIdClass::Handler);
            CHECK(configuration.cellConfiguration[1].invType == "HandlerTypeVal");
            CHECK(configuration.cellConfiguration[1].serialId == "");
            CHECK(configuration.cellConfiguration[2].id == "Sites128");
            CHECK(configuration.cellConfiguration[2].hostname == "");
            CHECK(configuration.cellConfiguration[2].ipAddress == "");
//            CHECK(configuration.cellConfiguration[2].macAddress[0] == "");
            CHECK(configuration.cellConfiguration[2].partNumber == "");
            CHECK(configuration.cellConfiguration[2].idClass == LTXC::Uxi::HwIdClass::DIB);
            CHECK(configuration.cellConfiguration[2].invType == "DibTypeVal");
            CHECK(configuration.cellConfiguration[2].serialId == "");
        }
        {
            auto lotStart = getEvent<LTXC::Uxi::LotStartData>();
            CHECK(lotStart.runType == LTXC::Uxi::RunType::Wafer);
            CHECK(lotStart.lotInfo.lotId == "7654321");
            CHECK(lotStart.lotInfo.lotStatusTest == 'N');
            CHECK(lotStart.lotInfo.testPassName == "WaferTest");
            CHECK(lotStart.lotInfo.productId == "TemsDut");
            CHECK(lotStart.lotInfo.operatorId == "SUT_Ooperator");
            CHECK(lotStart.lotInfo.testFacilityId == "Xcerra");
            CHECK(lotStart.lotInfo.testFloorId == "mil");
            CHECK(lotStart.lotInfo.operationFrequency == "OpFr01");
            CHECK(lotStart.lotInfo.engineeringLotId == "EngLot123");
            CHECK(lotStart.lotInfo.supervisorId == "SupId");
            CHECK(lotStart.lotInfo.testModeCode == 'P');
            CHECK(lotStart.lotInfo.burninTime == 1234);
            CHECK(lotStart.lotInfo.packageType == "QuadP");
            CHECK(lotStart.lotInfo.commandModeCode == "ModeC");
            CHECK(lotStart.lotInfo.testTemperature == "27C");
            CHECK(lotStart.lotInfo.userText == "Emulation unit test");
            CHECK(lotStart.lotInfo.auxDataFile == "DataFile1");
            CHECK(lotStart.lotInfo.productFamilyId == "TEMS_dut");
            CHECK(lotStart.lotInfo.dateCode == "L");
            CHECK(lotStart.lotInfo.fabProcessId == "FID1");
            CHECK(lotStart.lotInfo.testSpecName == "time_specs");
            CHECK(lotStart.lotInfo.testSpecVersion == "Ts7.24");
            CHECK(lotStart.lotInfo.flowId == "FlowNorm");
            CHECK(lotStart.lotInfo.designVersion == "DR7.32");
            CHECK(lotStart.lotInfo.romCode == "204");
        }

        unsigned int waferId = 20;
        unsigned int summaryCounter = 0;

        for(size_t wt = 0; wt < num_wf; ++wt)
        {
            vector<UTL::EndOfTestStruct> wfEOTs = EOTs[wt];
            //variables to keep track of de-activated sites in lot run
            unsigned int false1 = 2;
            unsigned int false2 = 34;
            unsigned int false3 = 66;
            unsigned int false4 = 98;

            {
                auto runStart = getEvent<LTXC::Uxi::RunStartData>();
                CHECK(runStart.runType == LTXC::Uxi::RunType::Wafer);
                CHECK(runStart.substrateType == "Wafer");
                CHECK(runStart.waferDiam == 0.1524);
                CHECK(runStart.dieSizeX == 0.001016);
                CHECK(runStart.dieSizeY == 0.001524);
                CHECK(runStart.xAxisOrientation == LTXC::Uxi::WaferDirection::Left);
                CHECK(runStart.yAxisOrientation == LTXC::Uxi::WaferDirection::Bottom);
                CHECK(runStart.originLocation == "UpperRight");
                CHECK(runStart.referenceDieX == 127);
                CHECK(runStart.referenceDieY == 31);
                CHECK(runStart.substrateId == ("A" + to_string(waferId)));
                CHECK(runStart.frameId == "FID1");
                CHECK(runStart.maskId == "Msk_Id");
                CHECK(runStart.substrateUnits == "Meter");
                CHECK(runStart.numXPoints == 0);
                CHECK(runStart.numYPoints == 0);
            }
            
            unsigned int xCounter = 0;
            for(size_t it = 0; it < num_td; ++it)
            {
                unsigned int arrSize = 0;

                {
                    auto startOfTest = getEvent<LTXC::Uxi::StartOfTestData>();

                    arrSize = startOfTest.isSiteLoaded.size();
                    for(unsigned int i = 1; i < arrSize; ++i)
                    {
                        if (i == unloaded1)
                            CHECK(startOfTest.isSiteLoaded[i] == false);
                        else
                            CHECK(startOfTest.isSiteLoaded[i] == true);
                    }

                    for(unsigned int i = 1; i < arrSize; ++i)
                    {
                        if(i == unloaded1 || (it != 0 && (i == false1 || i == false2 || i == false3 || i == false4)))
                            CHECK(startOfTest.isSiteSelected[i] == false);
                        else 
                            CHECK(startOfTest.isSiteSelected[i] == true);
                    }

                    for(unsigned int i = 1; i < arrSize; ++i)
                    {
                        if(i == unloaded1 || (it != 0 && (i == false1 || i == false2 || i == false3 || i == false4)))
                            CHECK(startOfTest.isSiteActive[i] == false);
                        else 
                            CHECK(startOfTest.isSiteActive[i] == true);
                    }

                    for(unsigned int i = 1; i < arrSize; ++i)
                    {
                        if(i == unloaded1 || (it != 0 && (i == false1 || i == false2 || i == false3 || i == false4)))
                            CHECK(startOfTest.xCoords[i] == -32768);
                        else 
                            CHECK(startOfTest.xCoords[i] == xCounter);
                    }
                    ++xCounter;

                    unsigned int yCounter = 0;
                    for(unsigned int i = 1; i < arrSize; ++i)
                    {
                        if(i == unloaded1 || (it != 0 && (i == false1 || i == false2 || i == false3 || i == false4)))
                            CHECK(startOfTest.yCoords[i] == -32768);
                        else 
                            CHECK(startOfTest.yCoords[i] == yCounter);

                        if (i != unloaded1)
                        ++yCounter;
                    }
                }
                if (wt == 0 && it == 0)
                {
                    auto txtFileOpened = getEvent<LTXC::Uxi::FileChangeData>();
                    CHECK(txtFileOpened.event == LTXC::Uxi::FileEvent::Opened);
                    CHECK(txtFileOpened.fileType == "DATALOG");
                    CHECK(txtFileOpened.fileFormat == "ASCII");
                    CHECK(txtFileOpened.specVersion == "");
                    CHECK(txtFileOpened.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_7654321_subLotWaf_Mix_tsr_1_1_tttfff.txt_open");
                    CHECK(txtFileOpened.newFilepath == "");
                }
                
                {
                    auto endOfTest = getEvent<LTXC::Uxi::EndOfTestData>();

                    UTL::EndOfTestStruct tdEOT = wfEOTs[it];

                    for(unsigned int i = 1; i < arrSize; ++i)
                    {
                        UTL::SITE site = (UTL::SITE)i;
                        if(i == unloaded1 || (it != 0 && (i == false1 || i == false2 || i == false3 || i == false4)))
                        {
                            CHECK(endOfTest.siteResults[i].site == 0);
                            CHECK(endOfTest.siteResults[i].serial == -1);
                            CHECK(endOfTest.siteResults[i].softBin == -1);
                            CHECK(endOfTest.siteResults[i].hardBin == -1);
                            CHECK(endOfTest.siteResults[i].pass == -1);
                        }
                        else {
                            CHECK(endOfTest.siteResults[i].site == 1);
                            CHECK(endOfTest.siteResults[i].serial == tdEOT.SerialNumbers[site]);
                            CHECK(endOfTest.siteResults[i].softBin == tdEOT.SoftwareBinNumbers[site]);
                            CHECK(endOfTest.siteResults[i].hardBin == tdEOT.HardwareBinNumbers[site]);
                            CHECK(endOfTest.siteResults[i].pass == static_cast<int32_t>(tdEOT.Results[site]));
                        }
                    }
                }
                
                if (wt == wfPartialSumm && it == tdPartialSumm)
                {
                    auto runPartialSummary = getEvent<LTXC::Uxi::RunSummaryData>(); // partial summary
                    CHECK(runPartialSummary.isPartialRunSummary == true);

                    UTL::BinInfoArrayStruct localBinInfo = binInfo[summaryCounter];
                    int nsites = 0;
                    const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);

                    for(unsigned int i = 0; i < runPartialSummary.softBinInfo.size(); ++i)
                    {
                        CHECK(runPartialSummary.softBinInfo[i].id == localBinInfo.SWBinNumber[i]);
                        CHECK(runPartialSummary.softBinInfo[i].name == (string)localBinInfo.BinName[i]);
                        CHECK(runPartialSummary.softBinInfo[i].passFail == (localBinInfo.Description[i] == "PASS" ? LTXC::Uxi::BinPassFail::Pass : LTXC::Uxi::BinPassFail::Fail));
                        CHECK(runPartialSummary.softBinInfo[i].totals[0] == localBinInfo.Count[i]);
                        int si = 0; // Site index will not incr over an unloaded site;
                        for (int pesi = 1; pesi < nsites+2; ++pesi) // PE has hidden 'site' 0 that isn't in regular and nsites doesn't account for unloaded1
                        {
                            if (pesi != unloaded1)
                            {
                                CHECK(runPartialSummary.softBinInfo[i].totals[pesi] == localBinInfo.SiteCount[sites[si]][i]); 
                                ++si;
                            }
                            else
                                CHECK(runPartialSummary.softBinInfo[i].totals[pesi] == 0);
                        }
                    }

                    UTL::HWBinInfoArrayStruct localHWBinInfo = hwBinInfo[summaryCounter];
                    for(unsigned int i = 0; i < runPartialSummary.hardBinInfo.size(); ++i)
                    {
                        CHECK(runPartialSummary.hardBinInfo[i].id == localHWBinInfo.BinNumber[i]);
                        CHECK(runPartialSummary.hardBinInfo[i].name == (string)localHWBinInfo.BinName[i]);
                        CHECK(runPartialSummary.hardBinInfo[i].passFail == (localHWBinInfo.Description[i] == "PASS" ? LTXC::Uxi::BinPassFail::Pass : LTXC::Uxi::BinPassFail::Fail));
                        CHECK(runPartialSummary.hardBinInfo[i].totals[0] == localHWBinInfo.Count[i]);
                        int si = 0; // Site index will not incr over an unloaded site;
                        for (int pesi = 1; pesi < nsites+2; ++pesi) // PE has hidden 'site' 0 that isn't in regular and nsites doesn't account for unloaded1
                        {
                            if (pesi != unloaded1)
                            {
                                CHECK(runPartialSummary.hardBinInfo[i].totals[pesi] == localHWBinInfo.SiteCount[sites[si]][i]);
                                ++si;
                            }
                            else
                                CHECK(runPartialSummary.hardBinInfo[i].totals[pesi] == 0);
                        }
                    }

                    for(unsigned int i = 1; i < runPartialSummary.siteSummary.size(); ++i)
                    {
                        CHECK(runPartialSummary.siteSummary[i].siteId == i);
                        CHECK(runPartialSummary.siteSummary[i].partCount == (i==unloaded1?0:1));
                        UTL::SITE site = (UTL::SITE)i;
                        if (i != unloaded1)
                        CHECK(runPartialSummary.siteSummary[i].totalPass == Passes[summaryCounter].SiteCount[site]);
                    }
                    
                    ++summaryCounter;
                }

                //increment untested site counters
                if(it != 0)
                {
                    ++false1;
                    ++false2;
                    ++false3;
                    ++false4;
                    // do not incr unloaded
                }
            }

            ++waferId;
            {
                auto runFinalSummary = getEvent<LTXC::Uxi::RunSummaryData>(); // final summary
                CHECK(runFinalSummary.isPartialRunSummary == false);

                UTL::BinInfoArrayStruct localBinInfo = binInfo[summaryCounter];
                int nsites = 0;
                const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);

                for(unsigned int i = 0; i < runFinalSummary.softBinInfo.size(); ++i)
                {
                    CHECK(runFinalSummary.softBinInfo[i].id == localBinInfo.SWBinNumber[i]);
                    CHECK(runFinalSummary.softBinInfo[i].name == (string)localBinInfo.BinName[i]);
                    CHECK(runFinalSummary.softBinInfo[i].passFail == (localBinInfo.Description[i] == "PASS" ? LTXC::Uxi::BinPassFail::Pass : LTXC::Uxi::BinPassFail::Fail));
                    CHECK(runFinalSummary.softBinInfo[i].totals[0] == localBinInfo.Count[i]);
                    int si = 0; // Site index will not incr over an unloaded site;
                    for (int pesi = 1; pesi < nsites+2; ++pesi) // PE has hidden 'site' 0 that isn't in regular and nsites doesn't account for unloaded1
                    {
                        if (pesi != unloaded1)
                        {
                            CHECK(runFinalSummary.softBinInfo[i].totals[pesi] == localBinInfo.SiteCount[sites[si]][i]);
                            ++si;
                        }
                        else
                            CHECK(runFinalSummary.softBinInfo[i].totals[pesi] == 0);
                    }
                }

                UTL::HWBinInfoArrayStruct localHWBinInfo = hwBinInfo[summaryCounter];
                for(unsigned int i = 0; i < runFinalSummary.hardBinInfo.size(); ++i)
                {
                    CHECK(runFinalSummary.hardBinInfo[i].id == localHWBinInfo.BinNumber[i]);
                    CHECK(runFinalSummary.hardBinInfo[i].name == (string)localHWBinInfo.BinName[i]);
                    CHECK(runFinalSummary.hardBinInfo[i].passFail == (localHWBinInfo.Description[i] == "PASS" ? LTXC::Uxi::BinPassFail::Pass : LTXC::Uxi::BinPassFail::Fail));
                    CHECK(runFinalSummary.hardBinInfo[i].totals[0] == localHWBinInfo.Count[i]);
                    int si = 0; // Site index will not incr over an unloaded site;
                    for (int pesi = 1; pesi < nsites+2; ++pesi) // PE has hidden 'site' 0 that isn't in regular and nsites doesn't account for unloaded1
                    {
                        if (pesi != unloaded1)
                        {
                            CHECK(runFinalSummary.hardBinInfo[i].totals[pesi] == localHWBinInfo.SiteCount[sites[si]][i]);
                            ++si;
                        }
                        else 
                            CHECK(runFinalSummary.hardBinInfo[i].totals[pesi] == 0);
                    }
                }

                for(unsigned int i = 1; i < runFinalSummary.siteSummary.size(); ++i)
                {
                    CHECK(runFinalSummary.siteSummary[i].siteId == i);
                    if (i == unloaded1)
                        CHECK(runFinalSummary.siteSummary[i].partCount == 0);
                    else if((i >= 2 && i <= 4) || (i >= 34 && i <= 36) || (i >= 66 && i <= 68) || (i >= 98 && i <= 100))
                        CHECK(runFinalSummary.siteSummary[i].partCount == (num_td - 1));
                    else
                        CHECK(runFinalSummary.siteSummary[i].partCount == num_td);
                    UTL::SITE site = (UTL::SITE)i;
                    if (i != unloaded1)
                    CHECK(runFinalSummary.siteSummary[i].totalPass == Passes[summaryCounter].SiteCount[site]);
                }

                CHECK(runFinalSummary.totalPartsTested ==  Passes[summaryCounter].Count + Fails[summaryCounter].Count);
                CHECK(runFinalSummary.totalPartsPassed ==  Passes[summaryCounter].Count);

                ++summaryCounter;
            }
            
        }

        {
            auto txtFileClosed = getEvent<LTXC::Uxi::FileChangeData>();
            CHECK(txtFileClosed.event == LTXC::Uxi::FileEvent::ClosedAndRenamed);
            CHECK(txtFileClosed.fileType == "DATALOG");
            CHECK(txtFileClosed.fileFormat == "ASCII");
            CHECK(txtFileClosed.specVersion == "");
            CHECK(txtFileClosed.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_7654321_subLotWaf_Mix_tsr_1_1_tttfff.txt_open");
            CHECK(txtFileClosed.newFilepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_7654321_subLotWaf_Mix_tsr_1_1_tttfff.txt");
        }
    }
    std::cout << "End   of WaferLot - Took " << local_feng(run_time) << "s to run " << num_wf << " wafers each with " << num_td << " passes with events subscribed." << std::endl;
    
    tcsPublisher->unsubscribe(LTXC::Uxi::ProgramEventType::StartOfTest, *ProgramEventsUtDump::instance());
    tcsPublisher->unsubscribe(LTXC::Uxi::ProgramEventType::EndOfTest, *ProgramEventsUtDump::instance());
    tcsPublisher->unsubscribe(LTXC::Uxi::ProgramEventType::Configuration, *ProgramEventsUtDump::instance());
    slot = 1, num_wf = 1, num_td = 1;
    EV_CURTP -> SetNextSerial(1);
    //clear vectors before re-running EmulateSubstrateLot
    clearEOTAndBins(EOTs, binInfo, Passes, Fails, hwBinInfo);
    EOTs.resize(num_wf);
    run_time = EmulateSubstrateLot(EOTs, binInfo, Passes, Fails, hwBinInfo, false, num_wf, num_td, 2, false, -1, -1, false);

    {
        {
            auto lotStart = getEvent<LTXC::Uxi::LotStartData>();

            CHECK(lotStart.runType == LTXC::Uxi::RunType::Wafer);
            CHECK(lotStart.lotInfo.lotId == "7654321");
            CHECK(lotStart.lotInfo.lotStatusTest == 'N');
            CHECK(lotStart.lotInfo.testPassName == "WaferTest");
            CHECK(lotStart.lotInfo.productId == "TemsDut");
            CHECK(lotStart.lotInfo.operatorId == "SUT_Ooperator");
            CHECK(lotStart.lotInfo.testFacilityId == "Xcerra");
            CHECK(lotStart.lotInfo.testFloorId == "mil");
            CHECK(lotStart.lotInfo.operationFrequency == "OpFr01");
            CHECK(lotStart.lotInfo.engineeringLotId == "EngLot123");
            CHECK(lotStart.lotInfo.supervisorId == "SupId");
            CHECK(lotStart.lotInfo.testModeCode == 'P');
            CHECK(lotStart.lotInfo.burninTime == 1234);
            CHECK(lotStart.lotInfo.packageType == "QuadP");
            CHECK(lotStart.lotInfo.commandModeCode == "ModeC");
            CHECK(lotStart.lotInfo.testTemperature == "27C");
            CHECK(lotStart.lotInfo.userText == "Emulation unit test");
            CHECK(lotStart.lotInfo.auxDataFile == "DataFile1");
            CHECK(lotStart.lotInfo.productFamilyId == "TEMS_dut");
            CHECK(lotStart.lotInfo.dateCode == "L");
            CHECK(lotStart.lotInfo.fabProcessId == "FID1");
            CHECK(lotStart.lotInfo.testSpecName == "time_specs");
            CHECK(lotStart.lotInfo.testSpecVersion == "Ts7.24");
            CHECK(lotStart.lotInfo.flowId == "FlowNorm");
            CHECK(lotStart.lotInfo.designVersion == "DR7.32");
            CHECK(lotStart.lotInfo.romCode == "204");
        }
        {
            auto runStart = getEvent<LTXC::Uxi::RunStartData>();
            CHECK(runStart.runType == LTXC::Uxi::RunType::Wafer);
            CHECK(runStart.substrateType == "Wafer");
            CHECK(runStart.waferDiam == 6);
            CHECK(runStart.dieSizeX == 0.04);
            CHECK(runStart.dieSizeY == 0.06);
            CHECK(runStart.xAxisOrientation == LTXC::Uxi::WaferDirection::Right);
            CHECK(runStart.yAxisOrientation == LTXC::Uxi::WaferDirection::Bottom);
            CHECK(runStart.originLocation == "UpperLeft");
            CHECK(runStart.referenceDieX == 127);
            CHECK(runStart.referenceDieY == 31);
            CHECK(runStart.substrateId == ("A22"));
            CHECK(runStart.frameId == "FID1");
            CHECK(runStart.maskId == "Msk_Id");
            CHECK(runStart.substrateUnits == "Inch");
        }
        {
            auto txtFileOpened = getEvent<LTXC::Uxi::FileChangeData>();
            CHECK(txtFileOpened.event == LTXC::Uxi::FileEvent::Opened);
            CHECK(txtFileOpened.fileType == "DATALOG");
            CHECK(txtFileOpened.fileFormat == "ASCII");
            CHECK(txtFileOpened.specVersion == "");
            CHECK(txtFileOpened.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_7654321_subLotWaf_Mix_tsr_1_1_tttfff.txt_open");
            CHECK(txtFileOpened.newFilepath == "");  
        }
        {
            auto runEnd = getEvent<LTXC::Uxi::RunSummaryData>();
            CHECK(runEnd.isPartialRunSummary == false);

            UTL::BinInfoArrayStruct localBinInfo = binInfo[0];
            int nsites = 0;
            const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);

            for(unsigned int i = 0; i < runEnd.softBinInfo.size(); ++i)
            {
                CHECK(runEnd.softBinInfo[i].id == localBinInfo.SWBinNumber[i]);
                CHECK(runEnd.softBinInfo[i].name == (string)localBinInfo.BinName[i]);
                CHECK(runEnd.softBinInfo[i].passFail == (localBinInfo.Description[i] == "PASS" ? LTXC::Uxi::BinPassFail::Pass : LTXC::Uxi::BinPassFail::Fail));
                CHECK(runEnd.softBinInfo[i].totals[0] == localBinInfo.Count[i]);
                int si = 0; // Site index will not incr over an unloaded site;
                for (int pesi = 1; pesi < nsites+2; ++pesi) // PE has hidden 'site' 0 that isn't in regular and nsites doesn't account for unloaded1
                {
                    if (pesi != unloaded1)
                    {
                        CHECK(runEnd.softBinInfo[i].totals[pesi] == localBinInfo.SiteCount[sites[si]][i]);
                        ++si;
                    }
                    else 
                        CHECK(runEnd.softBinInfo[i].totals[pesi] == 0);
                }
            }

            UTL::HWBinInfoArrayStruct localHWBinInfo = hwBinInfo[0];
            for(unsigned int i = 0; i < runEnd.hardBinInfo.size(); ++i)
            {
                CHECK(runEnd.hardBinInfo[i].id == localHWBinInfo.BinNumber[i]);
                CHECK(runEnd.hardBinInfo[i].name == (string)localHWBinInfo.BinName[i]);
                CHECK(runEnd.hardBinInfo[i].passFail == (localHWBinInfo.Description[i] == "PASS" ? LTXC::Uxi::BinPassFail::Pass : LTXC::Uxi::BinPassFail::Fail));
                CHECK(runEnd.hardBinInfo[i].totals[0] == localHWBinInfo.Count[i]);
                int si = 0; // Site index will not incr over an unloaded site;
                for (int pesi = 1; pesi < nsites+2; ++pesi) // PE has hidden 'site' 0 that isn't in regular and nsites doesn't account for unloaded1
                {
                    if (pesi != unloaded1)
                    {
                        CHECK(runEnd.hardBinInfo[i].totals[pesi] == localHWBinInfo.SiteCount[sites[si]][i]);
                        ++si;
                    }
                    else
                        CHECK(runEnd.hardBinInfo[i].totals[pesi] == 0);
                }
            }

            for(unsigned int i = 1; i < runEnd.siteSummary.size(); ++i)
            {
                CHECK(runEnd.siteSummary[i].siteId == i);
                if (i != unloaded1)
                {
                CHECK(runEnd.siteSummary[i].partCount == 1);
                UTL::SITE site = (UTL::SITE)i;
                CHECK(runEnd.siteSummary[i].totalPass == Passes[0].SiteCount[site]);
            }
                else
                {
                    CHECK(runEnd.siteSummary[i].partCount == 0);
                }
            }
        }

        {
            auto txtFileClosed1 = getEvent<LTXC::Uxi::FileChangeData>();
            CHECK(txtFileClosed1.event == LTXC::Uxi::FileEvent::Renamed);
            CHECK(txtFileClosed1.fileType == "UNKNOWN");
            CHECK(txtFileClosed1.fileFormat == "UNKNOWN");
            CHECK(txtFileClosed1.specVersion == "");
            CHECK(txtFileClosed1.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_7654321_subLotWaf_Mix_tsr_1_1_tttfff.txt");
            CHECK(txtFileClosed1.newFilepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_7654321_subLotWaf_Mix_tsr_1_1_tttfff.txt.bak.01");
        }
        {
            auto txtFileClosed2 = getEvent<LTXC::Uxi::FileChangeData>();
            CHECK(txtFileClosed2.event == LTXC::Uxi::FileEvent::ClosedAndRenamed);
            CHECK(txtFileClosed2.fileType == "DATALOG");
            CHECK(txtFileClosed2.fileFormat == "ASCII");
            CHECK(txtFileClosed2.specVersion == "");
            CHECK(txtFileClosed2.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_7654321_subLotWaf_Mix_tsr_1_1_tttfff.txt_open");
            CHECK(txtFileClosed2.newFilepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_7654321_subLotWaf_Mix_tsr_1_1_tttfff.txt");
        }
        
    }
    std::cout << "End   of WaferLot - Took " << local_feng(run_time) << "s to run " << num_wf << " wafers each with " << num_td << " passes with LotStart & RunStart." << std::endl;

    tcsPublisher->unsubscribe(LTXC::Uxi::ProgramEventType::LotStart, *ProgramEventsUtDump::instance());
    tcsPublisher->unsubscribe(LTXC::Uxi::ProgramEventType::RunStart, *ProgramEventsUtDump::instance());
    tcsPublisher->unsubscribe(LTXC::Uxi::ProgramEventType::RunSummary, *ProgramEventsUtDump::instance());
    slot = 1, num_wf = 1, num_td = 1;
    EV_CURTP -> SetNextSerial(1);
    //clear global EOTs before emulating lot
    clearEOTAndBins(EOTs, binInfo, Passes, Fails, hwBinInfo);
    EOTs.resize(num_wf);
    run_time = EmulateSubstrateLot(EOTs, binInfo, Passes, Fails, hwBinInfo, false, num_wf, num_td, 2, false, -1, -1, false);

    {
        auto txtFileOpened = getEvent<LTXC::Uxi::FileChangeData>();
        CHECK(txtFileOpened.event == LTXC::Uxi::FileEvent::Opened);
        CHECK(txtFileOpened.fileType == "DATALOG");
        CHECK(txtFileOpened.fileFormat == "ASCII");
        CHECK(txtFileOpened.specVersion == "");
        CHECK(txtFileOpened.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_7654321_subLotWaf_Mix_tsr_1_1_tttfff.txt_open");
        CHECK(txtFileOpened.newFilepath == "");

        auto txtFileClosed1 = getEvent<LTXC::Uxi::FileChangeData>();
        CHECK(txtFileClosed1.event == LTXC::Uxi::FileEvent::Renamed);
        CHECK(txtFileClosed1.fileType == "UNKNOWN");
        CHECK(txtFileClosed1.fileFormat == "UNKNOWN");
        CHECK(txtFileClosed1.specVersion == "");
        CHECK(txtFileClosed1.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_7654321_subLotWaf_Mix_tsr_1_1_tttfff.txt");
        CHECK(txtFileClosed1.newFilepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_7654321_subLotWaf_Mix_tsr_1_1_tttfff.txt.bak.02");

        auto txtFileClosed2 = getEvent<LTXC::Uxi::FileChangeData>();
        CHECK(txtFileClosed2.event == LTXC::Uxi::FileEvent::ClosedAndRenamed);
        CHECK(txtFileClosed2.fileType == "DATALOG");
        CHECK(txtFileClosed2.fileFormat == "ASCII");
        CHECK(txtFileClosed2.specVersion == "");
        CHECK(txtFileClosed2.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_7654321_subLotWaf_Mix_tsr_1_1_tttfff.txt_open");
        CHECK(txtFileClosed2.newFilepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_7654321_subLotWaf_Mix_tsr_1_1_tttfff.txt");
    }


    std::cout << "EVENTS#: " << eventsObj.size() << "\n";
    std::cout << "End   of WaferLot - Took " << local_feng(run_time) << "s to run " << num_wf << " wafers each with " << num_td << " passes with no subscriptions." << std::endl << std::endl;

    tcsPublisher->unsubscribe(LTXC::Uxi::ProgramEventType::FileChange, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::RunSummary, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::StartOfTest, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::EndOfTest, *ProgramEventsUtDump::instance());
    slot = 1, num_wf = 1, num_td = 1;
    EV_CURTP -> SetNextSerial(1);
    //clear vectors before re-running EmulateSubstrateLot
    clearEOTAndBins(EOTs, binInfo, Passes, Fails, hwBinInfo);
    EOTs.resize(num_wf);
    run_time = EmulateSubstrateLot(EOTs, binInfo, Passes, Fails, hwBinInfo, false, num_wf, num_td, 2, false, -1, -1, true);

    for(size_t it = 0; it < num_td; ++it)
    {
        unsigned int arrSize = 0;
        {
            auto startOfTest = getEvent<LTXC::Uxi::StartOfTestData>();

            arrSize = startOfTest.isSiteLoaded.size();
            for(unsigned int i = 1; i < arrSize; ++i)
                CHECK(startOfTest.isSiteLoaded[i] == (i!=unloaded1));

            for(unsigned int i = 1; i < arrSize; ++i)
                CHECK(startOfTest.isSiteSelected[i] == false);

            for(unsigned int i = 1; i < arrSize; ++i)
                CHECK(startOfTest.isSiteActive[i] == false);

            for(unsigned int i = 1; i < arrSize; ++i)
                    CHECK(startOfTest.yCoords[i] == -32768);
        }

        {
            auto endOfTest = getEvent<LTXC::Uxi::EndOfTestData>();

            for(unsigned int i = 1; i < arrSize; ++i)
            {
                CHECK(endOfTest.siteResults[i].site == 0);
                CHECK(endOfTest.siteResults[i].serial == -1);
                CHECK(endOfTest.siteResults[i].softBin == -1);
                CHECK(endOfTest.siteResults[i].hardBin == -1);
                CHECK(endOfTest.siteResults[i].pass == -1);
            }
        }
    }

    {
        auto runFinalSummary = getEvent<LTXC::Uxi::RunSummaryData>(); // final summary
        CHECK(runFinalSummary.isPartialRunSummary == false);

        UTL::BinInfoArrayStruct localBinInfo = binInfo[0];
        int nsites = 0;
        const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);

        for(unsigned int i = 0; i < runFinalSummary.softBinInfo.size(); ++i)
        {
            CHECK(runFinalSummary.softBinInfo[i].id == localBinInfo.SWBinNumber[i]);
            CHECK(runFinalSummary.softBinInfo[i].name == (string)localBinInfo.BinName[i]);
            CHECK(runFinalSummary.softBinInfo[i].passFail == (localBinInfo.Description[i] == "PASS" ? LTXC::Uxi::BinPassFail::Pass : LTXC::Uxi::BinPassFail::Fail));
            CHECK(runFinalSummary.softBinInfo[i].totals[0] == localBinInfo.Count[i]);
            int si = 0; // Site index will not incr over an unloaded site;
            for (int pesi = 1; pesi < nsites+2; ++pesi) // PE has hidden 'site' 0 that isn't in regular and nsites doesn't account for unloaded1
            {
                if (pesi != unloaded1)
                {
                    CHECK(runFinalSummary.softBinInfo[i].totals[pesi] == localBinInfo.SiteCount[sites[si]][i]);
                    si++;
                }
                else
                    CHECK(runFinalSummary.softBinInfo[i].totals[pesi] == 0);
            }
        }

        UTL::HWBinInfoArrayStruct localHWBinInfo = hwBinInfo[0];
        for(unsigned int i = 0; i < runFinalSummary.hardBinInfo.size(); ++i)
        {
            CHECK(runFinalSummary.hardBinInfo[i].id == localHWBinInfo.BinNumber[i]);
            CHECK(runFinalSummary.hardBinInfo[i].name == (string)localHWBinInfo.BinName[i]);
            CHECK(runFinalSummary.hardBinInfo[i].passFail == (localHWBinInfo.Description[i] == "PASS" ? LTXC::Uxi::BinPassFail::Pass : LTXC::Uxi::BinPassFail::Fail));
            CHECK(runFinalSummary.hardBinInfo[i].totals[0] == localHWBinInfo.Count[i]);
            int si = 0; // Site index will not incr over an unloaded site;
            for (int pesi = 1; pesi < nsites+2; ++pesi) // PE has hidden 'site' 0 that isn't in regular and nsites doesn't account for unloaded1
            {
                if (pesi != unloaded1)
                {
                    CHECK(runFinalSummary.hardBinInfo[i].totals[pesi] == localHWBinInfo.SiteCount[sites[si]][i]);
                    ++si;
                }
                else
                    CHECK(runFinalSummary.hardBinInfo[i].totals[pesi] == 0);
            }
        }

        for(unsigned int i = 1; i < runFinalSummary.siteSummary.size(); ++i)
        {
            CHECK(runFinalSummary.siteSummary[i].siteId == i);
            CHECK(runFinalSummary.siteSummary[i].partCount == 0);
            UTL::SITE site = (UTL::SITE)i;
            if (i != unloaded1)
            CHECK(runFinalSummary.siteSummary[i].totalPass == Passes[0].SiteCount[site]);
        }

        CHECK(runFinalSummary.totalPartsTested ==  Passes[0].Count + Fails[0].Count);
        CHECK(runFinalSummary.totalPartsPassed ==  Passes[0].Count);
    }

    std::cout << "EVENTS#: " << eventsObj.size() << "\n";
    std::cout << "End   of WaferLot - Took " << local_feng(run_time) << "s to run " << num_wf << " wafers each with " << num_td << " passes with TestStart subscription." << std::endl << std::endl;
}
// ***************************************************************************** 


/**
 * Test simulated lot comprised of strips, checking event data. (We checked subscription changes and substrate param changes above, so 1 strip lot should suffice.
 */
TEST(StripLot)
{
    // Note that TestData events are not tested in this SUT. They are already covered in /vobs/objects/datalog/unit_test/emulate
    // Duplicating the code here would be wasteful as it's already covered there.
    //
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::StartOfTest, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::EndOfTest, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::LotStart, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::RunStart, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::RunSummary, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::FileChange, *ProgramEventsUtDump::instance());
    std::cout << "Start of Test StripLot" << std::endl;
    int slot = 1, num_wf = 1, num_td = 2;
    //                                                slot, method, format, buf, AppendPinName, UnitAutoscaling, PerSiteSummary, EnableVerbose, EnableScan2007, ASCIISummaryOnly, FailOnlyMode
    std::vector<slot_attr_type> slots { slot_attr_type { slot, "UnisonDatalog", "ASCII", true, true, true, true, false, false, false, false },
                                        slot_attr_type { slot+1, "UnisonRITdb", "File", false, true, true, true, true, true, false, false } };
    //                                                                             id, sublot id, phid, enable tsr, num func fails, num scan fails, wafer id
    std::vector<std::pair<std::string, std::string> > filenames = SetupDlog(slots, "7654322", "StripLot", "Mix", true, 1, 1, "S20");
    EV_CURTP -> SetNextSerial(1);
    vector<vector<UTL::EndOfTestStruct>> EOTs;
    vector<UTL::BinInfoArrayStruct> binInfo;
    vector<UTL::BinCountStruct> Passes;
    vector<UTL::BinCountStruct> Fails; 
    vector<UTL::HWBinInfoArrayStruct> hwBinInfo;
    EOTs.resize(num_wf);
    double run_time = EmulateSubstrateLot(EOTs, binInfo, Passes, Fails, hwBinInfo, true, num_wf, num_td, 3, true, -1, -1, false);

    {
        {
            auto ritdbFileOpened = getEvent<LTXC::Uxi::FileChangeData>();
            CHECK(ritdbFileOpened.event == LTXC::Uxi::FileEvent::Opened);
            CHECK(ritdbFileOpened.fileType == "DATALOG");
            CHECK(ritdbFileOpened.fileFormat == "RITDB");
            CHECK(ritdbFileOpened.specVersion == "P008");
            CHECK(ritdbFileOpened.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot2_7654322_StripLot_Mix_tsr_1_1_tttttf.ritdb_open");
            CHECK(ritdbFileOpened.newFilepath == "");
        }
        {
            auto lotStart = getEvent<LTXC::Uxi::LotStartData>(); 
            
            CHECK(lotStart.runType == LTXC::Uxi::RunType::Strip);
            CHECK(lotStart.lotInfo.lotId == "7654322");
            CHECK(lotStart.lotInfo.lotStatusTest == 'N');
            CHECK(lotStart.lotInfo.testPassName == "StripTest");
            CHECK(lotStart.lotInfo.productId == "TemsDut");
            CHECK(lotStart.lotInfo.operatorId == "SUT_Ooperator");
            CHECK(lotStart.lotInfo.testFacilityId == "Xcerra");
            CHECK(lotStart.lotInfo.testFloorId == "mil");
            CHECK(lotStart.lotInfo.operationFrequency == "OpFr01");
            CHECK(lotStart.lotInfo.engineeringLotId == "EngLot123");
            CHECK(lotStart.lotInfo.supervisorId == "SupId");
            CHECK(lotStart.lotInfo.testModeCode == 'P');
            CHECK(lotStart.lotInfo.burninTime == 1234);
            CHECK(lotStart.lotInfo.packageType == "QuadP");
            CHECK(lotStart.lotInfo.commandModeCode == "ModeC");
            CHECK(lotStart.lotInfo.testTemperature == "27C");
            CHECK(lotStart.lotInfo.userText == "Emulation unit test");
            CHECK(lotStart.lotInfo.auxDataFile == "DataFile1");
            CHECK(lotStart.lotInfo.productFamilyId == "TEMS_dut");
            CHECK(lotStart.lotInfo.dateCode == "L");
            CHECK(lotStart.lotInfo.fabProcessId == "FID1");
            CHECK(lotStart.lotInfo.testSpecName == "time_specs");
            CHECK(lotStart.lotInfo.testSpecVersion == "Ts7.24");
            CHECK(lotStart.lotInfo.flowId == "FlowNorm");
            CHECK(lotStart.lotInfo.designVersion == "DR7.32");
            CHECK(lotStart.lotInfo.romCode == "204");
        }
        {
            auto runStart = getEvent<LTXC::Uxi::RunStartData>();
            CHECK(runStart.runType == LTXC::Uxi::RunType::Strip);
            CHECK(runStart.substrateType == "Strip");
            CHECK(runStart.dieSizeY == 0.001524);
            CHECK(runStart.dieSizeX == 0.001016);
            CHECK(runStart.xAxisOrientation == LTXC::Uxi::WaferDirection::Left);
            CHECK(runStart.yAxisOrientation == LTXC::Uxi::WaferDirection::Top);
            CHECK(runStart.substrateId == "S20");
            CHECK(runStart.frameId == "FID1");
            CHECK(runStart.numXPoints == 128);
            CHECK(runStart.numYPoints == 32);
            CHECK(runStart.substrateUnits == "Meter");
        }


        //variables to keep track of de-activated sites in lot run
        unsigned int false1 = 2;
        unsigned int false2 = 34;
        unsigned int false3 = 66;
        unsigned int false4 = 98;
        unsigned int unloaded1 = 121;
        unsigned int xCounter = 0;

        for(size_t it = 0; it < num_td; ++it)
        {
            unsigned int arrSize = 0;
            {
                auto startOfTest = getEvent<LTXC::Uxi::StartOfTestData>();

                arrSize = startOfTest.isSiteLoaded.size();
                for(unsigned int i = 1; i < arrSize; ++i)
                {
                    if (i == unloaded1)
                        CHECK(startOfTest.isSiteLoaded[i] == false);
                    else
                        CHECK(startOfTest.isSiteLoaded[i] == true);
                }

                for(unsigned int i = 1; i < arrSize; ++i)
                {
                    if(i == unloaded1 || (it != 0 && (i == false1 || i == false2 || i == false3 || i == false4)))
                        CHECK(startOfTest.isSiteSelected[i] == false);
                    else 
                        CHECK(startOfTest.isSiteSelected[i] == true);
                }

                for(unsigned int i = 1; i < arrSize; ++i)
                {
                    if(i == unloaded1 || (it != 0 && (i == false1 || i == false2 || i == false3 || i == false4)))
                        CHECK(startOfTest.isSiteActive[i] == false);
                    else 
                        CHECK(startOfTest.isSiteActive[i] == true);
                }

                for(unsigned int i = 1; i < arrSize; ++i)
                {
                    if(i == unloaded1 || (it != 0 && (i == false1 || i == false2 || i == false3 || i == false4)))
                        CHECK(startOfTest.xCoords[i] == -32768);
                    else 
                        CHECK(startOfTest.xCoords[i] == xCounter);
                }
                ++xCounter;

                unsigned int yCounter = 0;
                for(unsigned int i = 1; i < arrSize; ++i)
                {
                    if(i == unloaded1 || (it != 0 && (i == false1 || i == false2 || i == false3 || i == false4)))
                        CHECK(startOfTest.yCoords[i] == -32768);
                    else 
                        CHECK(startOfTest.yCoords[i] == yCounter);

                    if (i != unloaded1)
                    ++yCounter;
                }
            }
            if (it == 0)
            {
                auto txtFileOpened = getEvent<LTXC::Uxi::FileChangeData>();
                CHECK(txtFileOpened.event == LTXC::Uxi::FileEvent::Opened);
                CHECK(txtFileOpened.fileType == "DATALOG");
                CHECK(txtFileOpened.fileFormat == "ASCII");
                CHECK(txtFileOpened.specVersion == "");
                CHECK(txtFileOpened.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_7654322_StripLot_Mix_tsr_1_1_tttfff.txt_open");
                CHECK(txtFileOpened.newFilepath == "");
            }
            {
                auto endOfTest = getEvent<LTXC::Uxi::EndOfTestData>();
                vector<UTL::EndOfTestStruct> EOT = EOTs[0];
                
                for(unsigned int i = 1; i < arrSize; ++i)
                {
                    UTL::SITE site = (UTL::SITE)i;
                    if(i == unloaded1 || (it != 0 && (i == false1 || i == false2 || i == false3 || i == false4)))
                    {
                        CHECK(endOfTest.siteResults[i].site == 0);
                        CHECK(endOfTest.siteResults[i].serial == -1);
                        CHECK(endOfTest.siteResults[i].softBin == -1);
                        CHECK(endOfTest.siteResults[i].hardBin == -1);
                        CHECK(endOfTest.siteResults[i].pass == -1);
                    }
                    else {
                        CHECK(endOfTest.siteResults[i].site == 1);
                        CHECK(endOfTest.siteResults[i].serial == EOT[it].SerialNumbers[site]);
                        CHECK(endOfTest.siteResults[i].softBin == EOT[it].SoftwareBinNumbers[site]);
                        CHECK(endOfTest.siteResults[i].hardBin == EOT[it].HardwareBinNumbers[site]);
                        CHECK(endOfTest.siteResults[i].pass == static_cast<int32_t>(EOT[it].Results[site]));
                    }
                }
            }
        }

        {
            auto runEnd = getEvent<LTXC::Uxi::RunSummaryData>();

            CHECK(runEnd.isPartialRunSummary == false);
            UTL::BinInfoArrayStruct localBinInfo = binInfo[0];
            int nsites = 0;
            const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);

            for(unsigned int i = 0; i < runEnd.softBinInfo.size(); ++i)
            {
                CHECK(runEnd.softBinInfo[i].id == localBinInfo.SWBinNumber[i]);
                CHECK(runEnd.softBinInfo[i].name == (string)localBinInfo.BinName[i]);
                CHECK(runEnd.softBinInfo[i].passFail == (localBinInfo.Description[i] == "PASS" ? LTXC::Uxi::BinPassFail::Pass : LTXC::Uxi::BinPassFail::Fail));
                CHECK(runEnd.softBinInfo[i].totals[0] == localBinInfo.Count[i]);
                int si = 0; // Site index will not incr over an unloaded site;
                for (int pesi = 1; pesi < nsites+2; ++pesi) // PE has hidden 'site' 0 that isn't in regular and nsites doesn't account for unloaded1
                {
                    if (pesi != unloaded1)
                    {
                        CHECK(runEnd.softBinInfo[i].totals[pesi] == localBinInfo.SiteCount[sites[si]][i]);
                        ++si;
                    }
                    else
                        CHECK(runEnd.softBinInfo[i].totals[pesi] == 0);
                }
            }
            
            UTL::HWBinInfoArrayStruct localHWBinInfo = hwBinInfo[0];
            for(unsigned int i = 0; i < runEnd.hardBinInfo.size(); ++i)
            {
                CHECK(runEnd.hardBinInfo[i].id == localHWBinInfo.BinNumber[i]);
                CHECK(runEnd.hardBinInfo[i].name == (string)localHWBinInfo.BinName[i]);
                CHECK(runEnd.hardBinInfo[i].passFail == (localHWBinInfo.Description[i] == "PASS" ? LTXC::Uxi::BinPassFail::Pass : LTXC::Uxi::BinPassFail::Fail));
                CHECK(runEnd.hardBinInfo[i].totals[0] == localHWBinInfo.Count[i]);
                int si = 0; // Site index will not incr over an unloaded site;
                for (int pesi = 1; pesi < nsites+2; ++pesi) // PE has hidden 'site' 0 that isn't in regular and nsites doesn't account for unloaded1
                {
                    if (pesi != unloaded1)
                    {
                        CHECK(runEnd.hardBinInfo[i].totals[pesi] == localHWBinInfo.SiteCount[sites[si]][i]);
                        si++;
                    }
                    else
                        CHECK(runEnd.hardBinInfo[i].totals[pesi] == 0);
                }
            }

            for(unsigned int i = 1; i < runEnd.siteSummary.size(); ++i)
            {
                CHECK(runEnd.siteSummary[i].siteId == i);

                if(i == 2 || i == 34 || i == 66 || i == 98)
                    CHECK(runEnd.siteSummary[i].partCount == (num_td - 1));
                else if (i == unloaded1)
                    CHECK(runEnd.siteSummary[i].partCount == 0);
                else
                    CHECK(runEnd.siteSummary[i].partCount == num_td);

                UTL::SITE site = (UTL::SITE)i;
                if (i != unloaded1)
                CHECK(runEnd.siteSummary[i].totalPass == Passes[0].SiteCount[site]);
            }

            CHECK(runEnd.totalPartsTested == Passes[0].Count + Fails[0].Count);
            CHECK(runEnd.totalPartsPassed == Passes[0].Count);
        }
        

        {
        auto stdFileClosed = getEvent<LTXC::Uxi::FileChangeData>();
        CHECK(stdFileClosed.event == LTXC::Uxi::FileEvent::ClosedAndRenamed);
        CHECK(stdFileClosed.fileType == "DATALOG");
        CHECK(stdFileClosed.fileFormat == "ASCII");
        CHECK(stdFileClosed.specVersion == "");
        CHECK(stdFileClosed.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_7654322_StripLot_Mix_tsr_1_1_tttfff.txt_open");
        CHECK(stdFileClosed.newFilepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot1_7654322_StripLot_Mix_tsr_1_1_tttfff.txt");
        }

        {
        auto ritdbFileClosed = getEvent<LTXC::Uxi::FileChangeData>();
        CHECK(ritdbFileClosed.event == LTXC::Uxi::FileEvent::ClosedAndRenamed);
        CHECK(ritdbFileClosed.fileType == "DATALOG");
        CHECK(ritdbFileClosed.fileFormat == "RITDB");
        CHECK(ritdbFileClosed.specVersion == "P008");
        CHECK(ritdbFileClosed.filepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot2_7654322_StripLot_Mix_tsr_1_1_tttttf.ritdb_open");
        CHECK(ritdbFileClosed.newFilepath == "/vobs/ui/uii/unit_test/ProgramEventsSUT/ARCH/dlogfiles/slot2_7654322_StripLot_Mix_tsr_1_1_tttttf.ritdb");
        }
    }
    std::cout << "EVENTS#: " << eventsObj.size() << "\n";
    std::cout << "End   of StripLot - Took " << local_feng(run_time) << "s to run " << num_wf << " strips each with " << num_td << " passes with events subscribed." << std::endl;
    std::cout << "End of Test StripLot" << std::endl << std::endl;;
}

/**
 * Test program unload events
 */
TEST(ProgramUnload)
{
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::TestProgramLoad, *ProgramEventsUtDump::instance());
    tcsPublisher->subscribe(LTXC::Uxi::ProgramEventType::TesterOs, *ProgramEventsUtDump::instance());
    int num_td = 2;

    std::cout << "Start of Test ProgramUnload" << std::endl;
    setNoGo();
    double run_time = EmulateProgramLoadEvent(false, false, true);
    {
        auto data = getEvent<LTXC::Uxi::TestProgramLoadData>();
        CHECK(data.testProgramFile == "../UtProgram/Program/program.una");
        CHECK(data.startEnd == LTXC::Uxi::StartEnd::Start);
        CHECK(data.loadEvent == LTXC::Uxi::LoadEvent::Unload);
        CHECK(data.loadStatus == LTXC::Uxi::LoadStatus::LoadSuccess);
        CHECK(data.jobName == "TemsVerify");
        CHECK(data.jobVersion == "12");
        CHECK(data.testSpecificationName == "time_specs");
        CHECK(data.testSpecificationVersion == "Ts7.24");
    }
    {
        std::unique_lock<std::mutex> lock(mtx);
        messageReceived.wait(lock, []{ return (go); });
    }
    std::cout << "End   of Test ProgramUnload - Took " << local_feng(run_time) << "s to run " << num_td << " passes with events subscribed." << std::endl;
    setNoGo();
    run_time = EmulateProgramLoadEvent(false, false, false);
    {
        auto data = getEvent<LTXC::Uxi::TestProgramLoadData>();
        CHECK(data.testProgramFile == "../UtProgram/Program/program.una");
        CHECK(data.startEnd == LTXC::Uxi::StartEnd::End);
        CHECK(data.loadEvent == LTXC::Uxi::LoadEvent::Unload);
        CHECK(data.loadStatus == LTXC::Uxi::LoadStatus::LoadSuccess);
        CHECK(data.jobName == "");
        CHECK(data.jobVersion == "");
        CHECK(data.testSpecificationName == "");
        CHECK(data.testSpecificationVersion == "");
    }
    {
        std::unique_lock<std::mutex> lock(mtx);
        messageReceived.wait(lock, []{ return (go); });
    }
    CHECK_EQUAL(eventsObj.size(), 0);
    std::cout << "EVENTS#: " << eventsObj.size() << "\n";
    std::cout << "End   of Test ProgramUnload - Took " << local_feng(run_time) << "s to run " << num_td << " passes with events subscribed." << std::endl;
    std::cout << "End of Test ProgramUnload" << std::endl << std::endl;
}


LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP(programName, SetupForTests);

