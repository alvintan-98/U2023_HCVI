#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif



#include <UnisonDriver.h>

#include <dev/UTLDigitalSupport.h>


#include <unit_test/LtxUtso.h>

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <vector>
#include <string>
#include <map>
#include <algorithm>

////////////////////////////////////////////////////////////////////////////////
#include <testerbus/manager/TesterBusIf.h>
#include <XDB/Phoenix/derived/registers/PHX_GX1.h>

////////////////////////////////////////////////////////////////////////////////
#define CONSTRAINTS            (1)
#define NegativeTests               (1)
#define POSITIVE               (1)

////////////////////////////////////////////////////////////////////////////////
using namespace std;

#define CHECK_FALSE(x) CHECK(!(x))
#define CHECK_NOEQUAL(x,y) CHECK(!((x)==(y)))

////////////////////////////////////////////////////////////////////////////////
inline std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos) return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}

#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

////////////////////////////////////////////////////////////////////////////////
static int32_t intVar(const char* name)
{
    int result = 0;
    OpVar OpVar = OpVar::Find(name);
    if (OpVar.Valid())
    {
        const Expression expr = OpVar.GetContent();
        if (expr.GetType() == SV_INT)
        {
            result = int32_t(expr.GetIntValue()[*ActiveSites.Begin()]);
        }
    }

    return result;
}

////////////////////////////////////////////////////////////////////////////////
//
int32_t verboseLevel()
{
    static char *tmp = getenv("VERBOSE");
    int32_t verboseLevel = intVar("Verbose");

    if (tmp)
        verboseLevel = max(verboseLevel, (int32_t) strtol(tmp, 0, 10));

    return verboseLevel;
}

////////////////////////////////////////////////////////////////////////////////
//
void dprintf(const char* format, ...)
{
    if (verboseLevel() >= 1)
    {
        va_list arglist;
        va_start(arglist, format);
        vprintf(format, arglist);
        va_end(arglist);
    }
}

////////////////////////////////////////////////////////////////////////////////
//
#define dout if (verboseLevel()>=1) cout
#define derr if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": error: "
#define dinfo if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ <<": info: "
#define dwarn if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": warning: "

////////////////////////////////////////////////////////////////////////////////
//
bool isSim()
{
    return LTXC::Core::TesterBusIf().isSimMode();
}

//------------------------------------------------------------------------------
bool isTester()
{
    return !(isSim());
}

//------------------------------------------------------------------------------
bool isEUT()
{
    return UTL::SYS.GetProgramFileName().Length() == 0;
}

////////////////////////////////////////////////////////////////////////////////

static bool isLearnMode()
{
    static char *tmp = getenv("LTX_UT_ERROR_HANDLER");
    if (tmp)
        return true;
    return false;
}

////////////////////////////////////////////////////////////////////////////////
#if 0
#define VERBOSE
#define NEGATIVE
#define VERBOSE_CHECK
#undef  CHECK
#define CHECK

#else
#if 0
#define VERBOSE(text) \
    do \
    {\
        if (verboseLevel() >=3) \
            printf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
        text;\
    } while (0)
#endif
#define VERBOSE(text) \
        if (verboseLevel() >=3) \
            printf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
        text;

#define VERBOSE_CHECK(text) \
    do \
        {\
            if (verboseLevel() >=3) \
                printf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
            CHECK(text);\
        } while (0)

////////////////////////////////////////////////////////////////////////////////
//  The NEGATIVE macro is useful for qualifying error messages.
//  When environment variable LTX_UT_ERROR_HANDLER is set to Learn the macro prints
#define NEGATIVE(text) \
    do \
    {\
        if (isLearnMode()) \
            printf("\n%s:%d: error: %s\n", __FILE__, __LINE__, #text); \
        text;\
    } while (0)

#endif

////////////////////////////////////////////////////////////////////////////////
namespace
{

////////////////////////////////////////////////////////////////////////////////
class EntryExitMessage
{
public:
    EntryExitMessage(string fileName, uint32_t lineNo, string functionName)
    {
        mFileName = fileName;
        mLineNo = lineNo;
        mFunctionName = functionName;
        cout << "================================================================" << std::endl;
        cout << mFileName << ":" << mLineNo << ": info: begin " << mFunctionName << std::endl;
    }

    ~EntryExitMessage()
    {
        cout << mFileName << ":" << mLineNo << ": info: end   " << mFunctionName << std::endl << std::endl;
    }
private:
    string mFileName;
    uint32_t mLineNo;
    string mFunctionName;
};

#define PrintEntryExitMessage() EntryExitMessage entryExitMessage(__FILE__, __LINE__, __CLASS_NAME__)


}
////////////////////////////////////////////////////////////////////////////////
TEST(INIT)
{
}

////////////////////////////////////////////////////////////////////////////////
#if CONSTRAINTS

TEST(Constrtaints)
{
    PrintEntryExitMessage();

    ////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
    CHECK(setupObjects.Valid());

    UnsignedS1D max_val;
    UnsignedS1D min_val;

    DIGITAL.GetConstraints("P000", DIGITAL_CONSTR_DSP_SEND_WORD_SIZE, max_val, min_val);
    CHECK_EQUAL(128U, max_val[0]);
    CHECK_EQUAL(1U, min_val[0]);

    DIGITAL.GetConstraints("P000", DIGITAL_CONSTR_REG_SEND_WORD_SIZE, max_val, min_val);
    CHECK_EQUAL(128U, max_val[0]);
    CHECK_EQUAL(1U, min_val[0]);

    DIGITAL.GetConstraints("P000", DIGITAL_CONSTR_CAPTURE_WORD_SIZE, max_val, min_val);
    CHECK_EQUAL(128U, max_val[0]);
    CHECK_EQUAL(4U, min_val[0]);
}

#endif

////////////////////////////////////////////////////////////////////////////////
// EUT
#if NegativeTests

TEST(Negative)
{
    PrintEntryExitMessage();

    // Regular
    {
        ////////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////

        StringS1D names;
////////////////////////////////////////////////////////////////////////////////
// DSPSEND
#if 1
        {
            DIGITAL.ClearAllSends();
            UnsignedM1D sendData(1);
            StringS1D names(2);
            sendData.SetValue(0, 0);
            DIGITAL.DefineParallelSend("P000+P001", "DspSend1", "DspRefAll", "Group1", 1);    // pass
            DIGITAL.DefineParallelSend("P001+P002", "DspSend2", "DspRefAll", "Group2", 1);    // pass
            DIGITAL.LoadSend("DspSend1", sendData);                                    // pass
            DIGITAL.LoadSend("DspSend2", sendData);                                    // pass
            names[0] = "DspSend1";
            names[1] = "DspSend2";
            NEGATIVE(DIGITAL.StartSend(names));
        }
#endif

#if 1
        {
            DIGITAL.ClearAllSends();
            UnsignedM1D sendData(1);
            StringS1D names(2);
            sendData.SetValue(0, 0);
            DIGITAL.DefineParallelSend("P000+P001", "DspSend1", "DspRefAll", "Group1", 1);    // pass
            DIGITAL.DefineParallelSend("P001+P000", "DspSend2", "DspRefAll", "Group2", 1);    // pass
            DIGITAL.LoadSend("DspSend1", sendData);                                    // pass
            DIGITAL.LoadSend("DspSend2", sendData);                                    // pass
            names[0] = "DspSend1";
            names[1] = "DspSend2";
            NEGATIVE(DIGITAL.StartSend(names));
        }
#endif

#if 1
        // INVALID_PARAMETER: LoadSend: offset, maxWords,ratio
        {
            UnsignedM1D sendData(1);
            sendData.SetValue(0, 0);

            DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRef1", "Group1", 1);    // pass
            NEGATIVE(DIGITAL.LoadSend("DspSend1", sendData, UTL_VOID, UTL_VOID, UTL_VOID));

        }
#endif

#if 1
        // INVALID_PARAMETER: StartSend: offset, maxWords,ratio
        {
            UnsignedM1D sendData(1);
            StringS1D names(1, "DspSend1");
            sendData.SetValue(0, 0);

            DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRef1", "Group1", 1);    // pass
            DIGITAL.LoadSend("DspSend1", sendData);                                    // pass
            NEGATIVE(DIGITAL.StartSend(names[0], UTL_VOID, UTL_VOID, UTL_VOID));
            NEGATIVE(DIGITAL.StartSend(names, UTL_VOID, UTL_VOID, UTL_VOID));
        }
#endif
#if 1
        {
            DIGITAL.ClearAllSends();

            UnsignedM1D sendData(1);
            StringS1D names(128, "DspSend1");
            sendData.SetValue(0, 0);
            DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRef1", "Group1", 1);    // pass
            DIGITAL.LoadSend("DspSend1", sendData);                                    // pass
            DIGITAL.StartSend(names);                                                  // pass
        }
#endif

#if 1   // INVALID_PARAMETER: StartSend: Too Many Sends to Start (max 128)
        {
            DIGITAL.ClearAllSends();

            UnsignedM1D sendData(1);
            StringS1D names(129, "DspSend1");
            sendData.SetValue(0, 0);
            DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRef1", "Group1", 1);    // pass
            DIGITAL.LoadSend("DspSend1", sendData);                                    // pass
            NEGATIVE(DIGITAL.StartSend(names));
        }
#endif

// DSPSEND PARALLEL
#if 1
        // INVALID_PARAMETER: DefineParallelSend: Invalid reference(s)
        {
            DIGITAL.ClearAllSends();

            NEGATIVE(DIGITAL.DefineParallelSend("P000", "DspSend1", "$invalid_reference$", "Group1", 1));
            NEGATIVE(DIGITAL.DefineParallelSend("P000", "DspSend1", "CaptRef1", "Group1", 1));
        }
#endif

#if 1
        // OutOfRange 0 < maxWords < max
        {

            uint32_t maxDspWords = 1 << 24;
            uint32_t maxRspWords = 1024;
            DIGITAL.ClearAllSends();
            NEGATIVE(DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRef1", 0));
            NEGATIVE(DIGITAL.DefineParallelSend("P002", "DspSend2", "DspRef2", maxDspWords + 1));

            NEGATIVE(DIGITAL.DefineParallelSend("P000", "RegSend1", "RegRef1", 0));
            NEGATIVE(DIGITAL.DefineParallelSend("P002", "RegSend2", "RegRef2", maxRspWords + 1));
        }
#endif

#if 1
        //Grouping Errors
        {
            DIGITAL.ClearAllSends();
            DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRef1", "Group1", 1);         // pass
            NEGATIVE(DIGITAL.DefineParallelSend("P000+P002", "DspSend3", "DspRef3", "Group1", 5));
        }
#endif

////////////////////////////////////////////////////////////////////////////////
// DSPSEND SERIAL
#if 1
        // Invalid reference(s)
        {
            DIGITAL.ClearAllSends();
            NEGATIVE(DIGITAL.DefineSerialSend("P000", "DspSend1", "$invalid_reference$", "Group1", 1, 8, WORD_LSB_FIRST));
            NEGATIVE(DIGITAL.DefineSerialSend("P000", "DspSend1", "CaptRef1", "Group1", 1, 8, WORD_LSB_FIRST));
        }
#endif

#if 1
        // OutOfRange 0 < maxWords < max
        {
            uint32_t maxWords = 1 << 24;
            DIGITAL.ClearAllSends();
            NEGATIVE(DIGITAL.DefineSerialSend("P000", "DspSend1", "DspRef1", "Group1", 0, 8, WORD_LSB_FIRST));
            NEGATIVE(DIGITAL.DefineSerialSend("P000", "DspSend1", "DspRef1", "Group1", maxWords + 1, 8, WORD_LSB_FIRST));
        }
#endif

#if 1
        // OutOfRange: 0 < wordSize <= 128
        {
            DIGITAL.ClearAllSends();
            NEGATIVE(DIGITAL.DefineSerialSend("P000", "DspSend1", "DspRef1", "Group1", 1, 0, WORD_LSB_FIRST));
            NEGATIVE(DIGITAL.DefineSerialSend("P000", "DspSend1", "DspRef1", "Group1", 1, 129, WORD_LSB_FIRST));
        }
#endif

#if 1
        // OutOfRange numPins != 1
        {
            DIGITAL.ClearAllSends();
            NEGATIVE(DIGITAL.DefineSerialSend("P000+P002", "DspSend3", "DspRef3", "Group3", 1, 32, WORD_LSB_FIRST));
        }
#endif

#if 1
        //Load Send
        { // LoadSend Array is greater than WordCount in DefineParallelSend
            DIGITAL.ClearAllSends();
            DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRef1", "Group1", 10);
            NEGATIVE(DIGITAL.LoadSend("DspSend1", UnsignedM1D(11,0)));
        }

        {  // LoadSend Offset + WordCount is greater than WordCount in DefineParallelSend
            DIGITAL.ClearAllSends();
            DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRef1", "Group1", 10);
            NEGATIVE(DIGITAL.LoadSend("DspSend1", UnsignedM1D(11,0), 1, 12));
        }

        {  // Array size is less the  WordCount is greater than WordCount in DefineSerialSend
            DIGITAL.ClearAllSends();
            DIGITAL.DefineSerialSend("P000", "DspSend1", "DspRef1", "Group1", 20, 16 + 0, WORD_LSB_FIRST);
            NEGATIVE(DIGITAL.LoadSend("DspSend1", UnsignedM1D(9, 0), 0, 10));
        }

        {  // Array size is less the  WordCount is greater than WordCount in DefineSerialSend
            DIGITAL.ClearAllSends();
            DIGITAL.DefineSerialSend("P000", "DspSend1", "DspRef1", "Group1", 20, 16 + 32, WORD_LSB_FIRST);
            NEGATIVE(DIGITAL.LoadSend("DspSend1", UnsignedM1D(19, 0), 0, 10));
        }

        {  // Array size is less the  WordCount is greater than WordCount in DefineSerialSend
            DIGITAL.ClearAllSends();
            DIGITAL.DefineSerialSend("P000", "DspSend1", "DspRef1", "Group1", 20, 16 + 64, WORD_LSB_FIRST);
            NEGATIVE(DIGITAL.LoadSend("DspSend1", UnsignedM1D(29, 0), 0, 10));
        }

        {  // Array size is less the  WordCount is greater than WordCount in DefineSerialSend
            DIGITAL.ClearAllSends();
            DIGITAL.DefineSerialSend("P000", "DspSend1", "DspRef1", "Group1", 20, 16 + 96, WORD_LSB_FIRST);
            NEGATIVE(DIGITAL.LoadSend("DspSend1", UnsignedM1D(39, 0), 0, 10));
        }
#endif

        DIGITAL.ClearAllSends();

////////////////////////////////////////////////////////////////////////////////
// DSPCAPT PARALLEL
#if 1
        // Invalid reference(s)
        {
            DIGITAL.ClearAllCaptures();
            NEGATIVE(DIGITAL.DefineParallelCapture("P001", "DspCapt1", "$invalid_reference$", 1));
            NEGATIVE(DIGITAL.DefineParallelCapture("P001", "DspCapt1", "DspRef1", 1));
            NEGATIVE(DIGITAL.DefineParallelCapture("P001", "DspCapt1", "RegRef1", 1));
        }
#endif

#if 1
        // Incompatible Parameters Start Capture
        {
            DIGITAL.ClearAllCaptures();
            DIGITAL.DefineParallelCapture("P001", "DspCapt1", "CaptRef1", 8);    // pass
            DIGITAL.DefineParallelCapture("P003", "DspCapt2", "CaptRef2", 9);    // pass
            StringS1D names(2);
            names[0] = "DspCapt1";
            names[1] = "DspCapt2";
            NEGATIVE(DIGITAL.StartCapture(names));
        }

        // Incompatible Parameters Start Capture
        {
            DIGITAL.ClearAllCaptures();
            DIGITAL.DefineParallelCapture("P001", "DspCapt1", "CaptRef1", 8);                     // pass
            DIGITAL.DefineSerialCapture("P003", "DspCapt2", "CaptRef2", 8, 8, WORD_MSB_FIRST);    // pass
            StringS1D names(2);
            names[0] = "DspCapt1";
            names[1] = "DspCapt2";
            NEGATIVE(DIGITAL.StartCapture(names));
        }

        // Incompatible Parameters Start Capture
        {
            DIGITAL.ClearAllCaptures();
            DIGITAL.DefineSerialCapture("P001", "DspCapt1", "CaptRef1", 8, 8, WORD_LSB_FIRST);    // pass
            DIGITAL.DefineSerialCapture("P003", "DspCapt2", "CaptRef2", 8, 8, WORD_MSB_FIRST);    // pass
            StringS1D names(2);
            names[0] = "DspCapt1";
            names[1] = "DspCapt2";
            NEGATIVE(DIGITAL.StartCapture(names));
        }

        // Incompatible Parameters Start Capture
        {
            DIGITAL.ClearAllCaptures();
            DIGITAL.DefineSerialCapture("P001", "DspCapt1", "CaptRef1", 8, 8, WORD_LSB_FIRST);    // pass
            DIGITAL.DefineSerialCapture("P003", "DspCapt2", "CaptRef2", 8, 9, WORD_LSB_FIRST);    // pass
            StringS1D names(2);
            names[0] = "DspCapt1";
            names[1] = "DspCapt2";
            NEGATIVE(DIGITAL.StartCapture(names));
        }


        {
            DIGITAL.ClearAllCaptures();
            NEGATIVE(DIGITAL.DefineParallelCapture("AllPins", "DspCapt1", "CaptRefAll", 8));
        }

#endif

////////////////////////////////////////////////////////////////////////////////
// DSPCAPT SERIAL

#if 1
        // Invalid reference(s)
        {
            DIGITAL.ClearAllCaptures();
            NEGATIVE(DIGITAL.DefineSerialCapture("P001", "DspCapt1", "$invalid_reference$", 1, 8, WORD_MSB_FIRST));
            NEGATIVE(DIGITAL.DefineSerialCapture("P001", "DspCapt1", "DspRef1", 1, 8, WORD_MSB_FIRST));
            NEGATIVE(DIGITAL.DefineSerialCapture("P001", "DspCapt1", "RegRef1", 1, 8, WORD_MSB_FIRST));
        }
#endif

#if 1
        // OutOfRange 4 <= wordSize <=128
        {
            DIGITAL.ClearAllCaptures();
            NEGATIVE(DIGITAL.DefineSerialCapture("P001", "DspCapt1", "CaptRef1", 1, 3, WORD_MSB_FIRST));
            NEGATIVE(DIGITAL.DefineSerialCapture("P001", "DspCapt1", "CaptRef1", 1, 129, WORD_MSB_FIRST));
        }
#endif

#if 1
        // OutOfRange CaptStart
        {
            DIGITAL.DefineSerialCapture("P001", "DspCapt1", "CaptRef1", 1, 8, WORD_MSB_FIRST);    // pass
            UnsignedM1D offset(1, 1);
            UnsignedS1D maxWords(1, 1);
            NEGATIVE(DIGITAL.StartCapture("DspCapt1", offset, (UnsignedS1D) 0));
            NEGATIVE(DIGITAL.StartCapture("DspCapt1", (UnsignedM1D) 0, maxWords));
        }
#endif
        {

            DIGITAL.DefineSerialCapture("P001", "DspCapt1", "CaptRef1", 1, 8, WORD_MSB_FIRST);    // pass

            UnsignedM1D capt;
            UnsignedM offset;
            DIGITAL.StartCapture("DspCapt1");    // pass
            DIGITAL.TestPattern("SimpleBurst", false, TM_PASS);
            DIGITAL.ReadCapture("DspCapt1", capt, UTL_VOID); // pass

            offset[SITE_1] = 15;
            offset[SITE_2] = 16;

            NEGATIVE(DIGITAL.ReadCapture("DspCapt1", offset, 33, capt, UTL_VOID)); // fail

        }

        DIGITAL.ClearAllCaptures();
    }

    // Regular Shared Pins
    {
        ////////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1_shared");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////

// DSPSEND PARALLEL Shared Pins
#if 1
        // LoadSend() Shared Pin with site specific data
        {
            DIGITAL.ClearAllSends();

            DIGITAL.DefineParallelSend("P000_shared+P002_shared+P004", "DspSendParallelShared", "DspRefParallelShared", 128);
            UnsignedM1D sendData(128);
            for(int i = 0; i< 128; i++) sendData.SetValue(i,i);

            sendData[SITE_2][125] = 0; // should throw error since P000_shared and P002_shared are shared pins and site specific data for shared pins are not supported in ExtendedValidationMode
            EV_CURTP->SetExtendedValidationMode(true);
            UTL_DRIVER_MANAGER::SetExtendedValidation(true);

            NEGATIVE(DIGITAL.LoadSend("DspSendParallelShared", sendData));

            EV_CURTP->SetExtendedValidationMode(false);
            UTL_DRIVER_MANAGER::SetExtendedValidation(false);

        }
#endif

// DSPSEND PARALLEL Shared Pins (greater than 32 pins)
#if 1
        // LoadSend() Shared Pin with site specific data
        {
            DIGITAL.ClearAllSends();

            DIGITAL.DefineParallelSend("InPinsA+P000_shared+P002_shared+P004", "DspSendParallelShared2", "DspRefParallelShared2", 64);
            UnsignedM1D sendData(128);
            for(int i = 0; i< 128; i++) sendData.SetValue(i,i);

            sendData[SITE_2][125] = 0; // should throw error since P000_shared and P002_shared are shared pins and site specific data for shared pins are not supported in ExtendedValidationMode
            EV_CURTP->SetExtendedValidationMode(true);
            UTL_DRIVER_MANAGER::SetExtendedValidation(true);

            NEGATIVE(DIGITAL.LoadSend("DspSendParallelShared2", sendData));

            EV_CURTP->SetExtendedValidationMode(false);
            UTL_DRIVER_MANAGER::SetExtendedValidation(false);

        }
#endif



// DSPSEND SERIAL Shared Pins
#if 1
        // LoadSend() Shared Pin with site specific data
        {
            DIGITAL.ClearAllSends();

            DIGITAL.DefineSerialSend("P000_shared", "DspSendSerialShared", "DspRefSerialShared", 128, 8, WORD_MSB_FIRST);
            UnsignedM1D sendData(128);
            for(int i = 0; i< 128; i++) sendData.SetValue(i,i);

            sendData[SITE_2][125] = 0; // should throw error since P000_shared is shared pins and site specific data for shared pins are not supported in ExtendedValidationMode
            EV_CURTP->SetExtendedValidationMode(true);
            UTL_DRIVER_MANAGER::SetExtendedValidation(true);

            NEGATIVE(DIGITAL.LoadSend("DspSendSerialShared", sendData));

            EV_CURTP->SetExtendedValidationMode(false);
            UTL_DRIVER_MANAGER::SetExtendedValidation(false);

        }
#endif


    }

    // Multi Time Domain
    {
        ////////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());


        ////////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.ClearAllSends();

            UnsignedM1D send;
            send.Resize(10);
            StringS1D names;

            DIGITAL.DefineParallelSend("InPinsA", "DspSendA", "DspRefA", 10);
            DIGITAL.DefineParallelSend("InPinsB", "DspSendB", "DspRefB", 20);

            DIGITAL.LoadSend("DspSendA", send);
            DIGITAL.LoadSend("DspSendB", send);

            names.Resize(2);
            names[0] = "DspSendA";
            names[1] = "DspSendB";

            NEGATIVE(DIGITAL.StartSend(names));
        }
        ////////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.ClearAllSends();

            UnsignedM1D send;
            send.Resize(10);
            StringS1D names;

            // fail: groups sends belong to different domains
            DIGITAL.DefineParallelSend("InPinsA", "DspSendA", "DspRefA", "GroupA", 10);
            NEGATIVE(DIGITAL.DefineParallelSend("InPinsB", "DspSendB", "DspRefB", "GroupA", 20));
        }

        ////////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.ClearAllSends();
            DIGITAL.ClearAllCaptures();
        }
    }

}
#endif

////////////////////////////////////////////////////////////////////////////////
// EUT
#if POSITIVE & 1

TEST(Positive)
{
    PrintEntryExitMessage();

    {
        ////////////////////////////////////////////////////////////////////////////
        // muilti time domain normal usage - shell pass
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        if (1)
        {
            DIGITAL.ClearAllCaptures();

            StringS1D names;
            UnsignedM1D capt;

            //-- Domain A
            DIGITAL.DefineParallelCapture("OutPinsA", "DspCaptA1", "CaptRefA", 10);

            names.Resize(1);
            names[0] = "DspCaptA1";
            DIGITAL.StartCapture(names);

            //-- Domain B
            DIGITAL.DefineParallelCapture("OutPinsB1", "DspCaptB1", "CaptRefB", 20);
            DIGITAL.DefineParallelCapture("OutPinsB2", "DspCaptB2", "CaptRefB", 20);

            names.Resize(2);
            names[0] = "DspCaptB1";
            names[1] = "DspCaptB2";
            DIGITAL.StartCapture(names);

            //-- Domain C
            DIGITAL.DefineParallelCapture("OutPinsC1", "DspCaptC1", "CaptRefC", 30);
            DIGITAL.DefineParallelCapture("OutPinsC2", "DspCaptC2", "CaptRefC", 30);
            DIGITAL.DefineParallelCapture("OutPinsC3", "DspCaptC3", "CaptRefC", 30);

            names.Resize(3);
            names[0] = "DspCaptC1";
            names[1] = "DspCaptC2";
            names[2] = "DspCaptC3";
            DIGITAL.StartCapture(names);

            DIGITAL.TestPattern("MultiTimeDomainBurst", false, TM_PASS);

            //-- Domain A
            DIGITAL.ReadCapture("DspCaptA1", capt, UTL_VOID);
            CHECK_EQUAL(10, capt.GetSize());

            //-- Domain B
            DIGITAL.ReadCapture("DspCaptB1", capt, UTL_VOID);
            CHECK_EQUAL(20, capt.GetSize());
            DIGITAL.ReadCapture("DspCaptB2", capt, UTL_VOID);
            CHECK_EQUAL(20, capt.GetSize());

            //-- Domain C
            DIGITAL.ReadCapture("DspCaptC1", capt, UTL_VOID);
            CHECK_EQUAL(30, capt.GetSize());
            DIGITAL.ReadCapture("DspCaptC2", capt, UTL_VOID);
            CHECK_EQUAL(30, capt.GetSize());
            DIGITAL.ReadCapture("DspCaptC3", capt, UTL_VOID);
            CHECK_EQUAL(30, capt.GetSize());
        }

        // normal usage - shell pass
        if (1)
        {
            DIGITAL.ClearAllSends();

            StringS1D names;
            UnsignedM1D send(10);

            // Edit pattern to add a NEXT DspRefA to vector 88
            UTL::Pattern pat("pat00");
            pat.SetPinRefInstructionsForDomain(88, " N ", "A");

            //-- Domain A
            DIGITAL.DefineParallelSend("InPinsA", "DspSendA1", "DspRefA", 10);

            DIGITAL.LoadSend("DspSendA1", send);
            names.Resize(1);
            names[0] = "DspSendA1";
            DIGITAL.StartSend(names);

            //-- Domain B
            DIGITAL.DefineParallelSend("InPinsB1", "DspSendB1", "DspRefB", 10);
            DIGITAL.DefineParallelSend("InPinsB2", "DspSendB2", "DspRefB", 20);

            DIGITAL.LoadSend("DspSendB1", send);
            DIGITAL.LoadSend("DspSendB2", send);

            names.Resize(2);
            names[0] = "DspSendB1";
            names[1] = "DspSendB2";
            DIGITAL.StartSend(names);

            //-- Domain C
            DIGITAL.DefineParallelSend("InPinsC1", "DspSendC1", "DspRefC", 10);
            DIGITAL.DefineParallelSend("InPinsC2", "DspSendC2", "DspRefC", "GroupC", 20);
            DIGITAL.DefineParallelSend("InPinsC3", "DspSendC3", "DspRefC", "GroupC", 30);

            DIGITAL.LoadSend("DspSendC1", send);
            DIGITAL.LoadSend("DspSendC2", send);
            DIGITAL.LoadSend("DspSendC3", send);

            names.Resize(3);
            names[0] = "DspSendC1";
            names[1] = "DspSendC2";
            names[2] = "DspSendC3";
            DIGITAL.StartSend(names);

            DIGITAL.TestPattern("MultiTimeDomainBurst", false, TM_PASS);
        }

        // normal usage - shell pass
        if (1)
        {
            DIGITAL.ClearAllSends();

            UnsignedM1D send;
            send.Resize(10);
            StringS1D names;

            DIGITAL.DefineParallelSend("InPinsA", "RegSendA1", "RegRefA", 10);

            DIGITAL.LoadSend("RegSendA1", send);
            names.Resize(1);
            names[0] = "RegSendA1";
            DIGITAL.StartSend(names);

            DIGITAL.DefineParallelSend("InPinsB1", "RegSendB1", "RegRefB", "GroupB", 10);
            DIGITAL.DefineParallelSend("InPinsB2", "RegSendB2", "RegRefB", "GroupB", 20);

            DIGITAL.LoadSend("RegSendB1", send);
            DIGITAL.LoadSend("RegSendB2", send);

            names.Resize(1);
            names[0] = "RegSendB1";
            DIGITAL.StartSend(names);

            DIGITAL.DefineParallelSend("InPinsC1", "RegSendC1", "RegRefC", "GroupC", 10);
            DIGITAL.DefineParallelSend("InPinsC2", "RegSendC2", "RegRefC", "GroupC", 20);
            DIGITAL.DefineParallelSend("InPinsC3", "RegSendC3", "RegRefC", "GroupC", 30);

            DIGITAL.LoadSend("RegSendC1", send);
            DIGITAL.LoadSend("RegSendC2", send);
            DIGITAL.LoadSend("RegSendC3", send);

            names.Resize(1);
            names[0] = "RegSendC1";

            DIGITAL.StartSend(names);

            DIGITAL.TestPattern("MultiTimeDomainBurst", false, TM_PASS);

        }

        ////////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.ClearAllSends();
            DIGITAL.ClearAllCaptures();
        }
    }
}

#endif

TEST(RegisterSendMemoryManager)
{
    PrintEntryExitMessage();
    {
        ////////////////////////////////////////////////////////////////////////////



////////////////////////////////////////////////////////////////////////////////
#if 1
        {
            UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
            CHECK(setupObjects.Valid());

            UnsignedM1D size300(300);
            UnsignedM1D size400(400);

            DIGITAL.DefineParallelSend("P000", "RegSend1", "RegRef1", 300);    // pass
            DIGITAL.DefineParallelSend("P000", "RegSend2", "RegRef1", 300);    // pass
            DIGITAL.DefineParallelSend("P000", "RegSend3", "RegRef1", 300);    // pass
            DIGITAL.DefineParallelSend("P000", "RegSend4", "RegRef1", 400);    // pass

            DIGITAL.LoadSend("RegSend1", size300);
            DIGITAL.LoadSend("RegSend2", size300);
            DIGITAL.LoadSend("RegSend3", size300);
            // fail, there is not enough no memory
            NEGATIVE(DIGITAL.LoadSend("RegSend4", size400));

            DIGITAL.ClearAllSends();
        }

        {
            UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
            CHECK(setupObjects.Valid());

            UnsignedM1D size300(300);
            UnsignedM1D size400(400);

            DIGITAL.DefineParallelSend("P000", "RegSend1", "RegRef1", 300);    // pass
            DIGITAL.DefineParallelSend("P000", "RegSend2", "RegRef1", 300);    // pass
            DIGITAL.DefineParallelSend("P000", "RegSend3", "RegRef1", 300);    // pass
            DIGITAL.DefineParallelSend("P000", "RegSend4", "RegRef1", 400);    // pass

            DIGITAL.LoadSend("RegSend1", size300);
            DIGITAL.LoadSend("RegSend2", size300);
            DIGITAL.LoadSend("RegSend3", size300);
            DIGITAL.ClearSend("RegSend1");

            // fail, still there is not enough no memory
            NEGATIVE(DIGITAL.LoadSend("RegSend4", size400));

            DIGITAL.ClearAllSends();
        }

        {
            UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
            CHECK(setupObjects.Valid());

            UnsignedM1D size300(300);
            UnsignedM1D size400(400);

            DIGITAL.DefineParallelSend("P000", "RegSend1", "RegRef1", 300);    // pass
            DIGITAL.DefineParallelSend("P000", "RegSend2", "RegRef1", 300);    // pass
            DIGITAL.DefineParallelSend("P000", "RegSend3", "RegRef1", 300);    // pass
            DIGITAL.DefineParallelSend("P000", "RegSend4", "RegRef1", 400);    // pass

            DIGITAL.LoadSend("RegSend1", size300);
            DIGITAL.LoadSend("RegSend2", size300);
            DIGITAL.LoadSend("RegSend3", size300);

            DIGITAL.ClearSend("RegSend1");
            DIGITAL.ClearSend("RegSend2");

            DIGITAL.LoadSend("RegSend4", size400);  // pass, memory manager should reclaim memory allocated previously for RegSend1 and RegSend2

            DIGITAL.ClearAllSends();
        }
#endif
    }
}


/////////////////////////////// Done ///////////////////////////////////////////

