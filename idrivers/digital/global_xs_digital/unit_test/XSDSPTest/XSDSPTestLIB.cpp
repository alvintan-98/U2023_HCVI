#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif



#include <unit_test/LtxUtso.h>

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <string>
#include <map>
#include <algorithm>


#include "digital/global_xs_digital/xs_digital.h"
#include "XSDSPTestLIB.h"

////////////////////////////////////////////////////////////////////////////////
using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace Cosmos;
using namespace std;

#if 0
#undef CHECK
#define CHECK
#endif

////////////////////////////////////////////////////////////////////////////////
UnsignedM1D dualMuxParallelData(UnsignedM1D& data, uint32_t numWords)
{
    UnsignedM1D out;
    out.Resize(numWords * 2);

    for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
    {
        SITE site = it.GetValue();
        for (int wordNo = 0; wordNo < numWords; wordNo++)
        {
            out[site][wordNo * 2 + 0] = 0;
            out[site][wordNo * 2 + 1] = 0;
            for (int bitNo = 0; bitNo < 32; bitNo++)
            {
                if (data[site][wordNo] & (1 << bitNo))
                {
                    out[site][wordNo * 2 + ((bitNo + 1) % 2)] |= 1 << (bitNo / 2);
                }
            }
        }
    }
    return out;
}

////////////////////////////////////////////////////////////////////////////////
UnsignedM1D dualMuxSerialData(UnsignedM1D& data0, UnsignedM1D& data1, uint32_t numWords, uint32_t wordSize, WORD_ORIENTATION wordOrinetation)
{
    UnsignedM1D out;
    out.Resize(numWords);

    switch (wordOrinetation)
    {
        case WORD_MSB_FIRST:  //
            for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
            {
                SITE site = it.GetValue();
                for (int wordNo = 0; wordNo < numWords / 2; wordNo++)
                {
                    out[site][wordNo * 2 + 0] = 0;
                    out[site][wordNo * 2 + 1] = 0;

                    for (int bitNo = 0; bitNo < wordSize; bitNo++)
                    {
#if 0
                        if (data0[site][wordNo] & (1 << bitNo))
                        {
                            out[site][wordNo * 2 + bitNo / 16] |= 1 << ((bitNo % 16) * 2);
                        }
                        if (data1[site][wordNo] & (1 << bitNo))
                        {
                            out[site][wordNo * 2 + bitNo / 16] |= 1 << ((bitNo % 16) * 2 + 1);
                        }
#else
                        if (data0[site][wordNo] & (1 << bitNo))
                        {
                            out[site][wordNo * 2 + (wordSize - bitNo - 1) / 16] |= 1 << ((bitNo % 16) * 2);
                        }
                        if (data1[site][wordNo] & (1 << bitNo))
                        {
                            out[site][wordNo * 2 + (wordSize - bitNo - 1) / 16] |= 1 << ((bitNo % 16) * 2 + 1);
                        }
#endif
                    }
                }
            }
            break;
        default:  //
        case WORD_LSB_FIRST:  //
            for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
            {
                SITE site = it.GetValue();
                for (int wordNo = 0; wordNo < numWords / 2; wordNo++)
                {
                    out[site][wordNo * 2 + 0] = 0;
                    out[site][wordNo * 2 + 1] = 0;

                    for (int bitNo = 0; bitNo < wordSize; bitNo++)
                    {
#if 1
                        if (data0[site][wordNo] & (1 << bitNo))
                        {
                            out[site][wordNo * 2 + bitNo / 16] |= 1 << ((bitNo % 16) * 2);
                        }
                        if (data1[site][wordNo] & (1 << bitNo))
                        {
                            out[site][wordNo * 2 + bitNo / 16] |= 1 << ((bitNo % 16) * 2 + 1);
                        }
#else
                        if (data0[site][wordNo] & (1 << bitNo))
                        {
                            out[site][wordNo * 2 + (wordSize - bitNo - 1) / 16] |= 1 << ((bitNo % 16) * 2);
                        }
                        if (data1[site][wordNo] & (1 << bitNo))
                        {
                            out[site][wordNo * 2 + (wordSize - bitNo - 1) / 16] |= 1 << ((bitNo % 16) * 2 + 1);
                        }
#endif
                    }
                }
            }
            break;
    }
    return out;
}

////////////////////////////////////////////////////////////////////////////////
string instrumentName(PinML pins)
{
    bool result = false;
    utl_IPinML ipins = UTL_GetInternalPinML(PinML(pins));
    utl_HWAttr hwTypes = ipins.GetHWTypes();
    string str;

    if (pins.GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
    {
        if (hwTypes.Contains(XS_DIGITAL_DRIVER::GetFX1HWType())) str = "FX1";
        else if (hwTypes.Contains(XS_DIGITAL_DRIVER::GetFX2HWType())) str = "FX2";
        else if (hwTypes.Contains(XS_DIGITAL_DRIVER::GetFXHVHWType())) str = "FXHV";
        else if (hwTypes.Contains(XS_DIGITAL_DRIVER::GetFXHSHWType())) str = "FXHS";
    }
    return str;
}

////////////////////////////////////////////////////////////////////////////////
bool loadAdapterBoard()
{
    static bool DBDone = false;

    static int dig_slots[] = { 13, 14, 15, 16, 18, 19, 20, 21, 45, 46, 47, 48, 50, 51, 52, 53, 77, 78, 79, 80, 82, 83, 84, 85, 109, 110, 111, 112, 114, 115, 116, 117 };

    if (DBDone == false)
    {
        BoolS slot_valid;
        StringS DB = "Site1_____";
        for (int ii = 0; ii < sizeof(dig_slots) / sizeof(dig_slots[0]); ii++)
        {
            BoardInfoStruct bd = SYS.TesterBoardInfo(TESTHEAD_CRATE, dig_slots[ii], slot_valid);
            if (slot_valid == true)
            {
                if (bd.PartName == "TH_PECFX") DB[6] = '1';
                else if (bd.PartName == "TH_PECFX2") DB[7] = '2';
                else if (bd.PartName == "TH_PECHV") DB[8] = 'V';
                else if (bd.PartName == "TH_PECHS") DB[9] = 'S';
            }
        }

        Adapterboard AB(DB);
        if (AB.Valid())
        {
            BaseSymbol *symb = TR_FindSymbol((const char *) DB);
            if (symb != NULL)
            {
                EV_CURTP->SetActiveLoadboard(symb);
                std::cout << "Setting Adapter Board to " << DB << std::endl;
                DBDone = true;
            }
        }
    }

    return DBDone;
}

////////////////////////////////////////////////////////////////////////////////
static int Functional(StringS burstName, uint32_t numCycles, PinML funcPins)
{
    IMPORT_UT_CONTEXT();

    BOOL pass = true;

    ////////////////////////////////////////////////////////////////////////
    if (VerboseLevel() >= 1) cout << "  Burst = " << burstName << ", " << funcPins << endl;
    RunTime.GetActivePatternSetup().SetActivePins(funcPins);

    ////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    TMResultM expectResult = TM_PASS;
    TMResultM result = DIGITAL.TestPattern(burstName, true, expectResult);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    ////////////////////////////////////////////////////////////////////////
    pass = pass && checkPatternStatus(expectResult, result);
    pass = pass && checkCycleCounter(numCycles);

    ////////////////////////////////////////////////////////////////////////
    BREAKPOINT("AfterTest", pass);

    return pass;
}

////////////////////////////////////////////////////////////////////////////
static int ParallelSendVsFunctional(StringS burstName, PinML funcPins, uint32_t numCycles, StringS sendName, StringS sendRef, PinML sendPins)
{
    IMPORT_UT_CONTEXT();

    BOOL pass = true;
    UnsignedS maxWords = 256;

    ////////////////////////////////////////////////////////////////////////
    if (VerboseLevel() >= 1) printf("  Burst = %s, Send Pins = [%s], Func Pins = [%s]  ...\n", (const char*) burstName, toString(sendPins).c_str(), toString(funcPins).c_str());
    RunTime.GetActivePatternSetup().SetActivePins(sendPins + funcPins);

    ////////////////////////////////////////////////////////////////////////
    UnsignedM1D sendData(maxWords, 0);

    for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
    {
        uint32_t value = (wordNo << 0) | (wordNo << 8) | (wordNo << 16) | (wordNo << 24);
        sendData.SetValue(wordNo, value);
    }

    if (RunTime.GetActivePatternSetup().GetPinmodeInfo(sendPins[0]).Mux == PMMUX_DUAL && sendRef == "DspRef")
    {
        sendData = dualMuxParallelData(sendData, maxWords);
    }

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();
    DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, "Group1", sendData.GetSize());
    DIGITAL.LoadSend(sendName, sendData);

    StringS1D names(1);
    names[0] = sendName;
    DIGITAL.StartSend(names);

    BREAKPOINT("AfterSetup", pass);

    DIGITAL.SetTimeout(2);

    TMResultM expectResult = TM_PASS;
    TMResultM result = DIGITAL.TestPattern(burstName, true, expectResult);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    ////////////////////////////////////////////////////////////////////////
    pass = pass && checkPatternStatus(expectResult, result);
    pass = pass && checkCycleCounter(numCycles);

    BREAKPOINT("AfterTest", pass);

    ////////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();
    DIGITAL.AbortPattern();

    return pass;
}

////////////////////////////////////////////////////////////////////////////
static int ParallelSendVsFunctional2(StringS burstName, PinML funcPins, uint32_t numCycles, StringS sendName, StringS sendRef, PinML sendPins)
{
    IMPORT_UT_CONTEXT();

    BOOL pass = true;
    UnsignedS maxWords = 8;

    ////////////////////////////////////////////////////////////////////////
    if (VerboseLevel() >= 1) printf("  Burst = %s, Send Pins = [%s], Func Pins = [%s]  ...\n", (const char*) burstName, toString(sendPins).c_str(), toString(funcPins).c_str());

    RunTime.GetActivePatternSetup().SetActivePins(sendPins + funcPins);

    ////////////////////////////////////////////////////////////////////////
    UnsignedM1D sendData(maxWords, 0);

    for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
    {
        uint32_t value = (0x01010101 << 0) << wordNo;
        sendData.SetValue(wordNo, value);
    }

    if (RunTime.GetActivePatternSetup().GetPinmodeInfo(sendPins[0]).Mux == PMMUX_DUAL)
    {
        sendData = dualMuxParallelData(sendData, maxWords);
    }

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();
    DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, "Group1", sendData.GetSize());
    DIGITAL.LoadSend(sendName, sendData);

    StringS1D names(1);
    names[0] = sendName;
    DIGITAL.StartSend(names);

    BREAKPOINT("AfterSetup", pass);

    DIGITAL.SetTimeout(2);

    TMResultM expectResult = TM_PASS;
    TMResultM result = DIGITAL.TestPattern(burstName, true, expectResult);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    ////////////////////////////////////////////////////////////////////////
    pass = pass && checkPatternStatus(expectResult, result);
    pass = pass && checkCycleCounter(numCycles);

    BREAKPOINT("AfterTest", pass);

    ////////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();
    DIGITAL.AbortPattern();

    return pass;
}

////////////////////////////////////////////////////////////////////////////
static int ParallelCaptureVsFunctional(StringS burstName, PinML funcPins, uint32_t numCycles, StringS captName, StringS captRef, UnsignedS maxWords, uint32_t offset, uint32_t numWords, PinML captPins)
{
    IMPORT_UT_CONTEXT();

    BOOL pass = true;

    ////////////////////////////////////////////////////////////////////////
    if (VerboseLevel() >= 1)
    {
        if (offset != 0 || numWords != maxWords)
        {
            printf("  Burst = %s, Capt Pins = [%s], Func Pins = [%s]. Read with offset %d, wordCount %d  ...\n", (const char*) burstName, toString(captPins).c_str(), toString(funcPins).c_str(), offset, numWords);
        }
        else
        {
            printf("  Burst = %s, Capt Pins = [%s], Func Pins = [%s]  ...\n", (const char*) burstName, toString(captPins).c_str(), toString(funcPins).c_str());
        }
    }

    RunTime.GetActivePatternSetup().SetActivePins(captPins + funcPins);

    ////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();
    DIGITAL.DefineParallelCapture(captPins, captName, captRef, maxWords);
    DIGITAL.StartCapture(StringS1D(1, captName));

    BREAKPOINT("AfterSetup", pass);

    ////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);

    TMResultM expectResult = TM_PASS;
    TMResultM result = DIGITAL.TestPattern(burstName, true, expectResult);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    pass = pass && checkPatternStatus(expectResult, result);
    pass = pass && checkCycleCounter(numCycles);
    pass = pass && checkCaptureTimeout(captName);
    if (instrumentName(captPins) != "FXHS")
    {
        pass = pass && checkCaptureWordCount(captName, (uint32_t) maxWords);
    }

    ////////////////////////////////////////////////////////////////
    // Read
    {
        UnsignedM1D expectData(numWords);

        for (uint32_t wordNo = offset; wordNo < offset + numWords; wordNo++)
        {
            uint32_t value = ((wordNo << 0) | (wordNo << 8) | (wordNo << 16) | (wordNo << 24));

            //      if (RunTime.GetActivePatternSetup().GetDataRatio(0,0) == 2) value <<= 1; //QQQ ??? shouldn't be

            expectData.SetValue(wordNo - offset, value);
        }

        if (RunTime.GetActivePatternSetup().GetPinmodeInfo(captPins[0]).Mux == PMMUX_DUAL)
        {
            expectData = dualMuxParallelData(expectData, numWords / 2);
        }

        pass = pass && checkCapture(expectData, captName, offset, numWords, calculateCompareMask(captPins));
    }

    BREAKPOINT("AfterTest", pass);

    ////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();
    DIGITAL.AbortPattern();

    return pass;
}

////////////////////////////////////////////////////////////////////////////
static int SerialSendVsFunctional(StringS burstName, PinML funcPins, uint32_t numCycles, StringS sendName, StringS sendRef, UnsignedS maxWords, UnsignedS wordSize, WORD_ORIENTATION wordOrinetation, PinML sendPins)
{
    IMPORT_UT_CONTEXT();

    BOOL pass = true;

    const char* wordOrinetationName[] =
    {   "WORD_MSB_FIRST", "WORD_LSB_FIRST"};

    ////////////////////////////////////////////////////////////////////////
    if (VerboseLevel() >= 1) printf("  Burst = %s, Orientation = %s, Send Pins = [%s], Func Pins = [%s]  ...\n", (const char*) burstName, wordOrinetationName[wordOrinetation], toString(sendPins).c_str(), toString(funcPins).c_str());

    RunTime.GetActivePatternSetup().SetActivePins(sendPins + funcPins);

    ////////////////////////////////////////////////////////////////////////
    UnsignedM1D sendData(maxWords, 0);
    sendData.Resize(maxWords);

    switch (wordOrinetation)
    {
        case WORD_LSB_FIRST:  //
        {
            for (uint32_t wordNo = 0; wordNo < 0 + maxWords; wordNo++)
            {
                sendData.SetValue(wordNo - 0, 1 << (wordNo - 0));
            }
        }
        break;

        case WORD_MSB_FIRST:  //
        default://
        {
            for (uint32_t wordNo = 0; wordNo < 0 + maxWords; wordNo++)
            {
                sendData.SetValue(wordNo - 0, 1 << ((uint32_t) wordSize - (wordNo - 0) - 1));
            }
        }
        break;

    }

    if (RunTime.GetActivePatternSetup().GetPinmodeInfo(sendPins[0]).Mux == PMMUX_DUAL)
    {
        sendData = dualMuxSerialData(sendData, sendData, maxWords, wordSize, wordOrinetation);
    }

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();
    DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, sendData.GetSize(), wordSize, wordOrinetation);
    DIGITAL.LoadSend(sendName, sendData);

    StringS1D names(1);
    names[0] = sendName;
    DIGITAL.StartSend(names);

    BREAKPOINT("AfterSetup", pass);

    ////////////////////////////////////////////////////////////////////

    DIGITAL.SetTimeout(2);

    TMResultM expectResult = TM_PASS;
    TMResultM result = DIGITAL.TestPattern(burstName, true, expectResult);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    pass = pass && checkPatternStatus(expectResult, result);
    pass = pass && checkCycleCounter(numCycles);

    BREAKPOINT("AfterTest", pass);

    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();
    DIGITAL.AbortPattern();

    return pass;
}

////////////////////////////////////////////////////////////////////////////////
static int SerialCaptureVsFunctional(StringS burstName, uint32_t numCycles, StringS captName, StringS captRef, uint32_t offset, uint32_t numWords, UnsignedS maxWords, UnsignedS wordSize, WORD_ORIENTATION wordOrinetation, PinML funcPins, PinML captPins)
{

    IMPORT_UT_CONTEXT();

    BOOL pass = true;

    ////////////////////////////////////////////////////////////////////////
    const char* wordOrinetationName[] =
    {   "WORD_MSB_FIRST", "WORD_LSB_FIRST"};

    if (VerboseLevel() >= 1)
    {
        if (offset != 0 || numWords != maxWords)
        {
            printf("  Burst = %s, Orientation = %s, Capt Pins = [%s], Func Pins = [%s]. Read with offset %d, wordCount %d  ...\n", (const char*) burstName, wordOrinetationName[wordOrinetation], toString(captPins).c_str(), toString(funcPins).c_str(), offset, numWords);
        }
        else
        {
            printf("  Burst = %s, Orientation = %s, Capt Pins = [%s], Func Pins = [%s]  ...\n", (const char*) burstName, wordOrinetationName[wordOrinetation], toString(captPins).c_str(), toString(funcPins).c_str());
        }
    }

    RunTime.GetActivePatternSetup().SetActivePins(captPins + funcPins);

    ////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();

    DIGITAL.DefineSerialCapture(captPins, captName, captRef, maxWords, wordSize, wordOrinetation);
    DIGITAL.StartCapture(captName);

    BREAKPOINT("AfterSetup", pass);

    ////////////////////////////////////////////////////////////////////

    DIGITAL.SetTimeout(2);

    TMResultM expectResult = TM_PASS;
    TMResultM result = DIGITAL.TestPattern(burstName, true, expectResult);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    pass = pass && checkPatternStatus(expectResult, result);
    pass = pass && checkCycleCounter(numCycles);
    pass = pass && checkCaptureTimeout(captName);
    if (instrumentName(captPins) != "FXHS")
    {
        pass = pass && checkCaptureWordCount(captName, (uint32_t) maxWords);
    }

    ////////////////////////////////////////////////////////////////
    {
//        uint32_t offset = 0;
//        uint32_t numWords = maxWords;

        UnsignedM1D expectData(numWords);

        switch (wordOrinetation)
        {
            case WORD_LSB_FIRST:  //
            {
                // walking one's
                for (uint32_t wordNo = offset; wordNo < offset + numWords; wordNo++)
                {
                    expectData.SetValue(wordNo - offset, 1 << (wordNo - 0));
                }
            }
            break;

            case WORD_MSB_FIRST:  //

            default://
            {
                // walking one's
                for (uint32_t wordNo = offset; wordNo < offset + numWords; wordNo++)
                {
                    expectData.SetValue(wordNo - offset, 1 << ((uint32_t) wordSize - (wordNo - 0) - 1));
                }
            }
            break;

        }

        if (RunTime.GetActivePatternSetup().GetPinmodeInfo(captPins[0]).Mux == PMMUX_DUAL)
        {
            expectData = dualMuxSerialData(expectData, expectData, numWords, wordSize, wordOrinetation);
        }

        pass = pass && checkCapture(expectData, captName, offset, numWords, 0xFFFFFFFF);
    }

    BREAKPOINT("AfterTest", pass);

    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();
    DIGITAL.AbortPattern();

    return pass;
}

////////////////////////////////////////////////////////////////////////////
// One Wide Send/Comapre
static int ParallelSendAndCompare(StringS burstName, uint32_t numCycles, StringS sendName, StringS sendRef, PinML sendPins, PinML comparePins)
{
    IMPORT_UT_CONTEXT();
    BOOL pass = true;

    UnsignedS maxWords = 256;

    if (VerboseLevel() >= 1) printf("  Burst = %s, Send Pins = [%s], Compare Pins = [%s]  ...\n", (const char*) burstName, toString(sendPins).c_str(), toString(comparePins).c_str());

    RunTime.GetActivePatternSetup().SetActivePins(sendPins + comparePins);

    ////////////////////////////////////////////////////////////////////////
    UnsignedM1D sendData(maxWords, 0);

    for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
    {
        uint32_t value = ~((wordNo << 0) | (wordNo << 8) | (wordNo << 16) | (wordNo << 24));
        sendData.SetValue(wordNo, value);
    }

    if (RunTime.GetActivePatternSetup().GetPinmodeInfo(sendPins[0]).Mux == PMMUX_DUAL)
    {
        sendData = dualMuxParallelData(sendData, maxWords);
    }

    ////////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();
    DIGITAL.DefineParallelSend(sendPins + comparePins, sendName, sendRef, "Group1", sendData.GetSize());

    DIGITAL.LoadSend(sendName, sendData);
    StringS1D names(1);
    names[0] = sendName;

    DIGITAL.StartSend(names);
    BREAKPOINT("AfterSetup", pass);

    ////////////////////////////////////////////////////////////////////////

    DIGITAL.SetTimeout(2);

    TMResultM expectResult = TM_PASS;
    TMResultM result = DIGITAL.TestPattern(burstName, true, expectResult);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    pass = pass && checkPatternStatus(expectResult, result);
    pass = pass && checkCycleCounter(numCycles);

    BREAKPOINT("AfterTest", pass);

    ////////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();
    DIGITAL.AbortPattern();

    return pass;
}

////////////////////////////////////////////////////////////////////////////////
// group of 2 (DSP send and Dsp Compare
static int ParallelSendVsCompare(StringS burstName, uint32_t numCycles, StringS sendName, StringS sendRef, PinML sendPins, StringS compareName, StringS compareRef, PinML comparePins)
{
    IMPORT_UT_CONTEXT();

    BOOL pass = true;
    UnsignedS maxWords = 256;

    if (VerboseLevel() >= 1) printf("  Burst = %s, Send Pins = [%s], Compare Pins = [%s]  ...\n", (const char*) burstName, toString(sendPins).c_str(), toString(comparePins).c_str());

    ////////////////////////////////////////////////////////////////////////

    RunTime.GetActivePatternSetup().SetActivePins(sendPins + comparePins);

    ////////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();

    DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, "Group1", maxWords);
    DIGITAL.DefineParallelSend(comparePins, compareName, compareRef, "Group1", maxWords);

    UnsignedM1D sendData(maxWords, 0);

    for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
    {
        uint32_t value = (wordNo << 0) | (wordNo << 8) | (wordNo << 16) | (wordNo << 24);
        sendData.SetValue(wordNo, value);
    }

    DIGITAL.LoadSend(sendName, sendData);
    DIGITAL.LoadSend(compareName, sendData);
    StringS1D names(1);
    names[0] = sendName;

    DIGITAL.StartSend(names);
    BREAKPOINT("AfterSetup", pass);

    ////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);

    TMResultM expectResult = TM_PASS;
    TMResultM result = DIGITAL.TestPattern(burstName, true, expectResult);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    pass = pass && checkPatternStatus(expectResult, result);
    pass = pass && checkCycleCounter(numCycles);

    BREAKPOINT("AfterTest", pass);

    ////////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();
    DIGITAL.AbortPattern();

    return pass;
}

////////////////////////////////////////////////////////////////////////////////
static int TwoParDspSendsVsFunc(StringS burstName, uint32_t numCycles, StringS sendName1, StringS sendRef1, PinML sendPins1, StringS sendName2, StringS sendRef2, PinML sendPins2)
{
    IMPORT_UT_CONTEXT();

    BOOL pass = true;
    UnsignedS maxWords = 256;

    if (VerboseLevel() >= 1) printf("  Burst = %s, Send 1 Pins = [%s], Send 2 Pins = [%s]  ...\n", (const char*) burstName, toString(sendPins1).c_str(), toString(sendPins2).c_str());

    ////////////////////////////////////////////////////////////////////////
    ////////////////////////////////////////////////////////////////////////

    RunTime.GetActivePatternSetup().SetActivePins(sendPins1 + sendPins2);

    ////////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();
    DIGITAL.DefineParallelSend(sendPins1, sendName1, sendRef1, "Group1", maxWords);
    DIGITAL.DefineParallelSend(sendPins2, sendName2, sendRef2, "Group2", maxWords);

    UnsignedM1D sendData(maxWords);

    sendData.Clear();
    sendData.Resize(maxWords);

    // Walking One's
    for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
    {
        sendData.SetValue(wordNo, (uint32_t) (0x0101010101010101LL << wordNo));
    }

    DIGITAL.LoadSend(sendName1, sendData);

    sendData.Clear();
    sendData.Resize(maxWords);

    // Walking Zeros's
    for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
    {
        sendData.SetValue(wordNo, (uint32_t) (0x7F7F7F7F7F7F7F7FLL >> wordNo));
    }

    DIGITAL.LoadSend(sendName2, sendData);

    StringS1D names(2);
    names[0] = sendName1;
    names[1] = sendName2;

    DIGITAL.StartSend(names);
    BREAKPOINT("AfterSetup", pass);

    ////////////////////////////////////////////////////////////////////

    DIGITAL.SetTimeout(2);

    TMResultM expectResult = TM_PASS;
    TMResultM result = DIGITAL.TestPattern(burstName, true, expectResult);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    ////////////////////////////////////////////////////////////////
    pass = pass && checkPatternStatus(expectResult, result);
    pass = pass && checkCycleCounter(numCycles);

    BREAKPOINT("AfterTest", pass);

    ////////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();
    DIGITAL.AbortPattern();

    return pass;
}

////////////////////////////////////////////////////////////////////////////
static int SerialSendVsCapture(StringS burstName, uint32_t numCycles, StringS sendName, StringS sendRef, PinML sendPins, StringS captName, StringS captRef, PinML captPins, WORD_ORIENTATION wordOrinetation, uint32_t numBits)
{
    IMPORT_UT_CONTEXT();

    BOOL pass = true;
    uint32_t numWords = 1024 / numBits;
    uint32_t wordSize = (numBits + 31) / 32;

    ////////////////////////////////////////////////////////////////////
    const char* wordOrinetationName[] =
    {   "WORD_MSB_FIRST", "WORD_LSB_FIRST"};

    if (VerboseLevel() >= 1) printf("  Burst = %s, Orientation = %s, Word Size = %d, Send Pins = [%s], Capt Pins = [%s]  ...\n", (const char*) burstName, wordOrinetationName[wordOrinetation], numBits, toString(sendPins).c_str(), toString(captPins).c_str());

    ////////////////////////////////////////////////////////////////////////

    RunTime.GetActivePatternSetup().SetActivePins(sendPins + captPins);

    ////////////////////////////////////////////////////////////////////////
    UnsignedM1D sendData(numWords * wordSize);
    UnsignedM1D expectData(numWords * wordSize);

    switch (wordOrinetation)
    {
        //
        case WORD_MSB_FIRST://
        {
            for (uint32_t wordNo = 0; wordNo < numWords; wordNo++)
            {
                int bitNo = wordNo % numBits;
                //int bitNo = numBits ;
                for (uint32_t offset = 0; offset < wordSize; offset++)
                {
                    if (bitNo >= 32)
                    sendData.SetValue(wordNo * wordSize + offset, -1);
                    else if (bitNo > 0)
                    sendData.SetValue(wordNo * wordSize + offset, unsigned(1 << bitNo) - 1);
                    else
                    sendData.SetValue(wordNo * wordSize + offset, 0);

                    bitNo -= 32;
                }
            }
        }
        break;

        default:  //
        case WORD_LSB_FIRST://
        {
            for (uint32_t wordNo = 0; wordNo < numWords; wordNo++)
            {
                int bitNo = wordNo % numBits;
                //int bitNo = numBits ;
                for (uint32_t offset = 0; offset < wordSize; offset++)
                {
                    if (bitNo >= 32)
                    sendData.SetValue(wordNo * wordSize + offset, -1);
                    else if (bitNo > 0)
                    sendData.SetValue(wordNo * wordSize + offset, unsigned(1 << bitNo) - 1);
                    else
                    sendData.SetValue(wordNo * wordSize + offset, 0);
                    bitNo -= 32;
                }
            }
        }
        break;
    }

    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();

    DIGITAL.DefineSerialCapture(captPins, captName, captRef, numWords, numBits, wordOrinetation);
    DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, numWords, numBits, wordOrinetation);

    DIGITAL.StartCapture(captName);
    DIGITAL.LoadSend(sendName, sendData);

    StringS1D sendNames;

    sendNames.Resize(1);
    sendNames[0] = sendName;

    DIGITAL.StartSend(sendNames);

    BREAKPOINT("AfterSetup", pass);

    ////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);

    TMResultM expectResult = TM_PASS;
    TMResultM result = DIGITAL.TestPattern(burstName, true, expectResult);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    ////////////////////////////////////////////////////////////////////
    pass = pass && checkPatternStatus(expectResult, result);
    pass = pass && checkCycleCounter(numCycles);
    pass = pass && checkCaptureTimeout(captName);
    if (instrumentName(captPins) != "FXHS")
    {
        pass = pass && checkCaptureWordCount(captName, (uint32_t) numWords);
    }

    ////////////////////////////////////////////////////////////////////
    {
        uint32_t offset = 0;
        UnsignedM1D expectData = sendData;

        pass = pass && checkCapture(expectData, captName, UTL_VOID, UTL_VOID, 0xFFFFFFFF);
    }
    BREAKPOINT("AfterTest", pass);

    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();
    DIGITAL.AbortPattern();

    return pass;
}

static int ParkLoopRegiterSendVsCapture(StringS burstName, uint32_t numCycles, StringS sendName, StringS sendRef, PinML sendPins, StringS captName, StringS captRef, PinML captPins, DIGITAL_FLAG flag)
{
    IMPORT_UT_CONTEXT();

    BOOL pass = true;

    if (VerboseLevel() >= 1) printf("  Burst = %s, Send Pins = [%s], Capt Pins = [%s]  ...\n", (const char*) burstName, toString(sendPins).c_str(), toString(captPins).c_str());

    ////////////////////////////////////////////////////////////////////////
    ////////////////////////////////////////////////////////////////////////

    RunTime.GetActivePatternSetup().SetActivePins(sendPins + captPins);

    ////////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();

    uint32_t numParkLoops = IntS("NumParkLoops");
    uint32_t maxWords = 32;

    ////////////////////////////////////////////////////////////////////
    UnsignedM1D captData;
    UnsignedM1D sendData(maxWords);

    UnsignedM expectCycles = 41;
    UnsignedM wordCount = 0;
    UnsignedM counter = 0;

    ////////////////////////////////////////////////////////////////////
    DIGITAL.DefineParallelCapture(captPins, captName, captRef, maxWords);
    DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, maxWords);

    ////////////////////////////////////////////////////////////////////
    // Prologue
    ////////////////////////////////////////////////////////////////////

    ////////////////////////////////////////////////////////////////////
    // Arming
    for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
    {
        sendData.SetValue(wordNo, wordNo % sendPins.GetNumPins());
    }

    DIGITAL.StartCapture(captName);
    DIGITAL.LoadSend(sendName, sendData);
    DIGITAL.StartSend(sendName);

    ////////////////////////////////////////////////////////////////////
    DIGITAL.SetJSRIAddress(StringM("NoMux_X1_CpuLoop.Label1"));

    BREAKPOINT("AfterSetup", pass);

    ////////////////////////////////////////////////////////////////////

    DIGITAL.SetTimeout(2);

    //TMResultM expectResult = TM_NOTEST;
    //TMResultM result = DIGITAL.TestPattern(burstName, false, expectResult);
    DIGITAL.StartPattern(burstName, false);

    //pass = pass && checkPatternStatus(TM_NOTEST, result);

    ////////////////////////////////////////////////////////////////////
    // Loops
    uint32_t loopNo = 1;
    for (; loopNo < numParkLoops; loopNo++)
    {
        BOOL loopPass = true;

        if (VerboseLevel() >= 3) printf("    Loop %d out of %d\n", loopNo, numParkLoops);
        ////////////////////////////////////////////////////////////////
        if (!isSim())
        {
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(flag, true));
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true));
        }

        //   TIME.Wait(0.1);
        ////////////////////////////////////////////////////////////////////

        pass = pass && checkCycleCounter(expectCycles);
        pass = pass && checkCaptureTimeout(captName);
        // if (instrumentName(captPins) != "FXHS")
        {
            loopPass = loopPass && checkCaptureWordCount(captName, (uint32_t) maxWords);
        }

        ////////////////////////////////////////////////////////////////////
        if (BoolS("IntermittentFailures"))
        {
            uint32_t offset = 0;
            UnsignedM1D expectData = sendData;
            loopPass = loopPass && checkCapture(expectData, captName, UTL_VOID, UTL_VOID, calculateCompareMask(captPins));
        }
        {
            uint32_t offset = 4;
            uint32_t numWords = sendData.GetSize()-8;
            UnsignedM1D expectData = sendData.Slice(offset, offset + numWords);
            expectData.Resize(numWords);

            loopPass = loopPass && checkCapture(expectData, captName, offset, numWords, calculateCompareMask(captPins));
        }

        pass = pass && loopPass;

        BREAKPOINT("AfterTest", loopPass);

        ////////////////////////////////////////////////////////////////
        // Arm again
        switch (loopNo % 3)
        {
            case 0:  //
            {
                for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
                {
                    sendData.SetValue(wordNo, 0xAAAAAAAA >> wordNo);
                }
            }
            break;
            case 1:  //
            {
                for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
                {
                    sendData.SetValue(wordNo, 0xCCCCCCCC >> wordNo);
                }
            }
            break;
            case 2:  //
            {
                for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
                {
                    sendData.SetValue(wordNo, 0xF0F0F0f0 >> wordNo);
                }
            }
            break;
        }

        DIGITAL.StartCapture(captName);
        DIGITAL.LoadSend(sendName, sendData);
        DIGITAL.StartSend(sendName);

        expectCycles += 33;

        DIGITAL.SetJSRIAddress(StringM("NoMux_X1_CpuLoop.Label1"));

        ////////////////////////////////////////////////////////////////
        BREAKPOINT("AfterSetup", loopPass);
        //TIME.Wait(0.1);
        DIGITAL.SetFlag(flag, false);

    }

    ////////////////////////////////////////////////////////////////////
    // Epilogue
    ////////////////////////////////////////////////////////////////////
    if (VerboseLevel() >= 3) printf("    Loop %d out of %d\n", loopNo, numParkLoops);
    if (!isSim())
    {
        CHECK_EQUAL(false, DIGITAL.WaitForFlag(flag, true));
        CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true));
    }

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
    DIGITAL.SetFlag(flag, false);

    ////////////////////////////////////////////////////////////////////
    pass = pass && checkPatternStatus(TM_PASS, DIGITAL.WaitForPatternResult(UTL_VOID));
    pass = pass && checkCycleCounter(expectCycles);
    pass = pass && checkCaptureTimeout(captName);
    if (instrumentName(captPins) != "FXHS")
    {
        pass = pass && checkCaptureWordCount(captName, (uint32_t) maxWords);
    }

    ////////////////////////////////////////////////////////////////////
    if (BoolS("IntermittentFailures"))
    {
        uint32_t offset = 0;
        UnsignedM1D expectData = sendData;

        pass = pass && checkCapture(expectData, captName, UTL_VOID, UTL_VOID, calculateCompareMask(captPins));
    }

    {
        uint32_t offset = 4;
        uint32_t numWords = sendData.GetSize()-8;
        UnsignedM1D expectData = sendData.Slice(offset, offset + numWords);
        expectData.Resize(numWords);

        pass = pass && checkCapture(expectData, captName, offset, numWords, calculateCompareMask(captPins));
    }

    BREAKPOINT("AfterTest", pass);

    ////////////////////////////////////////////////////////////////////
    if (isSim()) DIGITAL.AbortPattern();

    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();

    return pass;
}


static int  RegisterSendWithSwitchOnStartOptions(StringS burstName, uint32_t numCycles, StringS sendName, StringS sendRef, PinML sendPins, StringS captName, StringS captRef, PinML captPins, DIGITAL_FLAG flag)
{
    IMPORT_UT_CONTEXT();

    BOOL pass = true;

    if (VerboseLevel() >= 1) printf("  Burst = %s, Send Pins = [%s], Func Pins = [%s]  ...\n", (const char*) burstName, toString(sendPins).c_str(), toString(captPins).c_str());

    ////////////////////////////////////////////////////////////////////////
    ////////////////////////////////////////////////////////////////////////

    RunTime.GetActivePatternSetup().SetActivePins(sendPins + captPins);

    ////////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();

    uint32_t numParkLoops = (IntS("NumParkLoops")+2)/3*3;
    uint32_t loopSize  = 96;
    uint32_t maxWords0 = loopSize * numParkLoops/3;
    uint32_t maxWords1 = 32;
    uint32_t maxWords2 = 32;
    uint32_t maxWords3 = 32;

    ////////////////////////////////////////////////////////////////////
    UnsignedM1D expectData(maxWords0);
    UnsignedM1D captData;

    UnsignedM expectCycles = 41;
    UnsignedM wordCount = 0;
    UnsignedM counter = 0;

    ////////////////////////////////////////////////////////////////////
    DIGITAL.DefineParallelCapture(captPins, captName, captRef, maxWords0);
    DIGITAL.DefineParallelSend(sendPins, sendName+"1", sendRef, maxWords1);
    DIGITAL.DefineParallelSend(sendPins, sendName+"2", sendRef, maxWords2);
    DIGITAL.DefineParallelSend(sendPins, sendName+"3", sendRef, maxWords3);

    ////////////////////////////////////////////////////////////////////
    // Generating and loading data
    for (uint32_t loopNo=0; loopNo < numParkLoops/3; loopNo++)
    {
        for (uint32_t wordNo = 0; wordNo < loopSize; wordNo++)
        {
            if (0<=wordNo && wordNo < maxWords1)
            {
                expectData.SetValue(loopNo*loopSize+wordNo, wordNo % sendPins.GetNumPins());
            }
            if (maxWords1<=wordNo && wordNo <maxWords1+maxWords2)
            {
                expectData.SetValue(loopNo*loopSize+wordNo, 0xAAAAAAAA >> wordNo);
            }
            if (maxWords1+maxWords2<=wordNo && wordNo <maxWords1+maxWords2+maxWords3)
            {
                expectData.SetValue(loopNo*loopSize+wordNo, 0xCCCCCCCC >> wordNo);
            }
        }
    }

    DIGITAL.LoadSend(sendName+"1", expectData.Slice(0, 0 + maxWords1-1));
    DIGITAL.LoadSend(sendName+"2", expectData.Slice(maxWords1, maxWords1 + maxWords2-1));
    DIGITAL.LoadSend(sendName+"3", expectData.Slice(maxWords1 + maxWords2, maxWords1 + maxWords2 + maxWords3-1));
    DIGITAL.StartCapture(captName);

    ////////////////////////////////////////////////////////////////////

    DIGITAL.SetTimeout(10);
    TMResultM result;

    DIGITAL.SetJSRIAddress(StringM("NoMux_X1_CpuLoop.Functional"));
    DIGITAL.StartPattern(burstName);

    ////////////////////////////////////////////////////////////////////
    // Loops
    uint32_t loopNo = 1;

    for (; loopNo <= numParkLoops; loopNo++)
    {
        BOOL loopPass = true;

        ////////////////////////////////////////////////////////////////

        if (!isSim())
        {
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(flag, true));
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true));
        }

        TIME.Wait(0.1);
        pass = pass && checkCycleCounter(expectCycles);

        ////////////////////////////////////////////////////////////////
        // Arm again
        uint32_t caseNo = (loopNo-1) % 3;
        //caseNo = 0;
        switch (caseNo)
        {
            default: //
            case 0:    //
            {
                if (VerboseLevel() >= 3) cout<<"    "<<loopNo <<". SwitchOnStart" <<endl;
                DIGITAL.SetJSRIAddress(StringM("NoMux_X1_CpuLoop.SwitchOnStart"));
                DIGITAL.StartSend(sendName + "1",UnsignedM1D(1,0), UnsignedM1D(1,maxWords1),DIGITAL_SEND_SWITCH_START);
                expectCycles += 33;

            }
            break;

            case 1:    //
            {
                if (VerboseLevel() >= 3) cout<<"    "<<loopNo <<". SwitchOnNext" <<endl;
                DIGITAL.SetJSRIAddress(StringM("NoMux_X1_CpuLoop.SwitchOnNext"));
                DIGITAL.StartSend(sendName + "2" ,UnsignedM1D(1,0), UnsignedM1D(1,maxWords2), DIGITAL_SEND_SWITCH_NEXT);
                expectCycles += 32;

            }
            break;
            case 2:    //
            {
                if (VerboseLevel() >= 3) cout<<"    "<<loopNo <<". SwitchOnLast" <<endl;
                DIGITAL.SetJSRIAddress(StringM("NoMux_X1_CpuLoop.SwitchOnLast"));
                DIGITAL.StartSend(sendName + "3",UnsignedM1D(1,0), UnsignedM1D(1,maxWords3) ,DIGITAL_SEND_SWITCH_LAST);
                expectCycles += 34;
            }
            break;
        }

        DIGITAL.SetFlag(flag, false);
    }

    ////////////////////////////////////////////////////////////////////
    // Epilogue
    ////////////////////////////////////////////////////////////////////
    if (VerboseLevel() >= 3) printf("    Executed %d loops\n", loopNo);
    if (!isSim())
    {
        CHECK_EQUAL(false, DIGITAL.WaitForFlag(flag, true));
        CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true));
    }

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
    DIGITAL.SetFlag(flag, false);

    ////////////////////////////////////////////////////////////////////
    pass = pass && checkPatternStatus(TM_PASS, DIGITAL.WaitForPatternResult(UTL_VOID));
    pass = pass && checkCycleCounter(expectCycles);
    pass = pass && checkCaptureTimeout(captName);

    if (instrumentName(captPins) != "FXHS")
    {
        pass = pass && checkCaptureWordCount(captName, (uint32_t) maxWords0);
    }

    ////////////////////////////////////////////////////////////////////
    {
        uint32_t offset = 0;
        pass = pass && checkCapture(expectData, captName, UTL_VOID, UTL_VOID, calculateCompareMask(captPins));
    }


    ////////////////////////////////////////////////////////////////////
    if (isSim()) DIGITAL.AbortPattern();

    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();

    return pass;
}





static int ParkLoopRegSendVsFunctional(StringS burstName, PinML funcPins, StringS sendName, StringS sendRef, PinML sendPins, DIGITAL_FLAG flag)
{
    IMPORT_UT_CONTEXT();

    BOOL pass = true;

    if (VerboseLevel() >= 1) printf("  Burst = %s, Send Pins = [%s], Func Pins = [%s]  ...\n", (const char*) burstName, toString(sendPins).c_str(), toString(funcPins).c_str());

    ////////////////////////////////////////////////////////////////////////
    ////////////////////////////////////////////////////////////////////////

    RunTime.GetActivePatternSetup().SetActivePins(sendPins + funcPins);

    ////////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();

    uint32_t numParkLoops = IntS("NumParkLoops");
    uint32_t maxWords = 32;

    ////////////////////////////////////////////////////////////////////
    UnsignedM1D captData;
    UnsignedM1D sendData(maxWords);

    UnsignedM expectCycles = 41;
    UnsignedM wordCount = 0;
    UnsignedM counter = 0;

    ////////////////////////////////////////////////////////////////////
    DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, maxWords);

    ////////////////////////////////////////////////////////////////////
    // Prologue
    ////////////////////////////////////////////////////////////////////

    ////////////////////////////////////////////////////////////////////
    // Arming
    for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
    {
        sendData.SetValue(wordNo, wordNo % sendPins.GetNumPins());
    }

    DIGITAL.LoadSend(sendName, sendData);
    DIGITAL.StartSend(sendName);

    ////////////////////////////////////////////////////////////////////
    DIGITAL.SetJSRIAddress(StringM("NoMux_X1_CpuLoopRegSendVsFunc.Label0"));

    BREAKPOINT("AfterSetup", pass);

    ////////////////////////////////////////////////////////////////////

    DIGITAL.SetTimeout(10);

//    TMResultM expectResult = TM_NOTEST;
//    TMResultM result = DIGITAL.TestPattern(burstName, false, expectResult);
    TMResultM result;
    DIGITAL.StartPattern(burstName);
    //TMResultM result = DIGITAL.TestPattern(burstName, true, expectResult);
    //DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

//    pass = pass && checkPatternStatus(TM_NOTEST, result);

    ////////////////////////////////////////////////////////////////////
    // Loops
    uint32_t loopNo = 1;
    for (; loopNo < numParkLoops; loopNo++)
    {
        BOOL loopPass = true;
        TIME.Wait(0.010);

        ////////////////////////////////////////////////////////////////

        if (!isSim())
        {
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(flag, true));
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true));
        }

        ////////////////////////////////////////////////////////////////
        // Arm again
        uint32_t caseNo = loopNo % 4;
        //caseNo = 0;
        switch (caseNo)
        {
            case 0:  //
            {
                DIGITAL.SetJSRIAddress(StringM("NoMux_X1_CpuLoopRegSendVsFunc.Label0"));
                for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
                {
                    sendData.SetValue(wordNo, wordNo % sendPins.GetNumPins());
                }
            }
            break;

            case 1:  //
            {
                DIGITAL.SetJSRIAddress(StringM("NoMux_X1_CpuLoopRegSendVsFunc.Label1"));
                for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
                {
                    sendData.SetValue(wordNo, 0xAAAAAAAA >> wordNo);
                }
            }
            break;
            case 2:  //
            {
                DIGITAL.SetJSRIAddress(StringM("NoMux_X1_CpuLoopRegSendVsFunc.Label2"));
                for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
                {
                    sendData.SetValue(wordNo, 0xCCCCCCCC >> wordNo);
                }
            }
            break;
            case 3:  //
            {
                DIGITAL.SetJSRIAddress(StringM("NoMux_X1_CpuLoopRegSendVsFunc.Label3"));
                for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
                {
                    sendData.SetValue(wordNo, 0xF0F0F0F0 >> wordNo);
                }
            }
            break;
        }

        DIGITAL.LoadSend(sendName, sendData);
        DIGITAL.StartSend(sendName);

        expectCycles += 33;

        DIGITAL.SetFlag(flag, false);
    }

    ////////////////////////////////////////////////////////////////////
    // Epilogue
    ////////////////////////////////////////////////////////////////////
    if (VerboseLevel() >= 3) printf("    Executed %d loops\n", loopNo);
    if (!isSim())
    {
        CHECK_EQUAL(false, DIGITAL.WaitForFlag(flag, true));
        CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true));
    }

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
    DIGITAL.SetFlag(flag, false);

    ////////////////////////////////////////////////////////////////////
    pass = pass && checkPatternStatus(TM_PASS, DIGITAL.WaitForPatternResult(UTL_VOID));
    pass = pass && checkCycleCounter(expectCycles);

    ////////////////////////////////////////////////////////////////////
    if (isSim()) DIGITAL.AbortPattern();

    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();

    return pass;
}

////////////////////////////////////////////////////////////////////////////////
//QQQ
static int ParkLoopCaptureVsFunctional(StringS burstName, PinML funcPins, StringS captName, StringS captRef, PinML captPins, DIGITAL_FLAG flag)
{
    IMPORT_UT_CONTEXT();

    BOOL pass = true;

    if (VerboseLevel() >= 1) printf("  Burst = %s, Send Pins = [%s], Capt Pins = [%s]  ...\n", (const char*) burstName, toString(funcPins).c_str(), toString(captPins).c_str());

    ////////////////////////////////////////////////////////////////////////
    ////////////////////////////////////////////////////////////////////////

    RunTime.GetActivePatternSetup().SetActivePins(funcPins + captPins);

    ////////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();

    uint32_t numParkLoops = IntS("NumParkLoops");
    uint32_t maxWords = 32;

    ////////////////////////////////////////////////////////////////////
    UnsignedM1D captData;
    UnsignedM1D sendData(maxWords);

    UnsignedM expectCycles = 41;
    UnsignedM wordCount = 0;
    UnsignedM counter = 0;

    ////////////////////////////////////////////////////////////////////
    DIGITAL.DefineParallelCapture(captPins, captName, captRef, maxWords);

    ////////////////////////////////////////////////////////////////////
    // Prologue
    ////////////////////////////////////////////////////////////////////

    ////////////////////////////////////////////////////////////////////
    // Arming
    for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
    {
        sendData.SetValue(wordNo, wordNo % funcPins.GetNumPins());
    }

    DIGITAL.StartCapture(captName);

    ////////////////////////////////////////////////////////////////////
    DIGITAL.SetJSRIAddress(StringM("NoMux_X1_CpuLoopDspCaptVsFunc.Label0"));

    BREAKPOINT("AfterSetup", pass);

    ////////////////////////////////////////////////////////////////////

    DIGITAL.SetTimeout(2);

    TMResultM expectResult = TM_NOTEST;
//    TMResultM result = DIGITAL.TestPattern(burstName, false, expectResult);
//
//    pass = pass && checkPatternStatus(TM_NOTEST, result);

    DIGITAL.StartPattern(burstName);

    ////////////////////////////////////////////////////////////////////
    // Loops
    uint32_t loopNo = 1;
    for (; loopNo < numParkLoops; loopNo++)
    {
        BOOL loopPass = true;

        if (VerboseLevel() >= 3) printf("    Loop %d out of %d\n", loopNo, numParkLoops);
        ////////////////////////////////////////////////////////////////
        if (!isSim())
        {
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(flag, true));
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true));
        }

        //   TIME.Wait(0.1);
        ////////////////////////////////////////////////////////////////////

        pass = pass && checkCycleCounter(expectCycles);
        pass = pass && checkCaptureTimeout(captName);
        // if (instrumentName(captPins) != "FXHS")
        {
            loopPass = loopPass && checkCaptureWordCount(captName, (uint32_t) maxWords);
        }

        ////////////////////////////////////////////////////////////////////
        if (BoolS("IntermittentFailures"))
        {
            uint32_t offset = 0;
            UnsignedM1D expectData = sendData;
            loopPass = loopPass && checkCapture(expectData, captName, UTL_VOID, UTL_VOID, calculateCompareMask(captPins));
        }
        {
            uint32_t offset = 4;
            uint32_t numWords = sendData.GetSize()-8;
            UnsignedM1D expectData = sendData.Slice(offset, offset + numWords);
            expectData.Resize(numWords);

            loopPass = loopPass && checkCapture(expectData, captName, offset, numWords, calculateCompareMask(captPins));
        }

        pass = pass && loopPass;

        BREAKPOINT("AfterTest", loopPass);

        ////////////////////////////////////////////////////////////////
        // Arm again
        uint32_t caseNo = loopNo % 4;
        //caseNo = 0;
        switch (caseNo)
        {
            case 0:  //
            {
                DIGITAL.SetJSRIAddress(StringM("NoMux_X1_CpuLoopDspCaptVsFunc.Label0"));
                for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
                {
                    sendData.SetValue(wordNo, wordNo % funcPins.GetNumPins());
                }
            }
            break;

            case 1:  //
            {
                DIGITAL.SetJSRIAddress(StringM("NoMux_X1_CpuLoopDspCaptVsFunc.Label1"));
                for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
                {
                    sendData.SetValue(wordNo, 0xAAAAAAAA >> wordNo);
                }
            }
            break;
            case 2:  //
            {
                DIGITAL.SetJSRIAddress(StringM("NoMux_X1_CpuLoopDspCaptVsFunc.Label2"));
                for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
                {
                    sendData.SetValue(wordNo, 0xCCCCCCCC >> wordNo);
                }
            }
            break;
            case 3:  //
            {
                DIGITAL.SetJSRIAddress(StringM("NoMux_X1_CpuLoopDspCaptVsFunc.Label3"));
                for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
                {
                    sendData.SetValue(wordNo, 0xF0F0F0f0 >> wordNo);
                }
            }
            break;
        }

        DIGITAL.StartCapture(captName);

        expectCycles += 33;

        ////////////////////////////////////////////////////////////////
        BREAKPOINT("AfterSetup", loopPass);
        //TIME.Wait(0.1);
        DIGITAL.SetFlag(flag, false);

    }

    ////////////////////////////////////////////////////////////////////
    // Epilogue
    ////////////////////////////////////////////////////////////////////
    if (VerboseLevel() >= 3) printf("    Loop %d out of %d\n", loopNo, numParkLoops);
    if (!isSim())
    {
        CHECK_EQUAL(false, DIGITAL.WaitForFlag(flag, true));
        CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true));
    }

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
    DIGITAL.SetFlag(flag, false);

    ////////////////////////////////////////////////////////////////////
    pass = pass && checkPatternStatus(TM_PASS, DIGITAL.WaitForPatternResult(UTL_VOID));
    pass = pass && checkCycleCounter(expectCycles);
    pass = pass && checkCaptureTimeout(captName);
    if (instrumentName(captPins) != "FXHS")
    {
        pass = pass && checkCaptureWordCount(captName, (uint32_t) maxWords);
    }

    ////////////////////////////////////////////////////////////////////
    if (BoolS("IntermittentFailures"))
    {
        uint32_t offset = 0;
        UnsignedM1D expectData = sendData;

        pass = pass && checkCapture(expectData, captName, UTL_VOID, UTL_VOID, calculateCompareMask(captPins));
    }

    {
        uint32_t offset = 4;
        uint32_t numWords = sendData.GetSize()-8;
        UnsignedM1D expectData = sendData.Slice(offset, offset + numWords);
        expectData.Resize(numWords);

        pass = pass && checkCapture(expectData, captName, offset, numWords, calculateCompareMask(captPins));
    }

    BREAKPOINT("AfterTest", pass);

    ////////////////////////////////////////////////////////////////////
    if (isSim()) DIGITAL.AbortPattern();

    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();

    return pass;
}
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1075, 0, 100))); // FVLB2
}

////////////////////////////////////////////////////////////////////////////////
TEST(Info)
{
    static int loopNo = 1;

    cout << "========================= Info =================================" << endl;
    if (loopNo == 1)
    {
        CHECK(loadAdapterBoard());

        if (VerboseLevel() > 0)
        {
            StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
            cout << endl;
            cout << "Adapter Board = \"" << ActiveAdapterName << "\"" << endl;
            cout << "Num Sites     = " << LoadedSites.GetNumSites() << endl;
            cout << "Num Pins      = " << PinML("AllPins").GetNumPins() << endl;
            print("AllPins");
            cout << endl;

            printf("Verbose Level              = %d\n", (int) VerboseLevel());
            printf("Check Pattern Status       = %s\n", BoolS("CheckPatternStatus")   ? "On" : "Off");
            printf("Check Cycle Counter        = %s\n", BoolS("CheckCycleCounter")    ? "On" : "Off");
            printf("Check WaitForCapture       = %s\n", BoolS("WaitForCapture")       ? "On" : "Off");
            printf("Check ReadCaptureWordCount = %s\n", BoolS("ReadCaptureWordCount") ? "On" : "Off");
            printf("Check ReadCapture          = %s\n", BoolS("ReadCapture")          ? "On" : "Off");
            printf("Force Fail                 = %s\n", BoolS("ForceFail")            ? "On" : "Off");

            printf("\n");
            printf("is EUT    = %s\n", isEUT()      ? "true" : "false");
            printf("is HUT    = %s\n", isHUT()      ? "true" : "false");
            printf("is Sim    = %s\n", isSim()      ? "true" : "false");
            printf("on Tester = %s\n", isOnTester() ? "true" : "false");

        }
    }
    printf("Loop No = %d\n", loopNo++);
}

////////////////////////////////////////////////////////////////////////////////
TEST(evX1_NoMux)
{
    PinML pins1("");
    PinML pins("AllPins");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    ////////////////////////////////////////////////////////////////////////
    if (BoolS("evX1_NoMux"))
    {
        printf("================================================================\n");
        printf("Mode: evX1, no mux,  pattern setup = NoMuxX1\n");

        ////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("TestNoMuxX1", "Mask2", "Levels2", "NoMuxX1");
        CHECK(setupObjects.Valid());

        if (BoolS("Functional"))
        {
            if (VerboseLevel() >= 1) printf("Simple functional test\n");
            Functional("Func", 24, pins);
        }

        ////////////////////////////////////////////////////////////////////////
        // Parallel dsp send vs functional
        if (BoolS("DspSend"))
        {
            if (VerboseLevel() >= 1) printf("\nOne parallel dsp send vs functional\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P12+P13+P14+P15", 536, "DspSend", "DspRef", "P04+P05+P06+P07"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P08+P09+P10+P11+P12+P13+P14+P15", 536, "DspSend", "DspRef", "P00+P01+P02+P03+P04+P05+P06+P07"));
                CHECK(ParallelSendVsFunctional2("ParDspSendVsFunc2", "P08+P09+P10+P11+P12+P13+P14+P15", 132, "DspSend", "DspRef", "P00+P01+P02+P03+P04+P05+P06+P07"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P28+P29+P30+P31", 536, "DspSend", "DspRef", "P20+P21+P22+P23"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P24+P25+P26+P27+P28+P29+P30+P31", 536, "DspSend", "DspRef", "P16+P17+P18+P19+P20+P21+P22+P23"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P44+P45+P46+P47", 536, "DspSend", "DspRef", "P36+P37+P38+P39"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P40+P41+P42+P43+P44+P45+P46+P47", 536, "DspSend", "DspRef", "P32+P33+P34+P35+P36+P37+P38+P39"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P40+P41+P42+P43+P44+P45+P46+P47+P56+P57+P58+P59+P60+P61+P62+P63", 536, "DspSend", "DspRef", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55"));
                CHECK(ParallelSendVsFunctional2("ParDspSendVsFunc2", "P40+P41+P42+P43+P44+P45+P46+P47+P56+P57+P58+P59+P60+P61+P62+P63", 132, "DspSend", "DspRef", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P76+P77+P78+P79", 536, "DspSend", "DspRef", "P68+P69+P70+P71"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P72+P73+P74+P75+P76+P77+P78+P79", 536, "DspSend", "DspRef", "P64+P65+P66+P67+P68+P69+P70+P71"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P92+P93+P94+P95", 536, "DspSend", "DspRef", "P84+P85+P86+P87"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P88+P89+P90+P91+P92+P93+P94+P95", 536, "DspSend", "DspRef", "P80+P81+P82+P83+P84+P85+P86+P87"));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Parallel Reg Test vs Functional
        if (BoolS("RegSend"))
        {
            if (VerboseLevel() >= 1) printf("\nOne parallel register send vs functional\n");

            ////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P12+P13+P14+P15", 528, "RegSend", "RegRef", "P04+P05+P06+P07"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P08+P09+P10+P11+P12+P13+P14+P15", 528, "RegSend", "RegRef", "P00+P01+P02+P03+P04+P05+P06+P07"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P28+P29+P30+P31", 528, "RegSend", "RegRef", "P20+P21+P22+P23"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P24+P25+P26+P27+P28+P29+P30+P31", 528, "RegSend", "RegRef", "P16+P17+P18+P19+P20+P21+P22+P23"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P44+P45+P46+P47", 528, "RegSend", "RegRef", "P36+P37+P38+P39"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P40+P41+P42+P43+P44+P45+P46+P47", 528, "RegSend", "RegRef", "P32+P33+P34+P35+P36+P37+P38+P39"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P40+P41+P42+P43+P44+P45+P46+P47+P56+P57+P58+P59+P60+P61+P62+P63", 528, "RegSend", "RegRef", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P76+P77+P78+P79", 528, "RegSend", "RegRef", "P68+P69+P70+P71"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P72+P73+P74+P75+P76+P77+P78+P79", 528, "RegSend", "RegRef", "P64+P65+P66+P67+P68+P69+P70+P71"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P92+P93+P94+P95", 528, "RegSend", "RegRef", "P84+P85+P86+P87"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P88+P89+P90+P91+P92+P93+P94+P95", 528, "RegSend", "RegRef", "P80+P81+P82+P83+P84+P85+P86+P87"));
            }
        }

        ////////////////////////////////////////////////////////////////////
        // Parallel Dsp Capture vs Functional
        if (BoolS("DspCapt"))
        {
            if (VerboseLevel() >= 1) printf("\nOne parallel dsp capture vs functional\n");

            ////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P04+P05+P06+P07", 528, "DspCapt", "CaptRef", 256, 0, 256, "P12+P13+P14+P15"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P00+P01+P02+P03+P04+P05+P06+P07", 528, "DspCapt", "CaptRef", 256, 0, 256, "P08+P09+P10+P11+P12+P13+P14+P15"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P20+P21+P22+P23", 528, "DspCapt", "CaptRef", 256, 0, 256, "P28+P29+P30+P31"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P16+P17+P18+P19+P20+P21+P22+P23", 528, "DspCapt", "CaptRef", 256, 0, 256, "P24+P25+P26+P27+P28+P29+P30+P31"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P36+P37+P38+P39", 528, "DspCapt", "CaptRef", 256, 0, 256, "P44+P45+P46+P47"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P32+P33+P34+P35+P36+P37+P38+P39", 528, "DspCapt", "CaptRef", 256, 0, 256, "P40+P41+P42+P43+P44+P45+P46+P47"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55", 528, "DspCapt", "CaptRef", 256, 0, 256, "P40+P41+P42+P43+P44+P45+P46+P47+P56+P57+P58+P59+P60+P61+P62+P63"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P68+P69+P70+P71", 528, "DspCapt", "CaptRef", 256, 0, 256, "P76+P77+P78+P79"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P64+P65+P66+P67+P68+P69+P70+P71", 528, "DspCapt", "CaptRef", 256, 0, 256, "P72+P73+P74+P75+P76+P77+P78+P79"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P84+P85+P86+P87", 528, "DspCapt", "CaptRef", 256, 0, 256, "P92+P93+P94+P95"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P80+P81+P82+P83+P84+P85+P86+P87", 528, "DspCapt", "CaptRef", 256, 0, 256, "P88+P89+P90+P91+P92+P93+P94+P95"));
            }
        }

        ////////////////////////////////////////////////////////////////////
        // Parallel Dsp Capture vs Functional. Read with offset and word count
        if (BoolS("DspCapt"))
        {
            if (VerboseLevel() >= 1) printf("\nOne parallel dsp capture vs functional. Read with offset and word count.\n");

            ////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P04+P05+P06+P07", 528, "DspCapt", "CaptRef", 256, 1, 1, "P12+P13+P14+P15"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P00+P01+P02+P03+P04+P05+P06+P07", 528, "DspCapt", "CaptRef", 256, 16, 128, "P08+P09+P10+P11+P12+P13+P14+P15"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P20+P21+P22+P23", 528, "DspCapt", "CaptRef", 256, 1, 1, "P28+P29+P30+P31"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P16+P17+P18+P19+P20+P21+P22+P23", 528, "DspCapt", "CaptRef", 256, 8, 16, "P24+P25+P26+P27+P28+P29+P30+P31"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P36+P37+P38+P39", 528, "DspCapt", "CaptRef", 256, 4 * 1, 12, "P44+P45+P46+P47"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P32+P33+P34+P35+P36+P37+P38+P39", 528, "DspCapt", "CaptRef", 256, 4 * 2, 22, "P40+P41+P42+P43+P44+P45+P46+P47"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55", 528, "DspCapt", "CaptRef", 256, 4 * 45, 4, "P40+P41+P42+P43+P44+P45+P46+P47+P56+P57+P58+P59+P60+P61+P62+P63"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P36+P37+P38+P39", 528, "DspCapt", "CaptRef", 256, 4 * 1 - 1, 12, "P44+P45+P46+P47"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P32+P33+P34+P35+P36+P37+P38+P39", 528, "DspCapt", "CaptRef", 256, 4 * 2 - 1, 22, "P40+P41+P42+P43+P44+P45+P46+P47"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55", 528, "DspCapt", "CaptRef", 256, 4 * 45 - 1, 4, "P40+P41+P42+P43+P44+P45+P46+P47+P56+P57+P58+P59+P60+P61+P62+P63"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P68+P69+P70+P71", 528, "DspCapt", "CaptRef", 256, 1, 1, "P76+P77+P78+P79"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P64+P65+P66+P67+P68+P69+P70+P71", 528, "DspCapt", "CaptRef", 256, 4 * 2, 64, "P72+P73+P74+P75+P76+P77+P78+P79"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P84+P85+P86+P87", 528, "DspCapt", "CaptRef", 256, 3, 32, "P92+P93+P94+P95"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P80+P81+P82+P83+P84+P85+P86+P87", 528, "DspCapt", "CaptRef", 256, 4 * 8, 74, "P88+P89+P90+P91+P92+P93+P94+P95"));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Serial Dsp Send vs Functional
        if (BoolS("DspSend"))
        {
            if (VerboseLevel() >= 1) printf("\nOne serial dsp send vs functional\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P12", 1140, "DspSend", "DspRef", 32, 32, WORD_LSB_FIRST, "P04"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P08", 1140, "DspSend", "DspRef", 32, 32, WORD_MSB_FIRST, "P00"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P28", 1140, "DspSend", "DspRef", 32, 32, WORD_LSB_FIRST, "P20"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P24", 1140, "DspSend", "DspRef", 32, 32, WORD_MSB_FIRST, "P16"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P44", 1140, "DspSend", "DspRef", 32, 32, WORD_LSB_FIRST, "P36"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P40", 1140, "DspSend", "DspRef", 32, 32, WORD_MSB_FIRST, "P32"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P76", 1140, "DspSend", "DspRef", 32, 32, WORD_LSB_FIRST, "P68"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P72", 1140, "DspSend", "DspRef", 32, 32, WORD_MSB_FIRST, "P64"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P92", 1140, "DspSend", "DspRef", 32, 32, WORD_LSB_FIRST, "P84"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P88", 1140, "DspSend", "DspRef", 32, 32, WORD_MSB_FIRST, "P80"));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Serial Reg Send vs Functional
        if (BoolS("RegSend"))
        {
            if (VerboseLevel() >= 1) printf("\nOne serial register send vs functional\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P12", 1140, "RegSend", "RegRef", 32, 32, WORD_LSB_FIRST, "P04"));
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P08", 1140, "RegSend", "RegRef", 32, 32, WORD_MSB_FIRST, "P00"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P28", 1140, "RegSend", "RegRef", 32, 32, WORD_LSB_FIRST, "P20"));
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P24", 1140, "RegSend", "RegRef", 32, 32, WORD_MSB_FIRST, "P16"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P44", 1140, "RegSend", "RegRef", 32, 32, WORD_LSB_FIRST, "P36"));
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P40", 1140, "RegSend", "RegRef", 32, 32, WORD_MSB_FIRST, "P32"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P76", 1140, "RegSend", "RegRef", 32, 32, WORD_LSB_FIRST, "P68"));
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P72", 1140, "RegSend", "RegRef", 32, 32, WORD_MSB_FIRST, "P64"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P92", 1140, "RegSend", "RegRef", 32, 32, WORD_LSB_FIRST, "P84"));
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P88", 1140, "RegSend", "RegRef", 32, 32, WORD_MSB_FIRST, "P80"));
            }
        }
        ////////////////////////////////////////////////////////////////////////
        // Serial Capture vs Functional
        if (BoolS("DspCapt"))
        {
            if (VerboseLevel() >= 1) printf("\nOne serial dsp capture vs functional\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_LSB_FIRST, "P04", "P12"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_MSB_FIRST, "P00", "P08"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_LSB_FIRST, "P20", "P28"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_MSB_FIRST, "P16", "P24"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_LSB_FIRST, "P36", "P44"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_MSB_FIRST, "P32", "P40"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_LSB_FIRST, "P68", "P76"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_MSB_FIRST, "P64", "P72"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_LSB_FIRST, "P84", "P92"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_MSB_FIRST, "P80", "P88"));
            }
        }
        ////////////////////////////////////////////////////////////////////////
        // Serial Capture vs Functional. Read with offset and word count
        if (BoolS("DspCapt"))
        {
            if (VerboseLevel() >= 1) printf("\nOne serial dsp capture vs functional. Read with offset and word count.\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 6, 8, 32, 32, WORD_LSB_FIRST, "P05", "P13"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 3, 16, 32, 32, WORD_MSB_FIRST, "P01", "P09"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 5, 16, 32, 32, WORD_LSB_FIRST, "P19", "P27"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 15, 4, 32, 32, WORD_MSB_FIRST, "P17", "P25"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 16, 32, 32, WORD_LSB_FIRST, "P37", "P45"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 11, 16, 32, 32, WORD_MSB_FIRST, "P36", "P44"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 7, 24, 32, 32, WORD_LSB_FIRST, "P69", "P77"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 8, 24, 32, 32, WORD_MSB_FIRST, "P70", "P78"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 1, 28, 32, 32, WORD_LSB_FIRST, "P87", "P95"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 4, 28, 32, 32, WORD_MSB_FIRST, "P86", "P94"));
            }
        }

        ////////////////////////////////////////////////////////////////////
        if (BoolS("DspSend"))
        {
            if (VerboseLevel() >= 1) printf("\nTwo parallel dsp sends (not grouped) vs functional\n");

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(TwoParDspSendsVsFunc("TwoDspSendsVsFunc", 232, "DspSend1", "DspRef", "P00+P01+P02+P03+P04+P05+P06+P07", "DspSend2", "DspRef", "P00+P01+P02+P03+P04+P05+P06+P07"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(TwoParDspSendsVsFunc("TwoDspSendsVsFunc", 232, "DspSend1", "DspRef", "P16+P17+P18+P19+P20+P21+P22+P23", "DspSend2", "DspRef", "P16+P17+P18+P19+P20+P21+P22+P23"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(TwoParDspSendsVsFunc("TwoDspSendsVsFunc", 232, "DspSend1", "DspRef", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55", "DspSend2", "DspRef", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55"));
            }
            ////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(TwoParDspSendsVsFunc("TwoDspSendsVsFunc", 232, "DspSend1", "DspRef", "P64+P65+P66+P67+P68+P69+P70+P71", "DspSend2", "DspRef", "P64+P65+P66+P67+P68+P69+P70+P71"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(TwoParDspSendsVsFunc("TwoDspSendsVsFunc", 232, "DspSend1", "DspRef", "P80+P81+P82+P83+P84+P85+P86+P87", "DspSend2", "DspRef", "P80+P81+P82+P83+P84+P85+P86+P87"));
            }
        }

        ////////////////////////////////////////////////////////////////////
        if (BoolS("DspSend") && BoolS("DspCompare"))
        {
            if (VerboseLevel() >= 1) printf("\nOne wide parallel dsp send with drive and compare pins, involves  all pins in  instruments\n");

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("DspSendAndComp", 628, "DspSend", "DspRef", "P00+P01+P02+P03+P04+P05+P06+P07", "P08+P09+P10+P11+P12+P13+P14+P15"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("DspSendAndComp", 628, "DspSend", "DspRef", "P16+P17+P18+P19+P20+P21+P22+P23", "P24+P25+P26+P27+P28+P29+P30+P31"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("DspSendAndComp", 628, "DspSend", "DspRef", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55", "P40+P41+P42+P43+P44+P45+P46+P47+P56+P57+P58+P59+P60+P61+P62+P63"));
            }
            ////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("DspSendAndComp", 628, "DspSend", "DspRef", "P64+P65+P66+P67+P68+P69+P70+P71", "P72+P73+P74+P75+P76+P77+P78+P79"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("DspSendAndComp", 628, "DspSend", "DspRef", "P80+P81+P82+P83+P84+P85+P86+P87", "P88+P89+P90+P91+P92+P93+P94+P95"));
            }
        }

        ////////////////////////////////////////////////////////////////////
        if (BoolS("RegSend") && BoolS(" RegCompare"))
        {
            if (VerboseLevel() >= 1) printf("\nOne wide parallel register send with drive and compare pins, involves  all pins in  instruments\n");

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("RegSendAndComp", 272, "RegSend", "RegRef", "P00+P01+P02+P03+P04+P05+P06+P07", "P08+P09+P10+P11+P12+P13+P14+P15"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("RegSendAndComp", 272, "RegSend", "RegRef", "P16+P17+P18+P19+P20+P21+P22+P23", "P24+P25+P26+P27+P28+P29+P30+P31"));
            }
            ////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("RegSendAndComp", 272, "RegSend", "RegRef", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55", "P40+P41+P42+P43+P44+P45+P46+P47+P56+P57+P58+P59+P60+P61+P62+P63"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("RegSendAndComp", 272, "RegSend", "RegRef", "P64+P65+P66+P67+P68+P69+P70+P71", "P72+P73+P74+P75+P76+P77+P78+P79"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("RegSendAndComp", 272, "RegSend", "RegRef", "P80+P81+P82+P83+P84+P85+P86+P87", "P88+P89+P90+P91+P92+P93+P94+P95"));
            }
        }

        ////////////////////////////////////////////////////////////////////
        if (BoolS("DspSend") && BoolS("DspCompare"))
        {
            if (VerboseLevel() >= 1) printf("\nOne parallel dsp sends vs one parallel dsp compare\n");

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsCompare("DspSendVsDspComp", 884, "DspSend1", "DspRef1", "P04+P05+P06+P07", "DspSend2", "DspRef2", "P12+P13+P14+P15"));
                CHECK(ParallelSendVsCompare("DspSendVsDspComp", 884, "DspSend1", "DspRef1", "P00+P01+P02+P03+P04+P05+P06+P07", "DspSend2", "DspRef2", "P08+P09+P10+P11+P12+P13+P14+P15"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsCompare("DspSendVsDspComp", 884, "DspSend1", "DspRef1", "P20+P21+P22+P23", "DspSend2", "DspRef2", "P28+P29+P30+P31"));
                CHECK(ParallelSendVsCompare("DspSendVsDspComp", 884, "DspSend1", "DspRef1", "P16+P17+P18+P19+P20+P21+P22+P23", "DspSend2", "DspRef2", "P24+P25+P26+P27+P28+P29+P30+P31"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsCompare("DspSendVsDspComp", 884, "DspSend1", "DspRef1", "P36+P37+P38+P39", "DspSend2", "DspRef2", "P44+P45+P46+P47"));
                CHECK(ParallelSendVsCompare("DspSendVsDspComp", 884, "DspSend1", "DspRef1", "P32+P33+P34+P35+P36+P37+P38+P39", "DspSend2", "DspRef2", "P40+P41+P42+P43+P44+P45+P46+P47"));
                CHECK(ParallelSendVsCompare("DspSendVsDspComp", 884, "DspSend1", "DspRef1", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55", "DspSend2", "DspRef2", "P40+P41+P42+P43+P44+P45+P46+P47+P56+P57+P58+P59+P60+P61+P62+P63"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsCompare("DspSendVsDspComp", 884, "DspSend1", "DspRef1", "P68+P69+P70+P71", "DspSend2", "DspRef2", "P76+P77+P78+P79"));
                CHECK(ParallelSendVsCompare("DspSendVsDspComp", 884, "DspSend1", "DspRef1", "P64+P65+P66+P67+P68+P69+P70+P71", "DspSend2", "DspRef2", "P72+P73+P74+P75+P76+P77+P78+P79"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsCompare("DspSendVsDspComp", 884, "DspSend1", "DspRef1", "P84+P85+P86+P87", "DspSend2", "DspRef2", "P92+P93+P94+P95"));
                CHECK(ParallelSendVsCompare("DspSendVsDspComp", 884, "DspSend1", "DspRef1", "P80+P81+P82+P83+P84+P85+P86+P87", "DspSend2", "DspRef2", "P88+P89+P90+P91+P92+P93+P94+P95"));
            }
        }

        ////////////////////////////////////////////////////////////////////
        if (BoolS("RegSend") && BoolS("RegCompare"))
        {
            if (VerboseLevel() >= 1) printf("\nOne parallel register sends vs one parallel register compare\n");

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsCompare("RegSendVsRegComp", 374, "RegSend1", "RegRef1", "P04+P05+P06+P07", "RegSend2", "RegRef2", "P12+P13+P14+P15"));
                CHECK(ParallelSendVsCompare("RegSendVsRegComp", 374, "RegSend1", "RegRef1", "P00+P01+P02+P03+P04+P05+P06+P07", "RegSend2", "RegRef2", "P08+P09+P10+P11+P12+P13+P14+P15"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsCompare("RegSendVsRegComp", 374, "RegSend1", "RegRef1", "P20+P21+P22+P23", "RegSend2", "RegRef2", "P28+P29+P30+P31"));
                CHECK(ParallelSendVsCompare("RegSendVsRegComp", 374, "RegSend1", "RegRef1", "P16+P17+P18+P19+P20+P21+P22+P23", "RegSend2", "RegRef2", "P24+P25+P26+P27+P28+P29+P30+P31"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsCompare("RegSendVsRegComp", 374, "RegSend1", "RegRef1", "P36+P37+P38+P39", "RegSend2", "RegRef2", "P44+P45+P46+P47"));
                CHECK(ParallelSendVsCompare("RegSendVsRegComp", 374, "RegSend1", "RegRef1", "P32+P33+P34+P35+P36+P37+P38+P39", "RegSend2", "RegRef2", "P40+P41+P42+P43+P44+P45+P46+P47"));
                CHECK(ParallelSendVsCompare("RegSendVsRegComp", 374, "RegSend1", "RegRef1", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55", "RegSend2", "RegRef2", "P40+P41+P42+P43+P44+P45+P46+P47+P56+P57+P58+P59+P60+P61+P62+P63"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsCompare("RegSendVsRegComp", 374, "RegSend1", "RegRef1", "P68+P69+P70+P71", "RegSend2", "RegRef2", "P76+P77+P78+P79"));
                CHECK(ParallelSendVsCompare("RegSendVsRegComp", 374, "RegSend1", "RegRef1", "P64+P65+P66+P67+P68+P69+P70+P71", "RegSend2", "RegRef2", "P72+P73+P74+P75+P76+P77+P78+P79"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsCompare("RegSendVsRegComp", 374, "RegSend1", "RegRef1", "P84+P85+P86+P87", "RegSend2", "RegRef2", "P92+P93+P94+P95"));
                CHECK(ParallelSendVsCompare("RegSendVsRegComp", 374, "RegSend1", "RegRef1", "P80+P81+P82+P83+P84+P85+P86+P87", "RegSend2", "RegRef2", "P88+P89+P90+P91+P92+P93+P94+P95"));
            }
        }

        if (BoolS("DspSend") && BoolS("DspCapt"))
        {
            if (VerboseLevel() >= 1) printf("\nOne serial dsp send vs serial capture. Different word size and orientation\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                for (uint32_t wordSize = 1; wordSize <= 128; wordSize += 16)
                {
                    CHECK(SerialSendVsCapture("DspSendVsDspCapt", 1140, "DspSend", "DspRef", "P04", "DspCapt", "CaptRef", "P12", WORD_LSB_FIRST, wordSize));
                    CHECK(SerialSendVsCapture("DspSendVsDspCapt", 1140, "DspSend", "DspRef", "P04", "DspCapt", "CaptRef", "P12", WORD_MSB_FIRST, wordSize));
                }
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                for (uint32_t wordSize = 5; wordSize <= 128; wordSize += 16)
                {
                    CHECK(SerialSendVsCapture("DspSendVsDspCapt", 1140, "DspSend", "DspRef", "P17", "DspCapt", "CaptRef", "P25", WORD_LSB_FIRST, wordSize));
                    CHECK(SerialSendVsCapture("DspSendVsDspCapt", 1140, "DspSend", "DspRef", "P18", "DspCapt", "CaptRef", "P26", WORD_MSB_FIRST, wordSize));
                }
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                for (uint32_t wordSize = 11; wordSize <= 128; wordSize += 16)
                {
                    CHECK(SerialSendVsCapture("DspSendVsDspCapt", 1140, "DspSend", "DspRef", "P37", "DspCapt", "CaptRef", "P45", WORD_LSB_FIRST, wordSize));
                    CHECK(SerialSendVsCapture("DspSendVsDspCapt", 1140, "DspSend", "DspRef", "P38", "DspCapt", "CaptRef", "P46", WORD_MSB_FIRST, wordSize));
                }
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                for (uint32_t wordSize = 14; wordSize <= 128; wordSize += 16)
                {
                    CHECK(SerialSendVsCapture("DspSendVsDspCapt", 1140, "DspSend", "DspRef", "P64", "DspCapt", "CaptRef", "P72", WORD_LSB_FIRST, wordSize));
                    CHECK(SerialSendVsCapture("DspSendVsDspCapt", 1140, "DspSend", "DspRef", "P65", "DspCapt", "CaptRef", "P73", WORD_MSB_FIRST, wordSize));

                }
            }
            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                for (uint32_t wordSize = 16; wordSize <= 128; wordSize += 16)
                {
                    CHECK(SerialSendVsCapture("DspSendVsDspCapt", 1140, "DspSend", "DspRef", "P82", "DspCapt", "CaptRef", "P90", WORD_LSB_FIRST, wordSize));
                    CHECK(SerialSendVsCapture("DspSendVsDspCapt", 1140, "DspSend", "DspRef", "P83", "DspCapt", "CaptRef", "P91", WORD_MSB_FIRST, wordSize));

                }

            }
        }
        if (BoolS("RegSend") && BoolS("DspCapt"))
        {
            if (VerboseLevel() >= 1) printf("\nOne serial register send vs serial capture. Different word size and orientation\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                for (uint32_t wordSize = 1; wordSize <= 128; wordSize += 16)
                {
                    CHECK(SerialSendVsCapture("RegSendVsDspCapt", 1040, "RegSend", "RegRef", "P04", "DspCapt", "CaptRef", "P12", WORD_LSB_FIRST, wordSize));
                    CHECK(SerialSendVsCapture("RegSendVsDspCapt", 1040, "RegSend", "RegRef", "P04", "DspCapt", "CaptRef", "P12", WORD_MSB_FIRST, wordSize));
                }
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                for (uint32_t wordSize = 2; wordSize <= 128; wordSize += 16)
                {
                    CHECK(SerialSendVsCapture("RegSendVsDspCapt", 1040, "RegSend", "RegRef", "P17", "DspCapt", "CaptRef", "P25", WORD_LSB_FIRST, wordSize));
                    CHECK(SerialSendVsCapture("RegSendVsDspCapt", 1040, "RegSend", "RegRef", "P18", "DspCapt", "CaptRef", "P26", WORD_MSB_FIRST, wordSize));
                }
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                for (uint32_t wordSize = 7; wordSize <= 128; wordSize += 16)
                {
                    CHECK(SerialSendVsCapture("RegSendVsDspCapt", 1040, "RegSend", "RegRef", "P33", "DspCapt", "CaptRef", "P41", WORD_LSB_FIRST, wordSize));
                    CHECK(SerialSendVsCapture("RegSendVsDspCapt", 1040, "RegSend", "RegRef", "P34", "DspCapt", "CaptRef", "P42", WORD_MSB_FIRST, wordSize));
                }
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                for (uint32_t wordSize = 12; wordSize <= 128; wordSize += 16)
                {
                    CHECK(SerialSendVsCapture("RegSendVsDspCapt", 1040, "RegSend", "RegRef", "P64", "DspCapt", "CaptRef", "P72", WORD_LSB_FIRST, wordSize));
                    CHECK(SerialSendVsCapture("RegSendVsDspCapt", 1040, "RegSend", "RegRef", "P69", "DspCapt", "CaptRef", "P77", WORD_MSB_FIRST, wordSize));
                }
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                for (uint32_t wordSize = 16; wordSize <= 128; wordSize += 16)
                {
                    CHECK(SerialSendVsCapture("RegSendVsDspCapt", 1040, "RegSend", "RegRef", "P83", "DspCapt", "CaptRef", "P91", WORD_LSB_FIRST, wordSize));
                    CHECK(SerialSendVsCapture("RegSendVsDspCapt", 1040, "RegSend", "RegRef", "P85", "DspCapt", "CaptRef", "P93", WORD_MSB_FIRST, wordSize));
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("RegSend"))
        {
            if (VerboseLevel() >= 1) printf("\nRegister send in park loop using DIGITAL_FLAG_F2 for synchronization\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopRegSendVsFunctional("F2LoopRegSendVsFunc", "P08+P09+P10+P11+P12+P13+P14+P15", "RegSend", "RegRef", "P00+P01+P02+P03+P04+P05+P06+P07", DIGITAL_FLAG_F2));
            }
            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopRegSendVsFunctional("F2LoopRegSendVsFunc", "P24+P25+P26+P27+P28+P29+P30+P31", "RegSend", "RegRef", "P16+P17+P18+P19+P20+P21+P22+P23", DIGITAL_FLAG_F2));
            }
            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopRegSendVsFunctional("F2LoopRegSendVsFunc", "P40+P41+P42+P43+P44+P45+P46+P47", "RegSend", "RegRef", "P32+P33+P34+P35+P36+P37+P38+P39", DIGITAL_FLAG_F2));
            }
            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopRegSendVsFunctional("F2LoopRegSendVsFunc", "P72+P73+P74+P75+P76+P77+P78+P79", "RegSend", "RegRef", "P64+P65+P66+P67+P68+P69+P70+P71", DIGITAL_FLAG_F2));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopRegSendVsFunctional("F2LoopRegSendVsFunc", "P88+P89+P90+P91+P92+P93+P94+P95", "RegSend", "RegRef", "P80+P81+P82+P83+P84+P85+P86+P87", DIGITAL_FLAG_F2));
            }
        }
        if (BoolS("RegSend") && BoolS("Failed"))
        {
            if (VerboseLevel() >= 1) printf("\nRegister send in park loop using DIGITAL_FLAG_CPU for synchronization\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopRegSendVsFunctional("CpuLoopRegSendVsFunc", "P08+P09+P10+P11+P12+P13+P14+P15", "RegSend", "RegRef", "P00+P01+P02+P03+P04+P05+P06+P07", DIGITAL_FLAG_CPU));
            }
            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopRegSendVsFunctional("CpuLoopRegSendVsFunc", "P24+P25+P26+P27+P28+P29+P30+P31", "RegSend", "RegRef", "P16+P17+P18+P19+P20+P21+P22+P23", DIGITAL_FLAG_CPU));
            }
            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopRegSendVsFunctional("CpuLoopRegSendVsFunc", "P40+P41+P42+P43+P44+P45+P46+P47", "RegSend", "RegRef", "P32+P33+P34+P35+P36+P37+P38+P39", DIGITAL_FLAG_CPU));
            }
            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopRegSendVsFunctional("CpuLoopRegSendVsFunc", "P72+P73+P74+P75+P76+P77+P78+P79", "RegSend", "RegRef", "P64+P65+P66+P67+P68+P69+P70+P71", DIGITAL_FLAG_CPU));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopRegSendVsFunctional("CpuLoopRegSendVsFunc", "P88+P89+P90+P91+P92+P93+P94+P95", "RegSend", "RegRef", "P80+P81+P82+P83+P84+P85+P86+P87", DIGITAL_FLAG_CPU));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("DspCapt"))
        {
            if (VerboseLevel() >= 1) printf("\nDsp capture in park loop using DIGITAL_FLAG_F2 for synchronization\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopCaptureVsFunctional("F2LoopDspCaptVsFunc", "P00+P01+P02+P03+P04+P05+P06+P07", "DspCapt", "CaptRef", "P08+P09+P10+P11+P12+P13+P14+P15", DIGITAL_FLAG_F2));
            }
            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopCaptureVsFunctional("F2LoopDspCaptVsFunc", "P16+P17+P18+P19+P20+P21+P22+P23", "DspCapt", "CaptRef", "P24+P25+P26+P27+P28+P29+P30+P31", DIGITAL_FLAG_F2));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopCaptureVsFunctional("F2LoopDspCaptVsFunc", "P32+P33+P34+P35+P36+P37+P38+P39", "DspCapt", "CaptRef", "P40+P41+P42+P43+P44+P45+P46+P47", DIGITAL_FLAG_F2));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopCaptureVsFunctional("F2LoopDspCaptVsFunc", "P64+P65+P66+P67+P68+P69+P70+P71", "DspCapt", "CaptRef", "P72+P73+P74+P75+P76+P77+P78+P79", DIGITAL_FLAG_F2));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopCaptureVsFunctional("F2LoopDspCaptVsFunc", "P80+P81+P82+P83+P84+P85+P86+P87", "DspCapt", "CaptRef", "P88+P89+P90+P91+P92+P93+P94+P95", DIGITAL_FLAG_F2));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("RegSend") && BoolS("DspCapt"))
        {
            if (VerboseLevel() >= 1) printf("\nRegister send and Dsp Capture in park loop using DIGITAL_FLAG_F2 for synchronization\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopRegiterSendVsCapture("F2LoopRegSendVsCapt", 1024, "RegSend", "RegRef", "P00+P01+P02+P03+P04+P05+P06+P07", "DspCapt", "CaptRef", "P08+P09+P10+P11+P12+P13+P14+P15", DIGITAL_FLAG_F2));
            }
            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopRegiterSendVsCapture("F2LoopRegSendVsCapt", 1024, "RegSend", "RegRef", "P16+P17+P18+P19+P20+P21+P22+P23", "DspCapt", "CaptRef", "P24+P25+P26+P27+P28+P29+P30+P31", DIGITAL_FLAG_F2));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopRegiterSendVsCapture("F2LoopRegSendVsCapt", 1024, "RegSend", "RegRef", "P32+P33+P34+P35+P36+P37+P38+P39", "DspCapt", "CaptRef", "P40+P41+P42+P43+P44+P45+P46+P47", DIGITAL_FLAG_F2));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopRegiterSendVsCapture("F2LoopRegSendVsCapt", 1024, "RegSend", "RegRef", "P64+P65+P66+P67+P68+P69+P70+P71", "DspCapt", "CaptRef", "P72+P73+P74+P75+P76+P77+P78+P79", DIGITAL_FLAG_F2));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParkLoopRegiterSendVsCapture("F2LoopRegSendVsCapt", 1024, "RegSend", "RegRef", "P80+P81+P82+P83+P84+P85+P86+P87", "DspCapt", "CaptRef", "P88+P89+P90+P91+P92+P93+P94+P95", DIGITAL_FLAG_F2));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("RegSend") && BoolS("DspCapt"))
        {
            if (VerboseLevel() >= 1)
                printf("\nRegister send and Dsp Capture in park loop. Various SendStart switch options.\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(RegisterSendWithSwitchOnStartOptions("F2LoopRegSendVsCapt", 1024, "RegSend", "RegRef", "P00+P01+P02+P03+P04+P05+P06+P07", "DspCapt", "CaptRef", "P08+P09+P10+P11+P12+P13+P14+P15", DIGITAL_FLAG_F2));
            }
            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(RegisterSendWithSwitchOnStartOptions("F2LoopRegSendVsCapt", 1024, "RegSend", "RegRef", "P16+P17+P18+P19+P20+P21+P22+P23", "DspCapt", "CaptRef", "P24+P25+P26+P27+P28+P29+P30+P31", DIGITAL_FLAG_F2));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(RegisterSendWithSwitchOnStartOptions("F2LoopRegSendVsCapt", 1024, "RegSend", "RegRef", "P32+P33+P34+P35+P36+P37+P38+P39", "DspCapt", "CaptRef", "P40+P41+P42+P43+P44+P45+P46+P47", DIGITAL_FLAG_F2));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(RegisterSendWithSwitchOnStartOptions("F2LoopRegSendVsCapt", 1024, "RegSend", "RegRef", "P64+P65+P66+P67+P68+P69+P70+P71", "DspCapt", "CaptRef", "P72+P73+P74+P75+P76+P77+P78+P79", DIGITAL_FLAG_F2));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(RegisterSendWithSwitchOnStartOptions("F2LoopRegSendVsCapt", 1024, "RegSend", "RegRef", "P80+P81+P82+P83+P84+P85+P86+P87", "DspCapt", "CaptRef", "P88+P89+P90+P91+P92+P93+P94+P95", DIGITAL_FLAG_F2));
            }
        }
    }

    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

////////////////////////////////////////////////////////////////////////////////
TEST(evX1_DualMux)
{
//    PinML pins("EvenPins");
    PinML pins("AllPins");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    ////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestDualMuxX1", "Mask2", "Levels2", "DualMuxX1");
    CHECK(setupObjects.Valid());

    ////////////////////////////////////////////////////////////////////////////
    if (BoolS("evX1_DualMux"))
    {
        printf("================================================================\n");
        printf("Mode: evX1, dual mux, pattern setup = DualMuxX1\n");

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("Functional"))
        {
            if (VerboseLevel() >= 1) printf("Simple functional test\n");
            Functional("Func", 24, pins);
        }

        ////////////////////////////////////////////////////////////////////////
        // Parallel Dsp Test vs Functional
        if (BoolS("DspSend"))
        {
            if (VerboseLevel() >= 1) printf("\nOne parallel dsp send vs functional\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional2("ParDspSendVsFunc2", "P08+P09+P10+P11+P12+P13+P14+P15", 132, "DspSend", "DspRef", "P00+P02+P04+P06"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P12+P13+P14+P15", 536, "DspSend", "DspRef", "P04+P06"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P08+P09+P10+P11+P12+P13+P14+P15", 536, "DspSend", "DspRef", "P00+P02+P04+P06"));
            }
            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P28+P29+P30+P31", 536, "DspSend", "DspRef", "P20+P22"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P24+P25+P26+P27+P28+P29+P30+P31", 536, "DspSend", "DspRef", "P16+P18+P20+P22"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P44+P45+P46+P47", 536, "DspSend", "DspRef", "P36+P38"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P40+P41+P42+P43+P44+P45+P46+P47", 536, "DspSend", "DspRef", "P32+P34+P36+P38"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P40+P41+P42+P43+P44+P45+P46+P47+P56+P57+P58+P59+P60+P61+P62+P63", 536, "DspSend", "DspRef", "P32+P34+P36+P38+P48+P50+P52+P54"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P76+P77+P78+P79", 536, "DspSend", "DspRef", "P68+P70"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P72+P73+P74+P75+P76+P77+P78+P79", 536, "DspSend", "DspRef", "P64+P66+P68+P70"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P92+P93+P94+P95", 536, "DspSend", "DspRef", "P84+P86"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P88+P89+P90+P91+P92+P93+P94+P95", 536, "DspSend", "DspRef", "P80+P82+P84+P86"));
            }
        }
        ////////////////////////////////////////////////////////////////////////
        // Parallel Reg Test vs Functional
        if (BoolS("RegSend"))
        {
            if (VerboseLevel() >= 1) printf("\nOne parallel register send vs functional\n");

            ////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P12+P13+P14+P15", 528, "RegSend", "RegRef", "P04+P05+P06+P07"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P08+P09+P10+P11+P12+P13+P14+P15", 528, "RegSend", "RegRef", "P00+P01+P02+P03+P04+P05+P06+P07"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P28+P29+P30+P31", 528, "RegSend", "RegRef", "P20+P21+P22+P23"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P24+P25+P26+P27+P28+P29+P30+P31", 528, "RegSend", "RegRef", "P16+P17+P18+P19+P20+P21+P22+P23"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                if (BoolS("NotIntegrated")) CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P36+P37+P38+P39", 528, "RegSend", "RegRef", "P44+P45+P46+P47"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P40+P41+P42+P43+P44+P45+P46+P47", 528, "RegSend", "RegRef", "P32+P33+P34+P35+P36+P37+P38+P39"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P40+P41+P42+P43+P44+P45+P46+P47+P56+P57+P58+P59+P60+P61+P62+P63", 528, "RegSend", "RegRef", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P76+P77+P78+P79", 528, "RegSend", "RegRef", "P68+P69+P70+P71"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P72+P73+P74+P75+P76+P77+P78+P79", 528, "RegSend", "RegRef", "P64+P65+P66+P67+P68+P69+P70+P71"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P92+P93+P94+P95", 528, "RegSend", "RegRef", "P84+P85+P86+P87"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P88+P89+P90+P91+P92+P93+P94+P95", 528, "RegSend", "RegRef", "P80+P81+P82+P83+P84+P85+P86+P87"));
            }
        }
        ////////////////////////////////////////////////////////////////////////
        // Parallel Dsp Captire Test vs Functional
        if (BoolS("DspCapt"))
        {
            if (VerboseLevel() >= 1) printf("\nOne parallel dsp capture vs functional\n");

            ////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P00+P01+P02+P03+P04+P05+P06+P07", 528, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P08+P10+P12+P14"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P20+P21+P22+P23", 528, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P28+P30"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P16+P17+P18+P19+P20+P21+P22+P23", 528, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P24+P26+P28+P30"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN) && BoolS("Failed"))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P36+P37+P38+P39", 528, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P44+P46"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P32+P33+P34+P35+P36+P37+P38+P39", 528, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P40+P42+P44+P46"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55", 528, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P40+P42+P44+P46+P56+P58+P60+P62"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P68+P69+P70+P71", 528, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P76+P78"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P64+P65+P66+P67+P68+P69+P70+P71", 528, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P72+P74+P76+P78"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P84+P85+P86+P87", 528, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P92+P94"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P80+P81+P82+P83+P84+P85+P86+P87", 528, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P88+P90+P92+P94"));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Serial Dsp Test vs Functional
        if (BoolS("DspSend"))
        {
            if (VerboseLevel() >= 1) printf("\nOne serial dsp send vs functional\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P12", 1140, "DspSend", "DspRef", 64, 32, WORD_LSB_FIRST, "P04"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P08", 1140, "DspSend", "DspRef", 64, 32, WORD_MSB_FIRST, "P00"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P28", 1140, "DspSend", "DspRef", 64, 32, WORD_LSB_FIRST, "P20"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P24", 1140, "DspSend", "DspRef", 64, 32, WORD_MSB_FIRST, "P16"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P44", 1140, "DspSend", "DspRef", 64, 32, WORD_LSB_FIRST, "P36"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P40", 1140, "DspSend", "DspRef", 64, 32, WORD_MSB_FIRST, "P32"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P76", 1140, "DspSend", "DspRef", 64, 32, WORD_LSB_FIRST, "P68"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P72", 1140, "DspSend", "DspRef", 64, 32, WORD_MSB_FIRST, "P64"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P92", 1140, "DspSend", "DspRef", 64, 32, WORD_LSB_FIRST, "P84"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P88", 1140, "DspSend", "DspRef", 64, 32, WORD_MSB_FIRST, "P80"));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Serial Capture Test vs Functional
        if (BoolS("DspCapt"))
        {
            if (VerboseLevel() >= 1) printf("\nOne serial dsp capture vs functional\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_LSB_FIRST, "P04", "P12"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_MSB_FIRST, "P00", "P08"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_LSB_FIRST, "P20", "P28"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_MSB_FIRST, "P16", "P24"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_LSB_FIRST, "P36", "P44"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_MSB_FIRST, "P32", "P40"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_LSB_FIRST, "P68", "P76"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_MSB_FIRST, "P64", "P72"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_LSB_FIRST, "P84", "P92"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 1040, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_MSB_FIRST, "P80", "P88"));
            }
        }

        ////////////////////////////////////////////////////////////////////
        if (BoolS("DspSend") && BoolS("DspCompare"))
        {
            if (VerboseLevel() >= 1) printf("\nOne wide parallel dsp send with drive and compare pins, involves  all pins in  instruments\n");

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("DspSendAndComp", 628, "DspSend", "DspRef", "P00+P02+P04+P06", "P08+P10+P12+P14"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("DspSendAndComp", 628, "DspSend", "DspRef", "P16+P18+P20+P22", "P24+P26+P28+P30"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("DspSendAndComp", 628, "DspSend", "DspRef", "P32+P34+P36+P38+P48+P50+P52+P54", "P40+P42+P44+P46+P56+P58+P60+P62"));
            }
            ////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("DspSendAndComp", 628, "DspSend", "DspRef", "P64+P66+P68+P70", "P72+P74+P76+P78"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("DspSendAndComp", 628, "DspSend", "DspRef", "P80+P82+P84+P86", "P88+P90+P92+P94"));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("RegSend") && BoolS("RegCompare"))
        {
            if (VerboseLevel() >= 1) printf("\nOne wide register send with drive and compare pins, involves  all pins in  instruments\n");

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("RegSendAndComp", 272, "RegSend", "RegRef", "P00+P02+P04+P06", "P08+P10+P12+P14"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("RegSendAndComp", 272, "RegSend", "RegRef", "P16+P18+P20+P22", "P24+P26+P28+P30"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("RegSendAndComp", 272, "RegSend", "RegRef", "P32+P34+P36+P38+P48+P50+P52+P54", "P40+P42+P44+P46+P56+P58+P60+P62"));
            }
            ////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("RegSendAndComp", 272, "RegSend", "RegRef", "P64+P66+P68+P70", "P72+P74+P76+P78"));
            }

            ////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendAndCompare("RegSendAndComp", 272, "RegSend", "RegRef", "P80+P82+P84+P86", "P88+P90+P92+P94"));
            }
        }
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

////////////////////////////////////////////////////////////////////////////////
TEST(evX2_NoMux)
{
    PinML pins("AllPins");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    ////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestNoMuxX2", "Mask2", "Levels2", "NoMuxX2");
    CHECK(setupObjects.Valid());

    ////////////////////////////////////////////////////////////////////////////
    if (BoolS("evX2_NoMux"))
    {
        printf("================================================================\n");
        printf("Mode: evX2, no mux,   pattern setup = NoMuxX2\n");

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("Functional"))
        {
            if (VerboseLevel() >= 1) printf("Simple functional test\n");
            Functional("Func", 24, pins);
        }

        ////////////////////////////////////////////////////////////////////////
        // Parallel dsp send vs functional
        if (BoolS("DspSend"))
        {
            if (VerboseLevel() >= 1) printf("\nOne parallel dsp send vs functional\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P12+P13+P14+P15", 600, "DspSend", "DspRef", "P04+P05+P06+P07"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P08+P09+P10+P11+P12+P13+P14+P15", 600, "DspSend", "DspRef", "P00+P01+P02+P03+P04+P05+P06+P07"));
                //                CHECK(ParallelSendVsFunctional2("ParDspSendVsFunc2", "P08+P09+P10+P11+P12+P13+P14+P15", 132, "DspSend", "DspRef", "P00+P01+P02+P03+P04+P05+P06+P07"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P28+P29+P30+P31", 600, "DspSend", "DspRef", "P20+P21+P22+P23"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P24+P25+P26+P27+P28+P29+P30+P31", 600, "DspSend", "DspRef", "P16+P17+P18+P19+P20+P21+P22+P23"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P44+P45+P46+P47", 600, "DspSend", "DspRef", "P36+P37+P38+P39"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P40+P41+P42+P43+P44+P45+P46+P47", 600, "DspSend", "DspRef", "P32+P33+P34+P35+P36+P37+P38+P39"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P40+P41+P42+P43+P44+P45+P46+P47+P56+P57+P58+P59+P60+P61+P62+P63", 600, "DspSend", "DspRef", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55"));
//                CHECK(ParallelSendVsFunctional2("ParDspSendVsFunc2", "P40+P41+P42+P43+P44+P45+P46+P47+P56+P57+P58+P59+P60+P61+P62+P63", 132, "DspSend", "DspRef", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P76+P77+P78+P79", 600, "DspSend", "DspRef", "P68+P69+P70+P71"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P72+P73+P74+P75+P76+P77+P78+P79", 600, "DspSend", "DspRef", "P64+P65+P66+P67+P68+P69+P70+P71"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P92+P93+P94+P95", 600, "DspSend", "DspRef", "P84+P85+P86+P87"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P88+P89+P90+P91+P92+P93+P94+P95", 600, "DspSend", "DspRef", "P80+P81+P82+P83+P84+P85+P86+P87"));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Parallel Reg Test vs Functional
        if (BoolS("RegSend"))
        {
            if (VerboseLevel() >= 1) printf("\nOne parallel register send vs functional\n");

            ////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P12+P13+P14+P15", 528, "RegSend", "RegRef", "P04+P05+P06+P07"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P08+P09+P10+P11+P12+P13+P14+P15", 528, "RegSend", "RegRef", "P00+P01+P02+P03+P04+P05+P06+P07"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P28+P29+P30+P31", 528, "RegSend", "RegRef", "P20+P21+P22+P23"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P24+P25+P26+P27+P28+P29+P30+P31", 528, "RegSend", "RegRef", "P16+P17+P18+P19+P20+P21+P22+P23"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P44+P45+P46+P47", 528, "RegSend", "RegRef", "P36+P37+P38+P39"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P40+P41+P42+P43+P44+P45+P46+P47", 528, "RegSend", "RegRef", "P32+P33+P34+P35+P36+P37+P38+P39"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P40+P41+P42+P43+P44+P45+P46+P47+P56+P57+P58+P59+P60+P61+P62+P63", 528, "RegSend", "RegRef", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P76+P77+P78+P79", 528, "RegSend", "RegRef", "P68+P69+P70+P71"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P72+P73+P74+P75+P76+P77+P78+P79", 528, "RegSend", "RegRef", "P64+P65+P66+P67+P68+P69+P70+P71"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P92+P93+P94+P95", 528, "RegSend", "RegRef", "P84+P85+P86+P87"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P88+P89+P90+P91+P92+P93+P94+P95", 528, "RegSend", "RegRef", "P80+P81+P82+P83+P84+P85+P86+P87"));
            }
        }

        ////////////////////////////////////////////////////////////////////
        // Parallel Dsp Capture vs Functional
        if (BoolS("DspCapt"))
        {
            if (VerboseLevel() >= 1) printf("\nOne parallel dsp capture vs functional\n");

            ////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
//                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P04+P06", 280 * 2, "DspCapt", "CaptRef", 256, 0, 256, "P12+P13+P14+P15"));
//                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P00+P02+P04+P06", 280 * 2, "DspCapt", "CaptRef", 256, 0, 256, "P08+P09+P10+P11+P12+P13+P14+P15"));

                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P04+P05+P06+P07", 1040, "DspCapt", "CaptRef", 256, 0, 256, "P12+P13+P14+P15"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P00+P01+P02+P03+P04+P05+P06+P07", 1040, "DspCapt", "CaptRef", 256, 0, 256, "P08+P09+P10+P11+P12+P13+P14+P15"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P20+P21+P22+P23", 1040, "DspCapt", "CaptRef", 256, 0, 256, "P28+P29+P30+P31"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P16+P17+P18+P19+P20+P21+P22+P23", 1040, "DspCapt", "CaptRef", 256, 0, 256, "P24+P25+P26+P27+P28+P29+P30+P31"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P36+P37+P38+P39", 1040, "DspCapt", "CaptRef", 256, 0, 256, "P44+P45+P46+P47"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P32+P33+P34+P35+P36+P37+P38+P39", 1040, "DspCapt", "CaptRef", 256, 0, 256, "P40+P41+P42+P43+P44+P45+P46+P47"));
                if (BoolS("Failed"))
                    CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55", 1040, "DspCapt", "CaptRef", 256, 0, 256, "P40+P41+P42+P43+P44+P45+P46+P47+P56+P57+P58+P59+P60+P61+P62+P63"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P68+P69+P70+P71", 1040, "DspCapt", "CaptRef", 256, 0, 256, "P76+P77+P78+P79"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P64+P65+P66+P67+P68+P69+P70+P71", 1040, "DspCapt", "CaptRef", 256, 0, 256, "P72+P73+P74+P75+P76+P77+P78+P79"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P84+P85+P86+P87", 1040, "DspCapt", "CaptRef", 256, 0, 256, "P92+P93+P94+P95"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P80+P81+P82+P83+P84+P85+P86+P87", 1040, "DspCapt", "CaptRef", 256, 0, 256, "P88+P89+P90+P91+P92+P93+P94+P95"));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Serial Dsp Send vs Functional
        if (BoolS("DspSend"))
        {
            if (VerboseLevel() >= 1) printf("\nOne serial dsp send vs functional\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P12", 1240, "DspSend", "DspRef", 32, 32, WORD_LSB_FIRST, "P04"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P08", 1240, "DspSend", "DspRef", 32, 32, WORD_MSB_FIRST, "P00"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P28", 1240, "DspSend", "DspRef", 32, 32, WORD_LSB_FIRST, "P20"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P24", 1240, "DspSend", "DspRef", 32, 32, WORD_MSB_FIRST, "P16"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P44", 1240, "DspSend", "DspRef", 32, 32, WORD_LSB_FIRST, "P36"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P40", 1240, "DspSend", "DspRef", 32, 32, WORD_MSB_FIRST, "P32"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P76", 1240, "DspSend", "DspRef", 32, 32, WORD_LSB_FIRST, "P68"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P72", 1240, "DspSend", "DspRef", 32, 32, WORD_MSB_FIRST, "P64"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P92", 1240, "DspSend", "DspRef", 32, 32, WORD_LSB_FIRST, "P84"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P88", 1240, "DspSend", "DspRef", 32, 32, WORD_MSB_FIRST, "P80"));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Serial Reg Send vs Functional
        if (BoolS("RegSend"))
        {
            if (VerboseLevel() >= 1) printf("\nOne serial register send vs functional\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P12", 1040, "RegSend", "RegRef", 32, 32, WORD_LSB_FIRST, "P04"));
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P08", 1040, "RegSend", "RegRef", 32, 32, WORD_MSB_FIRST, "P00"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P28", 1040, "RegSend", "RegRef", 32, 32, WORD_LSB_FIRST, "P20"));
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P24", 1040, "RegSend", "RegRef", 32, 32, WORD_MSB_FIRST, "P16"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P44", 1040, "RegSend", "RegRef", 32, 32, WORD_LSB_FIRST, "P36"));
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P40", 1040, "RegSend", "RegRef", 32, 32, WORD_MSB_FIRST, "P32"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P76", 1040, "RegSend", "RegRef", 32, 32, WORD_LSB_FIRST, "P68"));
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P72", 1040, "RegSend", "RegRef", 32, 32, WORD_MSB_FIRST, "P64"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P92", 1040, "RegSend", "RegRef", 32, 32, WORD_LSB_FIRST, "P84"));
                CHECK(SerialSendVsFunctional("SerRegSendVsFunc", "P88", 1040, "RegSend", "RegRef", 32, 32, WORD_MSB_FIRST, "P80"));
            }
        }
        ////////////////////////////////////////////////////////////////////////
        // Serial Capture vs Functional. Read with offset
        if (BoolS("DspCapt"))
        {
            if (VerboseLevel() >= 1) printf("\nOne serial dsp capture vs functional.\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_LSB_FIRST, "P05", "P13"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_MSB_FIRST, "P01", "P09"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_LSB_FIRST, "P19", "P27"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_MSB_FIRST, "P17", "P25"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_LSB_FIRST, "P37", "P45"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_MSB_FIRST, "P36", "P44"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_LSB_FIRST, "P69", "P77"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_MSB_FIRST, "P70", "P78"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_LSB_FIRST, "P87", "P95"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 32, 32, 32, WORD_MSB_FIRST, "P86", "P94"));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Serial Capture vs Functional
        if (BoolS("DspCapt"))
        {
            if (VerboseLevel() >= 1) printf("\nOne serial dsp capture vs functional. Read with offset and word count.\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 8, 8, 32, 32, WORD_LSB_FIRST, "P05", "P13"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 4, 16, 32, 32, WORD_MSB_FIRST, "P01", "P09"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 8, 16, 32, 32, WORD_LSB_FIRST, "P19", "P27"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 16, 4, 32, 32, WORD_MSB_FIRST, "P17", "P25"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 16, 32, 32, WORD_LSB_FIRST, "P37", "P45"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 16, 16, 32, 32, WORD_MSB_FIRST, "P36", "P44"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 24, 32, 32, WORD_LSB_FIRST, "P69", "P77"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 8, 24, 32, 32, WORD_MSB_FIRST, "P70", "P78"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 28, 32, 32, WORD_LSB_FIRST, "P87", "P95"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 4, 28, 32, 32, WORD_MSB_FIRST, "P86", "P94"));
            }
        }
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

////////////////////////////////////////////////////////////////////////////////
TEST(evX2_DualMux)
{
    PinML pins("AllPins");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    ////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestDualMuxX2", "Mask2", "Levels2", "DualMuxX2");
    CHECK(setupObjects.Valid());

    ////////////////////////////////////////////////////////////////////////////
    if (BoolS("evX2_DualMux"))
    {
        printf("================================================================\n");
        printf("Mode: evX2, dual mux,   pattern setup = DualMuxX2\n");

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("Functional"))
        {
            if (VerboseLevel() >= 1) printf("Simple functional test\n");
            Functional("Func", 24, pins);
        }

        ////////////////////////////////////////////////////////////////////////
        // Parallel Dsp Test vs Functional
        if (BoolS("DspSend"))
        {
            if (VerboseLevel() >= 1) printf("\nOne parallel dsp send vs functional\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                //CHECK(ParallelSendVsFunctional2("ParDspSendVsFunc2", "P08+P09+P10+P11+P12+P13+P14+P15", 132, "DspSend", "DspRef", "P00+P02+P04+P06"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P12+P13+P14+P15", 600, "DspSend", "DspRef", "P04+P06"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P08+P09+P10+P11+P12+P13+P14+P15", 600, "DspSend", "DspRef", "P00+P02+P04+P06"));
            }
            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P28+P29+P30+P31", 600, "DspSend", "DspRef", "P20+P22"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P24+P25+P26+P27+P28+P29+P30+P31", 600, "DspSend", "DspRef", "P16+P18+P20+P22"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P44+P45+P46+P47", 600, "DspSend", "DspRef", "P36+P38"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P40+P41+P42+P43+P44+P45+P46+P47", 600, "DspSend", "DspRef", "P32+P34+P36+P38"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P40+P41+P42+P43+P44+P45+P46+P47+P56+P57+P58+P59+P60+P61+P62+P63", 600, "DspSend", "DspRef", "P32+P34+P36+P38+P48+P50+P52+P54"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P76+P77+P78+P79", 600, "DspSend", "DspRef", "P68+P70"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P72+P73+P74+P75+P76+P77+P78+P79", 600, "DspSend", "DspRef", "P64+P66+P68+P70"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P92+P93+P94+P95", 600, "DspSend", "DspRef", "P84+P86"));
                CHECK(ParallelSendVsFunctional("ParDspSendVsFunc", "P88+P89+P90+P91+P92+P93+P94+P95", 600, "DspSend", "DspRef", "P80+P82+P84+P86"));
            }
        }
        ////////////////////////////////////////////////////////////////////////
        // Parallel Reg Test vs Functional
        if (BoolS("RegSend"))
        {
            if (VerboseLevel() >= 1) printf("\nOne parallel register send vs functional?\n");

            ////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P12+P13+P14+P15", 528, "RegSend", "RegRef", "P04+P05+P06+P07"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P08+P09+P10+P11+P12+P13+P14+P15", 528, "RegSend", "RegRef", "P00+P01+P02+P03+P04+P05+P06+P07"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P28+P29+P30+P31", 528, "RegSend", "RegRef", "P20+P21+P22+P23"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P24+P25+P26+P27+P28+P29+P30+P31", 528, "RegSend", "RegRef", "P16+P17+P18+P19+P20+P21+P22+P23"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                if (BoolS("NotIntegrated")) CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P36+P37+P38+P39", 528, "RegSend", "RegRef", "P44+P45+P46+P47"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P40+P41+P42+P43+P44+P45+P46+P47", 528, "RegSend", "RegRef", "P32+P33+P34+P35+P36+P37+P38+P39"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P40+P41+P42+P43+P44+P45+P46+P47+P56+P57+P58+P59+P60+P61+P62+P63", 528, "RegSend", "RegRef", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P76+P77+P78+P79", 528, "RegSend", "RegRef", "P68+P69+P70+P71"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P72+P73+P74+P75+P76+P77+P78+P79", 528, "RegSend", "RegRef", "P64+P65+P66+P67+P68+P69+P70+P71"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P92+P93+P94+P95", 528, "RegSend", "RegRef", "P84+P85+P86+P87"));
                CHECK(ParallelSendVsFunctional("ParRegSendVsFunc", "P88+P89+P90+P91+P92+P93+P94+P95", 528, "RegSend", "RegRef", "P80+P81+P82+P83+P84+P85+P86+P87"));
            }
        }
        ////////////////////////////////////////////////////////////////////////
        // Parallel Dsp Capture Test vs Functional
        if (BoolS("DspCapt"))
        {
            if (VerboseLevel() >= 1) printf("\nOne parallel dsp capture vs functional\n");

            ////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P00+P01+P02+P03+P04+P05+P06+P07", 1040, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P08+P10+P12+P14"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P20+P21+P22+P23", 1040, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P28+P30"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P16+P17+P18+P19+P20+P21+P22+P23", 1040, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P24+P26+P28+P30"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN) && BoolS("Failed"))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P36+P37+P38+P39", 1040, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P44+P46"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P32+P33+P34+P35+P36+P37+P38+P39", 1040, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P40+P42+P44+P46"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P32+P33+P34+P35+P36+P37+P38+P39+P48+P49+P50+P51+P52+P53+P54+P55", 1040, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P40+P42+P44+P46+P56+P58+P60+P62"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P68+P69+P70+P71", 1040, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P76+P78"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P64+P65+P66+P67+P68+P69+P70+P71", 1040, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P72+P74+P76+P78"));
            }

            ////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P84+P85+P86+P87", 1040, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P92+P94"));
                CHECK(ParallelCaptureVsFunctional("ParDspCaptVsFunc", "P80+P81+P82+P83+P84+P85+P86+P87", 1040, "DspCapt", "CaptRef", 256 * 2, 0, 256 * 2, "P88+P90+P92+P94"));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Serial Dsp Send vs Functional
        if (BoolS("DspSend"))
        {
            if (VerboseLevel() >= 1) printf("\nOne serial dsp send vs functional\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P12", 1240, "DspSend", "DspRef", 64, 32, WORD_LSB_FIRST, "P04"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P08", 1240, "DspSend", "DspRef", 64, 32, WORD_MSB_FIRST, "P00"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P28", 1240, "DspSend", "DspRef", 64, 32, WORD_LSB_FIRST, "P20"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P24", 1240, "DspSend", "DspRef", 64, 32, WORD_MSB_FIRST, "P16"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P44", 1240, "DspSend", "DspRef", 64, 32, WORD_LSB_FIRST, "P36"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P40", 1240, "DspSend", "DspRef", 64, 32, WORD_MSB_FIRST, "P32"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P76", 1240, "DspSend", "DspRef", 64, 32, WORD_LSB_FIRST, "P68"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P72", 1240, "DspSend", "DspRef", 64, 32, WORD_MSB_FIRST, "P64"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P92", 1240, "DspSend", "DspRef", 64, 32, WORD_LSB_FIRST, "P84"));
                CHECK(SerialSendVsFunctional("SerDspSendVsFunc", "P88", 1240, "DspSend", "DspRef", 64, 32, WORD_MSB_FIRST, "P80"));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Serial Capture Test vs Functional
        if (BoolS("DspCapt"))
        {
            if (VerboseLevel() >= 1) printf("\nOne serial dsp capture vs functional\n");

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX1") && PinML("FX1Pins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_LSB_FIRST, "P04", "P12"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_MSB_FIRST, "P00", "P08"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins16").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_LSB_FIRST, "P20", "P28"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_MSB_FIRST, "P16", "P24"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FX2") && PinML("FX2Pins32").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_LSB_FIRST, "P36", "P44"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_MSB_FIRST, "P32", "P40"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHV") && PinML("FXHVPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_LSB_FIRST, "P68", "P76"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_MSB_FIRST, "P64", "P72"));
            }

            ////////////////////////////////////////////////////////////////////
            if (BoolS("FXHS") && PinML("FXHSPins").GetBasicTypes().AllNotEqual(PINTYPE_NULL_PIN))
            {
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_LSB_FIRST, "P84", "P92"));
                CHECK(SerialCaptureVsFunctional("SerDspCaptVsFunc", 2064, "DspCapt", "CaptRef", 0, 64, 64, 32, WORD_MSB_FIRST, "P80", "P88"));
            }
        }
        ////////////////////////////////////////////////////////////////////////
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}


////////////////////////////////////////////////////////////////////////////
static void LoadParallelSend( StringS sendName, StringS sendRef, PinML sendPins)
{

    UnsignedS maxWords = 16;

    ////////////////////////////////////////////////////////////////////////
    UnsignedM1D sendData(maxWords, 0);

    ////////////////////////////////////////////////////////////////////////////
    DIGITAL.ClearAllSends();
    DIGITAL.ClearAllCaptures();
    DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, "Group1", sendData.GetSize());
    DIGITAL.LoadSend(sendName, sendData);
}


////////////////////////////////////////////////////////////////////////////////
//  Test for SPR179893.  This spr had a crash when the number of pids execeded
//  64K and then a new sequenceTable pid was created. This test creates the same
//  case by created 65000 dsp send patterns, then executing a functional pattern
//  that has not be run before. This causes a new SequenceTable to be created
//  with a pid > 64K which caused the crash (EV_ASSERT) to happen.
////////////////////////////////////////////////////////////////////////////////

TEST(SequenceTablePid)
{

    if (!isSim())
        return;

    PinML pins1("");
    PinML pins("AllPins");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    printf("================================================================\n");
    printf("SequenceTable Pid test, Mode: evX1, no mux,  pattern setup = NoMuxX1\n");

    ////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestNoMuxX1", "Mask2", "Levels2", "NoMuxX1");
    CHECK(setupObjects.Valid());

    // load 64K DspSend Patterns to cause the number of pids to be over 64K
    
    for (int sendIndex = 0; sendIndex < 65536; sendIndex++) {
        char sendName[32];
        sprintf(sendName, "DspSend%d", sendIndex);
        LoadParallelSend(sendName, "DspRef", "P00");
    }
    
    Functional("Func2", 24, pins);

    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}



TEST(Integration)
{
    PinML pins1("");
    PinML pins("AllPins");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    ////////////////////////////////////////////////////////////////////////
    if (BoolS("Integration"))
    {
        printf("================================================================\n");
        printf("Integration Mode: evX1, no mux,  pattern setup = NoMuxX1\n");

        ////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("TestNoMuxX1", "Mask2", "Levels2", "NoMuxX1");
        CHECK(setupObjects.Valid());

        if (BoolS("Functional"))
        {
            if (VerboseLevel() >= 1) printf("Simple functional test\n");
            Functional("Func", 24, pins);
        }

    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(CleanUp)
{
    printf("================================================================\n");
}
#endif

/////////////////////////////// Done ///////////////////////////////////////////

