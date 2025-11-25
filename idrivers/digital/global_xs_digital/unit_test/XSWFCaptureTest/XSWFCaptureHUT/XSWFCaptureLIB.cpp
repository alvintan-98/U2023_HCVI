//#include "Unison.h"
// Test all XS Waveform compile APIs to also test XS Waveform compile support.

#define TPA 1
#undef TPA

#include "unit_test/LtxUtso.h"
#include "dev/UTLDigitalSupport.h"
#include "digital/global_xs_digital/XS_WFCaptureSupport.h"
#include "digital/global_xs_digital/xs_digital.h"

int tr_sw_test_program = 1; /* indicates to sur_main that this is a test program. */
#include "WFCapture.hxx"
#include <map>
#include "XSWFCaptureLIB.h"

using namespace LTXC;
using namespace std;
const bool debugXSCaptureDriver = true;


const double driveOffset = -2e-9;

const double XSSamplerResolution = 5e-9;
const double dataRatio1Period = 100e-9;
const double dataRatio2Period = 50e-9;
const double loresPeriod = 50e-6;

const bool writeSimulatedData = false; // set to true to generate the simulated data files

namespace
{

UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
UTL_PROPERTY_MANAGER *pMan(0);

const char tab[] = "  ";

#if DEBUG
////////////////////////////////////////////////////////////////////////////////
static void printPinML(PinML pinML, Sites sites = LoadedSites)
{
    printf("%6s%6s", "No", "Name");
    for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE site = *siteItr;
        printf("%24s_%-3d", "SITE", site);
    }

    printf("\n");
    printf("%6s%6s", "--", "----");
    for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE site = *siteItr;
        printf("%24s-%-3s", "------", "---");
    }
    printf("\n");

    uint32_t numPins = pinML.GetNumPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pinML);

    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
    {
        stringstream s;
        PinM pinM = pinML[pinNo];

        if (pinM.ValidPin())
        {
            s << pinM.GetName();

            printf("%6d%6s", pinNo, s.str().c_str());

            for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE site = *siteItr;
                stringstream s;
                s << pinM.GetChannelName(site);
                const utl_PinSRec& pinSrec = iPins.GetPinRec(site, pinNo);

                int pinHwType = pinSrec.GetHardwareType();

                //    colons = s.str().find("Slot");
                if (s.str().size() > 0)
                    printf("%20s, ", s.str().c_str());
                else
                    printf("%20s  ", "Null Pin");
                if (s.str().size() > 0)
                    printf("%6s", UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetResourceManager()->GetHardwareTypeName(pinHwType));
                else
                    printf("%6s", "");
            }
            printf("\n");
        }
    }
}
#endif

#undef  BREAKPOINT
#define BREAKPOINT(name)  Breakpoint(__FILE__,__LINE__,__CLASS_NAME__.c_str(),(name), 0)

//
// input pair in the form { key, value }
template<class T, class U>
std::istream& operator>>(std::istream& input, pair<T, U>& data)
{
    input.ignore(256, '{');
    input >> data.first;
    input.ignore(256, ',');
    input >> data.second;
    input.ignore(256, '}');
    return (input);
}

//
// output pair in the form { key, value }
template<class T, class U>
std::ostream& operator<<(std::ostream& out, const pair<T, U>& data)
{
    out << "{" << data.first << "," << data.second << "}";
    return (out);
}

//
// output map in the form [len] = { pair, pair, }
template<class T, class U>
std::istream& operator>>(std::istream& input, map<T, U>& data)
{
    data.clear();
    // look for the open brace
    int len = -1;
    input.ignore(256, '[');
    input >> len;
    input.ignore(256, ']');
    input.ignore(256, '=');
    input.ignore(256, '{');

    // read data out of the buffer into the vector
    while (!input.eof() && !input.fail())
    {
        pair<T, U> value;
        input >> value;
        data.insert(value);

        // discard the trailing comma / spaces
        input.ignore(256, ',');

        // close brace indicates that we are at the end of the vector
        if (input.peek() == '}')
        {
            input.get();
            break;
        }
    }
    return (input);
}

//
// output map in the form:
//  [len] =
//  { pair, pair, }
template<class T, class U>
std::ostream& operator<<(std::ostream& out, const map<T, U>& data)
{
    int dataSize = data.size();
    out << "[" << dataSize << "] = " << endl << "{"; // endl is in there to break up the line
    for (typename map<T, U>::const_iterator dataIter = data.begin(); dataIter != data.end(); dataIter++)
        out << *dataIter << ",";
    out << "}";
    return (out);
}

//
// output vector in the form:
//  [len] =
//  { data, data, data, }
template<class T>
std::ostream& operator<<(std::ostream& out, const vector<T>& data)
{
    int lineCounter = 0;
    int dataSize = data.size();
    out << "[" << dataSize << "] = " << endl << "{"; // endl is in there to break up the line
    for (typename vector<T>::const_iterator dataIter = data.begin(); dataIter != data.end(); dataIter++)
    {
        // break up long lines
        if (++lineCounter > 100)
        {
            out << endl;
            lineCounter = 0;
        }
        out << *dataIter << ",";
    }
    out << "}";
    return (out);
}

//
// input vector in the form [len] = { data, data, data, }
template<class T>
std::istream& operator>>(std::istream& input, vector<T>& data)
{
    data.clear();
    // look for the open brace
    int len = -1;
    input.ignore(256, '[');
    input >> len;
    input.ignore(256, ']');
    input.ignore(256, '=');
    input.ignore(256, '{');

    // read data out of the buffer into the vector
    while (!input.eof() && !input.fail())
    {
        T value;
        input >> value;
        data.push_back(value);

        // discard the trailing comma / spaces
        input.ignore(256, ',');

        // close brace indicates that we are at the end of the vector
        if (input.peek() == '}')
        {
            input.get();
            break;
        }
    }
    return (input);
}

////////////////////////////////////////////////////////////////////////////////
// Get utl_HWAttr for GX1 instrument that supports pattern triggering
static utl_HWAttr& getFX12SVHwAttr()
{
    static utl_HWAttr hwAttr;
    if (hwAttr.GetNumHWTypes() == 0)
    {
        hwAttr.Add(XS_DIGITAL_DRIVER::GetFX1HWType());
        hwAttr.Add(XS_DIGITAL_DRIVER::GetFX2HWType());
        hwAttr.Add(XS_DIGITAL_DRIVER::GetFXHSHWType());
        hwAttr.Add(XS_DIGITAL_DRIVER::GetFXHVHWType());
        hwAttr.DisableInvalidPins();
    }
    return hwAttr;
}

////////////////////////////////////////////////////////////////////////////////
// Get utl_HWAttr for GX1 instrument that supports pattern triggering
static utl_HWAttr& getFX_2SVHwAttr()
{
    static utl_HWAttr hwAttr;
    if (hwAttr.GetNumHWTypes() == 0)
    {
        hwAttr.Add(XS_DIGITAL_DRIVER::GetFX2HWType());
        hwAttr.Add(XS_DIGITAL_DRIVER::GetFXHSHWType());
        hwAttr.DisableInvalidPins();
    }
    return hwAttr;
}


#if 0 // this is used in TrilevelExecLowRes, which is currently disabled
////////////////////////////////////////////////////////////////////////////////
// Get utl_HWAttr for GX1 instrument that supports pattern triggering
static utl_HWAttr& getFX_2__HwAttr()
{
    static utl_HWAttr hwAttr;
    if (hwAttr.GetNumHWTypes() == 0)
        hwAttr.Add(XS_DIGITAL_DRIVER::GetFX2HWType());
    return hwAttr;
}
#endif


}

////////////////////////////////////////////////////////////////////////////////
// This must be the first test
TEST (LoadBoardCheck)
{
    UT_LoadBoardInfo(); // print installed load board
}

////////////////////////////////////////////////////////////////////////////////
// This test needs to be the second test
TEST(Initialize)
{
    static bool DBDone = false;

    static int dig_slots[] = { 13, 14, 15, 16, 18, 19, 20, 21, 45, 46, 47, 48, 50, 51, 52, 53,
                               77,
                               78, 79, 80, 82, 83, 84, 85, 109, 110, 111, 112, 114, 115, 116, 117 };
    if (DBDone == false)
    {
        BoolS slot_valid;
        StringS DB = "Site1_____";
        for (int ii = 0; ii < sizeof(dig_slots) / sizeof(dig_slots[0]); ii++)
        {
            BoardInfoStruct bd = SYS.TesterBoardInfo(TESTHEAD_CRATE, dig_slots[ii], slot_valid);
            if (slot_valid == true)
            {
                if (bd.PartName == "TH_PECFX")
                    DB[6] = '1';
                else if (bd.PartName == "TH_PECFX2")
                    DB[7] = '2';
                else if (bd.PartName == "TH_PECHV")
                    DB[8] = 'V';
                else if (bd.PartName == "TH_PECHS")
                    DB[9] = 'S';
            }
        }
        Adapterboard AB(DB);
        if (AB.Valid())
        {
            BaseSymbol *symb = TR_FindSymbol((const char *) DB);
            if (symb != NULL)
            {
                EV_CURTP->SetActiveLoadboard(symb);
                std::cout << "Setting Adapterboard to " << DB << std::endl;
                DBDone = true;
            }
        }
    }
    CHECK(DBDone == true);

    PinML pins("PinFilter");
    DLOG.Functional(pins, TM_PASS, UTL_VOID, "Pass", UTL_VOID, 10, ER_FAIL);

#if DEBUG
    if (IntS("Verbose") >= 2 || isSim())
    {
        StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
        cout << endl;
        cout << "Adapter Board = \"" << ActiveAdapterName << "\"" << endl;
        cout << "Num Sites     = " << LoadedSites.GetNumSites() << endl;
        cout << "Num Pins      = " << PinML("AllPins").GetNumPins() << endl;
        if (1) //QQQ
        {
            printf("\n");
            printf("%s%s", tab, "Pins\n");
            printPinML("AllPins");
        }
        cout << endl;
    }
#endif
}

//
// Trilevel Exec
TEST(TrilevelExec)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Setup1", "diag_levels", "TestsDataRatio1");
        CHECK_ABORT_FAIL(setupObjects.Valid());

        DIGITAL.Disconnect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

        DIGITAL.ExecutePattern("PatCPM");
        BREAKPOINT("AfterBurst");

        EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecXS", EV_WFCAPTURE)));
        CHECK_ABORT_FAIL(wfc);

        // result datalog is normally created by the tool
        EVW_WFDataLog *wfd = new (BASE_SHMINFO) EVW_WFDataLog();
        CHECK_ABORT_FAIL(wfd != NULL);

        wfc->SetResultDatalog(wfd);


        EV_Pgid capturePins = wfc->GetWFCapturePins();
        utl_IPinML captureIPins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid((int) capturePins));

        ////////////////////////////////////////////////////////////////////////
        // start on count 1
        {
            int captureStartCycle = 1;
            int captureEndCycle = 100000;
            cout << "Start on count = " << captureStartCycle << endl;
            //

            wfc->SetStart("1");
            wfc->SetResponseEnable(0, TRUE);
            wfc->Execute(); // execute the capture

            // NOW CHECK THE RESULTS
            captureIPins.SetFilter(getFX12SVHwAttr());

            for (utl_IPinMLIter it = captureIPins.Begin(); !it.End(); ++it)
            {

                const utl_PinSRec& pinSrec = *it;

                if (pinSrec.Valid())
                {

                    int pgid = pinSrec.GetPgid();

                    cout << "  Validating capture on " << pinSrec.GetPinName() << " ("
                         << UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()) << ", "
                         << pinSrec.GetBoardSlot() << ", "
                         << pinSrec.GetBoardChannel() << ") ..."
                         << endl;

                    if (!isSim())
                    {
                        const double accuracy = max ((double) FloatS("Accuracy"), wfc->GetCacheGlobal().GetResolution()*2);
                        EVW_WFStreamHdl actualHandle = wfd->GetStream(pgid, EVW_WFCResponse);
                        EVW_WFStreamHdl expectHandle = wfd->GetStream(pgid, EVW_WFCDrive);
                        CHECK_ABORT_FAIL(actualHandle != WF_NULL_STREAM_HDL);
                        CHECK_ABORT_FAIL(expectHandle != WF_NULL_STREAM_HDL);
                        CHECK(wfd->CompareStreams (expectHandle, actualHandle, driveOffset, accuracy));
                    }

                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // start on count 6
        {
            int captureStartCycle = 6;
            cout << "Start on count = " << captureStartCycle << endl;

            wfc->SetStart("6");
            wfc->Execute(); // execute the capture

            for (utl_IPinMLIter it = captureIPins.Begin(); !it.End(); ++it)
            {
                const utl_PinSRec& pinSrec = *it;

                if (pinSrec.Valid())
                {
                    int pgid = pinSrec.GetPgid();

                    cout << "  Validating capture on " << pinSrec.GetPinName() << " ("
                         << UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()) << ", "
                         << pinSrec.GetBoardSlot() << ", "
                         << pinSrec.GetBoardChannel() << ") ..."
                         << endl;

                    if (!isSim())
                    {
                        const double accuracy = max ((double) FloatS("Accuracy"), wfc->GetCacheGlobal().GetResolution()*2);
                        EVW_WFStreamHdl actualHandle = wfd->GetStream(pgid, EVW_WFCResponse);
                        EVW_WFStreamHdl expectHandle = wfd->GetStream(pgid, EVW_WFCDrive);
                        CHECK_ABORT_FAIL(actualHandle != WF_NULL_STREAM_HDL);
                        CHECK_ABORT_FAIL(expectHandle != WF_NULL_STREAM_HDL);
                        CHECK(wfd->CompareStreams (expectHandle, actualHandle, driveOffset, accuracy));
                    }
                }
            }
        }
        // clean up the allocated datalog object
        wfc->SetResultDatalog(NULL);
        delete wfd;
    }
}

//
// Trilevel Exec
TEST(TrilevelExecDataRatio2)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {

        UnitTestSetupObjects setupObjects("SetupDataRatio2", "diag_levels", "TestsDataRatio2");
        CHECK_ABORT_FAIL(setupObjects.Valid());
        DIGITAL.Disconnect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

        DIGITAL.ExecutePattern("PatCPMDataRatio2");
        {
            BREAKPOINT("AfterBurst");
        }

        EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecXS", EV_WFCAPTURE)));
        CHECK_ABORT_FAIL(wfc);

        // result datalog is normally created by the tool
        EVW_WFDataLog *wfd = new (BASE_SHMINFO) EVW_WFDataLog();
        CHECK_ABORT_FAIL(wfd != NULL);

        wfc->SetResultDatalog(wfd);

        EV_Pgid capturePins = wfc->GetWFCapturePins();
        utl_IPinML captureIPins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid((int) capturePins));

        ////////////////////////////////////////////////////////////////////////
        // start on count 1
        {
            int captureStartCycle = 1;
            cout << "Start on count = " << captureStartCycle << endl;

            wfc->SetStart("1");
            wfc->SetResponseEnable(0, TRUE);
            wfc->Execute(); // execute the capture

            // NOW CHECK THE RESULTS
            double dataEdge = dataRatio2Period * .2;
            double returnEdge = dataRatio2Period * .6;

            // NOW CHECK THE RESULTS
            captureIPins.SetFilter(getFX12SVHwAttr());

            for (utl_IPinMLIter it = captureIPins.Begin(); !it.End(); ++it)
            {
                const utl_PinSRec& pinSrec = *it;

                if (pinSrec.Valid())
                {
                    int pgid = pinSrec.GetPgid();

                    cout << "  Validating capture on " << pinSrec.GetPinName() << " ("
                         << UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()) << ", "
                         << pinSrec.GetBoardSlot() << ", "
                         << pinSrec.GetBoardChannel() << ") ..."
                         << endl;

                    if (!isSim())
                    {
                        const double accuracy = max ((double) FloatS("Accuracy"), wfc->GetCacheGlobal().GetResolution()*2);
                        EVW_WFStreamHdl actualHandle = wfd->GetStream(pgid, EVW_WFCResponse);
                        EVW_WFStreamHdl expectHandle = wfd->GetStream(pgid, EVW_WFCDrive);
                        CHECK_ABORT_FAIL(actualHandle != WF_NULL_STREAM_HDL);
                        CHECK_ABORT_FAIL(expectHandle != WF_NULL_STREAM_HDL);
                        CHECK(wfd->CompareStreams (expectHandle, actualHandle, driveOffset, accuracy));
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // start on count 7
        {
            int captureStartCycle = 7;
            cout << "Start on count = " << captureStartCycle << endl;

            wfc->SetStart("7");
            wfc->Execute(); // execute the capture

            double dataEdge = dataRatio2Period * .2;
            double returnEdge = dataRatio2Period * .6;

            for (utl_IPinMLIter it = captureIPins.Begin(); !it.End(); ++it)
            {
                const utl_PinSRec& pinSrec = *it;

                if (pinSrec.Valid())
                {
                    int pgid = pinSrec.GetPgid();

                    cout << "  Validating capture on " << pinSrec.GetPinName() << " ("
                         << UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()) << ", "
                         << pinSrec.GetBoardSlot() << ", "
                         << pinSrec.GetBoardChannel() << ") ..."
                         << endl;

                    if (!isSim())
                    {
                        const double accuracy = max ((double) FloatS("Accuracy"), wfc->GetCacheGlobal().GetResolution()*2);
                        EVW_WFStreamHdl actualHandle = wfd->GetStream(pgid, EVW_WFCResponse);
                        EVW_WFStreamHdl expectHandle = wfd->GetStream(pgid, EVW_WFCDrive);
                        CHECK_ABORT_FAIL(actualHandle != WF_NULL_STREAM_HDL);
                        CHECK_ABORT_FAIL(expectHandle != WF_NULL_STREAM_HDL);
                        CHECK(wfd->CompareStreams (expectHandle, actualHandle, driveOffset, accuracy));
                    }
                }
            }
        }

        // clean up the allocated datalog object
        wfc->SetResultDatalog(NULL);
        delete wfd;
    }
}

//
// Trilevel Exec
TEST(TrilevelExecLong)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Setup1", "diag_levels", "TestsDataRatio1");
        CHECK_ABORT_FAIL(setupObjects.Valid());
        DIGITAL.Disconnect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

        DIGITAL.ExecutePattern("PatCPMLong");
        {
            BREAKPOINT("AfterBurst");
        }

        EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecXS_Long", EV_WFCAPTURE)));
        CHECK_ABORT_FAIL(wfc);

        // result datalog is normally created by the tool
        EVW_WFDataLog *wfd = new (BASE_SHMINFO) EVW_WFDataLog();
        CHECK_ABORT_FAIL(wfd != NULL);
        wfc->SetResultDatalog(wfd);

        EV_Pgid capturePins = wfc->GetWFCapturePins();
        utl_IPinML captureIPins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid((int) capturePins));


        ////////////////////////////////////////////////////////////////////////
        // start on count 1
        {

            int captureStartCycle = 1;
            cout << "Start on count = " << captureStartCycle << endl;

            wfc->SetStart("1");
            wfc->SetResponseEnable(0, TRUE);
            wfc->Execute(); // execute the capture

            // NOW CHECK THE RESULTS

            captureIPins.SetFilter(getFX12SVHwAttr());

            for (utl_IPinMLIter it = captureIPins.Begin(); !it.End(); ++it)
            {

                const utl_PinSRec& pinSrec = *it;

                if (pinSrec.Valid())
                {

                    int pgid = pinSrec.GetPgid();

                    cout << "  Validating capture on " << pinSrec.GetPinName() << " ("
                         << UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()) << ", "
                         << pinSrec.GetBoardSlot() << ", "
                         << pinSrec.GetBoardChannel() << ") ..."
                         << endl;

                    if (!isSim())
                    {
                        const double accuracy = max ((double) FloatS("Accuracy"), wfc->GetCacheGlobal().GetResolution()*2);
                        EVW_WFStreamHdl actualHandle = wfd->GetStream(pgid, EVW_WFCResponse);
                        EVW_WFStreamHdl expectHandle = wfd->GetStream(pgid, EVW_WFCDrive);
                        CHECK_ABORT_FAIL(actualHandle != WF_NULL_STREAM_HDL);
                        CHECK_ABORT_FAIL(expectHandle != WF_NULL_STREAM_HDL);
                        CHECK(wfd->CompareStreams (expectHandle, actualHandle, driveOffset, accuracy));
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // start on count 6
        {
            int captureStartCycle = 6;
            cout << "Start on count = " << captureStartCycle << endl;

            wfc->SetStart("6");
            wfc->Execute(); // execute the capture

            for (utl_IPinMLIter it = captureIPins.Begin(); !it.End(); ++it)
            {

                const utl_PinSRec& pinSrec = *it;

                if (pinSrec.Valid())
                {

                    int pgid = pinSrec.GetPgid();

                    cout << "  Validating capture on " << pinSrec.GetPinName() << " ("
                         << UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()) << ", "
                         << pinSrec.GetBoardSlot() << ", "
                         << pinSrec.GetBoardChannel() << ") ..."
                         << endl;

                    if (!isSim())
                    {
                        const double accuracy = max ((double) FloatS("Accuracy"), wfc->GetCacheGlobal().GetResolution()*2);
                        EVW_WFStreamHdl actualHandle = wfd->GetStream(pgid, EVW_WFCResponse);
                        EVW_WFStreamHdl expectHandle = wfd->GetStream(pgid, EVW_WFCDrive);
                        CHECK_ABORT_FAIL(actualHandle != WF_NULL_STREAM_HDL);
                        CHECK_ABORT_FAIL(expectHandle != WF_NULL_STREAM_HDL);
                        CHECK(wfd->CompareStreams (expectHandle, actualHandle, driveOffset, accuracy));
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // clean up the allocated datalog object
        wfc->SetResultDatalog(NULL);
        delete wfd;
    }
}

//
//
// Trilevel Exec with two XS board enabled and start on Label
TEST(TrilevelExecLowRes)
{
    return; // PAR - there is a bug in the generic layer preventing this test from working properly.
#if 0
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {
        utl_HWAttr hwTypes = UTL_GetInternalPinML("CapturePinsFX2").GetHWTypes();

        if (!hwTypes.Contains(XS_DIGITAL_DRIVER::GetFX2HWType()) && !hwTypes.Contains(XS_DIGITAL_DRIVER::GetFXHSHWType()))
        {
            cout << "Skipped : no FX2 board is installed" << endl;
            return;
        }

        UnitTestSetupObjects setupObjects("SetupLores", "diag_levels", "TestsLores");
        CHECK_ABORT_FAIL(setupObjects.Valid());
        DIGITAL.Disconnect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

        DIGITAL.ExecutePattern("PatCPM");
            BREAKPOINT("AfterBurst");

        EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecXS_Lores", EV_WFCAPTURE)));
        CHECK_ABORT_FAIL(wfc);

        // result datalog is normally created by the tool
        EVW_WFDataLog *wfd = new (BASE_SHMINFO) EVW_WFDataLog();
        CHECK_ABORT_FAIL(wfd != NULL);
        wfc->SetResultDatalog(wfd);


        EV_Pgid capturePins = wfc->GetWFCapturePins();
        utl_IPinML captureIPins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid((int) capturePins));

        ////////////////////////////////////////////////////////////////////////
        // start on lablel
        {

            int captureStartCycle = 1;
            cout << "Start on Label. Count = " << captureStartCycle << endl;

            wfc->Execute(); // execute the capture

            // NOW CHECK THE RESULTS
            captureIPins.SetFilter(getFX_2__HwAttr());

            for (utl_IPinMLIter it = captureIPins.Begin(); !it.End(); ++it)
            {
                const utl_PinSRec& pinSrec = *it;

                if (pinSrec.Valid())
                {
                    int pgid = pinSrec.GetPgid();

                    cout << "  Validating capture on " << pinSrec.GetPinName() << " ("
                         << UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()) << ", "
                         << pinSrec.GetBoardSlot() << ", "
                         << pinSrec.GetBoardChannel() << ") ..."
                         << endl;

                    if (!isSim())
                    {
                        const double accuracy = max ((double) FloatS("Accuracy"), wfc->GetCacheGlobal().GetResolution()*2);
                        EVW_WFStreamHdl actualHandle = wfd->GetStream(pgid, EVW_WFCResponse);
                        EVW_WFStreamHdl expectHandle = wfd->GetStream(pgid, EVW_WFCDrive);
                        CHECK_ABORT_FAIL(actualHandle != WF_NULL_STREAM_HDL);
                        CHECK_ABORT_FAIL(expectHandle != WF_NULL_STREAM_HDL);
                        CHECK(wfd->CompareStreams (expectHandle, actualHandle, driveOffset, accuracy));
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // clean up the allocated datalog object
        wfc->SetResultDatalog(NULL);
        delete wfd;
    }
#endif
}

//
//
// Trilevel Exec with two XS board enabled and start on Label
TEST(TrilevelExecLabelStartStop)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Setup1", "diag_levels", "TestsDataRatio1");
        CHECK_ABORT_FAIL(setupObjects.Valid());
        DIGITAL.Disconnect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

        DIGITAL.ExecutePattern("PatCPM");
        BREAKPOINT("AfterBurst");

        EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecXS_LabelStart", EV_WFCAPTURE)));
        CHECK_ABORT_FAIL(wfc);

        // result datalog is normally created by the tool
        EVW_WFDataLog *wfd = new (BASE_SHMINFO) EVW_WFDataLog();
        CHECK_ABORT_FAIL(wfd != NULL);
        wfc->SetResultDatalog(wfd);

        EV_Pgid capturePins = wfc->GetWFCapturePins();
        utl_IPinML captureIPins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid((int) capturePins));

        ////////////////////////////////////////////////////////////////////////
        // start and stop on label
        {

            int captureStartCycle = 8;
            int captureEndCycle = 15;
            cout << "Start and Stop on Labels. Count = " << captureStartCycle << ", " << captureEndCycle << endl;

            wfc->Execute(); // execute the capture

            // NOW CHECK THE RESULTS

            captureIPins.SetFilter(getFX12SVHwAttr());

            for (utl_IPinMLIter it = captureIPins.Begin(); !it.End(); ++it)
            {
                const utl_PinSRec& pinSrec = *it;

                if (pinSrec.Valid())
                {

                    int pgid = pinSrec.GetPgid();

                    cout << "  Validating capture on " << pinSrec.GetPinName() << " ("
                         << UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()) << ", "
                         << pinSrec.GetBoardSlot() << ", "
                         << pinSrec.GetBoardChannel() << ") ..."
                         << endl;

                    if (!isSim())
                    {
                        const double accuracy = max ((double) FloatS("Accuracy"), wfc->GetCacheGlobal().GetResolution()*2);
                        EVW_WFStreamHdl actualHandle = wfd->GetStream(pgid, EVW_WFCResponse);
                        EVW_WFStreamHdl expectHandle = wfd->GetStream(pgid, EVW_WFCDrive);
                        CHECK_ABORT_FAIL(actualHandle != WF_NULL_STREAM_HDL);
                        CHECK_ABORT_FAIL(expectHandle != WF_NULL_STREAM_HDL);
                        CHECK(wfd->CompareStreams (expectHandle, actualHandle, driveOffset, accuracy));
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // clean up the allocated datalog object
        wfc->SetResultDatalog(NULL);
        delete wfd;
    }
}


////////////////////////////////////////////////////////////////////////////////
// Scope Exec with two XS segments enabled
TEST(ScopeExec)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {


        UnitTestSetupObjects setupObjects("Setup1", "diag_levels", "TestsDataRatio1");
        CHECK_ABORT_FAIL(setupObjects.Valid());
        DIGITAL.Disconnect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

        DIGITAL.ExecutePattern("PatCPM");
        {
//        WaveformCaptureSimulatedData simData("ScopeExecXS_XSSimDataFile.txt", isSim(), writeSimulatedData);
            BREAKPOINT("AfterBurst");
        }

        EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("ScopeExecXS", EV_WFCAPTURE)));
        CHECK_ABORT_FAIL(wfc);

        // result datalog is normally created by the tool
        EVW_WFDataLog *wfd = new (BASE_SHMINFO) EVW_WFDataLog();
        CHECK_ABORT_FAIL(wfd != NULL);
        wfc->SetResultDatalog(wfd);

        EV_Pgid capturePins = wfc->GetWFCapturePins();
        utl_IPinML captureIPins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid((int) capturePins));

        ////////////////////////////////////////////////////////////////////////
        // start and stop on label
        {

            int captureStartCycle = 1; // start on count in the capture definition
            cout << "Start on Label. Count = " << captureStartCycle << endl;

            wfc->SetScopeEnable(0, TRUE);
            wfc->Execute(); // execute the capture

            // NOW CHECK THE RESULTS

            captureIPins.SetFilter(getFX12SVHwAttr());

            for (utl_IPinMLIter it = captureIPins.Begin(); !it.End(); ++it)
            {
                const utl_PinSRec& pinSrec = *it;

                if (pinSrec.Valid())
                {
                    int pgid = pinSrec.GetPgid();

                    cout << "  Validating capture on " << pinSrec.GetPinName() << " ("
                         << UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()) << ", "
                         << pinSrec.GetBoardSlot() << ", "
                         << pinSrec.GetBoardChannel() << ") ..."
                         << endl;

                    if (!isSim())
                    {
                        const double accuracy = max ((double) FloatS("Accuracy"), wfc->GetCacheGlobal().GetResolution()*2);
                        EVW_WFStreamHdl actualHandle = wfd->GetStream(pgid, EVW_WFCAnalogWaveform);
                        EVW_WFStreamHdl expectHandle = wfd->GetStream(pgid, EVW_WFCDrive);
                        CHECK_ABORT_FAIL(actualHandle != WF_NULL_STREAM_HDL);
                        CHECK_ABORT_FAIL(expectHandle != WF_NULL_STREAM_HDL);
                        CHECK(wfd->CompareStreams (expectHandle, actualHandle, driveOffset, accuracy));
                    }
                }
            }
        }

        // clean up the allocated datalog object
        wfc->SetResultDatalog(NULL);

        delete wfd;
    }
}

#if 1
//
TEST(MuxMode)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {

        UnitTestSetupObjects setupObjects("SetupMuxMode", "diag_levels", "TestsMuxMode");
        CHECK_ABORT_FAIL(setupObjects.Valid());
        DIGITAL.Disconnect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

        DIGITAL.ExecutePattern("PatMuxMode");
        BREAKPOINT("AfterBurst");
        EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("MuxModeCapt", EV_WFCAPTURE)));
        CHECK_ABORT_FAIL(wfc);

        // result datalog is normally created by the tool
        EVW_WFDataLog *wfd = new (BASE_SHMINFO) EVW_WFDataLog();
        CHECK_ABORT_FAIL(wfd != NULL);
        wfc->SetResultDatalog(wfd);


        EV_Pgid capturePinsPgId = wfc->GetWFCapturePins();
        PinML capturePins = UTL_GetPinMLFromPgid((int) capturePinsPgId);

        ////////////////////////////////////////////////////////////////////////
        // TriLevel Mode
        {
            int captureStartCycle = 1; // start on count in the capture definition
            cout << "Tri-Level Exec ..." << endl;

            wfc->SetResponseEnable(0, TRUE);
            wfc->SetScopeEnable(0, FALSE);
            wfc->Execute(); // execute the capture

            // NOW CHECK THE RESULTS

            for (PinMLIter it = capturePins.Begin(); !it.End(); ++it)
            {
                StringS pinName = (*it).GetName();
                utl_IPinML pin(UTL_GetInternalPinML(pinName));
                pin.SetFilter(getFX12SVHwAttr());

                const utl_PinSRec& pinSrec = *pin.Begin();
                if (pinSrec.Valid())
                {

                    StringS evenPinName = (*it).GetName();
                    StringS oddPinName = (*it).GetName();

                    evenPinName[2] &= ~1;
                    oddPinName[2] |= 1;

                    utl_IPinML evenPin(UTL_GetInternalPinML(evenPinName));
                    utl_IPinML oddPin(UTL_GetInternalPinML(evenPinName));

                    int pgid = pin.Begin()->GetPgid();
                    int pgid1 = evenPin.Begin()->GetPgid();
                    int pgid2 = oddPin.Begin()->GetPgid();

                    double edgeOffset1 = dataRatio1Period * .1;
                    double returnEdgeOffset1 = dataRatio1Period * .4;
                    double edgeOffset2 = dataRatio1Period * .6;
                    double returnEdgeOffset2 = dataRatio1Period * .9;

                    cout << "  Validating capture on " << pinSrec.GetPinName() << " ("
                         << UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()) << ", "
                         << pinSrec.GetBoardSlot() << ", "
                         << pinSrec.GetBoardChannel() << ") ..."
                         << endl;

                    if (!isSim())
                    {
                        const double accuracy = max ((double) FloatS("Accuracy"), wfc->GetCacheGlobal().GetResolution()*2);
                        EVW_WFStreamHdl actualHandle = wfd->GetStream(pgid, EVW_WFCResponse);
                        EVW_WFStreamHdl expectHandle = wfd->GetStream(pgid1, EVW_WFCDrive);
                        CHECK_ABORT_FAIL(actualHandle != WF_NULL_STREAM_HDL);
                        CHECK_ABORT_FAIL(expectHandle != WF_NULL_STREAM_HDL);
                        CHECK(wfd->CompareStreams (expectHandle, actualHandle, driveOffset, accuracy));
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Scope Mode
        {

            int captureStartCycle = 1; // start on count in the capture definition
            cout << "Scope Exec ..." << endl;

            wfc->SetResponseEnable(0, FALSE);
            wfc->SetScopeEnable(0, TRUE);
            wfc->Execute(); // execute the capture

            // NOW CHECK THE RESULTS

            for (PinMLIter it = capturePins.Begin(); !it.End(); ++it)
            {
                StringS pinName = (*it).GetName();
                utl_IPinML pin(UTL_GetInternalPinML(pinName));
                pin.SetFilter(getFX12SVHwAttr());

                const utl_PinSRec& pinSrec = *pin.Begin();
                if (pinSrec.Valid())
                {

                    StringS evenPinName = (*it).GetName();
                    StringS oddPinName = (*it).GetName();

                    evenPinName[2] &= ~1;
                    oddPinName[2] |= 1;

                    utl_IPinML evenPin(UTL_GetInternalPinML(evenPinName));
                    utl_IPinML oddPin(UTL_GetInternalPinML(evenPinName));

                    int pgid = pin.Begin()->GetPgid();
                    int pgid1 = evenPin.Begin()->GetPgid();
                    int pgid2 = oddPin.Begin()->GetPgid();

                    double edgeOffset1 = dataRatio1Period * .1;
                    double returnEdgeOffset1 = dataRatio1Period * .4;
                    double edgeOffset2 = dataRatio1Period * .6;
                    double returnEdgeOffset2 = dataRatio1Period * .9;

                    cout << "  Validating capture on " << pinSrec.GetPinName() << " ("
                         << UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()) << ", "
                         << pinSrec.GetBoardSlot() << ", "
                         << pinSrec.GetBoardChannel() << ") ..."
                         << endl;

                    if (!isSim())
                    {
                        const double accuracy = max ((double) FloatS("Accuracy"), wfc->GetCacheGlobal().GetResolution()*2);
                        EVW_WFStreamHdl actualHandle = wfd->GetStream(pgid, EVW_WFCAnalogWaveform);
                        EVW_WFStreamHdl expectHandle = wfd->GetStream(pgid1, EVW_WFCDrive);
                        CHECK_ABORT_FAIL(actualHandle != WF_NULL_STREAM_HDL);
                        CHECK_ABORT_FAIL(expectHandle != WF_NULL_STREAM_HDL);
                        CHECK(wfd->CompareStreams (expectHandle, actualHandle, driveOffset, accuracy));
                    }
                }

            }
        }
        // clean up the allocated datalog object
        wfc->SetResultDatalog(NULL);
        delete wfd;
    }
}

#endif

#if 1
//
TEST(DiffMode)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {

        utl_HWAttr hwTypes = UTL_GetInternalPinML("DiffPins").GetHWTypes();

        if (!hwTypes.Contains(XS_DIGITAL_DRIVER::GetFX2HWType()) && !hwTypes.Contains(XS_DIGITAL_DRIVER::GetFXHSHWType()))
        {
            cout << "Skipped : no FX2 or FXHS board is installed" << endl;
            return;
        }

        UnitTestSetupObjects setupObjects("SetupDiffMode", "diff_levels", "TestsDiffMode");
        CHECK_ABORT_FAIL(setupObjects.Valid());
        DIGITAL.Disconnect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

        DIGITAL.ExecutePattern("PatDiffMode");
        BREAKPOINT("AfterBurst");

        EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("DiffModeCapt", EV_WFCAPTURE)));
        CHECK_ABORT_FAIL(wfc);

        // result datalog is normally created by the tool
        EVW_WFDataLog *wfd = new (BASE_SHMINFO) EVW_WFDataLog();
        CHECK_ABORT_FAIL(wfd != NULL);
        wfc->SetResultDatalog(wfd);

        EV_Pgid capturePinsPgId = wfc->GetWFCapturePins();
        PinML capturePins = UTL_GetPinMLFromPgid((int) capturePinsPgId);
        utl_IPinML captureIPins = UTL_GetInternalPinML(capturePins);

        ////////////////////////////////////////////////////////////////////////
        // TriLevel Exec
        {
            int captureStartCycle = 1; // start on count in the capture definition
            cout << "Tri-Level Exec ..." << endl;

            wfc->SetResponseEnable(0, TRUE);
            wfc->SetScopeEnable(0, FALSE);
            wfc->Execute(); // execute the capture

            // NOW CHECK THE RESULTS

            for (PinMLIter it = capturePins.Begin(); !it.End(); ++it)
            {
                StringS pinName = (*it).GetName();
                utl_IPinML pin(UTL_GetInternalPinML(pinName));

                pin.SetFilter(getFX12SVHwAttr());

                const utl_PinSRec& pinSrec = *pin.Begin();
                if (pinSrec.Valid())
                {

                    StringS evenPinName = (*it).GetName();
                    StringS oddPinName = (*it).GetName();

                    evenPinName[2] &= ~1;
                    oddPinName[2] |= 1;

                    if (pinName == evenPinName)
                    {
                        utl_IPinML evenPin(UTL_GetInternalPinML(evenPinName));
                        utl_IPinML oddPin(UTL_GetInternalPinML(evenPinName));

                        int pgid = pin.Begin()->GetPgid();
                        int pgid1 = evenPin.Begin()->GetPgid();
                        int pgid2 = oddPin.Begin()->GetPgid();

                        double edgeOffset = dataRatio1Period * .1;
                        double returnEdgeOffset = dataRatio1Period * .7;

                        cout << "  Validating capture on " << pinSrec.GetPinName() << " ("
                             << UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()) << ", "
                             << pinSrec.GetBoardSlot() << ", "
                             << pinSrec.GetBoardChannel() << ") ..."
                             << endl;

                        if (!isSim())
                        {
                            const double accuracy = max ((double) FloatS("Accuracy"), wfc->GetCacheGlobal().GetResolution()*2);
                            EVW_WFStreamHdl actualHandle = wfd->GetStream(pgid, EVW_WFCResponse);
                            EVW_WFStreamHdl expectHandle = wfd->GetStream(pgid, EVW_WFCDrive);
                            CHECK_ABORT_FAIL(actualHandle != WF_NULL_STREAM_HDL);
                            CHECK_ABORT_FAIL(expectHandle != WF_NULL_STREAM_HDL);
                            CHECK(wfd->CompareStreams (expectHandle, actualHandle, driveOffset, accuracy));
                        }
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Scope Exec
        {

            int captureStartCycle = 1; // start on count in the capture definition
            cout << "Scope Exec ..." << endl;

            wfc->SetResponseEnable(0, FALSE);
            wfc->SetScopeEnable(0, TRUE);
            wfc->Execute(); // execute the capture

            // NOW CHECK THE RESULTS
            captureIPins.SetFilter(getFX_2SVHwAttr());

            for (utl_IPinMLIter it = captureIPins.Begin(); !it.End(); ++it)
            {
                const utl_PinSRec& pinSrec = *it;

                if (pinSrec.Valid())
                {

                    int pgid = pinSrec.GetPgid();

                    cout << "  Validating capture on " << pinSrec.GetPinName() << " ("
                         << UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()) << ", "
                         << pinSrec.GetBoardSlot() << ", "
                         << pinSrec.GetBoardChannel() << ") ..."
                         << endl;

                    if (!isSim())
                    {
                        const double accuracy = max ((double) FloatS("Accuracy"), wfc->GetCacheGlobal().GetResolution()*2);
                        EVW_WFStreamHdl actualHandle = wfd->GetStream(pgid, EVW_WFCAnalogWaveform);
                        EVW_WFStreamHdl expectHandle = wfd->GetStream(pgid, EVW_WFCDrive);
                        CHECK_ABORT_FAIL(actualHandle != WF_NULL_STREAM_HDL);
                        CHECK_ABORT_FAIL(expectHandle != WF_NULL_STREAM_HDL);
                        CHECK(wfd->CompareStreams (expectHandle, actualHandle, driveOffset, accuracy));
                    }
                }
            }
        }

        // clean up the allocated datalog object
        wfc->SetResultDatalog(NULL);
        delete wfd;

    }
}
#endif

TEST(MultiStagesScopeMode)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {


        UnitTestSetupObjects setupObjects("Setup1", "diag_levels", "TestsMultiStagesScopeMode");
        CHECK_ABORT_FAIL(setupObjects.Valid());
        DIGITAL.Disconnect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

        DIGITAL.ExecutePattern("PatCPMLong");
        {
//        WaveformCaptureSimulatedData simData("ScopeExecXS_XSSimDataFile.txt", isSim(), writeSimulatedData);
            BREAKPOINT("AfterBurst");
        }

        EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("MultiStagesScopeCapt", EV_WFCAPTURE)));
        CHECK_ABORT_FAIL(wfc);

        // result datalog is normally created by the tool
        EVW_WFDataLog *wfd = new (BASE_SHMINFO) EVW_WFDataLog();
        CHECK_ABORT_FAIL(wfd != NULL);
        wfc->SetResultDatalog(wfd);

        EV_Pgid capturePins = wfc->GetWFCapturePins();
        utl_IPinML captureIPins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid((int) capturePins));

        ////////////////////////////////////////////////////////////////////////
        // start and stop on label
        {

            int captureStartCycle = 1; // start on count in the capture definition
            cout << "Start on Label. Count = " << captureStartCycle << endl;

            wfc->SetScopeEnable(0, TRUE);
            wfc->Execute(); // execute the capture

            // NOW CHECK THE RESULTS

            captureIPins.SetFilter(getFX12SVHwAttr());

            for (utl_IPinMLIter it = captureIPins.Begin(); !it.End(); ++it)
            {
                const utl_PinSRec& pinSrec = *it;

                if (pinSrec.Valid())
                {
                    int pgid = pinSrec.GetPgid();

                    cout << "  Validating capture on " << pinSrec.GetPinName() << " ("
                         << UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()) << ", "
                         << pinSrec.GetBoardSlot() << ", "
                         << pinSrec.GetBoardChannel() << ") ..."
                         << endl;

                    if (!isSim())
                    {
                        const double accuracy = max ((double) FloatS("Accuracy"), wfc->GetCacheGlobal().GetResolution()*2);
                        EVW_WFStreamHdl actualHandle = wfd->GetStream(pgid, EVW_WFCAnalogWaveform);
                        EVW_WFStreamHdl expectHandle = wfd->GetStream(pgid, EVW_WFCDrive);
                        CHECK_ABORT_FAIL(actualHandle != WF_NULL_STREAM_HDL);
                        CHECK_ABORT_FAIL(expectHandle != WF_NULL_STREAM_HDL);
                        CHECK(wfd->CompareStreams (expectHandle, actualHandle, driveOffset, accuracy));
                    }
                }
            }
        }

        // clean up the allocated datalog object
        wfc->SetResultDatalog(NULL);

        delete wfd;
    }
}

#if 0
TEST(MuxDiffMode)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {
    }
}
#endif

TEST(Cleanup)
{
    cout << endl;
}

