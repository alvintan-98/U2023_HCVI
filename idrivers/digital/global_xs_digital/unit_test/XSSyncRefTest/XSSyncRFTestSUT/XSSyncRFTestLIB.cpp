#include <cstdint>
#include <cstdarg>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <string>

#include "UnisonInclude.h"
#include "UnisonRelease.h"
#include <unit_test/LtxUtso.h>

////////////////////////////////////////////////////////////////////////////////
using namespace UTL;
using namespace std;

#define LOCAL static
////////////////////////////////////////////////////////////////////////////////
LOCAL std::string className(const std::string& prettyFunction);
#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

class EntryExitMessage;
#define PrintEntryExitMessage() EntryExitMessage entryExitMessage(__FILE__, __LINE__, __CLASS_NAME__)

////////////////////////////////////////////////////////////////////////////////
static void verbose(uint32_t indent, int line, const char* func, const char* msg)
{
    cout << "    " << std::setfill ('0') << std::setw (4) << line 
         << ": " << std::setfill (' ') << std::setw (26) << func 
         << ":" << (indent == 1 ? "    " : "        ")
         << "\"" << msg << "\""
         << endl;
}

#define stringize(s) #s
#define XSTR(s) stringize(s)
#define FAIL(text) ( verbose(2,__LINE__,__FUNCTION__,XSTR(text)), text)
#define PASS(text) ( verbose(2,__LINE__,__FUNCTION__,XSTR(text)),  text)
#define TEXT(text) ( verbose(1,__LINE__,__CLASS_NAME__.c_str(),XSTR(text)),  text)

void ErrorCondition(const char *text) 
{ 
    cout << "-- ERROR CONDITION \"" << text << "\" --" << endl; 
}

void dprintf(const char* format, ...)
{
    char msg[1024];
    va_list arglist;
    va_start(arglist, format);
    vsprintf(msg, format, arglist);
    va_end(arglist);
    uint32_t len = strlen(msg);
    if (len > 0)
        msg[len - 1] = '\0';
    cout << "    -- " << msg << " --" << endl;
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
LOCAL std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos)
        return "::";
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
        cout << "================================================================" << endl;
        cout << "Entering TEST(" << mTestName << ") " << mFileName << ":" << mLineNo << endl;
    }

    ~EntryExitMessage()
    {
        cout << "Exiting  TEST(" << mTestName  << ")" << endl << endl;
    }

private:
    string mFileName;
    uint32_t mLineNo;
    string mTestName;
};

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
static void setupRfDig(const PinML &actors)
{
    // Setup RF pin as dighsb
    RF.SetMeasure(actors, RF_SCALAR, -10.0, 3.5e9, 3e3, 1, RF_AVERAGE_UTP);   //uses 3.072MHz sample rate
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void setupRfAwg1Tone(const PinML &actors)
{
    // Setup RF pin as awghsb
    RF.DefineSineWaveform("sineWave", actors, 50e6, 0.16e6, 90.0, RF_MODULATION_I);
    RF.DefineSineWaveform("sineWave", actors, 50e6, 0.16e6, 0.0, RF_MODULATION_Q);
    RF.LoadWaveform("sineWave", RF_TONE_1);
    RF.ConnectAWG(actors, RF_MODULATION_I_Q);
    RF.SetWaveformSampleRate("sineWave", 65.536e6, RF_MODULATION_I_Q);
    RF.SetWaveformFilterFrequency("sineWave", 50.0e6, RF_MODULATION_I_Q);
    RF.SelectWaveform("sineWave", actors, RF_MODULATION_I_Q);
    RF.SetAWGCommonModeOffset(actors, 0.0, RF_MODULATION_I_Q);
    RF.SetAWGGain(actors, 0.5, DSP_ANALOG_GAIN, RF_MODULATION_I_Q);
    RF.SetAWGGain(actors, 1.0, DSP_DIGITAL_GAIN, RF_MODULATION_I_Q);
    RF.SetSource(actors, -10.0, 2.4e9);
    RF.EnableModulation(actors);
}


static PinM sysOut1("SysOut1");  // S1= @SYSTRIGOUT1 S2= @SYSTRIGOUT2
static PinM sysOut2("SysOut2");  // S1= @SYSTRIGOUT3 S2= @SYSTRIGOUT4
static PinM sysOut3("SysOut3");  // S1= @SYSTRIGOUT5 S2= @SYSTRIGOUT6
static PinM sysOut4("SysOut4");  // S1= @SYSTRIGOUT7 S2= @SYSTRIGOUT8

static PinM sysIn1("SysIn1");    // S1= @SYSTRIGIN1  S2= @SYSTRIGIN2
static PinM sysIn2("SysIn2");    // S1= @SYSTRIGIN3  S2= @SYSTRIGIN4
static PinM sysIn3("SysIn3");    // S1= @SYSTRIGIN5  S2= @SYSTRIGIN6
static PinM sysIn4("SysIn4");    // S1= @SYSTRIGIN7  S2= @SYSTRIGIN8

static PinM fx1("FX1");
static PinM fx2("FX2");

static PinM rf1("RF1");          // S1= @RF32_1      S2= @RF32_2
static PinM rf2("RF2");          // S1= @RF32_3      S2= @RF32_4
static PinM rf3("RF3");          // S1= @RF32_5      S2= @RF32_6
static PinM rf4("RF4");          // S1= @RF32_7      S2= @RF32_8

static PinM dig1("DIG1");        // S1= @DIG_1_AP    S2= @DIG_2_AP
static PinM awg1("AWG1");        // S1= @AWG_1_AP    S2= @AWG_1_AP

namespace pos
{
    void fx_to_dig(StringS ref1, PinM generator1, PinM actor1)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s\n", (const char*) generator1.GetName(), (const char*) actor1.GetName());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( DIGITAL.ConnectSyncRefTrigger(ref1, generator1, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));
        PASS( DSP.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( DSP.DisconnectTrigger(actor1, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());
    }

    void fx_to_rf(StringS ref1, PinM generator1, PinM actor1)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s\n", (const char*) generator1.GetName(), (const char*) actor1.GetName());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( RF.DefineSetup("setup", actor1, RF_MEASURE_VECTOR));
        PASS( RF.ResolveSetup("setup"));

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( RF.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1));

        ///////////////////////////////////////////////////////////////////////
        // Other setup
        PASS( setupRfDig(actor1));
        PASS( RF.Prepare());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( DIGITAL.ConnectSyncRefTrigger(ref1, generator1, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));

        PASS( RF.StartMeasure(actor1));
        ///////////////////////////////////////////////////////////////////////
        // cleanup

        PASS( RF.DisconnectTrigger(actor1, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());

        PASS( RF.DeleteSetup("setup"));
    }

    void fx_to_rf_rf(StringS ref1, PinM generator1, PinM actor1, PinM actor2)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s + %s\n", (const char*) generator1.GetName(), (const char*) actor1.GetName(), (const char*) actor2.GetName());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( RF.DefineSetup("setup", actor1, RF_SOURCE_MOD));
        PASS( RF.DefineSetup ("setup", actor2, RF_MEASURE));
        PASS( RF.ResolveSetup("setup"));

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( RF.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.ConnectTrigger(actor2, DSP_TRIGGER_START, ref1));

        ///////////////////////////////////////////////////////////////////////
        // Other setup
        PASS( setupRfAwg1Tone(actor1));
        PASS( setupRfDig(actor2));
        PASS( RF.Prepare());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( DIGITAL.ConnectSyncRefTrigger(ref1, generator1, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));

        PASS( RF.StartAWG(actor1,RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.StartMeasure(actor2));
        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( RF.DisconnectTrigger(actor1, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.DisconnectTrigger(actor2, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());

        PASS(RF.DeleteSetup("setup"));

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( RF.DefineSetup("setup", actor1, RF_MEASURE));
        PASS( RF.DefineSetup ("setup", actor2, RF_MEASURE));
        PASS( RF.ResolveSetup("setup"));

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( RF.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1));
        PASS( RF.ConnectTrigger(actor2, DSP_TRIGGER_START, ref1));

        ///////////////////////////////////////////////////////////////////////
        // Other setup
        PASS( setupRfDig(actor1));
        PASS( setupRfDig(actor2));
        PASS( RF.Prepare());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( DIGITAL.ConnectSyncRefTrigger(ref1, generator1, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));

        PASS( RF.StartMeasure(actor1));
        PASS( RF.StartMeasure(actor2));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( RF.DisconnectTrigger(actor1, DSP_TRIGGER_START));
        PASS( RF.DisconnectTrigger(actor2, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());

        PASS(RF.DeleteSetup("setup"));
    }

    void fx_to_rf_and_fx_to_rf(StringS ref1, PinM generator1, PinM actor1, StringS ref2, PinM generator2, PinM actor2)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s and Generator %s to Actor %s. One Setup\n", (const char*) generator1.GetName(), (const char*) actor1.GetName(), (const char*) generator2.GetName(), (const char*) actor2.GetName());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( RF.DefineSetup("setup", actor1, RF_SOURCE_MOD));
        PASS( RF.DefineSetup ("setup", actor2, RF_MEASURE));
        PASS( RF.ResolveSetup("setup"));

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( RF.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.ConnectTrigger(actor2, DSP_TRIGGER_START, ref2));

        ///////////////////////////////////////////////////////////////////////
        // Other setup
        PASS( setupRfAwg1Tone(actor1));
        PASS( setupRfDig(actor2));
        PASS( RF.Prepare());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( DIGITAL.ConnectSyncRefTrigger(ref1, generator1, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));
        PASS( DIGITAL.ConnectSyncRefTrigger(ref2, generator2, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));

        PASS( RF.StartAWG(actor1,RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.StartMeasure(actor2));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( RF.DisconnectTrigger(actor1, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.DisconnectTrigger(actor2, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());

        PASS(RF.DeleteSetup("setup"));

        dprintf("Generator %s to Actor %s and Generator %s to Actor %s. Two Setups\n", (const char*) generator1.GetName(), (const char*) actor1.GetName(), (const char*) generator2.GetName(), (const char*) actor2.GetName());

        ///////////////////////////////////////////////////////////////////////
        // 2 separate setups
        PASS( RF.DefineSetup("setup1", actor1, RF_SOURCE_MOD));
        PASS( RF.ResolveSetup("setup1"));

        PASS( RF.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( setupRfAwg1Tone(actor1));

        PASS( RF.DefineSetup ("setup2", actor2, RF_MEASURE));
        PASS( RF.ResolveSetup("setup2"));

        PASS( RF.ConnectTrigger(actor2, DSP_TRIGGER_START, ref2));
        PASS( setupRfDig(actor2));

        PASS( RF.Prepare());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( DIGITAL.ConnectSyncRefTrigger(ref1, generator1, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));
        PASS( DIGITAL.ConnectSyncRefTrigger(ref2, generator2, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));

        PASS( RF.StartAWG(actor1,RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.StartMeasure(actor2));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( RF.DisconnectTrigger(actor1, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.DisconnectTrigger(actor2, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());

        PASS(RF.DeleteSetup("setup1"));
        PASS(RF.DeleteSetup("setup2"));
    }

    void pat_to_dig(StringS burst, StringS ref1, PinM actor1)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s\n", (const char*) ref1, (const char*) actor1.GetName());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( DIGITAL.ConnectSyncRefs(burst));
        PASS( DSP.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1));

        ///////////////////////////////////////////////////////////////////////
        //
        TMResultM result = PASS (DIGITAL.TestPattern(burst, false, TM_PASS));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( DSP.DisconnectTrigger(actor1, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());
    }

    void pat_to_rf(StringS burst, StringS ref1, PinM actor1)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s\n", (const char*) ref1, (const char*) actor1.GetName());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( RF.DefineSetup("setup", actor1, RF_MEASURE_VECTOR));
        PASS( RF.ResolveSetup("setup"));

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( RF.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1));

        ///////////////////////////////////////////////////////////////////////
        // Other setup
        PASS( setupRfDig(actor1));
        FAIL( RF.Prepare());

        PASS( DIGITAL.ConnectSyncRefs(burst));
        PASS( RF.StartMeasure(actor1));

        ///////////////////////////////////////////////////////////////////////
        //
        TMResultM result = PASS (DIGITAL.TestPattern(burst, false, TM_PASS));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( RF.DisconnectTrigger(actor1, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());

        PASS( RF.DeleteSetup("setup"));
    }

    void pat_to_rf_rf(StringS burst, StringS ref1, PinM actor1, PinM actor2)
    {

        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s + %s\n", (const char*) ref1, (const char*) actor1.GetName(), (const char*) actor2.GetName());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( RF.DefineSetup("setup", actor1, RF_SOURCE_MOD));
        PASS( RF.DefineSetup ("setup", actor2, RF_MEASURE));
        PASS( RF.ResolveSetup("setup"));

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( RF.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.ConnectTrigger(actor2, DSP_TRIGGER_START, ref1));

        ///////////////////////////////////////////////////////////////////////
        // Other setup
        PASS( setupRfAwg1Tone(actor1));
        PASS( setupRfDig(actor2));
        FAIL( RF.Prepare());

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( DIGITAL.ConnectSyncRefs(burst));
        PASS( RF.StartAWG(actor1,RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.StartMeasure(actor2));

        ///////////////////////////////////////////////////////////////////////
        //
        TMResultM result = PASS (DIGITAL.TestPattern(burst, false, TM_PASS));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( RF.DisconnectTrigger(actor1, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.DisconnectTrigger(actor2, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());

        PASS(RF.DeleteSetup("setup"));
    }

    void pat_to_sys_and_pat_to_sys(StringS burst, StringS ref1, PinM actor1, StringS ref2, PinM actor2)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s and Generator %s to Actor %s\n", (const char*) ref1, (const char*) actor1.GetName(), (const char*) ref2, (const char*) actor2.GetName());

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( DIGITAL.ConnectSyncRefs(burst));
        PASS( SYS.ConnectSyncRef(actor1, ref1));
        PASS( SYS.ConnectSyncRef(actor2, ref2));

        ///////////////////////////////////////////////////////////////////////
        //
        TMResultM result = PASS (DIGITAL.TestPattern(burst, false, TM_PASS));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS(SYS.DisconnectSyncRef(actor1));
        PASS(SYS.DisconnectSyncRef(actor2));
        PASS( DIGITAL.DisconnectSyncRefs());
    }

    void pat_to_rf_and_pat_to_rf(StringS burst, StringS ref1, PinM actor1, StringS ref2, PinM actor2)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s and Generator %s to Actor %s...\n", (const char*) ref1, (const char*) actor1.GetName(), (const char*) ref2, (const char*) actor2.GetName());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( RF.DefineSetup("setup", actor1, RF_SOURCE_MOD));
        PASS( RF.DefineSetup ("setup", actor2, RF_MEASURE));
        PASS( RF.ResolveSetup("setup"));

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( RF.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.ConnectTrigger(actor2, DSP_TRIGGER_START, ref2));

        ///////////////////////////////////////////////////////////////////////
        // Other setup
        PASS( setupRfAwg1Tone(actor1));
        PASS( setupRfDig(actor2));
        FAIL( RF.Prepare());

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( DIGITAL.ConnectSyncRefs(burst));
        PASS( RF.StartAWG(actor1,RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.StartMeasure(actor2));

        ///////////////////////////////////////////////////////////////////////
        //
        TMResultM result = PASS (DIGITAL.TestPattern(burst, false, TM_PASS));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( RF.DisconnectTrigger(actor1, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.DisconnectTrigger(actor2, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());

        PASS(RF.DeleteSetup("setup"));
    }

    void pin_to_sys_and_pat_to_sys(StringS ref1, PinM generator1, PinM actor1, StringS burst, StringS ref2, PinM actor2)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s and Generator %s to Actor %s\n", (const char*) generator1.GetName(), (const char*) actor1.GetName(),(const char*) ref2, (const char*) actor2.GetName());

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( DIGITAL.ConnectSyncRefs(burst));
        PASS( DIGITAL.ConnectSyncRefTrigger(ref1, generator1, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));

        PASS( SYS.ConnectSyncRef(actor1, ref1));
        PASS( SYS.ConnectSyncRef(actor2, ref2));
        ///////////////////////////////////////////////////////////////////////
        //
        TMResultM result = PASS (DIGITAL.TestPattern(burst, false, TM_PASS));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS(SYS.DisconnectSyncRef(actor1));
        PASS(SYS.DisconnectSyncRef(actor2));
        PASS( DIGITAL.DisconnectSyncRefs());
    }

    void pin_to_rf_and_pat_to_rf(StringS ref1, PinM generator1, PinM actor1, StringS burst, StringS ref2, PinM actor2)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s and Generator %s to Actor %s\n", (const char*) generator1.GetName(), (const char*) actor1.GetName(),(const char*) ref2, (const char*) actor2.GetName());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( RF.DefineSetup("setup", actor1, RF_SOURCE_MOD));
        PASS( RF.DefineSetup ("setup", actor2, RF_MEASURE));
        PASS( RF.ResolveSetup("setup"));

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( RF.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.ConnectTrigger(actor2, DSP_TRIGGER_START, ref2));

        ///////////////////////////////////////////////////////////////////////
        // Other setup
        PASS( setupRfAwg1Tone(actor1));
        PASS( setupRfDig(actor2));
        FAIL( RF.Prepare());

        ///////////////////////////////////////////////////////////////////////
        PASS( DIGITAL.ConnectSyncRefs(burst));
        PASS( DIGITAL.ConnectSyncRefTrigger(ref1, generator1, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));

        PASS( RF.StartAWG(actor1,RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.StartMeasure(actor2));

        ///////////////////////////////////////////////////////////////////////
        //
        TMResultM result = PASS (DIGITAL.TestPattern(burst, false, TM_PASS));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( RF.DisconnectTrigger(actor1, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.DisconnectTrigger(actor2, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());

        PASS(RF.DeleteSetup("setup"));
    }
} // namespace pos

namespace neg
{
    map<string, bool> omitCall;

    void fx_to_dig(StringS ref1, PinM generator1, PinM actor1)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s\n", (const char*) generator1.GetName(), (const char*) actor1.GetName());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( DIGITAL.ConnectSyncRefTrigger(ref1, generator1, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));
        PASS( DSP.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( DSP.DisconnectTrigger(actor1, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());
    }

    void fx_to_rf(StringS ref1, PinM generator1, PinM actor1)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s\n", (const char*) generator1.GetName(), (const char*) actor1.GetName());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( RF.DefineSetup("setup", actor1, RF_MEASURE_VECTOR));
        if (!omitCall["RF.ResolveSetup"]) PASS( RF.ResolveSetup("setup"));

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( RF.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1));

        ///////////////////////////////////////////////////////////////////////
        // Other setup
        PASS( setupRfDig(actor1));
        if (!omitCall["RF.Prepare"]) PASS( RF.Prepare());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( DIGITAL.ConnectSyncRefTrigger(ref1, generator1, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));
        PASS( RF.StartMeasure(actor1));

        ///////////////////////////////////////////////////////////////////////
        // cleanup

        PASS( RF.DisconnectTrigger(actor1, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());

        PASS( RF.DeleteSetup("setup"));
    }

    void fx_to_rf_rf(StringS ref1, PinM generator1, PinM actor1, PinM actor2)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s + %s\n", (const char*) generator1.GetName(), (const char*) actor1.GetName(), (const char*) actor2.GetName());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( RF.DefineSetup("setup", actor1, RF_SOURCE_MOD));
        PASS( RF.DefineSetup ("setup", actor2, RF_MEASURE));
        if (!omitCall["RF.ResolveSetup"]) PASS( RF.ResolveSetup("setup"));

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( RF.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.ConnectTrigger(actor2, DSP_TRIGGER_START, ref1));

        ///////////////////////////////////////////////////////////////////////
        // Other setup
        PASS( setupRfAwg1Tone(actor1));
        PASS( setupRfDig(actor2));
        if (!omitCall["RF.Prepare"]) PASS( RF.Prepare());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( DIGITAL.ConnectSyncRefTrigger(ref1, generator1, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));

        PASS( RF.StartAWG(actor1,RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.StartMeasure(actor2));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( RF.DisconnectTrigger(actor1, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.DisconnectTrigger(actor2, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());

        PASS(RF.DeleteSetup("setup"));

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( RF.DefineSetup("setup", actor1, RF_MEASURE));
        PASS( RF.DefineSetup ("setup", actor2, RF_MEASURE));
        if (!omitCall["RF.ResolveSetup"]) PASS( RF.ResolveSetup("setup"));

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( RF.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1));
        PASS( RF.ConnectTrigger(actor2, DSP_TRIGGER_START, ref1));

        ///////////////////////////////////////////////////////////////////////
        // Other setup
        PASS( setupRfDig(actor1));
        PASS( setupRfDig(actor2));
        if (!omitCall["RF.Prepare"]) PASS( RF.Prepare());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( DIGITAL.ConnectSyncRefTrigger(ref1, generator1, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));

        PASS( RF.StartMeasure(actor1));
        PASS( RF.StartMeasure(actor2));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( RF.DisconnectTrigger(actor1, DSP_TRIGGER_START));
        PASS( RF.DisconnectTrigger(actor2, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());

        PASS(RF.DeleteSetup("setup"));
    }

    void fx_to_rf_and_fx_to_rf(StringS ref1, PinM generator1, PinM actor1, StringS ref2, PinM generator2, PinM actor2)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s and Generator %s to Actor %s. One Setup No Prepare,\n", (const char*) generator1.GetName(), (const char*) actor1.GetName(), (const char*) generator2.GetName(), (const char*) actor2.GetName());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( RF.DefineSetup("setup", actor1, RF_SOURCE_MOD));
        PASS( RF.DefineSetup ("setup", actor2, RF_MEASURE));
        if (!omitCall["RF.ResolveSetup"]) PASS( RF.ResolveSetup("setup"));

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( RF.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.ConnectTrigger(actor2, DSP_TRIGGER_START, ref2));

        ///////////////////////////////////////////////////////////////////////
        // Other setup
        PASS( setupRfAwg1Tone(actor1));
        PASS( setupRfDig(actor2));
        if (!omitCall["RF.Prepare"]) PASS( RF.Prepare());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( DIGITAL.ConnectSyncRefTrigger(ref1, generator1, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));
        PASS( DIGITAL.ConnectSyncRefTrigger(ref2, generator2, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));

        PASS( RF.StartAWG(actor1,RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.StartMeasure(actor2));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( RF.DisconnectTrigger(actor1, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.DisconnectTrigger(actor2, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());

        PASS(RF.DeleteSetup("setup"));

        dprintf("Generator %s to Actor %s and Generator %s to Actor %s. Wrong Order\n", (const char*) generator1.GetName(), (const char*) actor1.GetName(), (const char*) generator2.GetName(), (const char*) actor2.GetName());

        ///////////////////////////////////////////////////////////////////////
        // 2 separate setups
        PASS( RF.DefineSetup("setup1", actor1, RF_SOURCE_MOD));
        if (!omitCall["RF.ResolveSetup"]) PASS( RF.ResolveSetup("setup1"));

        PASS( RF.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( setupRfAwg1Tone(actor1));
        if (!omitCall["RF.Prepare"]) PASS( RF.Prepare());

        PASS( RF.DefineSetup ("setup2", actor2, RF_MEASURE));
        if (!omitCall["RF.ResolveSetup"]) PASS( RF.ResolveSetup("setup2"));

        PASS( RF.ConnectTrigger(actor2, DSP_TRIGGER_START, ref2));
        PASS( setupRfDig(actor2));

        if (!omitCall["RF.Prepare"]) PASS( RF.Prepare());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( DIGITAL.ConnectSyncRefTrigger(ref1, generator1, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));
        PASS( DIGITAL.ConnectSyncRefTrigger(ref2, generator2, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));

        PASS( RF.StartAWG(actor1,RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.StartMeasure(actor2));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( RF.DisconnectTrigger(actor1, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.DisconnectTrigger(actor2, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());

        PASS(RF.DeleteSetup("setup1"));
        PASS(RF.DeleteSetup("setup2"));
    }

    void pat_to_dig(StringS burst, StringS ref1, PinM actor1)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s\n", (const char*) ref1, (const char*) actor1.GetName());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( DIGITAL.ConnectSyncRefs(burst));
        PASS( DSP.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1));

        ///////////////////////////////////////////////////////////////////////
        //
        TMResultM result = PASS (DIGITAL.TestPattern(burst, false, TM_PASS));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( DSP.DisconnectTrigger(actor1, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());
    }

    void pat_to_rf(StringS burst, StringS ref1, PinM actor1)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s\n", (const char*) ref1, (const char*) actor1.GetName());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( RF.DefineSetup("setup", actor1, RF_MEASURE_VECTOR));
        if (!omitCall["RF.ResolveSetup"]) PASS( RF.ResolveSetup("setup"));

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( RF.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1));

        ///////////////////////////////////////////////////////////////////////
        // Other setup
        PASS( setupRfDig(actor1));

        if (!omitCall["RF.Prepare"]) PASS( RF.Prepare());

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        if (!omitCall["DIGITAL.ConnectSyncRefs"]) PASS( DIGITAL.ConnectSyncRefs(burst));

        ///////////////////////////////////////////////////////////////////////
        // Start
        PASS( RF.StartMeasure(actor1));

        ///////////////////////////////////////////////////////////////////////
        //
        TMResultM result = PASS (DIGITAL.TestPattern(burst, false, TM_PASS));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( RF.DisconnectTrigger(actor1, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());

        PASS( RF.DeleteSetup("setup"));
    }

    void pat_to_rf_rf(StringS burst, StringS ref1, PinM actor1, PinM actor2)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s + %s\n", (const char*) ref1, (const char*) actor1.GetName(), (const char*) actor2.GetName());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( RF.DefineSetup("setup", actor1, RF_SOURCE_MOD));
        PASS( RF.DefineSetup ("setup", actor2, RF_MEASURE));
        if (!omitCall["RF.ResolveSetup"]) PASS( RF.ResolveSetup("setup"));

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( RF.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.ConnectTrigger(actor2, DSP_TRIGGER_START, ref1));

        ///////////////////////////////////////////////////////////////////////
        // Other setup
        PASS( setupRfAwg1Tone(actor1));
        PASS( setupRfDig(actor2));
        if (!omitCall["RF.Prepare"]) PASS( RF.Prepare());

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        if (!omitCall["DIGITAL.ConnectSyncRefs"]) PASS( DIGITAL.ConnectSyncRefs(burst));

        ///////////////////////////////////////////////////////////////////////
        // start
        PASS( RF.StartAWG(actor1,RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.StartMeasure(actor2));

        ///////////////////////////////////////////////////////////////////////
        //
        TMResultM result = PASS (DIGITAL.TestPattern(burst, false, TM_PASS));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( RF.DisconnectTrigger(actor1, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.DisconnectTrigger(actor2, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());

        PASS(RF.DeleteSetup("setup"));
    }

    void pat_to_rf_and_pat_to_rf(StringS burst, StringS ref1, PinM actor1, StringS ref2, PinM actor2)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s and Generator %s to Actor %s\n", (const char*) ref1, (const char*) actor1.GetName(), (const char*) ref2, (const char*) actor2.GetName());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( RF.DefineSetup("setup", actor1, RF_SOURCE_MOD));
        PASS( RF.DefineSetup ("setup", actor2, RF_MEASURE));
        if (!omitCall["RF.ResolveSetup"]) PASS( RF.ResolveSetup("setup"));

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( RF.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.ConnectTrigger(actor2, DSP_TRIGGER_START, ref2));

        ///////////////////////////////////////////////////////////////////////
        // Other setup
        PASS( setupRfAwg1Tone(actor1));
        PASS( setupRfDig(actor2));
        if (!omitCall["RF.Prepare"]) PASS( RF.Prepare());

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        if (!omitCall["DIGITAL.ConnectSyncRefs"]) PASS( DIGITAL.ConnectSyncRefs(burst));

        ///////////////////////////////////////////////////////////////////////
        // Start
        PASS( RF.StartAWG(actor1,RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.StartMeasure(actor2));

        ///////////////////////////////////////////////////////////////////////
        //
        TMResultM result = PASS (DIGITAL.TestPattern(burst, false, TM_PASS));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( RF.DisconnectTrigger(actor1, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.DisconnectTrigger(actor2, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());

        PASS(RF.DeleteSetup("setup"));
    }

    void pin_to_rf_and_pat_to_rf(StringS ref1, PinM generator1, PinM actor1, StringS burst, StringS ref2, PinM actor2)
    {
        IMPORT_UT_CONTEXT();

        dprintf("Generator %s to Actor %s and Generator %s to Actor %s\n", (const char*) generator1.GetName(), (const char*) actor1.GetName(),(const char*) ref2, (const char*) actor2.GetName());

        ///////////////////////////////////////////////////////////////////////
        //
        PASS( RF.DefineSetup("setup", actor1, RF_SOURCE_MOD));
        PASS( RF.DefineSetup ("setup", actor2, RF_MEASURE));
        if (!omitCall["RF.ResolveSetup"]) PASS( RF.ResolveSetup("setup"));

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        PASS( RF.ConnectTrigger(actor1, DSP_TRIGGER_START, ref1, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.ConnectTrigger(actor2, DSP_TRIGGER_START, ref2));

        ///////////////////////////////////////////////////////////////////////
        // Other setup
        PASS( setupRfAwg1Tone(actor1));
        PASS( setupRfDig(actor2));
        if (!omitCall["RF.Prepare"]) PASS( RF.Prepare());

        ///////////////////////////////////////////////////////////////////////
        // trigger connections
        if (!omitCall["DIGITAL.ConnectSyncRefs"]) PASS( DIGITAL.ConnectSyncRefs(burst));

        PASS( DIGITAL.ConnectSyncRefTrigger(ref1, generator1, DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE));

        ///////////////////////////////////////////////////////////////////////
        // Start
        PASS( RF.StartAWG(actor1,RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.StartMeasure(actor2));

        ///////////////////////////////////////////////////////////////////////
        //
        TMResultM result = PASS (DIGITAL.TestPattern(burst, false, TM_PASS));

        ///////////////////////////////////////////////////////////////////////
        // cleanup
        PASS( RF.DisconnectTrigger(actor1, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
        PASS( RF.DisconnectTrigger(actor2, DSP_TRIGGER_START));
        PASS( DIGITAL.DisconnectSyncRefs());

        PASS(RF.DeleteSetup("setup"));
    }
} // namespace neg

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
TEST(Validate)
{
    PrintEntryExitMessage();

    CHECK(sysOut1.Valid());
    CHECK(sysOut2.Valid());
    CHECK(sysOut3.Valid());
    CHECK(sysOut4.Valid());

    CHECK(sysIn1.Valid());
    CHECK(sysIn2.Valid());
    CHECK(sysIn3.Valid());
    CHECK(sysIn4.Valid());

    CHECK(rf1.Valid());
    CHECK(rf2.Valid());
    CHECK(rf3.Valid());
    CHECK(rf4.Valid());

    CHECK(fx1.Valid());
    CHECK(fx2.Valid());

    CHECK(dig1.Valid());
    CHECK(awg1.Valid());
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
TEST(Positive)
{
    PrintEntryExitMessage();

    SetUnitTestCheckAdvisory(true);

    {
        UnitTestSetupObjects setupObjects("PatSetup1", "TO_DIG_SYS");
        CHECK(setupObjects.Valid());

        TEXT(pos::fx_to_dig("FX1", fx1, dig1));
        TEXT(pos::fx_to_dig("FX2", fx2, dig1));
    }

    {
        UnitTestSetupObjects setupObjects("PatSetup1", "TO_RF_SYS");
        CHECK(setupObjects.Valid());

        TEXT(pos::fx_to_rf("FX1", fx1, rf1));
        TEXT(pos::fx_to_rf("FX1", fx1, rf2));
        TEXT(pos::fx_to_rf("FX1", fx1, rf3));
        TEXT(pos::fx_to_rf("FX2", fx2, rf1));
        TEXT(pos::fx_to_rf("FX2", fx2, rf2));
        TEXT(pos::fx_to_rf("FX2", fx2, rf3));

        TEXT(pos::fx_to_rf_rf("FX1", fx1, rf1, rf2));
        TEXT(pos::fx_to_rf_rf("FX1", fx1, rf2, rf3));
        TEXT(pos::fx_to_rf_rf("FX2", fx2, rf3, rf4));
        TEXT(pos::fx_to_rf_rf("FX2", fx2, rf4, rf1));

        TEXT(pos::fx_to_rf_and_fx_to_rf("FX1", fx1, rf4, "FX2", fx2, rf1));
    }

    {
        UnitTestSetupObjects setupObjects("PatSetup1", "TO_SYS_RF");
        CHECK(setupObjects.Valid());

        TEXT(pos::fx_to_rf("FX1", fx1, rf1));
        TEXT(pos::fx_to_rf("FX1", fx1, rf2));
        TEXT(pos::fx_to_rf("FX1", fx1, rf3));
        TEXT(pos::fx_to_rf("FX2", fx2, rf1));
        TEXT(pos::fx_to_rf("FX2", fx2, rf2));
        TEXT(pos::fx_to_rf("FX2", fx2, rf3));

        TEXT(pos::fx_to_rf_rf("FX1", fx1, rf1, rf2));
        TEXT(pos::fx_to_rf_rf("FX1", fx1, rf2, rf3));
        TEXT(pos::fx_to_rf_rf("FX2", fx2, rf3, rf4));
        TEXT(pos::fx_to_rf_rf("FX2", fx2, rf4, rf1));

        TEXT(pos::fx_to_rf_and_fx_to_rf("FX1", fx1, rf4, "FX2", fx2, rf1));
    }

    {
        UnitTestSetupObjects setupObjects("PatSetup1", "TO_SYS");
        CHECK(setupObjects.Valid());

        TEXT(pos::pat_to_sys_and_pat_to_sys("Burst2", "PAT1", sysIn1, "PAT2", sysIn2));
        TEXT(pos::pat_to_sys_and_pat_to_sys("HwMs2",  "PAT1", sysIn1, "PAT2", sysIn2));
        TEXT(pos::pin_to_sys_and_pat_to_sys("FX1", fx1, sysIn1, "Burst1", "PAT1", sysIn2));
    }

    {
        UnitTestSetupObjects setupObjects("PatSetup1", "TO_DIG_SYS");
        CHECK(setupObjects.Valid());

        TEXT(pos::pat_to_sys_and_pat_to_sys("Burst2", "PAT1", sysIn2, "PAT2", sysIn1));
    }

    {
        UnitTestSetupObjects setupObjects("PatSetup1", "TO_DIG_SYS");
        CHECK(setupObjects.Valid());

        TEXT(pos::pat_to_dig("Burst1", "PAT1", dig1));
    }

    {
        UnitTestSetupObjects setupObjects("PatSetup1", "TO_DIG_AWG_RF_SYS");
        CHECK(setupObjects.Valid());

        // OK to have RF destination pins without prepare if we don't use them
        TEXT(pos::pat_to_dig("Burst1", "PAT1", dig1));
    }

    {
        UnitTestSetupObjects setupObjects("PatSetup1", "TO_RF_DIG_AWG_SYS");
        CHECK(setupObjects.Valid());

        // OK to have RF destination pins without prepare if we don't use them
        TEXT(pos::pat_to_dig("Burst1", "PAT1", dig1));
    }

    {
        UnitTestSetupObjects setupObjects("PatSetup1", "TO_RF_SYS");
        CHECK(setupObjects.Valid());

        TEXT(pos::pat_to_rf("Burst1", "PAT1", rf1));
        TEXT(pos::pat_to_rf_rf("Burst1", "PAT1", rf1, rf2));
        TEXT(pos::pat_to_rf_and_pat_to_rf("Burst2", "PAT1", rf1, "PAT2", rf2));
        TEXT(pos::pat_to_rf_and_pat_to_rf("HwMs2",  "PAT1", rf1, "PAT2", rf2));
        TEXT(pos::pin_to_rf_and_pat_to_rf("FX1", fx1, rf1, "Burst1", "PAT1", rf3));
    }

    {
        UnitTestSetupObjects setupObjects("PatSetup1", "TO_SYS_RF");
        CHECK(setupObjects.Valid());

        TEXT(pos::pat_to_rf("Burst1", "PAT1", rf1));
        TEXT(pos::pat_to_rf_rf("Burst1", "PAT1", rf1, rf2));
        TEXT(pos::pat_to_rf_and_pat_to_rf("Burst2", "PAT1", rf1, "PAT2", rf2));
        TEXT(pos::pat_to_rf_and_pat_to_rf("HwMs2",  "PAT1", rf1, "PAT2", rf2));
        TEXT(pos::pin_to_rf_and_pat_to_rf("FX1", fx1, rf1, "Burst1", "PAT1", rf3));
    }
}

TEST(Negative)
{
    PrintEntryExitMessage();

    SetUnitTestCheckAdvisory(true);

    // Omitting certain calls
    {
        UnitTestSetupObjects setupObjects("PatSetup1", "TO_RF_SYS");
        CHECK(setupObjects.Valid());

        neg::omitCall.clear();
        neg::omitCall["RF.Prepare"] = true;  // Omit that call

        ErrorCondition("Skipping RF.Prepare TO_RF_SYS");
        TEXT(neg::fx_to_rf("FX1", fx1, rf1));
        TEXT(neg::fx_to_rf_rf("FX1", fx1, rf1, rf2));
        TEXT(neg::fx_to_rf_and_fx_to_rf("FX1", fx1, rf4, "FX2", fx2, rf1));

        neg::omitCall.clear();
        neg::omitCall["RF.ResolveSetup"] = true;

        ErrorCondition("Skipping RF.ResolveSetup TO_RF_SYS");
        TEXT(neg::fx_to_rf("FX1", fx1, rf1));
        TEXT(neg::fx_to_rf_rf("FX1", fx1, rf1, rf2));
        TEXT(neg::fx_to_rf_and_fx_to_rf("FX1", fx1, rf4, "FX2", fx2, rf1));
    }

    {
        UnitTestSetupObjects setupObjects("PatSetup1", "TO_SYS_RF");
        CHECK(setupObjects.Valid());

        neg::omitCall.clear();
        neg::omitCall["RF.Prepare"] = true;  // Omit that call

        ErrorCondition("Skipping RF.Prepare TO_SYS_RF");
        TEXT(neg::fx_to_rf("FX1", fx1, rf1));
        TEXT(neg::fx_to_rf_rf("FX1", fx1, rf1, rf2));
        TEXT(neg::fx_to_rf_and_fx_to_rf("FX1", fx1, rf4, "FX2", fx2, rf1));

        neg::omitCall.clear();
        neg::omitCall["RF.ResolveSetup"] = true;

        ErrorCondition("Skipping RF.ResolveSetup TO_SYS_RF");
        TEXT(neg::fx_to_rf("FX1", fx1, rf1));
        TEXT(neg::fx_to_rf_rf("FX1", fx1, rf1, rf2));
        TEXT(neg::fx_to_rf_and_fx_to_rf("FX1", fx1, rf4, "FX2", fx2, rf1));
    }

    // wrong sync table
    {
        neg::omitCall.clear(); // Don't omit any calls

        {
            UnitTestSetupObjects setupObjects("PatSetup1", "TO_RF_SYS");
            CHECK(setupObjects.Valid());

            ErrorCondition("No dig1 in sync table TO_RF_SYS");
            TEXT(neg::fx_to_dig("FX1", fx1, dig1));
        }

        {
            UnitTestSetupObjects setupObjects("PatSetup1", "TO_SYS_RF");
            CHECK(setupObjects.Valid());

            ErrorCondition("No dig1 in sync table TO_SYS_RF");
            TEXT(neg::fx_to_dig("FX1", fx1, dig1));
        }

        {
            UnitTestSetupObjects setupObjects("PatSetup1", "TO_DIG_SYS");
            CHECK(setupObjects.Valid());

            ErrorCondition("No rf pins in sync table TO_DIG_SYS");
            TEXT(neg::fx_to_dig("FX1", fx1, rf1));
        }

        {
            UnitTestSetupObjects setupObjects("PatSetup1", "TO_DIG_AWG_RF_SYS");
            CHECK(setupObjects.Valid());

            ErrorCondition("Extra RF pins in sync table TO_DIG_AWG_RF_SYS (no prepare)");
            TEXT(neg::fx_to_dig("FX1", fx1, dig1));
        }
    }

    // Omitting certain calls
    {
        UnitTestSetupObjects setupObjects("PatSetup1", "TO_RF_SYS");
        CHECK(setupObjects.Valid());

        {
            neg::omitCall.clear();
            neg::omitCall["RF.Prepare"] = true;  // Omit that call

            ErrorCondition("Skipping RF.Prepare TO_RF_SYS");
            TEXT(neg::pat_to_rf("Burst1", "PAT1", rf1));
            TEXT(neg::pat_to_rf_rf("Burst1", "PAT1", rf1, rf2));
            TEXT(neg::pat_to_rf_and_pat_to_rf("Burst2", "PAT1", rf1, "PAT2", rf2));
            TEXT(neg::pin_to_rf_and_pat_to_rf("FX1", fx1, rf1, "Burst1", "PAT1", rf3));
        }

        {
            neg::omitCall.clear();
            neg::omitCall["RF.ResolveSetup"] = true;  // Omit that call

            ErrorCondition("Skipping RF.ResolveSetup TO_RF_SYS");
            TEXT(neg::pat_to_rf("Burst1", "PAT1", rf1));
            TEXT(neg::pat_to_rf_rf("Burst1", "PAT1", rf1, rf2));
            TEXT(neg::pat_to_rf_and_pat_to_rf("Burst2", "PAT1", rf1, "PAT2", rf2));
            TEXT(neg::pin_to_rf_and_pat_to_rf("FX1", fx1, rf1, "Burst1", "PAT1", rf3));
        }

        {
            neg::omitCall.clear();
            neg::omitCall["DIGITAL.ConnectSyncRefs"] = true;  // Omit that call

            ErrorCondition("Skipping DIGITAL.ConnectSyncRefs TO_RF_SYS");
            TEXT(neg::pat_to_rf("Burst1", "PAT1", rf1));
            TEXT(neg::pat_to_rf_rf("Burst1", "PAT1", rf1, rf2));
            TEXT(neg::pat_to_rf_and_pat_to_rf("Burst2", "PAT1", rf1, "PAT2", rf2));
            TEXT(neg::pin_to_rf_and_pat_to_rf("FX1", fx1, rf1, "Burst1", "PAT1", rf3));
        }
    }

    // Omitting certain calls
    {
        UnitTestSetupObjects setupObjects("PatSetup1", "TO_SYS_RF");
        CHECK(setupObjects.Valid());

        {
            neg::omitCall.clear();
            neg::omitCall["RF.Prepare"] = true;  // Omit that call

            ErrorCondition("Skipping RF.Prepare TO_SYS_RF");
            TEXT(neg::pat_to_rf("Burst1", "PAT1", rf1));
            TEXT(neg::pat_to_rf_rf("Burst1", "PAT1", rf1, rf2));
            TEXT(neg::pat_to_rf_and_pat_to_rf("Burst2", "PAT1", rf1, "PAT2", rf2));
            TEXT(neg::pin_to_rf_and_pat_to_rf("FX1", fx1, rf1, "Burst1", "PAT1", rf3));
        }

        {
            neg::omitCall.clear();
            neg::omitCall["RF.ResolveSetup"] = true;  // Omit that call

            ErrorCondition("Skipping RF.ResolveSetup TO_SYS_RF");
            TEXT(neg::pat_to_rf("Burst1", "PAT1", rf1));
            TEXT(neg::pat_to_rf_rf("Burst1", "PAT1", rf1, rf2));
            TEXT(neg::pat_to_rf_and_pat_to_rf("Burst2", "PAT1", rf1, "PAT2", rf2));
            TEXT(neg::pin_to_rf_and_pat_to_rf("FX1", fx1, rf1, "Burst1", "PAT1", rf3));
        }

        {
            neg::omitCall.clear();
            neg::omitCall["DIGITAL.ConnectSyncRefs"] = true;  // Omit that call

            ErrorCondition("Skipping DIGITAL.ConnectSyncRefs TO_SYS_RF");
            TEXT(neg::pat_to_rf("Burst1", "PAT1", rf1));
            TEXT(neg::pat_to_rf_rf("Burst1", "PAT1", rf1, rf2));
            TEXT(neg::pat_to_rf_and_pat_to_rf("Burst2", "PAT1", rf1, "PAT2", rf2));
            TEXT(neg::pin_to_rf_and_pat_to_rf("FX1", fx1, rf1, "Burst1", "PAT1", rf3));
        }
    }

    // wrong sync table
    {
        neg::omitCall.clear(); // Don't omit any calls

        {
            UnitTestSetupObjects setupObjects("PatSetup1", "TO_RF_SYS");
            CHECK(setupObjects.Valid());

            ErrorCondition("No dig1 in sync table TO_RF_SYS");
            TEXT(neg::pat_to_dig("Burst1", "PAT1", dig1));
        }

        {
            UnitTestSetupObjects setupObjects("PatSetup1", "TO_SYS_RF");
            CHECK(setupObjects.Valid());

            ErrorCondition("No dig1 in sync table TO_SYS_RF");
            TEXT(neg::pat_to_dig("Burst1", "PAT1", dig1));
        }

        {
            UnitTestSetupObjects setupObjects("PatSetup1", "TO_DIG_SYS");
            CHECK(setupObjects.Valid());

            ErrorCondition("No rf pins in sync table TO_DIG_SYS");
            TEXT(neg::pat_to_rf("Burst1", "PAT1", rf1));
        }
    }
}
