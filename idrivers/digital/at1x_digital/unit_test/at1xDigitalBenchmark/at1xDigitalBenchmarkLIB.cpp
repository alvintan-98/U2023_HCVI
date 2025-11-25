/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                       *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
 *   writing by LTX-Credence, you have no license to use or exploit this   *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of LTX-Credence.           *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

#include "RunTimeData.hxx"
#include <EVO_SyncReference.hxx>

#include <UnisonDriver.h>
#include <unit_test/LtxUtso.h>
#include <dev/unit_test/UTL_UnitTestUtilities.h>
#include <utl_PinML.h>

#include <testerbus/hwaccess/HWContext.h>
#include <testerbus/manager/TesterBusIf.h>
#include <testerbus/resource/Resource.h>
#include <testerbus/manager/ThreadInfo.h>
#include <XDB/Phoenix/derived/registers/PHX_AT1x.h>

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace Cosmos;
using namespace std;

using namespace PHX_AT1x;
using namespace SEG1;
using namespace CHEZ;

#include <support_lib/at1x/include/at1xUnitTestDebug.h>
#include <unistd.h>
#include <sys/utsname.h>
extern UTL_PROPERTY_MANAGER* viPropertyManager;

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(Init)
{
    static int loopNo = 1;

    if (loopNo == 1)
    {
        time_t tm = time(NULL);
        struct utsname uts;
        uname(&uts);
        char hostName[HOST_NAME_MAX] = "Unknown";
        char userName[LOGIN_NAME_MAX] = "Unknown";
        gethostname(hostName, HOST_NAME_MAX);
        getlogin_r(userName, LOGIN_NAME_MAX);

        printf("Date          = %s", asctime(localtime(&tm)));
        printf("Build         = %s\n", getenv("TARGET_NAME"));
        printf("System        = %s %s\n", uts.sysname, uts.release);
        printf("Host          = %s\n", hostName);
        printf("User          = %s\n", userName);

        BoardInfoStruct boardInfoStruct = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
        printf("Load board    = %04d-%02d %02d %2s %-30s\n", (int) boardInfoStruct.Prefix, (int) boardInfoStruct.PartNumber, (int) boardInfoStruct.Variation, (const char*) boardInfoStruct.Revision, "");  //(const char*) boardInfoStruct.PartName);

        StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
        PinML adapterBoardPins = TestProg.GetActiveAdapterboard().GetPinList();
        cout << endl;

        cout << "Adapter Board = \"" << ActiveAdapterName << "\"" << endl;
        displayPins(adapterBoardPins, DISPLAY_FORMAT_COMMA_SEPARATED);
        cout << endl;

        const char* falseTrue[] = { "false", "true" };
        printf("Simulator      = %s\n", falseTrue[isSim()]);
        printf("\n");
    }

    printf("The following is comma separated spreadsheet.\n");
    printf("################ Benchmark Test Begin ##############################\n");
    printf("\n");

    loopNo++;
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(Initialize)
{
    PrintTestName();

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.WaitForAllDelays();            
                TIME.StartTimer();
                DIGITAL.Initialize(pins);
                time += TIME.StopTimer();
            }
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n");

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(Connect)
{
    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    DIGITAL.Initialize(testPins);
    DIGITAL.SetLoadMode(testPins, DIGITAL_LD_MODE_RCLOAD);
    DIGITAL.SetRlv(testPins, 45.0);
    DIGITAL.SetClv(testPins, 100e-12);    
    {
        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites. for CAN Connect\n");
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");
    
        PinML canpins;
    
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            Sites sites;
            canpins += testPins[pinNo];
            printf("%20d,", canpins.GetNumPins());
    
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                int maxLoops = 32;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();            
                    TIME.StartTimer();
                    DIGITAL.Connect(canpins, DIGITAL_CAN_DCL_TO_DUT);
                    time += TIME.StopTimer();
                    DIGITAL.Disconnect(canpins, DIGITAL_CAN_DCL_TO_DUT);
                }
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }
    {
        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites. for LIN Connect\n");
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");
    
        DIGITAL.SetRlv(testPins, 500.0);
        DIGITAL.SetClv(testPins, 1e-9);    
     
        PinML linpins;    
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            Sites sites;
            linpins += testPins[pinNo];
            printf("%20d,", linpins.GetNumPins());
    
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                int maxLoops = 32;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();            
                    TIME.StartTimer();
                    DIGITAL.Connect(linpins, DIGITAL_LIN_DCL_TO_DUT);
                    time += TIME.StopTimer();
                    DIGITAL.Disconnect(linpins, DIGITAL_LIN_DCL_TO_DUT);
                }
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }    

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(Disconnect)
{
    PrintTestName();

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT);
                TIME.WaitForAllDelays();            
                TIME.StartTimer();
                DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT);
                time += TIME.StopTimer();
            }
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n");

    RunTime.SetActiveSites(savedSites);
}
#endif
////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(SetDriveMode)
{
    PrintTestName();

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;
    DIGITAL.Initialize(testPins);
    {
        printf("Time (ms) vs number of pins and number of sites.\n");
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");
     
        PinML pins;
    
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            Sites sites;
            pins += testPins[pinNo];
            printf("%20d,", pins.GetNumPins());
    
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
    
                DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT);
    
                double time = 0;
                int maxLoops = 32;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();            
                    TIME.StartTimer();
                    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON);
                    time += TIME.StopTimer();
                }
                DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }
    
    RunTime.SetActiveSites(savedSites);
}
#endif
////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(SetLoadMode)
{
    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;
    DIGITAL.Initialize(testPins);
    int maxLoops = 32;

    vector<pair<DIGITAL_LOAD_MODE, std::string>> loadModes = { { DIGITAL_LD_MODE_OFF, "DIGITAL_LD_MODE_OFF"  }, 
                                                               { DIGITAL_LD_MODE_RLOAD, "DIGITAL_LD_MODE_RLOAD" },
                                                               { DIGITAL_LD_MODE_CLOAD, "DIGITAL_LD_MODE_CLOAD" },
                                                               { DIGITAL_LD_MODE_RCLOAD, "DIGITAL_LD_MODE_RCLOAD" }
                                                             };
    for (vector<pair<DIGITAL_LOAD_MODE, std::string>>::const_iterator it = loadModes.begin(); it != loadModes.end(); ++it)
    {
        DIGITAL_LOAD_MODE loadMode = it->first;
        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites.  LOADMODE = %s. Not Connect, update cache only\n", it->second.c_str());
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");
     
        PinML pins;
    
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            Sites sites;
            pins += testPins[pinNo];
            printf("%20d,", pins.GetNumPins());
    
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DIGITAL.SetRlv(pins, 45.0);
                DIGITAL.SetClv(pins, 100e-12);        
                double time = 0;
    
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();            
                    TIME.StartTimer();
                    DIGITAL.SetLoadMode(pins, loadMode);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }
    
    for (vector<pair<DIGITAL_LOAD_MODE, std::string>>::const_iterator it = loadModes.begin(); it != loadModes.end(); ++it)
    {
        DIGITAL_LOAD_MODE loadMode = it->first;
        PrintTestName();        
        printf("Time (ms) vs number of pins and number of sites.  LOADMODE = %s.  Pins are CAN Connected\n", it->second.c_str());
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");    
        PinML pins;
    
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            Sites sites;
            pins += testPins[pinNo];
            printf("%20d,", pins.GetNumPins());
    
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DIGITAL.SetRlv(pins, 45.0);
                DIGITAL.SetClv(pins, 100e-12);            
                DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT);
    
                double time = 0;
    
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();            
                    TIME.StartTimer();
                    DIGITAL.SetLoadMode(pins, loadMode);
                    time += TIME.StopTimer();
                }
                DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }
        
    RunTime.SetActiveSites(savedSites);
}
#endif
////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(SetRlv)
{
    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;
    DIGITAL.Initialize(testPins);
    DIGITAL.SetLoadMode(testPins, DIGITAL_LD_MODE_RCLOAD);
    DIGITAL.SetClv(testPins, 100e-12);   
    DIGITAL.SetRlv(testPins, 60.0); 


    vector<double> CanRLoad = { 45.0, 60.0 };
    for (vector<double>::iterator it = CanRLoad.begin(); it != CanRLoad.end(); it++)
    {
        PrintTestName();

        double rlv = *it;
        printf("Time (ms) vs number of pins and number of sites for CAN RLOAD =%f.\n", rlv);
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");
            
 
        PinML pins;
    
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            Sites sites;
            pins += testPins[pinNo];
            printf("%20d,", pins.GetNumPins());
    
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
    
                DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT);
    
                double time = 0;
                int maxLoops = 32;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();            
                    TIME.StartTimer();
                    DIGITAL.SetRlv(pins, rlv);
                    time += TIME.StopTimer();
                }
                DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }
 
    DIGITAL.SetClv(testPins, 1e-9);    
    DIGITAL.SetRlv(testPins, 1000.0); 
    vector<double> LinRLoad = { 500.0, 1000.0 };

    for (vector<double>::iterator it = LinRLoad.begin(); it != LinRLoad.end(); it++)
    {
        double rlv = *it;
        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites for LIN RLOAD = %f Ohm.\n", rlv);
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");
        

        PinML pins;
   
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            Sites sites;
            pins += testPins[pinNo];
            printf("%20d,", pins.GetNumPins());

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
    
                DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT);
    
                double time = 0;
                int maxLoops = 32;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();            
                    TIME.StartTimer();
                    DIGITAL.SetRlv(pins, rlv);
                    time += TIME.StopTimer();
                }
                DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(SetClv)
{

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;
    DIGITAL.Initialize(testPins);
    DIGITAL.SetLoadMode(testPins, DIGITAL_LD_MODE_RCLOAD);
    DIGITAL.SetRlv(testPins, 45.0);    
    DIGITAL.SetClv(testPins, 100e-12);   

    {
        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites for CAN CLOAD = 100pF.\n");
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");

        PinML pins;
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            Sites sites;
            pins += testPins[pinNo];
            printf("%20d,", pins.GetNumPins());

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);

                DIGITAL.Connect(pins, DIGITAL_CAN_DCL_TO_DUT);

                double time = 0;
                int maxLoops = 32;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();
                    TIME.StartTimer();
                    DIGITAL.SetClv(pins, 100e-12);
                    time += TIME.StopTimer();
                }
                DIGITAL.Disconnect(pins, DIGITAL_CAN_DCL_TO_DUT);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    vector<double> LinCLoad = { 1e-9, 10e-9 };
    DIGITAL.SetRlv(testPins, 1000.0);    
    DIGITAL.SetClv(testPins, 10e-9);   

    for (vector<double>::iterator it = LinCLoad.begin(); it != LinCLoad.end(); ++it)
    {
        double clv = *it;
        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites for LIN CLOAD = %fnF.\n", clv * 1e9);
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");
        PinML pins;
   
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            Sites sites;
            pins += testPins[pinNo];
            printf("%20d,", pins.GetNumPins());

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
    
                DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT);
    
                double time = 0;
                int maxLoops = 32;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();            
                    TIME.StartTimer();
                    DIGITAL.SetClv(pins, clv);
                    time += TIME.StopTimer();
                }
                DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(SetVihVil)
{
    PrintTestName();

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);

            DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT);
            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                FloatM1D results;
                TIME.WaitForAllDelays();            
                TIME.StartTimer();
                DIGITAL.SetVihVil(pins, 4.0, 1.0);
                time += TIME.StopTimer();
            }
            DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT);
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n");

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(SetVih)
{
    PrintTestName();

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);

            DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT);
            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                FloatM1D results;
                TIME.WaitForAllDelays();            
                TIME.StartTimer();
                DIGITAL.SetVih(pins, 4.0);
                time += TIME.StopTimer();
            }
            DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT);
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n");

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(SetVil)
{
    PrintTestName();

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);

            DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT);
            int maxLoops = 32;
            double time = 0;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                FloatM1D results;
                TIME.WaitForAllDelays();            
                TIME.StartTimer();
                DIGITAL.SetVil(pins, 1.0);
                time += TIME.StopTimer();
            }
            DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT);
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n");

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(SetVohVol)
{
    PrintTestName();

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);

            DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT);
            int maxLoops = 32;
            double time = 0;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                FloatM1D results;
                TIME.WaitForAllDelays();            
                TIME.StartTimer();
                DIGITAL.SetVohVol(pins, 4.0, 1.0);
                time += TIME.StopTimer();
            }
            DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT);
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n");

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(SetVol)
{
    PrintTestName();

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);

            DIGITAL.Connect(pins, DIGITAL_LIN_DCL_TO_DUT);
            int maxLoops = 32;
            double time = 0;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                FloatM1D results;
                TIME.WaitForAllDelays();            
                TIME.StartTimer();
                DIGITAL.SetVol(pins, 1.0);
                time += TIME.StopTimer();
            }
            DIGITAL.Disconnect(pins, DIGITAL_LIN_DCL_TO_DUT);
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n");

    RunTime.SetActiveSites(savedSites);
}
#endif

TEST(End)
{
    printf("################ Benchmark Test End  ###############################\n");
}
