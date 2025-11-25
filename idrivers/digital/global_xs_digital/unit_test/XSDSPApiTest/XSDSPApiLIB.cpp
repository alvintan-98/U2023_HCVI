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

////////////////////////////////////////////////////////////////////////////////
#define CONSTRAINTS            (1)
#define NEGATIVE               (1)
#define POSITIVE               (0)

////////////////////////////////////////////////////////////////////////////////
using namespace std;
using namespace UTL;
#define LOCAL static
////////////////////////////////////////////////////////////////////////////////
#define cinfo  cout<<__FILE__ << ":" << __LINE__ << ": info: "
#define cerror cout<<__FILE__ << ":" << __LINE__ << ": error: "
////////////////////////////////////////////////////////////////////////////////
LOCAL std::string className(const std::string& prettyFunction);
#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

////////////////////////////////////////////////////////////////////////////////
#define PrintEntryExitMessage() EntryExitMessage entryExitMessage(__FILE__, __LINE__, __CLASS_NAME__)

////////////////////////////////////////////////////////////////////////////////
void dprintf(const char* format, ...)
{
    if (getenv("LTX_UT_ERROR_HANDLER") || getenv("DO_GCOV"))
    {
        char msg[1024];
        va_list arglist;
        va_start(arglist, format);
        vsprintf(msg, format, arglist);
        va_end(arglist);

        printf(msg);
    }
}
////////////////////////////////////////////////////////////////////////////////
LOCAL std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos) return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}

////////////////////////////////////////////////////////////////////////////////
class EntryExitMessage
{
public:
    EntryExitMessage(string fileName, uint32_t lineNo, string testName)
    {
        mFileName = fileName;
        mLineNo = lineNo;
        mTestName = testName;
        cout << "================================================================" << std::endl;

        if (BoolS(mTestName.c_str()))
        {
            cout << mFileName << ":" << mLineNo << " begin   " << mTestName << std::endl;
        }
        else
        {
            cout << mFileName << ":" << mLineNo << " skipping " << mTestName << std::endl;
        }
    }

    ~EntryExitMessage()
    {
        if (BoolS(mTestName.c_str()))
        {
            cout << mFileName << ":" << mLineNo << " end     " << mTestName << std::endl;
        }
        cout << std::endl;
    }

private:
    string mFileName;
    uint32_t mLineNo;
    string mTestName;
};

////////////////////////////////////////////////////////////////////////////////
struct OPTION: public map<uint32_t, uint32_t>
{
    enum
    {
        Verbose,
        Negative,
        Positive,
        IncorrectlyImplemented,
        CorrectlyImplemented,
    };

    bool isSet(uint32_t option)
    {
        return get(option);
    }
    bool isReset(uint32_t option)
    {
        return !get(option);
    }
    uint32_t get(uint32_t option)
    {
        return operator[](option);
    }
    uint32_t set(uint32_t option, uint32_t val = 1)
    {
        return operator[](option) = val;
    }
    uint32_t reset(uint32_t option)
    {
        return operator[](option) = 0;
    }
};
LOCAL OPTION option;


////////////////////////////////////////////////////////////////////////////////
TEST(Info)
{
    char* str = NULL;

    option.set(OPTION::Verbose, IntS("Verbose"));
    option.set(OPTION::Negative, BoolS("Negative"));
    option.set(OPTION::Positive, BoolS("Positive"));

    option.set(OPTION::CorrectlyImplemented, BoolS("CorrectlyImplemented"));
    option.set(OPTION::IncorrectlyImplemented, BoolS("IncorrectlyImplemented"));

    if (option.isSet(OPTION::Verbose))
    {
        cout << "========================= Info =================================" << endl;

        StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
        cout << endl;
        cout << "Adapter Board = \"" << ActiveAdapterName << "\"" << endl;
        cout << "Num Sites     = " << LoadedSites.GetNumSites() << endl;
        cout << "Num Pins      = " << PinML("AllPins").GetNumPins() << endl;
        cout << endl;

        printf("Verbose                  = %d\n", option.get(OPTION::Verbose));

        printf("Negative                 = %s\n",
                option.isSet(OPTION::Negative) ? "On" : "Off");
        printf("Positive                 = %s\n",
                option.isSet(OPTION::Positive) ? "On" : "Off");
        printf("Correctly Implemented    = %s\n",
                option.isSet(OPTION::CorrectlyImplemented) ? "On" : "Off");
        printf("Incorrectly Implemented  = %s\n",
                option.isSet(OPTION::IncorrectlyImplemented) ? "On" : "Off");
    }
}

////////////////////////////////////////////////////////////////////////////////
TEST(ConstrtaintsTest)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {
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
        CHECK_EQUAL(1U, min_val[0]);
    }
}

////////////////////////////////////////////////////////////////////////////////
TEST(ApiTest)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        StringS1D names;

        ////////////////////////////////////////////////////////////////////////
        //  DspSend
        {
            ////////////////////////////////////////////////////////////////////
#if 1

//Clear
            if (option.isSet(OPTION::Positive))
            {
                DIGITAL.ClearAllSends();            // pass
            }

            if (option.isSet(OPTION::Negative))
            {
                DIGITAL.ClearAllSends();            // pass

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nClearSend with non existing name (fail)\n");
                    DIGITAL.ClearSend("Send");  //  fail
                }
            }

#endif

            ////////////////////////////////////////////////////////////////////
#if 1

//Load
            if (option.isSet(OPTION::Positive))
            {
                UnsignedM1D sendData(1);
                sendData.SetValue(0, 0);
                DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRef1", "Group1", 1);               // pass
                DIGITAL.LoadSend("DspSend1", sendData, UnsignedM(0), UnsignedM(0));                   // pass
                DIGITAL.LoadSend("DspSend1", sendData, UnsignedM(0), UnsignedM(0), UnsignedM(1));     // pass
            }
#endif

            ////////////////////////////////////////////////////////////////////
#if 1

//Start
            if (option.isSet(OPTION::Positive))
            {
                UnsignedM1D sendData(1);
                StringS1D names(1, "DspSend1");
                sendData.SetValue(0, 0);

                DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRef1", "Group1", 1);    // pass
                DIGITAL.LoadSend("DspSend1", sendData);                                    // pass

                DIGITAL.StartSend(names[0], UTL_VOID, UTL_VOID, UTL_VOID);                 // pass
                DIGITAL.StartSend(names, UTL_VOID, UTL_VOID, UTL_VOID);                    // pass
            }
#endif

            ////////////////////////////////////////////////////////////////////
#if 1

// INVALID_PARAMETER: DefineParallelSend: Invalid reference(s)
            if (option.isSet(OPTION::Negative))
            {
                DIGITAL.ClearAllSends();

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nDefineParallelSend with invalid reference (fail)\n");
                    DIGITAL.DefineParallelSend("P000", "DspSend1", "$invalid_reference$", "Group1", 1);    //  fail

                }

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nDefineParallelSend with invalid reference (fail)\n");
                    DIGITAL.DefineParallelSend("P000", "DspSend1", "CaptRef1", "Group1", 1);               //  fail

                }
            }
#endif

            ////////////////////////////////////////////////////////////////////
#if 0
// Because of Logic of generic driver the test won't reach physical driver
// DefineParallelSend: Double Definition

            if (option.isSet(OPTION::Positive))
            {

                uint32_t maxDspWords = 16;

                DIGITAL.ClearAllSends();
                DIGITAL.DefineParallelSend("P000", "DspSend", "DspRef1", maxDspWords);    // pass
                DIGITAL.DefineParallelSend("P000", "DspSend", "DspRef1", maxDspWords);    // pass
            }
#endif

#if 1
// DefineParallelSend: Double Load

            if (option.isSet(OPTION::Negative))
            {
                UnsignedM1D sendData;
                DIGITAL.ClearAllSends();
                DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRefAll", "Group1", 10);
                DIGITAL.DefineParallelSend("P001", "DspSend2", "DspRefAll", "Group1", 20);
                sendData.Resize(10);
                DIGITAL.LoadSend("DspSend1", sendData);
                sendData.Resize(20);
                DIGITAL.LoadSend("DspSend2", sendData);
                DIGITAL.ClearSend("DspSend1");
                DIGITAL.DefineParallelSend("P001", "DspSend2", "DspRefAll", "Group1", 20);
                DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRefAll", "Group1", 30);

                DIGITAL.ClearAllSends();
                DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRefAll", "Group1", 10);
                DIGITAL.DefineParallelSend("P001", "DspSend2", "DspRefAll", "Group1", 20);
                sendData.Resize(10);
                DIGITAL.LoadSend("DspSend1", sendData);
                sendData.Resize(20);
                DIGITAL.LoadSend("DspSend2", sendData);
                DIGITAL.ClearSend("DspSend1");
                DIGITAL.DefineParallelSend("P001", "DspSend2", "DspRefAll", "Group1", 20);
                DIGITAL.DefineParallelSend("P000", "DspSend3", "DspRefAll", "Group1", 30);
            }

#endif


#if 1
// DefineParallelSend: Delete Segment

            if (option.isSet(OPTION::Positive))
            {
                UnsignedM1D sendData;
                DIGITAL.ClearAllSends();
                DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRefAll", "Group1", 10);
                DIGITAL.DefineParallelSend("P001", "DspSend2", "DspRefAll", "Group1", 20);
                sendData.Resize(10);
                DIGITAL.LoadSend("DspSend1", sendData);
                sendData.Resize(10);
                DIGITAL.LoadSend("DspSend2", sendData);
                DIGITAL.ClearSend("DspSend1");
                DIGITAL.ClearSend("DspSend2");
            }

#endif

#if 1
// LoadSend Invalid sendData size
            if (option.isSet(OPTION::Negative))
            {
                UnsignedM1D sendData;
                DIGITAL.ClearAllSends();
                DIGITAL.DefineParallelSend("P001", "DspSend1", "DspRefAll", "Group1", 20);
                DIGITAL.LoadSend("DspSend1", sendData);
            }

#endif

#if 1
// LoadSend Ratio Per Site
            if (option.isSet(OPTION::Negative))
            {
                UnsignedS maxWords = 10;
                UnsignedM offset;
                UnsignedM wordCount;
                UnsignedM ratio;
                for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    offset[siteNo] = 0;
                    wordCount[siteNo] = maxWords;
                    ratio[siteNo] = (uint32_t) siteNo;
                }
                UnsignedM1D sendData;
                sendData.Resize(maxWords);

                DIGITAL.ClearAllSends();
                DIGITAL.DefineParallelSend("P001", "DspSend1", "DspRefAll", "Group1", maxWords);
                DIGITAL.LoadSend("DspSend1", sendData, offset, wordCount, ratio);
            }

#endif
#if 1
// LoadSend Ratio 0
            if (option.isSet(OPTION::Negative))
            {
                UnsignedS maxWords = 10;
                UnsignedM offset;
                UnsignedM wordCount;
                UnsignedM ratio;
                for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    offset[siteNo] = 0;
                    wordCount[siteNo] = maxWords;
                    ratio[siteNo] = (uint32_t) 0;
                }
                UnsignedM1D sendData;
                sendData.Resize(maxWords);

                DIGITAL.ClearAllSends();
                DIGITAL.DefineParallelSend("P001", "DspSend1", "DspRefAll", "Group1", maxWords);
                DIGITAL.LoadSend("DspSend1", sendData, offset, wordCount, ratio);
            }

#endif



#if 1
// LoadSend Offset !=0
            if (option.isSet(OPTION::Negative))
            {
                UnsignedS maxWords = 10;
                UnsignedM1D sendData;
                sendData.Resize(maxWords);

                DIGITAL.ClearAllSends();
                DIGITAL.DefineParallelSend("P001", "DspSend1", "DspRefAll", "Group1", maxWords);
                DIGITAL.LoadSend("DspSend1", sendData, 0, 0);  //pass
                DIGITAL.LoadSend("DspSend1", sendData, 1, 3);   //fail
            }

#endif
#if 1
// StartSend Offset !=0
            if (option.isSet(OPTION::Negative))
            {
                UnsignedS maxWords = 10;
                UnsignedM1D sendData;
                sendData.Resize(maxWords);

                DIGITAL.ClearAllSends();
                DIGITAL.DefineParallelSend("P001", "DspSend1", "DspRefAll", "Group1", maxWords);
                DIGITAL.LoadSend("DspSend1", sendData);  //pass
                DIGITAL.StartSend("DspSend1", UnsignedM1D(1,0), UnsignedM1D(1,0), DIGITAL_SEND_SWITCH_START);   //pass
                DIGITAL.StartSend("DspSend1", UnsignedM1D(1,1), UnsignedM1D(1,3), DIGITAL_SEND_SWITCH_START);   //fail
            }

#endif

#if 1
// Start RegSend
            if (option.isSet(OPTION::Negative))
            {
                UnsignedS maxWords = 10;
                UnsignedM1D sendData;
                sendData.Resize(maxWords);

                DIGITAL.ClearAllSends();
                DIGITAL.DefineParallelSend("P001", "DspSend1", "RegRefAll", "Group1", maxWords);
                DIGITAL.LoadSend("DspSend1", sendData);  //pass
                DIGITAL.StartSend("DspSend1", UnsignedM1D(1,0), UnsignedM1D(1,0), DIGITAL_SEND_SWITCH_START);   //pass
                DIGITAL.StartSend("DspSend1", UnsignedM1D(2,1), UnsignedM1D(1,3), DIGITAL_SEND_SWITCH_START);   //fail

                UnsignedM1D offset(1,0);
                UnsignedM1D wordCount(1,0);
                for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    offset[siteNo] = (uint32_t) siteNo;
                    wordCount[siteNo] = (uint32_t) siteNo;
                }
                DIGITAL.StartSend("DspSend1", UnsignedM1D(1,1), UnsignedM1D(1,1), DIGITAL_SEND_SWITCH_START);   //pass
                DIGITAL.StartSend("DspSend1", offset, UnsignedM1D(1,0), DIGITAL_SEND_SWITCH_START);   //fail
                DIGITAL.StartSend("DspSend1", UnsignedM1D(1,0), wordCount, DIGITAL_SEND_SWITCH_START);   //fail
            }

#endif


#if 1
// Load RegSend: Persite value for Offset and WordCount is not supported.
            if (option.isSet(OPTION::Negative))
            {
                UnsignedS maxWords = 10;
                UnsignedM offset;
                UnsignedM wordCount;
                UnsignedM ratio;
                for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    offset[siteNo] = (uint32_t) siteNo;
                    wordCount[siteNo] = maxWords;
                    ratio[siteNo] = (uint32_t) 1;
                }
                UnsignedM1D sendData;
                sendData.Resize(maxWords);

                DIGITAL.ClearAllSends();
                DIGITAL.DefineParallelSend("P001", "DspSend1", "RegRefAll", "Group1", maxWords);
                DIGITAL.LoadSend("DspSend1", sendData, offset, wordCount);
            }

#endif

#if 1
// Load RegSend: Persite value for Offset and WordCount is not supported.
            if (option.isSet(OPTION::Negative))
            {
                UnsignedS maxWords = 10;
                UnsignedM offset;
                UnsignedM wordCount;
                UnsignedM ratio;
                for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    offset[siteNo] = (uint32_t) siteNo;
                    wordCount[siteNo] = maxWords;
                    ratio[siteNo] = (uint32_t) 1;
                }
                UnsignedM1D sendData;
                sendData.Resize(maxWords);

                DIGITAL.ClearAllSends();
                DIGITAL.DefineParallelSend("P001", "DspSend1", "RegRefAll", "Group1", maxWords);
                DIGITAL.LoadSend("DspSend1", sendData, offset, wordCount, ratio);
            }

#endif

#if 1

//DefineParallelSend: WordCount

            if (option.isSet(OPTION::Negative))
            {

                uint32_t maxDspWords = 1 << 31;
                uint32_t maxRspWords = 1 << 12;

                DIGITAL.ClearAllSends();

                if (option.isSet(OPTION::IncorrectlyImplemented))
                {
                    dprintf("\nDefineParallelSend with parameter that is out of range:  WordCount is zero (fail)\n");
                    DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRef1", 0);                  // fail

                }

                if (option.isSet(OPTION::IncorrectlyImplemented))
                {
                    dprintf("\nDefineParallelSend with parameter that is out of range:  WordCount is too big (fail)\n");
                    DIGITAL.DefineParallelSend("P002", "DspSend2", "DspRef2", maxDspWords + 1);    // fail

                }

                dprintf("\nDefineParallelSend (REG) with parameter that is out of range:  WordCount is zero (fail,  but should be 1 error physical driver should ignore nested delete)\n");
                DIGITAL.DefineParallelSend("P000", "RegSend1", "RegRef1", 0);                  // fail

                dprintf("\nDefineParallelSend (REG) with parameter that is out of range  WordCount too big (fail)\n");
                DIGITAL.DefineParallelSend("P002", "RegSend2", "RegRef2", maxRspWords + 1);    // fail
            }
#endif

            ////////////////////////////////////////////////////////////////////
#if 1

// INVALID_PARAMETER:  DefineParallelSend: Grouping Errors

            if (option.isSet(OPTION::Negative))
            {
                DIGITAL.ClearAllSends();
                DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRef1", "Group1", 1);         // pass

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nDefineParallelSend with invalid grouping:  Common Pins (fail)\n");
                    DIGITAL.DefineParallelSend("P000+P002", "DspSend3", "DspRef3", "Group1", 5);    //  fail

                }
            }
#endif

            ////////////////////////////////////////////////////////////////////
#if 1

// INVALID_PARAMETER: DefineSerialSend: Invalid reference(s)

            if (option.isSet(OPTION::Negative))
            {

                DIGITAL.ClearAllSends();

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nDefineSerialSend with invalid reference (fail)\n");
                    DIGITAL.DefineSerialSend("P000", "DspSend1", "$invalid_reference$", "Group1", 1, 8, WORD_LSB_FIRST);    //  fail

                }

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nDefineSerialSend with invalid reference (fail)\n");
                    DIGITAL.DefineSerialSend("P000", "DspSend1", "CaptRef1", "Group1", 1, 8, WORD_LSB_FIRST);               //  fail

                }
            }
#endif

            ////////////////////////////////////////////////////////////////////
#if 1

// INVALID_PARAMETER:  DefineSerialSend: WordCount is Out Of Range

            if (option.isSet(OPTION::Negative))
            {
                uint32_t maxWords = 1 << 28;
                DIGITAL.ClearAllSends();

                if (option.isSet(OPTION::IncorrectlyImplemented))
                {
                    dprintf("\nDefineSerialSend with parameter that is out of range:  WordCount is zero (fail)\n");
                    DIGITAL.DefineSerialSend("P000", "DspSend1", "DspRef1", "Group1", 0, 8, WORD_LSB_FIRST);                // fail
                }

                if (option.isSet(OPTION::IncorrectlyImplemented))
                {
                    dprintf("\nDefineSerialSend with parameter that is out of range: WordCount too big (fail)\n");
                    DIGITAL.DefineSerialSend("P000", "DspSend1", "DspRef1", "Group1", maxWords + 1, 8, WORD_LSB_FIRST);     // fail
                }

            }
#endif
            ////////////////////////////////////////////////////////////////////
#if 1

// INVALID_PARAMETER:  DefineSerialSend: WordSize is Out Of Range

            if (option.isSet(OPTION::Negative))
            {
                DIGITAL.ClearAllSends();

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nDefineSerialSend with parameter that is out of range:  WordSize is zero (fail)\n");
                    DIGITAL.DefineSerialSend("P000", "DspSend1", "DspRef1", "Group1", 1, 0, WORD_LSB_FIRST);    //  fail

                }

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nDefineSerialSend with parameter that is out of range:  WordSize is too big  (fail)\n");
                    DIGITAL.DefineSerialSend("P000", "DspSend1", "DspRef1", "Group1", 1, 129, WORD_LSB_FIRST);  //  fail

                }
            }
#endif

            ////////////////////////////////////////////////////////////////////
#if 1

// INVALID_PARAMETER:  DefineSerialSend: numPins != 1

            if (option.isSet(OPTION::Negative))
            {
                DIGITAL.ClearAllSends();

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nDefineSerialSend with parameter that is incorrect:  Number of Pins != 1 (fail)\n");
                    DIGITAL.DefineSerialSend("P000+P002", "DspSend3", "DspRef3", "Group3", 1, 32, WORD_LSB_FIRST);    // fail

                }
            }
#endif

            ////////////////////////////////////////////////////////////////////
#if 1

//Grouping
            if (option.isSet(OPTION::Positive))
            {
                DIGITAL.ClearAllSends();
                DIGITAL.DefineSerialSend("P000", "DspSend1", "DspRef1", "Group1", 1, 32, WORD_MSB_FIRST);    // pass
                DIGITAL.DefineSerialSend("P002", "DspSend2", "DspRef2", "Group1", 1, 32, WORD_LSB_FIRST);
            }

            if (option.isSet(OPTION::Positive))
            {
                DIGITAL.ClearAllSends();
                DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRef1", "Group1", 1);                      // pass
                DIGITAL.DefineSerialSend("P002", "DspSend2", "DspRef2", "Group1", 1, 32, WORD_MSB_FIRST);    // pass
            }
#endif

            DIGITAL.ClearAllSends();
        }

        //  DspCapture
        {

            ////////////////////////////////////////////////////////////////////
#if 1

// INVALID_PARAMETER: DefineParallelCapture: Invalid reference(s)
            if (option.isSet(OPTION::Negative))
            {
                DIGITAL.ClearAllCaptures();

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nDefineParallelCapture with invalid reference (fail)\n");
                    DIGITAL.DefineParallelCapture("P001", "DspCapt1", "$invalid_reference$", 1);     //  fail

                }

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nDefineParallelCapture with invalid reference (fail)\n");
                    DIGITAL.DefineParallelCapture("P001", "DspCapt1", "DspRef1", 1);     //  fail

                }

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nDefineParallelCapture with invalid reference (fail)\n");
                    DIGITAL.DefineParallelCapture("P001", "DspCapt1", "RegRef1", 1);     //  fail

                }
            }
#endif
            ////////////////////////////////////////////////////////////////////
#if 1

// StartCapture: Compatible Parameters

            if (option.isSet(OPTION::Positive))
            {
                DIGITAL.ClearAllCaptures();                                          // pass
                DIGITAL.DefineParallelCapture("P001", "DspCapt1", "CaptRef1", 8);    // pass
                DIGITAL.DefineParallelCapture("P033", "DspCapt2", "CaptRef2", 8);    // pass
                StringS1D names(2);
                names[0] = "DspCapt1";
                names[1] = "DspCapt2";
                DIGITAL.StartCapture(names);                                          // pass
            }

#endif
            ////////////////////////////////////////////////////////////////////
#if 1

// StartCapture

            if (option.isSet(OPTION::Positive))
            {
                DIGITAL.ClearAllCaptures();                                          // pass
                DIGITAL.DefineParallelCapture("P001", "DspCapt1", "CaptRef1", 8);    // pass
                DIGITAL.DefineParallelCapture("P033", "DspCapt2", "CaptRef2", 9);    // pass

                StringS1D names(2);
                names[0] = "DspCapt1";
                names[1] = "DspCapt2";

                DIGITAL.StartCapture(names);    //  pass
            }

            if (option.isSet(OPTION::Negative))
            {
                DIGITAL.ClearAllCaptures();                                          // pass
                DIGITAL.DefineParallelCapture("P001", "DspCapt1", "CaptRefAll", 8);  // pass
                DIGITAL.DefineParallelCapture("P002", "DspCapt2", "CaptRefAll", 9);  // pass

                StringS1D names(2);
                names[0] = "DspCapt1";
                names[1] = "DspCapt2";

                DIGITAL.StartCapture(names);    //  fail
            }

            ////////////////////////////////////////////////////////////////////
            if (option.isSet(OPTION::Positive))
            {

                DIGITAL.ClearAllCaptures();                                                           // pass
                DIGITAL.DefineParallelCapture("P001", "DspCapt1", "CaptRef1", 8);                     // pass
                DIGITAL.DefineSerialCapture("P033", "DspCapt2", "CaptRef2", 8, 8, WORD_MSB_FIRST);    // pass
                StringS1D names(2);
                names[0] = "DspCapt1";
                names[1] = "DspCapt2";

                DIGITAL.StartCapture(names);    //  pass
            }

            if (option.isSet(OPTION::Negative))
            {

                UnsignedS maxWords = 16;
                UnsignedM1D offset(1, 0);
                for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    offset[siteNo] = (uint32_t) siteNo;
                }

                DIGITAL.DefineParallelCapture("P001", "DspCapt1", "CaptRefAll", maxWords);
                DIGITAL.StartCapture("DspCapt1", offset, UnsignedS1D(1,8) );    //  fail
            }



            ////////////////////////////////////////////////////////////////////
            if (option.isSet(OPTION::Positive))
            {
                DIGITAL.ClearAllCaptures();                                                           // pass
                DIGITAL.DefineSerialCapture("P001", "DspCapt1", "CaptRef1", 8, 8, WORD_LSB_FIRST);    // pass
                DIGITAL.DefineSerialCapture("P033", "DspCapt2", "CaptRef2", 8, 8, WORD_MSB_FIRST);    // pass

                StringS1D names(2);
                names[0] = "DspCapt1";
                names[1] = "DspCapt2";

                DIGITAL.StartCapture(names);                                                          // pass
            }

            ////////////////////////////////////////////////////////////////////
            if (option.isSet(OPTION::Positive))
            {
                DIGITAL.ClearAllCaptures();                                                           // pass
                DIGITAL.DefineSerialCapture("P001", "DspCapt1", "CaptRef1", 8, 8, WORD_LSB_FIRST);    // pass
                DIGITAL.DefineSerialCapture("P033", "DspCapt2", "CaptRef2", 8, 9, WORD_LSB_FIRST);    // pass

                StringS1D names(2);
                names[0] = "DspCapt1";
                names[1] = "DspCapt2";

               DIGITAL.StartCapture(names);   //  pass
            }

#endif

            ////////////////////////////////////////////////////////////////////
#if 1

// INVALID_PARAMETER: DefineSerialCapture: Invalid reference(s)

            if (option.isSet(OPTION::Negative))
            {

                DIGITAL.ClearAllCaptures();

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nDefineSerialCapture with invalid reference (fail)\n");
                    DIGITAL.DefineSerialCapture("P001", "DspCapt1", "$invalid_reference$", 1, 8, WORD_MSB_FIRST);    //  fail

                }

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nDefineSerialCapture with invalid reference (fail)\n");
                    DIGITAL.DefineSerialCapture("P001", "DspCapt1", "DspRef1", 1, 8, WORD_MSB_FIRST);    //  fail
                }

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nDefineSerialCapture with invalid reference (fail)\n");
                    DIGITAL.DefineSerialCapture("P001", "DspCapt1", "RegRef1", 1, 8, WORD_MSB_FIRST);    //  fail

                }
            }
#endif

            ////////////////////////////////////////////////////////////////////
#if 1

// INVALID_PARAMETER: DefineSerialCapture:  OutOfRange 1 <= wordSize <=32

            if (option.isSet(OPTION::Negative))
            {

                DIGITAL.ClearAllCaptures();

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nDefineSerialCapture with parameter that is out of range:  WordSize is too small (fail)\n");
                    DIGITAL.DefineSerialCapture("P001", "DspCapt1", "CaptRef1", 1, 0, WORD_MSB_FIRST);    //  fail

                }

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nDefineSerialCapture with parameter that is out of range:  WordSize is too big   (fail)\n");
                    DIGITAL.DefineSerialCapture("P001", "DspCapt1", "CaptRef1", 1, 129, WORD_MSB_FIRST);   //fail

                }
            }
#endif

            ////////////////////////////////////////////////////////////////////
#if 1

// StartCapture: Incompatible Parameters or Parameters Out Of Range
            if (option.isSet(OPTION::Negative))
            {

                DIGITAL.ClearAllCaptures();

                DIGITAL.DefineSerialCapture("P001", "DspCapt1", "CaptRef1", 1, 8, WORD_MSB_FIRST);    // pass
                UnsignedM1D offset(1, 1);
                UnsignedS1D maxWords(1, 1);

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nStartCapture with incompatible parameters (fail)\n");
                    DIGITAL.StartCapture("DspCapt1", offset, (UnsignedS1D) 0);    //  fail

                }

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nStartCapture with incompatible parameters (fail)\n");
                    DIGITAL.StartCapture("DspCapt1", (UnsignedM1D) 0, maxWords);    //  fail

                }

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nStartCapture with bad parameters (fail)\n");
                    DIGITAL.StartCapture("DspCapt1", offset, maxWords);    //  fail

                }

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nStartCapture with compatible parameters (fail)\n");
                    DIGITAL.StartCapture("DspCapt1", (UnsignedM1D) 0, (UnsignedS1D) 10);    //  fail

                }

            }
#endif

            ////////////////////////////////////////////////////////////////////
#if 1

// ReadCapture: Compatible Parameters
            if (option.isSet(OPTION::Positive))
            {
                DIGITAL.ClearAllCaptures();
                DIGITAL.DefineSerialCapture("P001", "DspCapt1", "CaptRef1", 64, 8, WORD_MSB_FIRST);    // pass

                UnsignedM1D capt;
                UnsignedM count;

                DIGITAL.StartCapture("DspCapt1");                           // pass
                DIGITAL.TestPattern("SimpleBurst", false, TM_PASS);         // pass

                DIGITAL.WaitForCapture("DspCapt1");                         // pass
                DIGITAL.ReadCaptureWordCount("DspCapt1", count, UTL_VOID);  // pass
                DIGITAL.ReadCapture("DspCapt1", capt, UTL_VOID);            // pass
                DIGITAL.ReadCapture("DspCapt1", 11, 33, capt, UTL_VOID);    // pass

            }
#endif
            ////////////////////////////////////////////////////////////////////
#if 1

// ReadCapture: Incompatible Parameters or Parameters Out Of Range

            if (option.isSet(OPTION::Negative))
            {
                DIGITAL.ClearAllCaptures();
                DIGITAL.DefineSerialCapture("P001", "DspCapt1", "CaptRef1", 64, 8, WORD_MSB_FIRST);    // pass

                UnsignedM1D capt;
                UnsignedM offset;

                DIGITAL.StartCapture("DspCapt1");                   // pass
                DIGITAL.TestPattern("SimpleBurst", false, TM_PASS); // pass
                DIGITAL.WaitForCapture("DspCapt1");                 // pass

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    offset[SITE_1] = 15;
                    offset[SITE_2] = 16;

                    dprintf("\nWaitForCapture: Offsets per site are different (fail)\n");
                    DIGITAL.ReadCapture("DspCapt1", offset, 33, capt, UTL_VOID); //  fail

                }
            }

            DIGITAL.ClearAllCaptures();     // pass
        }
    }

#endif
}

////////////////////////////////////////////////////////////////////////////////
TEST(SharedPinsTest)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1_shared");
        CHECK(setupObjects.Valid());

// DSPSEND PARALLEL Shared Pins
#if 1
         // LoadSend() Shared Pin with same data on all sites
        {
            DIGITAL.ClearAllSends();

            DIGITAL.DefineParallelSend("P000_shared+P002_shared+P004", "DspSendParallelShared", "DspRefParallelShared", 128);
            UnsignedM1D sendData(128);
            for(int i = 0; i< 128; i++) sendData.SetValue(i,i);

            EV_CURTP->SetExtendedValidationMode(true);
            UTL_DRIVER_MANAGER::SetExtendedValidation(true);

            DIGITAL.LoadSend("DspSendParallelShared", sendData);

            EV_CURTP->SetExtendedValidationMode(false);
            UTL_DRIVER_MANAGER::SetExtendedValidation(false);

        }
        // LoadSend() Shared Pin with site specific data
        {
            DIGITAL.ClearAllSends();

            DIGITAL.DefineParallelSend("P000_shared+P002_shared+P004", "DspSendParallelShared", "DspRefParallelShared", 128);
            UnsignedM1D sendData(128);
            for(int i = 0; i< 128; i++) sendData.SetValue(i,i);

            sendData[SITE_1][125] = 0; // should throw error since P00_shared and P01_shared are shared pins and site specific data for shared pins are not supported in ExtendedValidationMode
            EV_CURTP->SetExtendedValidationMode(true);
            UTL_DRIVER_MANAGER::SetExtendedValidation(true);

            DIGITAL.LoadSend("DspSendParallelShared", sendData);
            DIGITAL.StartSend("DspSendParallelShared");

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

            sendData[SITE_1][125] = 0; // should throw error since P00_shared is shared pins and site specific data for shared pins are not supported in ExtendedValidationMode
            EV_CURTP->SetExtendedValidationMode(true);
            UTL_DRIVER_MANAGER::SetExtendedValidation(true);

            DIGITAL.LoadSend("DspSendSerialShared", sendData);

            EV_CURTP->SetExtendedValidationMode(false);
            UTL_DRIVER_MANAGER::SetExtendedValidation(false);

        }
#endif

    }
}
////////////////////////////////////////////////////////////////////////////////
TEST(GenericLayerApiTest)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        //  DspSend
        {
            ////////////////////////////////////////////////////////////////////
            DIGITAL.ClearAllSends();

            DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRef1", "Group1", 10);                         // pass
            DIGITAL.DefineSerialSend("P002", "DspSend2", "DspRef2", "Group2", 11, 31, WORD_LSB_FIRST);       // pass
            DIGITAL.DefineParallelSend("P004+P006", "RegRefAll", 30);                                        // pass

            DigitalSendInfoStruct sendInfo;

            sendInfo = DIGITAL.GetSendInfo("DspSend1");

            CHECK_EQUAL(UnsignedS(10), sendInfo.WordCount);
            CHECK_EQUAL(DigitalSendTypeS(DIGITAL_SEND_PARALLEL), sendInfo.Type);
            CHECK_EQUAL(StringS("DspRef1"), sendInfo.SendRef);
            CHECK_EQUAL(PinML("P000"), sendInfo.Pins);
            CHECK_EQUAL(StringS("Group1"), sendInfo.GroupName);

            sendInfo = DIGITAL.GetSendInfo("RegRefAll");

            CHECK_EQUAL(UnsignedS(30), sendInfo.WordCount);
            CHECK_EQUAL(DigitalSendTypeS(DIGITAL_SEND_PARALLEL), sendInfo.Type);
            CHECK_EQUAL(UTL_VOID, sendInfo.SendRef);
            CHECK_EQUAL(PinML("P004+P006"), sendInfo.Pins);
            CHECK_EQUAL(UTL_VOID, sendInfo.GroupName);

            sendInfo = DIGITAL.GetSendInfo("DspSend2");

            CHECK_EQUAL(UnsignedS(11), sendInfo.WordCount);
            CHECK_EQUAL(UnsignedS(31), sendInfo.WordSize);
            CHECK_EQUAL(DigitalSendTypeS(DIGITAL_SEND_SERIAL), sendInfo.Type);
            CHECK_EQUAL(WordOrientationS(WORD_LSB_FIRST), sendInfo.WordOrientation);
            CHECK_EQUAL(StringS("DspRef2"), sendInfo.SendRef);
            CHECK_EQUAL(PinML("P002"), sendInfo.Pins);
            CHECK_EQUAL(StringS("Group2"), sendInfo.GroupName);

            DIGITAL.ClearSend("DspSend2");

            if (option.isSet(OPTION::CorrectlyImplemented))
            {
                dprintf("\nGetSendInfo on  not defined or deleted send (fail)\n");
                sendInfo = DIGITAL.GetSendInfo("DspSend2");  //  fail
            }

        }
        //  DspCapture
        {

            ////////////////////////////////////////////////////////////////////
            DIGITAL.ClearAllCaptures();
            DIGITAL.DefineParallelCapture("P001", "Capt1", "CaptRef1", 22);                // pass
            DIGITAL.DefineSerialCapture("P033", "CaptRef2", 21, 27, WORD_MSB_FIRST);       // pass

            DigitalCaptureInfoStruct captInfo;

            captInfo = DIGITAL.GetCaptureInfo("Capt1");

            CHECK_EQUAL(UnsignedS(22), captInfo.MaxWords);
            CHECK_EQUAL(DigitalSendTypeS(DIGITAL_CAPTURE_PARALLEL), captInfo.Type);
            CHECK_EQUAL(StringS("CaptRef1"), captInfo.CaptureRef);
            CHECK_EQUAL(PinML("P001"), captInfo.Pins);

            captInfo = DIGITAL.GetCaptureInfo("CaptRef2");

            CHECK_EQUAL(UnsignedS(21), captInfo.MaxWords);
            CHECK_EQUAL(UnsignedS(27), captInfo.WordSize);
            CHECK_EQUAL(DigitalSendTypeS(DIGITAL_CAPTURE_SERIAL), captInfo.Type);
            CHECK_EQUAL(WordOrientationS(WORD_MSB_FIRST), captInfo.WordOrientation);
            CHECK_EQUAL(UTL_VOID, captInfo.CaptureRef);
            CHECK_EQUAL(PinML("P033"), captInfo.Pins);

            DIGITAL.ClearCapture("CaptRef2");

            if (option.isSet(OPTION::CorrectlyImplemented))
            {
                dprintf("\nGetCaptureInfo on not defined or deleted capture (fail)\n");
                captInfo = DIGITAL.GetCaptureInfo("CaptRef2");  //  fail

            }
        }

    }
}

////////////////////////////////////////////////////////////////////////////////
TEST(NameSpaceApiTest)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {
        ////////////////////////////////////////////////////////////////////////
        // start with name space 1
        {

            UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
            CHECK(setupObjects.Valid());

            ////////////////////////////////////////////////////////////////////
            //  DspSend
            {
                DIGITAL.ClearAllSends();

                DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRefAll", "Group1", 20);                         // pass

                DigitalSendInfoStruct sendInfo;

                sendInfo = DIGITAL.GetSendInfo("DspSend1");

                CHECK_EQUAL(UnsignedS(20), sendInfo.WordCount);
                CHECK_EQUAL(DigitalSendTypeS(DIGITAL_SEND_PARALLEL), sendInfo.Type);
                CHECK_EQUAL(StringS("DspRefAll"), sendInfo.SendRef);
                CHECK_EQUAL(PinML("P000"), sendInfo.Pins);
                CHECK_EQUAL(StringS("Group1"), sendInfo.GroupName);

                UnsignedM1D sendData(sendInfo.WordCount);

                DIGITAL.LoadSend("DspSend1", sendData);
                DIGITAL.StartSend("DspSend1");
            }

            ////////////////////////////////////////////////////////////////////
            //  DspCapture
            {
                DIGITAL.ClearAllCaptures();
                DIGITAL.DefineParallelCapture("P001", "Capt1", "CaptRefAll", 22);                 // pass

                DigitalCaptureInfoStruct captInfo;

                captInfo = DIGITAL.GetCaptureInfo("Capt1");

                CHECK_EQUAL(UnsignedS(22), captInfo.MaxWords);
                CHECK_EQUAL(DigitalSendTypeS(DIGITAL_CAPTURE_PARALLEL), captInfo.Type);
                CHECK_EQUAL(StringS("CaptRefAll"), captInfo.CaptureRef);
                CHECK_EQUAL(PinML("P001"), captInfo.Pins);

                UnsignedM1D captData;
                DIGITAL.StartCapture("Capt1");
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // switch to name space 2
        {

            UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup2");
            CHECK(setupObjects.Valid());

            ////////////////////////////////////////////////////////////////////
            //  DspSend
            {
                DIGITAL.ClearAllSends();

                DIGITAL.DefineParallelSend("P000", "DspSend1", "DspRef1", "Group1", 10);                         // pass

                DigitalSendInfoStruct sendInfo;
                sendInfo = DIGITAL.GetSendInfo("DspSend1");

                CHECK_EQUAL(UnsignedS(10), sendInfo.WordCount);
                CHECK_EQUAL(DigitalSendTypeS(DIGITAL_SEND_PARALLEL), sendInfo.Type);
                CHECK_EQUAL(StringS("DspRef1"), sendInfo.SendRef);
                CHECK_EQUAL(PinML("P000"), sendInfo.Pins);
                CHECK_EQUAL(StringS("Group1"), sendInfo.GroupName);
            }

            ////////////////////////////////////////////////////////////////////
            //  DspCapture
            {

                DIGITAL.ClearAllCaptures();
                DIGITAL.DefineSerialCapture("P033", "Capt1", "CaptRef2", 21, 27, WORD_MSB_FIRST);       // pass

                DigitalCaptureInfoStruct captInfo;
                captInfo = DIGITAL.GetCaptureInfo("Capt1");

                CHECK_EQUAL(UnsignedS(21), captInfo.MaxWords);
                CHECK_EQUAL(UnsignedS(27), captInfo.WordSize);
                CHECK_EQUAL(DigitalSendTypeS(DIGITAL_CAPTURE_SERIAL), captInfo.Type);
                CHECK_EQUAL(WordOrientationS(WORD_MSB_FIRST), captInfo.WordOrientation);
                CHECK_EQUAL(StringS("CaptRef2"), captInfo.CaptureRef);
                CHECK_EQUAL(PinML("P033"), captInfo.Pins);
            }

        }

        ////////////////////////////////////////////////////////////////////////
        // back to name space 1. All waveform defined in name space 1 shall exist
        {
            UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
            CHECK(setupObjects.Valid());

            ////////////////////////////////////////////////////////////////////
            //  DspSend
            {
                DigitalSendInfoStruct sendInfo;

                sendInfo = DIGITAL.GetSendInfo("DspSend1");

                CHECK_EQUAL(UnsignedS(20), sendInfo.WordCount);
                CHECK_EQUAL(DigitalSendTypeS(DIGITAL_SEND_PARALLEL), sendInfo.Type);
                CHECK_EQUAL(StringS("DspRefAll"), sendInfo.SendRef);
                CHECK_EQUAL(PinML("P000"), sendInfo.Pins);
                CHECK_EQUAL(StringS("Group1"), sendInfo.GroupName);

                UnsignedM1D sendData(sendInfo.WordCount);
                DIGITAL.LoadSend("DspSend1", sendData);
                DIGITAL.StartSend("DspSend1");
            }

            ////////////////////////////////////////////////////////////////////
            //  DspCapture
            {
                DigitalCaptureInfoStruct captInfo;

                captInfo = DIGITAL.GetCaptureInfo("Capt1");

                CHECK_EQUAL(UnsignedS(22), captInfo.MaxWords);
                CHECK_EQUAL(DigitalSendTypeS(DIGITAL_CAPTURE_PARALLEL), captInfo.Type);
                CHECK_EQUAL(StringS("CaptRefAll"), captInfo.CaptureRef);
                CHECK_EQUAL(PinML("P001"), captInfo.Pins);

                UnsignedM1D captData;
                DIGITAL.StartCapture("Capt1");
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // back to name space 2. All waveform defined in name space 2 shall exist
        {
            UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup2");
            CHECK(setupObjects.Valid());

            ////////////////////////////////////////////////////////////////////
            //  DspSend
            {
                DigitalSendInfoStruct sendInfo;
                sendInfo = DIGITAL.GetSendInfo("DspSend1");

                CHECK_EQUAL(UnsignedS(10), sendInfo.WordCount);
                CHECK_EQUAL(DigitalSendTypeS(DIGITAL_SEND_PARALLEL), sendInfo.Type);
                CHECK_EQUAL(StringS("DspRef1"), sendInfo.SendRef);
                CHECK_EQUAL(PinML("P000"), sendInfo.Pins);
                CHECK_EQUAL(StringS("Group1"), sendInfo.GroupName);

                // Delete All waveforms in name space 2
                DIGITAL.ClearAllSends();
            }

            ////////////////////////////////////////////////////////////////////
            //  DspCapture
            {

                DigitalCaptureInfoStruct captInfo;
                captInfo = DIGITAL.GetCaptureInfo("Capt1");

                CHECK_EQUAL(UnsignedS(21), captInfo.MaxWords);
                CHECK_EQUAL(UnsignedS(27), captInfo.WordSize);
                CHECK_EQUAL(DigitalSendTypeS(DIGITAL_CAPTURE_SERIAL), captInfo.Type);
                CHECK_EQUAL(WordOrientationS(WORD_MSB_FIRST), captInfo.WordOrientation);
                CHECK_EQUAL(StringS("CaptRef2"), captInfo.CaptureRef);
                CHECK_EQUAL(PinML("P033"), captInfo.Pins);

                // Delete All waveforms in name space 2
                DIGITAL.ClearAllCaptures();
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // back to name space 1. All waveform defined in name space 1 shall exist
        {

            UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
            CHECK(setupObjects.Valid());

            ////////////////////////////////////////////////////////////////////
            //  DspSend
            {
                DigitalSendInfoStruct sendInfo;

                sendInfo = DIGITAL.GetSendInfo("DspSend1");

                CHECK_EQUAL(UnsignedS(20), sendInfo.WordCount);
                CHECK_EQUAL(DigitalSendTypeS(DIGITAL_SEND_PARALLEL), sendInfo.Type);
                CHECK_EQUAL(StringS("DspRefAll"), sendInfo.SendRef);
                CHECK_EQUAL(PinML("P000"), sendInfo.Pins);
                CHECK_EQUAL(StringS("Group1"), sendInfo.GroupName);
            }

            ////////////////////////////////////////////////////////////////////
            //  DspCapture
            {
                DigitalCaptureInfoStruct captInfo;

                captInfo = DIGITAL.GetCaptureInfo("Capt1");

                CHECK_EQUAL(UnsignedS(22), captInfo.MaxWords);
                CHECK_EQUAL(DigitalSendTypeS(DIGITAL_CAPTURE_PARALLEL), captInfo.Type);
                CHECK_EQUAL(StringS("CaptRefAll"), captInfo.CaptureRef);
                CHECK_EQUAL(PinML("P001"), captInfo.Pins);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // back to name space 2. All waveform in name space 2 have been deleted previously, so some calls fail
        {
            UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup2");
            CHECK(setupObjects.Valid());

            ////////////////////////////////////////////////////////////////////
            //  DspSend
            {
                DigitalSendInfoStruct sendInfo;

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nGetSendInfo on  not defined or deleted send  (fail)\n");
                    sendInfo = DIGITAL.GetSendInfo("DspSend1"); //  fail

                }
            }

            ////////////////////////////////////////////////////////////////////
            //  DspCapture
            {

                DigitalCaptureInfoStruct captInfo;

                if (option.isSet(OPTION::CorrectlyImplemented))
                {
                    dprintf("\nGetCaptureInfo on not defined or deleted capture\n");
                    captInfo = DIGITAL.GetCaptureInfo("Capt1");  //  fail
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // back again to name space 1. All waveform defined in name space 1 shall exist. This time is to physical driver to handle  rest of API calls
        {

            UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
            CHECK(setupObjects.Valid());

            ////////////////////////////////////////////////////////////////////
            //  DspSend
            {
                DigitalSendInfoStruct sendInfo;

                sendInfo = DIGITAL.GetSendInfo("DspSend1");

                CHECK_EQUAL(UnsignedS(20), sendInfo.WordCount);
                CHECK_EQUAL(DigitalSendTypeS(DIGITAL_SEND_PARALLEL), sendInfo.Type);
                CHECK_EQUAL(StringS("DspRefAll"), sendInfo.SendRef);
                CHECK_EQUAL(PinML("P000"), sendInfo.Pins);
                CHECK_EQUAL(StringS("Group1"), sendInfo.GroupName);

                UnsignedM1D sendData(sendInfo.WordCount);
                DIGITAL.LoadSend("DspSend1", sendData);
                DIGITAL.StartSend("DspSend1");
            }

            ////////////////////////////////////////////////////////////////////
            //  DspCapture
            {
                DigitalCaptureInfoStruct captInfo;

                captInfo = DIGITAL.GetCaptureInfo("Capt1");

                CHECK_EQUAL(UnsignedS(22), captInfo.MaxWords);
                CHECK_EQUAL(DigitalSendTypeS(DIGITAL_CAPTURE_PARALLEL), captInfo.Type);
                CHECK_EQUAL(StringS("CaptRefAll"), captInfo.CaptureRef);
                CHECK_EQUAL(PinML("P001"), captInfo.Pins);

                UnsignedM1D captData;
                if (option.isSet(OPTION::IncorrectlyImplemented))
                {
                    dprintf("\nThese calls must pass. On fail, it means that DIGITAL.ClearAllCaptures() executed in name space 2 affects on name space 1\n");
                    DIGITAL.StartCapture("Capt1");

                }
            }
        }
    }
}

/////////////////////////////// Done ///////////////////////////////////////////

