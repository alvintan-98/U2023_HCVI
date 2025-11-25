//-----------------------------------------------------------------------------
// MPTMiscTestLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests the miscellaneous  functionality of the Tornado MP driver.
// The test requires a loopback board with finger cards.
//-----------------------------------------------------------------------------

#include <RunTimeData.hxx>

// Unison includes
#include <dev/UTLDigitalSupport.h>

#define  UNIT_TEST 
#include "MP_PatternLV.h"

#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"

#define  DUMP_VLD 0

class MP_PatternLV;
using namespace std;

#include <unit_test/LtxUtso.h>

const unsigned int MAX_MP_20_BIT_COUNT = 0x000fffff + 2;

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace  {
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    // return true is on simulator
    bool isSim() {
        static bool isSim = dvrMgr->isSimulator();
        return isSim;
    }
    unsigned int VecLoadAddr = 0;

    bool IsHUT()
    {
        static bool hut(UTL::SYS.GetProgramFileName().Length() != 0);
        return hut;
    }

    void Breakpoint (const char* BPName)
    {
        if (RunTime.BreakpointActive(BPName)) {
            StringS UserStr = "At Breakpoint: ";
            UserStr += BPName;
            RunTime.Breakpoint(BPName, UserStr);
        }
    }
} // namespace

class modData_t 
{
public:
    const char * label;
    unsigned int expectedCycles( );
    unsigned int vecOffset;
    unsigned int loopCycles;
    unsigned int initCycles;
    unsigned int initCount;
    unsigned int reqCount;
    unsigned int opCode;
    unsigned int operand;
    int dataRatio;
};

bool packetRcvd = false;
const unsigned int opRPT     = 0x02000000;
const unsigned int opRPTI    = 0x01000000;
const unsigned int opLOOP1   = 0x0c000000;
const unsigned int opLOOP1E  = 0x0d000000;
const unsigned int opLOOP2   = 0x0e000000;
const unsigned int opLOOP2E  = 0x0f000000;

//****************************************
const unsigned int noMicroInstCount = 224;  
const unsigned int rptCycles = 1;            // num of sequencer cycles / repeat

/**** Rpt Modify Test ****/
const unsigned int numRepeatTests = 6;
const unsigned int rptCount = 1234589;       // non modified seq count 
//const unsigned int rpt1Offset = 8;           // vector where modified RPT is located
const unsigned int rpt1Offset = 1;           // DR8 vector location where RPT is modified

/**** RptI Modify Test ****/
const unsigned int numRepeatITests = 4;
const unsigned int patRptICount = 2000013;    // no modified seq. count
//const unsigned int rpt2Offset = 88;           // vector where modified RPTI is located
const unsigned int rpt2Offset = 11;           // DR8 vector where modified RPTI is located

/**** Modify Repeat Fail Test **/
const unsigned int numFailRepeatTests = 6;
const unsigned int rptFailCount = 25; 
//const unsigned int rptFailOffset = 32;        // vector where fails is and modify takes place
const unsigned int rptFailOffset = 4;        // DR8 vector where fails is and modify takes place
unsigned int expectRptFailCount[7] = {20, 20, 10, 30, 10101011, 10, 20};

/**** Small Loop Modify Test **/
const unsigned int numSmallModLoopTests = 5;
const unsigned int patSmallCount = 45;        // non modified seq count
const unsigned int loopSmallLen = 3;              // loop count * sequencer instructions 
const unsigned int loopSmallEnd = 15 - 1;        // DR8 vector where loop end is modified
const unsigned int loopSmallOffset = 13;         // DR8 vector where modified LOOP is located
//const unsigned int loopSmallEnd = 120 - 8;
//const unsigned int loopSmallOffset = 104;         // vector where modified LOOP is located

/**** Large Loop Modify Test **/
const unsigned int numLargeModLoopTests = 5;
const unsigned int patLargeCount = 3145773;   // non modified seq count
//const unsigned int loopLargeOffset = 32;      // vector where modified LOOP is located
//const unsigned int loopLargeEnd = 40;        // vector for loop end
const unsigned int loopLargeOffset = 4;      // DR8 vector where modified LOOP is located
const unsigned int loopLargeEnd = 5;        // DR8 vector for loop end
const unsigned int loopLargeLen = 3;          // loop count * sequencer instructions 

/**** Modify Loop Fail Test **/
const unsigned int numFailLoopTests = 3;      // 
const unsigned int loopFailCount = 15;        // total sequencer count prior to modification
//const unsigned int loopFailOffset = 32;       // vector where loop starts
//const unsigned int loopFailEnd = 40;          // vector where loop ends
const unsigned int loopFailOffset = 4;       // DR8 vector where loop starts
const unsigned int loopFailEnd = 5;           // DR8 vector where loop ends
const unsigned int loopFailLen = 3;           // loop count * sequencer instructions 
unsigned int expectLoopFailCount[4] = {24, 32, 40, 24};

/**** Conditional Loop Modify Test **/
const unsigned int numCondModLoopTests = 5;
// const unsigned int patCLoopCount = 21;        // non modified seq count for resetflag(f1)
const unsigned int patCLoopCount = 53;        // non modified seq count for setflag(f1)
//const unsigned int condLoopOffset = 16;        // vector where modified LOOP begin is located
//const unsigned int condLoopEnd = 32;           // vector end loop location to be modified
const unsigned int condLoopOffset = 2;       // DR8 vector where modified LOOP begin is located
const unsigned int condLoopEnd = 4;          // DR8 end vector location
const unsigned int condLoopLen = 8;           // loop count * sequencer instructions 


// in this table the initCycles should be the original pattern sequencer count
//                   loopCycles is the initial sequencer count of the loop
//                   initCount is the initial count for the repeat/loop
//                   reqCount is the new loop/repeat count
//                   opCode is the new op code (0 == unchanged)
//                   operand is the new expected operand
// the initial values are used to compute the change in cycle count

const char * label;
unsigned int vecOffset;
unsigned int loopCycles;
unsigned int initCycles;
unsigned int initCount;
unsigned int reqCount;
unsigned int opCode;
unsigned int operand;
int dataRatio;

struct modData_t vldRptMods[] = {
    { "ModifyRptPat.Repeat", rpt1Offset, rptCycles, rptCount, 10, 10, 0, 10-2 },          // RPT 10 --> RPT 10
    { "ModifyRptPat.Repeat", rpt1Offset, rptCycles, rptCount, 10, 30, 0, 30-2 },          // RPT 10 --> RPT 30
    { "ModifyRptPat.Repeat", rpt1Offset, rptCycles, rptCount, 10, 1048577, 0, 1048575 },  // RPT 30 --> RPT 1048577
    { "ModifyRptPat.Repeat", rpt1Offset, rptCycles, rptCount, 10, 2000000, opRPTI, 1 },   // RPT 1048577 --> RPTI 2000000 
    { "ModifyRptPat.Repeat", rpt1Offset, rptCycles, rptCount, 10, 1234567, 0, 1},         // RPTI 2000000 --> RPTI 1234567 
    { "ModifyRptPat.Repeat", rpt1Offset, rptCycles, rptCount, 10, 10, opRPT, 10-2 }       // RPTI 1234567 --> RPT 10  
};

struct modData_t vldRptIMods[] = {
    { "ModifyRptIPat.RepeatI", rpt2Offset, rptCycles, patRptICount, 2000000ul, 2000000ul, 0, 0 }, // RPTI --> RPTI no change  
    { "ModifyRptIPat.RepeatI", rpt2Offset, rptCycles, patRptICount, 2000000ul, 2147487ul, 0, 0 }, // RPTI --> RPTI global index 0
    { "ModifyRptIPat.RepeatI", rpt2Offset, rptCycles, patRptICount, 2000000ul, 360, opRPT, 358 },  // RPTI --> RPT   
    { "ModifyRptIPat.RepeatI", rpt2Offset, rptCycles, patRptICount, 2000000ul, 2000000ul, opRPTI, 0 } // RPTI --> RPTI no change  
};

struct modData_t vldSmallLoopMods[] = {
    { "ModifySmallLoopPat.Loop3", loopSmallOffset, loopSmallLen, patSmallCount, 10, 10, 0, 10-2 }, // Loop3 st - no modify - stays the same
    { "ModifySmallLoopPat.Loop3", loopSmallEnd,    loopSmallLen, patSmallCount, 10, 10, 0, 0 },   // Loop3 end

    { "ModifySmallLoopPat.Loop3", loopSmallOffset, loopSmallLen, patSmallCount, 10, 9, 0, 9-2 },  // Loop3 st  -> change loop 3 count
    { "ModifySmallLoopPat.Loop3", loopSmallEnd,    loopSmallLen, patSmallCount, 10, 9, 0, 0 },    // Loop3 end

    { "ModifySmallLoopPat.Loop3", loopSmallOffset, loopSmallLen, patSmallCount, 10, 8, 0, 8-2 },  // Loop3 st  -> change loop 3 count
    { "ModifySmallLoopPat.Loop3", loopSmallEnd,    loopSmallLen, patSmallCount, 10, 8, 0, 0 },    // Loop3 end

    { "ModifySmallLoopPat.Loop3", loopSmallOffset, loopSmallLen, patSmallCount, 10, 7, 0, 7-2 },  // Loop3 st  -> change loop 3 count
    { "ModifySmallLoopPat.Loop3", loopSmallEnd,    loopSmallLen, patSmallCount, 10, 7, 0, 0 },    // Loop3 end

    { "ModifySmallLoopPat.Loop3", loopSmallOffset, loopSmallLen, patSmallCount, 10, 10, 0, 10-2 },  // Loop3 st  -> change loop 3 count
    { "ModifySmallLoopPat.Loop3", loopSmallEnd,    loopSmallLen, patSmallCount, 10, 10, 0, 0 }    // Loop3 end
};

struct modData_t vldLargeLoopMods[] = {
    { "ModifyLargeLoopPat.LargeL", loopLargeOffset, loopLargeLen, patLargeCount, 1048586, 1048586, 0, 8 },  // Loop st
    { "ModifyLargeLoopPat.LargeL", loopLargeEnd,    loopLargeLen, patLargeCount, 1048586, 1048586, 0, 1 },  // Loop end

    { "ModifyLargeLoopPat.LargeL", loopLargeOffset, loopLargeLen, patLargeCount, 1048586, 1048596, 0, 18 },  // Loop st
    { "ModifyLargeLoopPat.LargeL", loopLargeEnd,    loopLargeLen, patLargeCount, 1048586, 1048596, 0, 1 },  // Loop end

    { "ModifyLargeLoopPat.LargeL", loopLargeOffset, loopLargeLen, patLargeCount, 1048586, 1555555, 0, 50697 },  // Loop st
    { "ModifyLargeLoopPat.LargeL", loopLargeEnd,    loopLargeLen, patLargeCount, 1048586, 1555555, 0, 1 },  // Loop end

    { "ModifyLargeLoopPat.LargeL", loopLargeOffset, loopLargeLen, patLargeCount, 1048586, 20104875, 0, 3327659 }, // Loop st
    { "ModifyLargeLoopPat.LargeL", loopLargeEnd,    loopLargeLen, patLargeCount, 1048586, 20104875, 0, 19 },  // Loop end

    { "ModifyLargeLoopPat.LargeL", loopLargeOffset, loopLargeLen, patLargeCount, 1048586, 1048586, 0, 8}, // Loop st
    { "ModifyLargeLoopPat.LargeL", loopLargeEnd,    loopLargeLen, patLargeCount, 1048586, 1048586, 0, 1 }  // Loop end
};

struct modData_t vldCLoopMods[] = {
    { "ModifyCondLoopPat.CLoopA", condLoopOffset, condLoopLen, patCLoopCount, 5, 5, 0, 5-2}, // Loop st
    { "ModifyCondLoopPat.CLoopA", condLoopEnd,   condLoopLen, patCLoopCount, 5, 5, 0, 0 },  // Loop end

    { "ModifyCondLoopPat.CLoopA", condLoopOffset, condLoopLen, patCLoopCount, 5, 10, 0, 10-2}, // Loop st
    { "ModifyCondLoopPat.CLoopA", condLoopEnd,   condLoopLen, patCLoopCount, 5, 10, 0, 0 },  // Loop end

    { "ModifyCondLoopPat.CLoopA", condLoopOffset, condLoopLen, patCLoopCount, 5, 1048577, 0, 1048575}, // Loop st
    { "ModifyCondLoopPat.CLoopA", condLoopEnd,   condLoopLen, patCLoopCount, 5, 1048577, 0, 0 },  // Loop end

    { "ModifyCondLoopPat.CLoopA", condLoopOffset, condLoopLen, patCLoopCount, 5, 1058555, 0, 58555 }, // Loop st
    { "ModifyCondLoopPat.CLoopA", condLoopEnd,   condLoopLen, patCLoopCount, 5, 20, 0, 1},  // Loop end

    { "ModifyCondLoopPat.CLoopA", condLoopOffset, condLoopLen, patCLoopCount, 5, 5, 0, 5-2}, // Loop st
    { "ModifyCondLoopPat.CLoopA", condLoopEnd,   condLoopLen, patCLoopCount, 5, 5, 0, 0}  // Loop end
};

struct modData_t failRptMods[] = {
    { "ModifyRptFailPat.FailTag", rptFailOffset, rptCycles, rptFailCount, 20, 20, 0, 20-2 },          // RPT --> RPT
    { "ModifyRptFailPat.FailTag", rptFailOffset, rptCycles, rptFailCount, 20, 10, 0, 10-2 },          // RPT --> RPT
    { "ModifyRptFailPat.FailTag", rptFailOffset, rptCycles, rptFailCount, 20, 30, 0, 30-2 },          // RPT --> RPT
    { "ModifyRptFailPat.FailTag", rptFailOffset, rptCycles, rptFailCount, 20, 10101011, opRPTI, 1 },  // RPTI --> RPTI
    { "ModifyRptFailPat.FailTag", rptFailOffset, rptCycles, rptFailCount, 20, 10, opRPT, 10-2 },      // RPTI --> RPT
    { "ModifyRptFailPat.FailTag", rptFailOffset, rptCycles, rptFailCount, 20, 20, 0, 20-2 }           // RPT --> RPT
};

struct modData_t failLoopMods[] = {
    { "ModifyLoopFailPat.FailTag", loopFailOffset, loopFailLen, loopFailCount, 3, 4, 0, 4-2 }, // Loop st
    { "ModifyLoopFailPat.FailTag", loopFailEnd, loopFailLen, loopFailCount, 3, 4, 0, 0   }, // Loop st

    { "ModifyLoopFailPat.FailTag", loopFailOffset, loopFailLen, loopFailCount, 3, 5, 0, 5-2 }, // Loop st
    { "ModifyLoopFailPat.FailTag", loopFailEnd, loopFailLen, loopFailCount, 3, 5, 0, 0 }, // Loop st

    { "ModifyLoopFailPat.FailTag", loopFailOffset, loopFailLen, loopFailCount, 3, 3, 0, 3-2 }, // Loop st
    { "ModifyLoopFailPat.FailTag", loopFailEnd, loopFailLen, loopFailCount, 3, 3, 0, 0 }  // Loop st
};

modData_t *modDataPtr;
bool vldOpcodeError = false;
bool vldOperandError = false;
bool vldVecOffsetError = false;
bool vldFramingError = false;
int  numRep = 1;
int  numItter = 1;
unsigned int modData_t::expectedCycles( )
{
    return initCycles + ( reqCount - initCount ) * loopCycles;
}

// Passing in a patternName.label so strip the pattern name
// out of the combination and get the translated patternlv 
// out of it all to get the start address.
const unsigned int getLoadAddress( const StringS& Name, int &dataRatio )
{
    StringS pat_name;
    IntS name_length = Name.Length();
    if (name_length > 0) {
        IntS delimiter_position = Name.Find(".");
        if (delimiter_position > 0) {
            pat_name = Name.Substring(0, delimiter_position);
        }
        else {
            pat_name = Name;
        }
    } 

    UTL::Pattern pat(pat_name);
    int id = pat.GetIdentifier();
    UTLPatternSupport utlpat(id);
    if (!utlpat.Valid()) {
        char buff[1024];
        sprintf(buff, "Could not find pattern %s", (const char *) Name);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
        return 0;
    }
    UTLDigitalSliceIter dsIter = utlpat.GetDigitalSliceIter();
    dsIter.Begin();
    UTLDigitalSlice digSlice = *dsIter;
    dataRatio = digSlice.GetDataRatio();
    unsigned int digTypeId = UTLPatternSupport::GetDigitalTypeId("MP");
    UTLPatternType patType(MP_PAT, digTypeId, dataRatio);
       
    UTLInstrPatVarSupport translv = utlpat.GetTranslatedPatternVar(digSlice , patType);
    if (!translv.Valid()) {
        char buff[1024];
        sprintf(buff, "Could not get the UTLInstrPatVarSupport object for pattern %s", (const char *) Name);
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, buff);
        return 0;
    }
    MP_PatternLV *MPLV = MP_PatternLVManager::Instance() -> GetPatternLV(translv.GetID());
    if (MPLV == NULL) {
        char buff[1024];
        sprintf(buff, "Could not get the MP_PatternLV for translated pattern id=%d", translv.GetID());
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, buff);
        return 0;
    }
    unsigned int startAddr = (MPLV->GetParallelPhysicalAddress()/84) * 32;
    return startAddr;
}


void vldCallback( unsigned int * vldStream, unsigned int len )
{
    // only interested in MODI packets at this time
    if ( ( *vldStream & 0xf0000000 ) == 0x90000000 ) 
        {
            // get # of modifications
            int numMods = (*vldStream & 0x000003fff) + 1;
            numItter = numRep * numMods;
#if DUMP_VLD
            cout << "Vld MODI packet" << endl;
            cout << std::hex << std::showbase << *vldStream << endl;
#endif
            for (int ii = 0; ii < numMods; ++ii) 
                {
                    unsigned int vecAddr = *(++vldStream);
                    unsigned int mask = *(++vldStream);
                    unsigned int change = *(++vldStream);
                    unsigned int opcode = (change & 0x1f000000) & mask;
                    unsigned int operand = (change & 0x0fffff) & mask;
#if DUMP_VLD
                    cout << vecAddr << endl;
                    cout << mask << endl;
                    cout << change << endl;
#endif
                    int dataRatio = modDataPtr->dataRatio;
                    if ( ((modDataPtr->vecOffset * dataRatio) + VecLoadAddr ) != vecAddr )
                        {
                            std::cout << std::showbase << std::hex << "expected vecOffset ( " 
                                      << (VecLoadAddr + ((modDataPtr->vecOffset)*dataRatio)) 
                                      << " ) != vecAddr( " << vecAddr << " )" << endl;  
                            vldVecOffsetError = true;

                        }
                    if( modDataPtr->opCode != opcode )
                        {
                            std::cout << std::showbase << std::hex << "expected opCode ( " 
                                      << modDataPtr->opCode << " ) != opcode ( " << opcode << " )" << endl;
                            vldOpcodeError = true;
                        }
                    if (modDataPtr->reqCount <= MAX_MP_20_BIT_COUNT) { 
                        // Don't bother to check the RPTI table index at this point.
                        if( modDataPtr->operand != operand )
                            {
                                std::cout << std::showbase << std::hex << "expected operand ( " << modDataPtr->operand 
                                          << " ) !=  operand ( " << operand << " )" << endl;
                                vldOperandError = true;
                            }
                    }
                    ++modDataPtr;
                    if(numMods >1 && numItter > 1)// gets set for the first mod only - need it for all subsequent mods too.
                    {
                        //if (numMods > 1 ) {   // gets set for the first mod only - need it for all subsequent mods too.
                        modDataPtr->dataRatio = dataRatio;

                    }
                    numItter--;
                }
#if DUMP_VLD
            cout << *(vldStream+1) << endl;
            cout << *(vldStream+2) << endl; // CRC
            cout << "End Vld MODI packet" << endl;
#endif
            if( (*(++vldStream) & 0xf0000000) != 0xe0000000 )  // verify the end marker
                {
                    std::cout << "end marker error ( " << std::showbase << std::hex << *vldStream << " )" << endl;
                    vldFramingError = true;
                }
            packetRcvd = true;
        }
    else if ( ( *vldStream & 0xf0000000 ) == 0x80000000 ) 
        {
            std::cout << "Invalid packet type 0x8" << std::endl;
            vldFramingError = true;
            packetRcvd = true;
        }
}

unsigned int getSequencerCount(const PinML& pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    LTXC::Core::Resource myRsrcs;
    myRsrcs = ipins.GetFilteredTesterBusResource();
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    const int regAddr = LTXC::PHX_MP1::SEG1::PAT::FCC_TSTCB;
    unsigned int val = reg.read(regAddr);
    return val;
}

//------------------------------------------------------------------------------
//  Tests start here.
//------------------------------------------------------------------------------

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

//-----------------------------------------------------------------------------------
// Test the default status values
//-----------------------------------------------------------------------------------
TEST(MPMiscTestMisc)
{
    if(IsHUT())
        return;
    numRep = 1;
    // run on tester and simulator
    FloatS DefaultInvalidFloat = 8589934592.0; // default value 2**33 per syntax document
    IntS DefaultInvalidInt =  2147483630;
    FloatS DefaultTimeout = 600.0;
    FloatS tempFloat;
    IntS tempInt;
    static bool bFirstTime = true;

    // Enable the calls to MP_PatMemHwAccess::setOpcodeOperand() in MP_PatternLV::LoadSlice() 
    // and MP_PatternLV::UpdateRepeatCount() in SimMode.
    // The TXR_DIR_DAT "memory depth" key tag field is set to 16K, to limit the SW simulator memory allocation.
    // This means that the unit test must limit pattern memory size to 16k or less when running in simulation
    // otherwise pattern memory and/or segment order tables will be corrupted.
    // This should only be required for methods that call DIGITAL.ModifyRepeatCounter in simulation.
    //
    MP_PatternLV::SetOpcodeOperand(true);

    cout << "*******************************" << endl;
    cout << "Start of TEST(MPTMiscTestMisc) " << endl;
    cout << "*******************************" << endl;

    cout << "Testing Get/SetInvalidFloatValue()" << endl;

    if( bFirstTime ) {
        tempFloat = DIGITAL.GetInvalidFloatValue();
        CHECK( tempFloat == DefaultInvalidFloat );
        if(tempFloat != DefaultInvalidFloat )
            cout << "    GetInvalidFloatValue() default should be: " << DefaultInvalidFloat << "  read back value was: " << tempFloat << endl;
    }

    DIGITAL.SetInvalidFloatValue( -1.234 );
    tempFloat = DIGITAL.GetInvalidFloatValue();
    CHECK( -1.234 ==  tempFloat );
    if( -1.234 !=  tempFloat )
        cout << "    SetInvalidFloatValue to: -1.234 " <<  "  read back value was: " << tempFloat << endl;

    DIGITAL.SetInvalidFloatValue( 1.234 );
    tempFloat = DIGITAL.GetInvalidFloatValue();
    CHECK( 1.234 ==  tempFloat );
    if( 1.234 !=  tempFloat )
        cout << "    SetInvalidFloatValue to: 1.234 " <<  "  read back value was: " << tempFloat << endl;

    cout << "Testing Get/SetInvalidIntgerValue()" << endl;

    if( bFirstTime ) 
        {
            tempInt = DIGITAL.GetInvalidIntegerValue();
            CHECK( tempInt == DefaultInvalidInt );
            if(tempInt != DefaultInvalidInt )
                cout << "    GetInvalidIntegerValue() default should be: " << DefaultInvalidInt << "  read back value was: " << tempInt << endl;
        }
    
    DIGITAL.SetInvalidIntegerValue( -1234 );
    tempInt = DIGITAL.GetInvalidIntegerValue();
    CHECK( -1234 ==  tempInt );
    if( -1234 !=  tempInt )
        cout << "    SetInvalidIntegerValue to: -1234 " <<  "  read back value was: " << tempInt << endl;

    DIGITAL.SetInvalidIntegerValue( 1234 );
    tempInt = DIGITAL.GetInvalidIntegerValue();
    CHECK( 1234 ==  tempInt );
    if( 1234 !=  tempInt )
        cout << "    SetInvalidIntegerValue to: 1234 " <<  "  read back value was: " << tempInt << endl;

    cout << "Testing Get/SetTimeout()" << endl;

    if( bFirstTime ) 
        {
            tempFloat = DIGITAL.GetTimeout();
            CHECK( tempFloat == DefaultTimeout);
            if( tempFloat != DefaultTimeout)
                cout << "    Default Timeout  value should be:  " <<  DefaultTimeout << "  read back value was: " << tempFloat << endl;
        }

    DIGITAL.SetTimeout(1.234);
    tempFloat = DIGITAL.GetTimeout();
    CHECK( tempFloat == 1.234);
    if( tempFloat != 1.234)
        cout << "   Set Timeout  value to: 1.234 " <<  "  read back value was: " << tempFloat << endl;

    DIGITAL.SetTimeout(601.0);
    tempFloat = DIGITAL.GetTimeout();
    CHECK( tempFloat == 1.234);
    if( tempFloat != 1.234)
        cout << "    SetTimeout to invalid value of 601, should readback previous value of: 1.234 " <<  "  read back value was: " << tempFloat << endl;

    DIGITAL.SetTimeout(-1.0);
    tempFloat = DIGITAL.GetTimeout();
    CHECK( tempFloat == 1.234);
    if( tempFloat != 1.234)
        cout << "    SetTimeout to invalid value of -1.0, should readback previous value of: 1.234 " <<  "  read back value was: " << tempFloat << endl;

    bFirstTime = false;
    cout << endl << "MPT Misc tests complete"  << endl << endl;
}

//-----------------------------------------------------------------------------------
//   Basic test with no micro instructions.
//-----------------------------------------------------------------------------------
TEST(MPMiscTestBurst)
{
    std::cout << "\n******************************" << std::endl;
    std::cout << "Start of TEST(MPMiscTestBurst)" << std::endl;
    std::cout << "******************************" << std::endl;
    numRep = 1;
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
    CHECK(setupObjects.Valid());

    PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;
    DIGITAL.SetTimeout(10.0);  // set timeout
    DIGITAL.SetCompareMode (allPins, DIGITAL_CMP_MODE_MASK);
    DIGITAL.SetCompareMode ("P1D4+P1D5+P1D6+P1D7+P1D8", DIGITAL_CMP_MODE_PATTERN);

    //-----------------------------------------------------------------------------------------------------------------
    unsigned int expectedSequencerCount;
    unsigned int sequencerCount;

    cout << "----------------------------------------------" << endl;
    cout << " Running original patterns w/o microinstructions (expected to pass )" << endl;
    cout << "----------------------------------------------" << endl;
        
    resultsM = DIGITAL.TestPattern(StringS("NoMicroInstrBurst"), true, TM_PASS);
    DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultsM == TM_PASS);
    if (resultsM != TM_PASS) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "Site " << *siteItr << " Pass/Fail status = " 
                 << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) 
                 << ".  Expected = TM_PASS" << endl;
        }
    }
    Breakpoint("AfterBurstExecute");

    expectedSequencerCount = noMicroInstCount;
    sequencerCount = getSequencerCount(allPins);
    if (isSim())
        sequencerCount = expectedSequencerCount;
    CHECK(sequencerCount == expectedSequencerCount);
    if (sequencerCount != expectedSequencerCount) {
        cout << "Normal burst (TestPattern) sequencer count = ";
        cout << std::noshowbase << std::dec << sequencerCount << "(" << std::showbase << std::hex << sequencerCount << ")";
        cout << ".  Expected = " << std::noshowbase << std::dec << expectedSequencerCount;
        cout << "(" << std::showbase << std::hex << expectedSequencerCount << ")" << endl;
    }
}

//-----------------------------------------------------------------------------------
//  Test the modification of repeat values with both non indirect and indirect values.
//-----------------------------------------------------------------------------------
TEST(MPMiscTestModRpt)
{
    if(IsHUT() && isSim())
        return;

    MP_PatternLV::testPortRegisterVldCallback( &vldCallback );
    vldOpcodeError = false;
    vldOperandError = false;
    vldVecOffsetError = false;
    vldFramingError = false;

    std::cout << "\n*******************************" << std::endl;
    std::cout << "Start of TEST(MPMiscTestModRpt)" << std::endl;
    std::cout << "*******************************" << std::endl;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
    CHECK(setupObjects.Valid());

    DIGITAL.SetTimeout(10);
    PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;
    DIGITAL.SetTimeout(600.0);  // set max timeout
    DIGITAL.SetCompareMode (allPins, DIGITAL_CMP_MODE_MASK);
    DIGITAL.SetCompareMode ("P1D4+P1D5+P1D6+P1D7+P1D8", DIGITAL_CMP_MODE_PATTERN);

    //-----------------------------------------------------------------------------------------------------------------
    // Test ModifyRepeatCounter
    //-----------------------------------------------------------------------------------------------------------------
    modDataPtr = &vldRptMods[0];
    unsigned int expectedSequencerCount;
    unsigned int sequencerCount;

    cout << "----------------------------------------------" << endl;
    cout << " Running original patterns (expected to pass )" << endl;
    cout << "----------------------------------------------" << endl;
        
    resultsM = DIGITAL.TestPattern(StringS("ThreadPassingRptNoModify"), true, TM_PASS);
    DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
           
    CHECK(resultsM == TM_PASS);
    if (resultsM != TM_PASS) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "Site " << *siteItr << " Pass/Fail status = " 
                 << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) 
                 << ".  Expected = TM_PASS" << endl;
        }
    }

    if (! isSim()) {
        expectedSequencerCount = rptCount;
        cout << "Expected sequencer counter = " << std::dec << expectedSequencerCount << endl;
        sequencerCount = getSequencerCount(allPins);
        CHECK(sequencerCount == expectedSequencerCount);
        if (sequencerCount != expectedSequencerCount) {
            cout << "Normal burst (TestPattern) sequencer count = ";
            cout << std::noshowbase << std::dec << sequencerCount << "(" << std::showbase << std::hex << sequencerCount << ")";
            cout << ".  Expected = " << std::noshowbase << std::dec << expectedSequencerCount;
            cout << "(" << std::showbase << std::hex << expectedSequencerCount << ")" << endl;
        }
    }

    Breakpoint("AfterRptNoModify");

    // Now modify the pattern.

    unsigned int lastCount = modDataPtr-> initCount; 
    const char * lastLbl = modDataPtr->label;
    for (int jj = 0; jj < numRepeatTests; ++jj) 
        {
            numRep = numRepeatTests -jj;
            packetRcvd = false;

            if ( lastLbl != modDataPtr->label ) {
                lastLbl = modDataPtr->label;
                lastCount = modDataPtr->initCount;
            }
            //-----------------------------------------------------------------------------------------------------------------
            cout << "----------------------------------------------" << endl;
            cout << "  Modifying RPT Counter from ";
            cout << std::noshowbase << std::dec << lastCount << " (" << std::showbase <<std::hex << lastCount << ")";
            cout << " to " << std::noshowbase << std::dec << modDataPtr->reqCount << " (" << std::showbase << std::hex << modDataPtr->reqCount << ")" << endl;
            cout << "@" << modDataPtr->label << endl;
            cout << "----------------------------------------------" << endl;
            lastCount = modDataPtr->reqCount;
            UnsignedM value = modDataPtr->reqCount;
            expectedSequencerCount = modDataPtr->expectedCycles();

            VecLoadAddr = getLoadAddress(modDataPtr->label, modDataPtr->dataRatio);            
            DIGITAL.ModifyRepeatCounter(modDataPtr->label, value); 
            Breakpoint("AfterRepeatModify");
            if ( ! isSim() ) 
                {
                    resultsM = DIGITAL.TestPattern(StringS("ThreadPassingRptModify"), true, TM_PASS);
                    DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            
                    CHECK(resultsM == TM_PASS);
                    if (resultsM != TM_PASS) 
                        {
                            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
                                {
                                    cout << "Site " << *siteItr << " Pass/Fail status = " 
                                         << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) 
                                         << ".  Expected = TM_PASS" << endl;
                                }
                        }
                    sequencerCount = getSequencerCount(allPins);
                    cout << "Mod[" << std::dec << jj << "] expected sequencer counter = " << std::dec << expectedSequencerCount << endl;
                    CHECK(sequencerCount == expectedSequencerCount);
                    if (sequencerCount != expectedSequencerCount) 
                        {
                            cout << "Modified burst (TestPattern) sequencer count = ";
                            cout << std::noshowbase << std::dec << sequencerCount << "(" << std::showbase << std::hex << sequencerCount << ")";
                            cout << ".  Expected = " << std::noshowbase << std::dec << expectedSequencerCount;
                            cout << "(" << std::showbase << std::hex << expectedSequencerCount << ")" << endl;
                            cout << ".  Expected = " << expectedSequencerCount << endl;
                        }
                    Breakpoint("AfterModifyRepeatTestPattern");
                }
            int timeout = clock();
            while (packetRcvd == false) 
                {
                    if ( (clock() - timeout) > 10 ) 
                        {
                            cout << "No vld packet" << std::endl;
                            ++modDataPtr;
                            break;
                        }
                }

        }

    CHECK( vldOpcodeError != true );
    CHECK( vldOperandError != true );  // requires indirect data support
    CHECK( vldVecOffsetError != true );
    CHECK( vldFramingError != true );
    MP_PatternLV::testPortRegisterVldCallback( 0 );  // unregister vld callback
}

//-------------------------------------------------------------------------------------
//  Test the modification of a repeat indirect value with other repeat indirect values.
//-------------------------------------------------------------------------------------
TEST(MPMiscTestModRptIndirect)
{
    if(IsHUT() && isSim())
        return;

    MP_PatternLV::testPortRegisterVldCallback( &vldCallback );
    vldOpcodeError = false;
    vldOperandError = false;
    vldVecOffsetError = false;
    vldFramingError = false;

    std::cout << "\n***************************************" << std::endl;
    std::cout << "Start of TEST(MPMiscTestModRptIndirect)" << std::endl;
    std::cout << "***************************************" << std::endl;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
    CHECK(setupObjects.Valid());

    DIGITAL.SetTimeout(10);
    PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;
    DIGITAL.SetTimeout(600.0);  // set max timeout
    DIGITAL.SetCompareMode (allPins, DIGITAL_CMP_MODE_MASK);
    DIGITAL.SetCompareMode ("P1D4+P1D5+P1D6+P1D7+P1D8", DIGITAL_CMP_MODE_PATTERN);

    //-----------------------------------------------------------------------------------------------------------------
    // Test ModifyRepeatCounter
    //-----------------------------------------------------------------------------------------------------------------
    modDataPtr = &vldRptIMods[0];
    unsigned int expectedSequencerCount;
    unsigned int sequencerCount;

    cout << "----------------------------------------------" << endl;
    cout << " Running original patterns (expected to pass )" << endl;
    cout << "----------------------------------------------" << endl;
        
    resultsM = DIGITAL.TestPattern(StringS("ThreadPassingRptINoModify"), true, TM_PASS);
    DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
           
    CHECK(resultsM == TM_PASS);
    if (resultsM != TM_PASS) 
        {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
                {
                    cout << "Site " << *siteItr << " Pass/Fail status = " 
                         << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) 
                         << ".  Expected = TM_PASS" << endl;
                }
        }
    if (! isSim()) 
        {
            expectedSequencerCount = patRptICount;
            cout << "Expected sequencer counter = " << std::dec << expectedSequencerCount << endl;
            sequencerCount = getSequencerCount(allPins);
            CHECK(sequencerCount == expectedSequencerCount);
            if (sequencerCount != expectedSequencerCount) 
                {
                    cout << "Normal burst (TestPattern) sequencer count = ";
                    cout << std::noshowbase << std::dec << sequencerCount << "(" << std::showbase << std::hex << sequencerCount << ")";
                    cout << ".  Expected = " << std::noshowbase << std::dec << expectedSequencerCount;
                    cout << "(" << std::showbase << std::hex << expectedSequencerCount << ")" << endl;
                }
        }
    Breakpoint("AfterRptINoModify");

    // Now modify the pattern.

    unsigned int lastCount = modDataPtr-> initCount; 
    const char * lastLbl = modDataPtr->label;
    for (int jj = 0; jj < numRepeatITests; ++jj) 
        {
            packetRcvd = false;
            numRep = numRepeatITests - jj;
            if ( lastLbl != modDataPtr->label ) {
                lastLbl = modDataPtr->label;
                lastCount = modDataPtr->initCount;
            }
            //-----------------------------------------------------------------------------------------------------------------
            cout << "----------------------------------------------" << endl;
            cout << "  Modifying RPT Indirect Counter from ";
            cout << std::noshowbase << std::dec << lastCount << " (" << std::showbase <<std::hex << lastCount << ")";
            cout << " to " << std::noshowbase << std::dec << modDataPtr->reqCount << " (" << std::showbase << std::hex << modDataPtr->reqCount << ")" << endl;
            cout << "@" << modDataPtr->label << endl;
            cout << "----------------------------------------------" << endl;
            lastCount = modDataPtr->reqCount;
            UnsignedM value = modDataPtr->reqCount;
            expectedSequencerCount = modDataPtr->expectedCycles();

            VecLoadAddr = getLoadAddress(modDataPtr->label, modDataPtr->dataRatio);            
            DIGITAL.ModifyRepeatCounter(modDataPtr->label, value); 
            Breakpoint("AfterRepeatIModify");
            if ( ! isSim() ) 
                {
                    resultsM = DIGITAL.TestPattern(StringS("ThreadPassingRptIModify"), true, TM_PASS);
                    DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            
                    CHECK(resultsM == TM_PASS);
                    if (resultsM != TM_PASS) 
                        {
                            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
                                {
                                    cout << "Site " << *siteItr << " Pass/Fail status = " 
                                         << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) 
                                         << ".  Expected = TM_PASS" << endl;
                                }
                        }
                    cout << "Mod[" << std::dec << jj << "]  Expected sequencer counter = " << std::dec << expectedSequencerCount << endl;
                    sequencerCount = getSequencerCount(allPins);
                    CHECK(sequencerCount == expectedSequencerCount);
                    if (sequencerCount != expectedSequencerCount) 
                        {
                            cout << "Modified burst (TestPattern) sequencer count = ";
                            cout << std::noshowbase << std::dec << sequencerCount << "(" << std::showbase << std::hex << sequencerCount << ")";
                            cout << ".  Expected = " << std::noshowbase << std::dec << expectedSequencerCount;
                            cout << "(" << std::showbase << std::hex << expectedSequencerCount << ")" << endl;
                            cout << ".  Expected = " << expectedSequencerCount << endl;
                        }
                    Breakpoint("AfterModifyRepeatITestPattern");
                }
            int timeout = clock();
            while (packetRcvd == false) 
                {
                    if ( (clock() - timeout) > 10 ) 
                        {
                            cout << "No vld packet" << std::endl;
                            ++modDataPtr;
                            break;
                        }
                }

        }

    CHECK( vldOpcodeError != true );
    CHECK( vldOperandError != true );  // requires indirect data support
    CHECK( vldVecOffsetError != true );
    CHECK( vldFramingError != true );
    MP_PatternLV::testPortRegisterVldCallback( 0 );  // unregister vld callback
}


//-----------------------------------------------------------------------------------
//  Test the modification of small loop counters , i.e. < 2^20.
//-----------------------------------------------------------------------------------
TEST(MPMiscTestModSmallLoop)
{

    MP_PatternLV::testPortRegisterVldCallback( &vldCallback );
    vldOpcodeError = false;
    vldOperandError = false;
    vldVecOffsetError = false;
    vldFramingError = false;

    std::cout << "\n*************************************" << std::endl;
    std::cout << "Start of TEST(MPMiscTestModSmallLoop)" << std::endl;
    std::cout << "*************************************" << std::endl;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;
        DIGITAL.SetTimeout(600.0);  // set max timeout
        DIGITAL.SetCompareMode (allPins, DIGITAL_CMP_MODE_MASK);
        DIGITAL.SetCompareMode ("P1D4+P1D5+P1D6+P1D7+P1D8", DIGITAL_CMP_MODE_PATTERN);

        unsigned int expectedSequencerCount;
        unsigned int sequencerCount;

        cout << "----------------------------------------------" << endl;
        cout << " Running original patterns (expected to pass )" << endl;
        cout << "----------------------------------------------" << endl;
        
        resultsM = DIGITAL.TestPattern(StringS("ThreadPassingSmallLoopNoModify"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) 
            {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
                    {
                        cout << "Site " << *siteItr << " Pass/Fail status = " 
                             << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) 
                             << ".  Expected = TM_PASS" << endl;
                    }
            }
        if (! isSim()) 
            {
                expectedSequencerCount = patSmallCount;
                cout << "Expected sequencer count = " << std::dec << expectedSequencerCount << endl;
                sequencerCount = getSequencerCount(allPins);
                CHECK(sequencerCount == expectedSequencerCount);
                if (sequencerCount != expectedSequencerCount) 
                    {
                        cout << "Normal burst (TestPattern) sequencer count = ";
                        cout << std::noshowbase << std::dec << sequencerCount << "(" << std::showbase << std::hex << sequencerCount << ")";
                        cout << ".  Expected = " << std::noshowbase << std::dec << expectedSequencerCount;
                        cout << "(" << std::showbase << std::hex << expectedSequencerCount << ")" << endl;
                    }
            }
        Breakpoint("AfterSmallLoopNoModify");

        // now do loop counter
        modDataPtr = &vldSmallLoopMods[0];
        unsigned int lastCount = modDataPtr->initCount;
        const char * lastLbl = modDataPtr->label;

        // Now modify the pattern
        for (int jj = 0; jj < numSmallModLoopTests; ++jj) 
            {
        	numRep = numSmallModLoopTests - jj;
                packetRcvd = false;
                //-----------------------------------------------------------------------------------------------------------------
                if ( lastLbl != modDataPtr->label ) {
                    lastLbl = modDataPtr->label;
                    lastCount = modDataPtr->initCount;
                }
                cout << "----------------------------------------------" << endl;
                cout << "  Modifying Loop Counter from ";
                cout << std::noshowbase << std::dec << lastCount << " (" << std::showbase <<std::hex << lastCount << ")";
                cout << " to " << std::noshowbase << std::dec << modDataPtr->reqCount << " (" << std::showbase << std::hex << modDataPtr->reqCount << ")" << endl;
                cout << "@" << modDataPtr->label << endl;
                cout << "----------------------------------------------" << endl;

                VecLoadAddr = getLoadAddress(modDataPtr->label, modDataPtr->dataRatio);            
                lastCount = modDataPtr->reqCount;
                UnsignedM value = modDataPtr->reqCount;
                expectedSequencerCount = modDataPtr->expectedCycles();

                DIGITAL.ModifyLoopCounter(modDataPtr->label, value); 

                if ( ! isSim() ) 
                    {
                        resultsM = DIGITAL.TestPattern(StringS("ThreadPassingSmallLoopModify"), true, TM_PASS);
                        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            
                        CHECK(resultsM == TM_PASS);
                        if (resultsM != TM_PASS) 
                            {
                                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
                                    {
                                        cout << "Site " << *siteItr << " Pass/Fail status = " 
                                             << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) 
                                             << ".  Expected = TM_PASS" << endl;
                                    }
                            }
                        sequencerCount = getSequencerCount(allPins);
                        cout << "Mod[" << std::dec << jj << "]  Expected sequencer count = " << std::dec << expectedSequencerCount << endl;
                        CHECK(sequencerCount == expectedSequencerCount);
                        if (sequencerCount != expectedSequencerCount) 
                            {
                                cout << "Modified burst (TestPattern) sequencer count = ";
                                cout << std::noshowbase << std::dec << sequencerCount << "(" << std::showbase << std::hex << sequencerCount << ")";
                                cout << ".  Expected = " << std::noshowbase << std::dec << expectedSequencerCount;
                                cout << "(" <<  std::showbase << std::hex << expectedSequencerCount << ")" << endl;
                            }
                        Breakpoint("AfterSmallLoopModify" );
                    }
                int timeout = clock();
                while (packetRcvd == false) 
                    {
                        if ( (clock() - timeout) > 10 ) 
                            {
                                cout << "No vld packet" << std::endl;
                                ++modDataPtr;
                                break;
                            }
                    }
            }
    }
    CHECK( vldOpcodeError != true );
    CHECK( vldOperandError != true );  // requires indirect data support
    CHECK( vldVecOffsetError != true );
    CHECK( vldFramingError != true );
    MP_PatternLV::testPortRegisterVldCallback( 0 );  // unregister vld callback
}

//-----------------------------------------------------------------------------------
//  Loop counters greater then 2^20 are split across loop begin and loop end.
//  Test the modification of these large loop counters.
//-----------------------------------------------------------------------------------
TEST(MPMiscTestModLargeLoop)
{
    MP_PatternLV::testPortRegisterVldCallback( &vldCallback );
    vldOpcodeError = false;
    vldOperandError = false;
    vldVecOffsetError = false;
    vldFramingError = false;

    std::cout << "\n*************************************" << std::endl;
    std::cout << "Start of TEST(MPMiscTestModLargeLoop)" << std::endl;
    std::cout << "*************************************" << std::endl;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
    CHECK(setupObjects.Valid());

    DIGITAL.SetTimeout(10);
    PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;
    DIGITAL.SetTimeout(600.0);  // set max timeout
    DIGITAL.SetCompareMode (allPins, DIGITAL_CMP_MODE_MASK);
    DIGITAL.SetCompareMode ("P1D4+P1D5+P1D6+P1D7+P1D8", DIGITAL_CMP_MODE_PATTERN);

    unsigned int expectedSequencerCount;
    unsigned int sequencerCount;


    cout << "----------------------------------------------" << endl;
    cout << " Running original patterns (expected to pass )" << endl;
    cout << "----------------------------------------------" << endl;
        
    resultsM = DIGITAL.TestPattern(StringS("ThreadPassingLargeLoopNoModify"), true, TM_PASS);
    DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    Breakpoint("AfterThreadPassingLargeLoopNoModify");
           
    CHECK(resultsM == TM_PASS);
    if (resultsM != TM_PASS) 
        {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
                {
                    cout << "Site " << *siteItr << " Pass/Fail status = " 
                         << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) 
                         << ".  Expected = TM_PASS" << endl;
                }
        }
    if (! isSim()) 
        {
            expectedSequencerCount = patLargeCount;
            cout << "Expected sequencer count = " << std::dec << expectedSequencerCount << endl;
            sequencerCount = getSequencerCount(allPins);
            CHECK(sequencerCount == expectedSequencerCount);
            if (sequencerCount != expectedSequencerCount) 
                {
                    cout << "Normal burst (TestPattern) sequencer count = ";
                    cout << std::noshowbase << std::dec << sequencerCount << "(" << std::showbase << std::hex << sequencerCount << ")";
                    cout << ".  Expected = " << std::noshowbase << std::dec << expectedSequencerCount;
                    cout << "(" << std::showbase << std::hex << expectedSequencerCount << ")" << endl;
                }
            Breakpoint("AfterLargeLoopNoModify");
        }

    // now do loop counter

    modDataPtr = &vldLargeLoopMods[0];
    unsigned int lastCount = modDataPtr->initCount;
    const char * lastLbl = modDataPtr->label;

    for (int jj = 0; jj < numLargeModLoopTests; ++jj) 
        {
            numRep = numLargeModLoopTests-jj;
            packetRcvd = false;
            //-----------------------------------------------------------------------------------------------------------------
            if ( lastLbl != modDataPtr->label ) {
                lastLbl = modDataPtr->label;
                lastCount = modDataPtr->initCount;
            }
            cout << "----------------------------------------------" << endl;
            cout << "  Modifying Loop Counter from ";
            cout << std::noshowbase << std::dec << lastCount << " (" << std::showbase <<std::hex << lastCount << ")";
            cout << " to " << std::noshowbase << std::dec << modDataPtr->reqCount << " (" << std::showbase << std::hex << modDataPtr->reqCount << ")" << endl;
            cout << "@" << modDataPtr->label << endl;
            cout << "----------------------------------------------" << endl;

            VecLoadAddr = getLoadAddress(modDataPtr->label, modDataPtr->dataRatio);            
            lastCount = modDataPtr->reqCount;
            UnsignedM value = modDataPtr->reqCount;
            expectedSequencerCount = modDataPtr->expectedCycles();
                   
            DIGITAL.ModifyLoopCounter(modDataPtr->label, value); 

            if ( ! isSim() ) 
                {
                    resultsM = DIGITAL.TestPattern(StringS("ThreadPassingLargeLoopModify"), true, TM_PASS);
                    DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            
                    CHECK(resultsM == TM_PASS);
                    if (resultsM != TM_PASS) 
                        {
                            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
                                {
                                    cout << "Site " << *siteItr << " Pass/Fail status = " 
                                         << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) 
                                         << ".  Expected = TM_PASS" << endl;
                                }
                        }
                    sequencerCount = getSequencerCount(allPins);
                    CHECK(sequencerCount == expectedSequencerCount);
                    cout << "Expected sequencer count = " << std::dec << expectedSequencerCount << endl;
                    if (sequencerCount != expectedSequencerCount) 
                        {
                            cout << "Modified burst (TestPattern) sequencer count = ";
                            cout << std::noshowbase << std::dec << sequencerCount << "(" << std::showbase << std::hex << sequencerCount << ")";
                            cout << ".  Expected = " << std::noshowbase << std::dec << expectedSequencerCount;
                            cout << "(" <<  std::showbase << std::hex << expectedSequencerCount << ")" << endl;
                        }
                    Breakpoint("AfterLargeLoopModify" );
                }
            int timeout = clock();
            while (packetRcvd == false) 
                {
                    if ( (clock() - timeout) > 10 ) 
                        {
                            cout << "No vld packet" << std::endl;
                            ++modDataPtr;
                            break;
                        }
                }
        }

    CHECK( vldOpcodeError != true );
    CHECK( vldOperandError != true );  // requires indirect data support
    CHECK( vldVecOffsetError != true );
    CHECK( vldFramingError != true );
    MP_PatternLV::testPortRegisterVldCallback( 0 );  // unregister vld callback
}

//--------------------------------------------------------
//  Test the modification of the conditional loop counter.
//--------------------------------------------------------
TEST(MPMiscTestModCondLoop)
{
    MP_PatternLV::testPortRegisterVldCallback( &vldCallback );
    vldOpcodeError = false;
    vldOperandError = false;
    vldVecOffsetError = false;
    vldFramingError = false;

    std::cout << "\n************************************" << std::endl;
    std::cout << "Start of TEST(MPMiscTestModCondLoop)" << std::endl;
    std::cout << "************************************" << std::endl;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
    CHECK(setupObjects.Valid());
    PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;
    DIGITAL.SetTimeout(600.0);  // set max timeout
    DIGITAL.SetCompareMode (allPins, DIGITAL_CMP_MODE_MASK);
    DIGITAL.SetCompareMode ("P1D4+P1D5+P1D6+P1D7+P1D8", DIGITAL_CMP_MODE_PATTERN);

    unsigned int expectedSequencerCount;
    unsigned int sequencerCount;

    cout << "----------------------------------------------" << endl;
    cout << " Running original patterns (expected to pass )" << endl;
    cout << "----------------------------------------------" << endl;
        
    resultsM = DIGITAL.TestPattern(StringS("ThreadPassingCondLoopNoModify"), true, TM_PASS);
    DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
           
    CHECK(resultsM == TM_PASS);
    if (resultsM != TM_PASS) 
        {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
                {
                    cout << "Site " << *siteItr << " Pass/Fail status = " 
                         << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) 
                         << ".  Expected = TM_PASS" << endl;
                }
        }
    if (! isSim()) 
        {
            expectedSequencerCount = patCLoopCount;
            cout << "Expected sequencer count = " << std::dec << expectedSequencerCount << endl;
            sequencerCount = getSequencerCount(allPins);
            CHECK(sequencerCount == expectedSequencerCount);
            if (sequencerCount != expectedSequencerCount) 
                {
                    cout << "Normal burst (TestPattern) sequencer count = ";
                    cout << std::noshowbase << std::dec << sequencerCount << "(" << std::showbase << std::hex << sequencerCount << ")";
                    cout << ".  Expected = " << std::noshowbase << std::dec << expectedSequencerCount;
                    cout << "(" << std::showbase << std::hex << expectedSequencerCount << ")" << endl;
                }
            Breakpoint("AfterCondLoopNoModify");
        }

    // now do loop counter
    modDataPtr = &vldCLoopMods[0];
    unsigned int lastCount = modDataPtr->initCount;
    const char * lastLbl = modDataPtr->label;

    // Now modify the pattern
    for (int jj = 0; jj < numCondModLoopTests; ++jj) 
        {
            numRep = numCondModLoopTests-jj;
            packetRcvd = false;
            //-----------------------------------------------------------------------------------------------------------------
            if ( lastLbl != modDataPtr->label ) {
                lastLbl = modDataPtr->label;
                lastCount = modDataPtr->initCount;
            }
            cout << "----------------------------------------------" << endl;
            cout << "  Modifying Conditional Loop Counter from ";
            cout << std::noshowbase << std::dec << lastCount << " (" << std::showbase <<std::hex << lastCount << ")";
            cout << " to " << std::noshowbase << std::dec << modDataPtr->reqCount << " (" << std::showbase << std::hex << modDataPtr->reqCount << ")" << endl;
            cout << "@" << modDataPtr->label << endl;
            cout << "----------------------------------------------" << endl;

            VecLoadAddr = getLoadAddress(modDataPtr->label, modDataPtr->dataRatio);            
            lastCount = modDataPtr->reqCount;
            UnsignedM value = modDataPtr->reqCount;
            // expectedSequencerCount = patCLoopCount;  this is true if we use the RESETFLAG(F1)
            expectedSequencerCount = modDataPtr->expectedCycles();  // only use this when SETFLAG(F1) is in the pattern.
                   
            DIGITAL.ModifyLoopCounter(modDataPtr->label, value); 

            if ( ! isSim() ) 
                {
                    resultsM = DIGITAL.TestPattern(StringS("ThreadPassingCondLoopModify"), true, TM_PASS);
                    DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            
                    CHECK(resultsM == TM_PASS);
                    if (resultsM != TM_PASS) 
                        {
                            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
                                {
                                    cout << "Site " << *siteItr << " Pass/Fail status = " 
                                         << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) 
                                         << ".  Expected = TM_PASS" << endl;
                                }
                        }
                    sequencerCount = getSequencerCount(allPins);
                    cout << "Mod[" << std::dec << jj << "]  Expected sequencer count = " << std::dec << expectedSequencerCount << endl;
                    CHECK(sequencerCount == expectedSequencerCount);
                    if (sequencerCount != expectedSequencerCount) 
                        {
                            cout << "Modified burst (TestPattern) sequencer count = ";
                            cout << std::noshowbase << std::dec << sequencerCount << "(" << std::showbase << std::hex << sequencerCount << ")";
                            cout << ".  Expected = " << std::noshowbase << std::dec << expectedSequencerCount;
                            cout << "(" <<  std::showbase << std::hex << expectedSequencerCount << ")" << endl;
                        }
                    Breakpoint("AfterCondLoopModify" );
                }
            int timeout = clock();
            while (packetRcvd == false) 
                {
                    if ( (clock() - timeout) > 10 ) 
                        {
                            cout << "No vld packet" << std::endl;
                            ++modDataPtr;
                            break;
                        }
                }
        }

    CHECK( vldOpcodeError != true );
    CHECK( vldOperandError != true );  // requires indirect data support
    CHECK( vldVecOffsetError != true );
    CHECK( vldFramingError != true );
    MP_PatternLV::testPortRegisterVldCallback( 0 );  // unregister vld callback
}


//-----------------------------------------------------------------------------------
//    Test the modification of the repeat value on a vector containing known fails.
//-----------------------------------------------------------------------------------
TEST(MPMiscTestModRptFail)
{
    if ( isSim() ) 
        return;

    MP_PatternLV::testPortRegisterVldCallback( &vldCallback );
    vldOpcodeError = false;
    vldOperandError = false;
    vldVecOffsetError = false;
    vldFramingError = false;

    std::cout << "\n***********************************" << std::endl;
    std::cout << "Start of TEST(MPMiscTestModRptFail)" << std::endl;
    std::cout << "***********************************" << std::endl;
    PinML pins("P1D6");

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
    CHECK(setupObjects.Valid());
    DIGITAL.SetTimeout(10);
    PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;
    DIGITAL.SetTimeout(600.0);  // set max timeout
    DIGITAL.SetCompareMode (allPins, DIGITAL_CMP_MODE_MASK);
    DIGITAL.SetCompareMode ("P1D4+P1D5+P1D6+P1D7+P1D8", DIGITAL_CMP_MODE_PATTERN);

    unsigned int expectedSequencerCount;
    unsigned int sequencerCount;

    //---------------------------------------------
    // Test ModifyRepeatCounter for Failing Thread
    //---------------------------------------------
         
    cout << "----------------------------------------------" << endl;
    cout << " Running failing patterns (expected to fail ) " << endl;
    cout << "----------------------------------------------" << endl;
         
    bool enableDlog = true;
    const int maxFails = 100;
    resultsM = DIGITAL.TestPattern(StringS("ThreadFailingRptModify"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
    DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

    UnsignedM1D pinFailCount(pins.GetNumPins(), 0);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
        {
            DIGITAL.ReadCounter(pins, DIGITAL_FAIL_COUNTER, pinFailCount, 0);
            CHECK_EQUAL(expectRptFailCount[0], pinFailCount[*siteItr][0]);
        }  
  
    CHECK(resultsM != TM_PASS);
    if (resultsM == TM_PASS) 
        {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
                {
                    cout << "Site " << *siteItr << " Pass/Fail status = " 
                         << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) 
                         << ".  Expected = TM_PASS" << endl;
                }
        }

    // expectedSequencerCount = failRptMods[0].expectedCycles();
    expectedSequencerCount = rptFailCount;
    sequencerCount = getSequencerCount(allPins);
    CHECK(sequencerCount == expectedSequencerCount);
    if (sequencerCount != expectedSequencerCount) 
        {
            cout << "Normal burst (TestPattern) sequencer count = ";
            cout << std::noshowbase << std::dec << sequencerCount << "(" << std::showbase << std::hex << sequencerCount << ")";
            cout << ".  Expected = " << std::noshowbase << std::dec << expectedSequencerCount;
            cout << "(" << std::showbase << std::hex << expectedSequencerCount << ")" << endl;
        }
    Breakpoint("AfterFailingRptCount");


    modDataPtr = &failRptMods[0];
    unsigned int lastCount = modDataPtr->initCount;

    for (int jj = 0; jj < numFailRepeatTests; ++jj) 
        {
            numRep = numFailRepeatTests-jj;
            modDataPtr = &failRptMods[jj];
            cout << "----------------------------------------------" << endl;
            cout << "  Modify Failing RPT Counter from ";
            cout << std::noshowbase << std::dec << lastCount << " (" << std::showbase <<std::hex << lastCount << ")";
            cout << " to " << std::noshowbase << std::dec << modDataPtr->reqCount << " (" << std::showbase << std::hex << modDataPtr->reqCount << ")" << endl;
            cout << "----------------------------------------------" << endl;
            VecLoadAddr = getLoadAddress(modDataPtr->label, modDataPtr->dataRatio);            
            lastCount = modDataPtr->reqCount;
            UnsignedM value = modDataPtr->reqCount;
            expectedSequencerCount = modDataPtr->expectedCycles();
                         
            DIGITAL.ModifyRepeatCounter(modDataPtr->label, value); 

            resultsM = DIGITAL.TestPattern(StringS("ThreadFailingRptModify"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
            DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
            UnsignedM1D pinModFailCount(pins.GetNumPins(), 0);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
                {
                    DIGITAL.ReadCounter(pins, DIGITAL_FAIL_COUNTER, pinModFailCount, 0);
                    CHECK_EQUAL(expectRptFailCount[jj+1], pinModFailCount[*siteItr][0]);
                    if (pinModFailCount[*siteItr][0] != expectRptFailCount[jj+1]) {
                        cout << "      actual fail count " << pinModFailCount[*siteItr][0] << ", Expected = " << expectRptFailCount[jj] << std::endl;
                    }
                }  
            
            CHECK(resultsM != TM_PASS);
            if (resultsM == TM_PASS) 
                {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
                        {
                            cout << "Site " << *siteItr << " Pass/Fail status = " 
                                 << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) 
                                 << ".  Expected = TM_FAIL" << endl;
                        }
                }
            sequencerCount = getSequencerCount(allPins);
            CHECK(sequencerCount == expectedSequencerCount);
            if (sequencerCount != expectedSequencerCount) 
                {
                    cout << "Modified burst (TestPattern) sequencer count = ";
                    cout << std::noshowbase << std::dec << sequencerCount << "(" << std::showbase << std::hex << sequencerCount << ")";
                    cout << ".  Expected = " << std::noshowbase << std::dec << expectedSequencerCount;
                    cout << "(" << std::showbase << std::hex << expectedSequencerCount << ")" << endl;
                }

            Breakpoint("AfterFailingRptCount");
        } 

    CHECK( vldOpcodeError != true );
    CHECK( vldOperandError != true );  // requires indirect data support
    CHECK( vldVecOffsetError != true );
    CHECK( vldFramingError != true );
    MP_PatternLV::testPortRegisterVldCallback( 0 );  // unregister vld callback
}


//-----------------------------------------------------------------------------------
//  Test the modification of a loop counter where the loop contains known fails.
//-----------------------------------------------------------------------------------
TEST(MPMiscTestModLoopFail)
{
    if ( isSim() ) 
        return;

    MP_PatternLV::testPortRegisterVldCallback( &vldCallback );
    vldOpcodeError = false;
    vldOperandError = false;
    vldVecOffsetError = false;
    vldFramingError = false;

    std::cout << "\n************************************" << std::endl;
    std::cout << "Start of TEST(MPMiscTestModLoopFail)" << std::endl;
    std::cout << "************************************" << std::endl;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
    CHECK(setupObjects.Valid());

    DIGITAL.SetTimeout(10);
    PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;
    DIGITAL.SetTimeout(600.0);  // set max timeout
    DIGITAL.SetCompareMode (allPins, DIGITAL_CMP_MODE_MASK);
    DIGITAL.SetCompareMode ("P1D4+P1D5+P1D6+P1D7+P1D8", DIGITAL_CMP_MODE_PATTERN);

    unsigned int expectedSequencerCount;
    unsigned int sequencerCount;

    PinML pins("P1D8");
         
    cout << "----------------------------------------------" << endl;
    cout << " Running failing patterns (expected to fail ) " << endl;
    cout << "----------------------------------------------" << endl;
         
    bool enableDlog = true;
    const int maxFails = 100;
    resultsM = DIGITAL.TestPattern(StringS("ThreadFailingLoopModify"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
    DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

    UnsignedM1D pinFailCount(pins.GetNumPins(), 0);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
        {
            DIGITAL.ReadCounter(pins, DIGITAL_FAIL_COUNTER, pinFailCount, 0);
            CHECK_EQUAL(expectLoopFailCount[0], pinFailCount[*siteItr][0]);
        }  
    CHECK(resultsM != TM_PASS);
    if (resultsM == TM_PASS) 
        {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
                {
                    cout << "Site " << *siteItr << " Pass/Fail status = " 
                         << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) 
                         << ".  Expected = TM_PASS" << endl;
                }
        }
    expectedSequencerCount = loopFailCount;
    sequencerCount = getSequencerCount(allPins);
    CHECK(sequencerCount == expectedSequencerCount);
    if (sequencerCount != expectedSequencerCount) 
        {
            cout << "Normal burst (TestPattern) sequencer count = ";
            cout << std::noshowbase << std::dec << sequencerCount << "(" << std::showbase << std::hex << sequencerCount << ")";
            cout << ".  Expected = " << std::noshowbase << std::dec << expectedSequencerCount;
            cout << "(" << std::showbase << std::hex << expectedSequencerCount << ")" << endl;
        }
    Breakpoint("AfterFailingLoopCount");

    modDataPtr = &failLoopMods[0];
    unsigned int lastCount = modDataPtr->initCount;
    const char* lastLbl = modDataPtr->label;

    for (int jj = 0; jj < numFailLoopTests; ++jj) 
        {
            numRep = numFailLoopTests-jj;
            packetRcvd = false;
            if (lastLbl != modDataPtr->label) {
                lastLbl = modDataPtr->label;
                lastCount = modDataPtr->initCount;
            }
            cout << "----------------------------------------------" << endl;
            cout << "  Modify Fail Loop Counter from ";
            cout << std::noshowbase << std::dec << lastCount << " (" << std::showbase <<std::hex << lastCount << ")";
            cout << " to " << std::noshowbase << std::dec << modDataPtr->reqCount << " (" << std::showbase << std::hex << modDataPtr->reqCount << ")" << endl;
            cout << "----------------------------------------------" << endl;
            VecLoadAddr = getLoadAddress(modDataPtr->label, modDataPtr->dataRatio);            
            lastCount = modDataPtr->reqCount;
            UnsignedM value = modDataPtr->reqCount;
            expectedSequencerCount = modDataPtr->expectedCycles();
                         
            DIGITAL.ModifyLoopCounter(modDataPtr->label, value); 
            resultsM = DIGITAL.TestPattern(StringS("ThreadFailingLoopModify"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
            DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

            UnsignedM1D pinModFailCount(pins.GetNumPins(), 0);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
                {
                    DIGITAL.ReadCounter(pins, DIGITAL_FAIL_COUNTER, pinModFailCount, 0);
                    CHECK_EQUAL(expectLoopFailCount[jj+1], pinModFailCount[*siteItr][0]);
                    if (pinModFailCount[*siteItr][0] != expectLoopFailCount[jj+1]) {
                        cout << "      actual fail count " << pinModFailCount[*siteItr][0] << ", Expected = " << expectLoopFailCount[jj] << std::endl;
                    }
                }

            CHECK(resultsM != TM_PASS);
            if (resultsM == TM_PASS) 
                {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
                        {
                            cout << "Site " << *siteItr << " Pass/Fail status = " 
                                 << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) 
                                 << ".  Expected = TM_FAIL" << endl;
                        }
                }
            sequencerCount = getSequencerCount(allPins);
            CHECK(sequencerCount == expectedSequencerCount);
            if (sequencerCount != expectedSequencerCount) 
                {
                    cout << "Modified burst (TestPattern) sequencer count = ";
                    cout << std::noshowbase << std::dec << sequencerCount << "(" << std::showbase << std::hex << sequencerCount << ")";
                    cout << ".  Expected = " << std::noshowbase << std::dec << expectedSequencerCount;
                    cout << "(" << std::showbase << std::hex << expectedSequencerCount << ")" << endl;
                    cout << ".  Expected = " << expectedSequencerCount << endl;
                }

            Breakpoint("AfterFailingModifyLoopCount");
        }
    int timeout = clock();
    while (packetRcvd == false) 
        {
            if ((clock() - timeout) > 10)
                {
                    cout << "No vld packet" << std::endl;
                    ++modDataPtr;
                    break;
                }
        }

    CHECK( vldOpcodeError != true );
    CHECK( vldOperandError != true );  // requires indirect data support
    CHECK( vldVecOffsetError != true );
    CHECK( vldFramingError != true );
    MP_PatternLV::testPortRegisterVldCallback( 0 );  // unregister vld callback
}

//--------------------------------------------------------
//  Testing illegal modifications.
//--------------------------------------------------------
TEST(MPMiscConstraintsMC)
{
    if (IsHUT()) 
        return;
    numRep = 1;
    const UnsignedM LowLoopFail = 0;
    const UnsignedM LowRptFail = 1;
    const UnsignedM LowPass = 2;
    const UnsignedM HighPass = 0xffffffff;
    const UnsignedM ValidCount = 30;
    const UnsignedM OrigCount = 10;

    const StringS PatternNotFound = "NoPattern.Label";
    const StringS LabelNotFound = "ModifyPatConstraints.NoLabel";
    const StringS ValidLoop  = "ModifyPatConstraints.Loop";
    const StringS ValidRepeat = "ModifyPatConstraints.Repeat";

    bool testResult = false;

    cout << "\n**********************************" << endl;
    cout << "Start of TEST(MPMiscConstraintsMC)" << std::endl;
    cout << "**********************************" << endl;
   
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
    CHECK(setupObjects.Valid());

    DIGITAL.SetTimeout(10);

    PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;

   
    cout << "----------------------------------------------" << endl;
    cout << " Running original patterns (expected to pass ) " << endl;
    cout << "----------------------------------------------" << endl;
    resultsM = DIGITAL.TestPattern(StringS("ThreadConstraintsBurst"), true, TM_PASS);
    DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
      

    cout << "----------------------------------------------" << endl;
    cout << " Invalid Parameter Loop (LowLimit error 0)      " << endl;
    cout << "----------------------------------------------" << endl;
    DIGITAL.ModifyLoopCounter( ValidLoop, 0 );

    cout << "----------------------------------------------" << endl;
    cout << " Invalid Parameter Loop (LowLimit error 1)      " << endl;
    cout << "----------------------------------------------" << endl;
    DIGITAL.ModifyLoopCounter( ValidLoop, 1 );
    
    cout << "----------------------------------------------" << endl;
    cout << " valid Parameter Loop (LowLimit good 2)      " << endl;
    cout << "----------------------------------------------" << endl;
    DIGITAL.ModifyLoopCounter( ValidLoop, 2 );
    
    cout << "----------------------------------------------" << endl;
    cout << " Invalid Parameter Loop (HighLimit error)     " << endl;
    cout << "----------------------------------------------" << endl;
    DIGITAL.ModifyLoopCounter( ValidLoop, 0x80000000 );
    
    cout << "----------------------------------------------" << endl;
    cout << " Valid Parameter Loop (HighLimit good)     " << endl;
    cout << "----------------------------------------------" << endl;
    DIGITAL.ModifyLoopCounter( ValidLoop, 0x7FFFFFFF );

    cout << "----------------------------------------------" << endl;
    cout << " Invalid Parameter Loop (Loop loc not found)" << endl;
    cout << "----------------------------------------------" << endl;
    DIGITAL.ModifyLoopCounter( ValidRepeat, ValidCount );

    cout << "----------------------------------------------" << endl;
    cout << " Invalid Parameter Repeat (Pattern not found)  " << endl;
    cout << "----------------------------------------------" << endl;
    DIGITAL.ModifyRepeatCounter( PatternNotFound, ValidCount );

    cout << "----------------------------------------------" << endl;
    cout << " Invalid Parameter Repeat (Label not found)   " << endl;
    cout << "----------------------------------------------" << endl;
    DIGITAL.ModifyRepeatCounter( LabelNotFound, ValidCount );
    
    cout << "----------------------------------------------" << endl;
    cout << " Invalid Parameter Repeat (LowLimit error)    " << endl;
    cout << "----------------------------------------------" << endl;
    DIGITAL.ModifyRepeatCounter( ValidRepeat, 0 );
    
    cout << "----------------------------------------------" << endl;
    cout << " Valid Parameter Repeat (LowLimit good)    " << endl;
    cout << "----------------------------------------------" << endl;
    DIGITAL.ModifyRepeatCounter( ValidRepeat, 1 );
    
    cout << "----------------------------------------------" << endl;
    cout << " Invalid Parameter Repeat (HighLimit error)   " << endl;
    cout << "----------------------------------------------" << endl;
    DIGITAL.ModifyRepeatCounter( ValidRepeat, 0x80000000 );
    
    cout << "----------------------------------------------" << endl;
    cout << " Valid Parameter Repeat (HighLimit good)   " << endl;
    cout << "----------------------------------------------" << endl;
    DIGITAL.ModifyRepeatCounter( ValidRepeat, 0x7FFFFFFF );

    cout << "----------------------------------------------" << endl;
    cout << " Invalid Parameter Repeat (Pattern not found) " << endl;
    cout << "----------------------------------------------" << endl;
    DIGITAL.ModifyRepeatCounter( PatternNotFound, ValidCount );

    cout << "----------------------------------------------" << endl;
    cout << " Invalid Parameter Repeat (Label not found)   " << endl;
    cout << "----------------------------------------------" << endl;
    DIGITAL.ModifyRepeatCounter( LabelNotFound, ValidCount );

    cout << "------------------------------------------------" << endl;
    cout << " Invalid Parameter Repeat (Repeat loc not found)" << endl;
    cout << "------------------------------------------------" << endl;
    DIGITAL.ModifyRepeatCounter( ValidLoop, ValidCount );

    cout << "----------------------------------------------" << endl;
    cout << " Valid Loop                    (no error)     " << endl;
    cout << "----------------------------------------------" << endl;
    DIGITAL.ModifyLoopCounter( ValidLoop, ValidCount );

    cout << "----------------------------------------------" << endl;
    cout << " Valid Repeat                  (No error)     " << endl;
    cout << "----------------------------------------------" << endl;
    DIGITAL.ModifyRepeatCounter( ValidRepeat, ValidCount );
      
    Breakpoint("AfterThreadConstraintBurst");

    //-----------------------------------------------------------------------------------------------------------------
    // Restore patterns so they will pass the next time the HUT is run
    //-----------------------------------------------------------------------------------------------------------------
    DIGITAL.ModifyRepeatCounter( ValidRepeat, OrigCount );
    DIGITAL.ModifyLoopCounter( ValidLoop, OrigCount );
}

TEST (MPSequences)
{
    cout << "----------------------------------------------" << endl;
    cout << " Test DIGITAL APIs used in Sequences          " << endl;
    cout << "----------------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
    CHECK(setupObjects.Valid());
    PinML all_pins =  RunTime.GetActivePatternSetup().GetPatternPins();

    if (IsHUT() == false) {
        DIGITAL.StartPattern ("NoMicroInstrPat");

        // Test the following DIGITAL APIs to ensure they produce a run time fault as they are not supported in Sequences
        SEQ.BeginRecording ("NegTest");

        // 1. DIGITAL CONNECTION
        DIGITAL.Connect(all_pins, DIGITAL_DCL_TO_DUT);                                     // Property: DCL_PATH 
        DIGITAL.Disconnect (all_pins, DIGITAL_DCL_TO_DUT);                                 // Property: DCL_PATH 
        // ConnectStateM1D connect = DIGITAL.GetConnectState (all_pins, DIGITAL_DCL_TO_DUT);  // not reporting an error while it should

        // 2. DIGITAL LEVELS
        DIGITAL.SetVih (all_pins, 2.0);                 // Property: VIH, EXEC_LEVELS
        DIGITAL.SetVil (all_pins, 1.0);                 // Property: VIL, EXEC_LEVELS
        DIGITAL.SetVihVil (all_pins, 2.0, 1.0);         // Property: VIH, VIL, EXEC_LEVELS
        // FloatM1D vih = DIGITAL.GetVih (all_pins);    // not reporting an error while it should
        // FloatM1D vil = DIGITAL.GetVil (all_pins);    // not reporting an error while it should
        DIGITAL.SetVoh (all_pins, 1.5);                 // Property: VOH, EXEC_LEVELS
        DIGITAL.SetVol (all_pins, 1.5);                 // Property: VOL, EXEC_LEVELS
        DIGITAL.SetVohVol (all_pins, 1.5, 1.5);         // Property: VOH, VOL, EXEC_LEVELS
        // FloatM1D voh = DIGITAL.GetVoh (all_pins);    // not reporting an error while it should
        // FloatM1D vol = DIGITAL.GetVol (all_pins);    // not reporting an error while it should
        DIGITAL.SetIoh (all_pins, 1.1);                 // Property: IOH, EXEC_LEVELS
        DIGITAL.SetIol (all_pins, 1.2);                 // Property: IOL, EXEC_LEVELS
        DIGITAL.SetVref (all_pins, 1.2);                // Property: VREF, EXEC_LEVELS
        DIGITAL.SetRlv (all_pins, 1.3);                 // Property: RLV, EXEC_LEVELS
        DIGITAL.SetIohIol (all_pins, 1.4, 1.5, 1.6);    // Property: IOH, IOL, VREF, EXEC_LEVELS
        // FloatM1D ioh = DIGITAL.GetIoh (all_pins);    // not reporting an error while it should
        // FloatM1D iol = DIGITAL.GetIol (all_pins);    // not reporting an error while it should
        // FloatM1D vrf = DIGITAL.GetVref (all_pins);   // not reporting an error while it should
        // FloatM1D rlv = DIGITAL.GetRlv (all_pins);    // not reporting an error while it should
        DIGITAL.SetVch (all_pins, 0.1);                 // Property: VCH, EXEC_LEVELS
        DIGITAL.SetVcl (all_pins, 0.1);                 // Property: VCL, EXEC_LEVELS
        DIGITAL.SetVchVcl (all_pins, 0.3, 0.4);         // Property: VCH, VCL, EXEC_LEVELS
        // FloatM1D vch = DIGITAL.GetVch (all_pins);    // not reporting an error while it should
        // FloatM1D vcl = DIGITAL.GetVcl (all_pins);    // not reporting an error while it should

        // 3. DIGITAL PIN MODES
        // DIGITAL.SetInstrumentMode (const PinML& Pins, const StringM& Mode);
        // StringM1D mode = DIGITAL.GetInstrumentMode (const PinML& Pins, const StringS& Mode);
        DIGITAL.SetDriveMode (all_pins, DIGITAL_DRV_MODE_LOW);                   // Property: DRV_MODE
        // DigitalDrvModeM1D drv_mode = DIGITAL.GetDriveMode (all_pins);         // not reporting an error while it should
        DIGITAL.SetCompareMode (all_pins, DIGITAL_CMP_MODE_MASK);                // Property: CMP_MODE
        // DigitalCmpModeM1D cmp_mode = DIGITAL.GetCompareMode (all_pins);       // not reporting an error while it should
        DIGITAL.SetLoadMode (all_pins, DIGITAL_LD_MODE_OFF);                     // Property: LOAD_MODE
        // DigitalLoadModeM1D load_mode = DIGITAL.GetLoadMode (all_pins);        // not reporting an error while it should
 
        // 4. DIGITAL PIN STATES
        DIGITAL.SetDriveState (all_pins, DIGITAL_DRV_STATE_OFF);                 // Property: DRV_STATE
        // DigitalDrvStateM1D drv_state = DIGITAL.GetDriveState (all_pins);      // not reporting an error while it should
        DigitalCmpStateM1D cmp_state (all_pins.GetNumPins());
        DigitalCmpStateM1D exp_cmp_state (all_pins.GetNumPins());
        DIGITAL.ReadCompareState (all_pins, cmp_state, exp_cmp_state);           // Property: CMP_STATE 
        // TMResultM tm_result = DIGITAL.TestCompareState (all_pins, cmp_state); // not reporting an error while it should 
        FloatM1D delay (all_pins.GetNumPins());
        // tm_result = DIGITAL.TestCompareStateSequential(all_pins, drv_state, cmp_state, delay); // not reporting an error while it should

        // DIGITAL TIMING EXCEPTIONS
        // DIGITAL.AdjustPeriod ("WaveformTable0.T0", 15.0e-9); 
        // DIGITAL.AdjustFrequency ("WaveformTable0.T0", 533.3333e6); 
        // FloatM per = DIGITAL.GetPeriod ("WaveformTable0.T0");
        // FloatM freq = DIGITAL.GetFrequency ("WaveformTable0.T0");
        // DIGITAL.AdjustTiming (const PinML &pins, const StringS &markerExprName, const FloatM &value);
        // DIGITAL.AdjustTiming (const PinML &pins, const StringS &markerExprName, const FloatM1D &value);
        // FloatM1D edge = DIGITAL.GetTiming (const PinML &pins, const StringS &markerExprName);

        // 7. DIGITAL BURST CONTROL
        // DIGITAL.StartPattern ("NoMicroInstrPat");
        // DIGITAL.ExecutePattern ("NoMicroInstrPat");
        // tm_result = DIGITAL.TestPattern ("NoMicroInstrPat");
        DIGITAL.WaitForPattern ();                                                  // Property: DT_PB_WAIT_DONE
        TMResultM tm_result = DIGITAL.WaitForPatternResult (TM_PASS);               // Property: DT_PB_WAIT_DONE, DT_PB_CACHE_FC
        DIGITAL.AbortPattern ();                                                    // Property: DT_PB_ABORT
        DigitalPatternStatusM pat_status;
        DIGITAL.ReadPatternStatus (pat_status);                                     // Property: PAT_STAT
        // IntM num_recs = DIGITAL.GetNumPatternInfoRecs ();                        // not reporting an error while it should 
        // DigitalPatternInfoStruct pat_info_struct = DIGITAL.GetPatternInfo ();    // not reporting an error while it should 
        // DigitalPatternPinStruct pin_info_struct = DIGITAL.GetPatternPinInfo ();  // not reporting an error while it should 
        // DIGITAL.SetJSRIAddress (const StringM& Label);                           // not supported by MP1
        // StringM jsri = DIGITAL.GetJSRIAddress ();                                // not supported by MP1
        // DIGITAL.SetActiveKeepAlivePattern (const Pattern& Pattrn );              // not supported by Sequences, but not tested either
        // DIGITAL.ClearActiveKeepAlivePattern ();
        // Pattern pat DIGITAL.GetActiveKeepAlivePattern ();

        // 8. DIGITAL FLAGS AND COUNTERS
        // DIGITAL.SetFlag (DIGITAL_FLAG_F1, true);                                    // Property: FL_FVAL
        // BoolM flag;
        // // DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag, true);                          // not reporting an error while it should 
        // BoolM1D flags;
        // // DIGITAL.ReadFlag (all_pins, DIGITAL_FLAG_FAIL, flags, true);             // not reporting an error while it should 
        BoolM status = DIGITAL.WaitForFlag (DIGITAL_FLAG_F1, true);                    // Property: FL_WVAL
        // UnsignedM pat_cntr_val;
        // // DIGITAL.ReadCounter (DIGITAL_CYCLE_COUNTER, pat_cntr_val, 10);           // not reporting an error while it should 
        // UnsignedM1D pin_cntr_val;
        // // DIGITAL.ReadCounter (all_pins, DIGITAL_FAIL_COUNTER, pin_cntr_val, 10);  // not reporting an error while it should 

        // 9. DIGITAL FAIL LOG
        // DigitalPackedFailsStruct fails = DIGITAL.CaptureFailCycles (all_pins, "NoMicroInstrPat", 10, DIGITAL_PACK_BY_PINS, 10, 100); // Property: BURST_EXEC, CF_EXEC
        // DigitalPackedFailsStructArray fails_array = DIGITAL.CaptureDomainFailCycles (...)
        // fails = DIGITAL.CaptureAllCycles (all_pins, "NoMicroInstrPat", 10, DIGITAL_PACK_BY_PINS, 10, 100);                           // Property: BURST_EXEC, CF_EXEC
        // DigitalPackedFailsStructArray fails_array = CaptureAllDomainCycles (...)

        // 10. DIGITAL PARAMETER SEARCH 
        // void SetupSearch (const PinML& Pins, const Parameter& Param, const FloatS& Minimum, const FloatS& Maximum, const StringS& Name);
        // UnsignedM1D ExecuteSearchStep (const StringS& Name, const FloatM1D& Value);
        // void RestoreSearchParam ();
        // DigitalSearchStatusM ExecuteSearch (const PinML& Pins, const Axis& AxisObject, const StringS& Name, const DigitalSearchAlgorithmS& Algorithm);
        // void ReadSearchResult (FloatM1D &Result, const FloatM1D& SimulatedValue);
        // void ReadSearchAllPass (FloatM &Result, const FloatM& SimulatedValue);
        // void ReadSearchLastPass (FloatM &Result, const FloatM& SimulatedValue);

        // 11. DIGITAL MEMORY TEST
        // void ProcessMemoryBISTData (const DigitalBISTDataStruct& Data, BitMap& Map, const CollectModeS& CollectMode, const StringS& FrameDescriptor, const UnsignedS& MemoryNumber, DigitalMemoryResultM& Result);

        // 12. DIGITAL DSP SEND
        // DIGITAL.DefineParallelSend (...)
        // DIGITAL.DefineSerialSend (...)
        // DIGITAL.GetSendNames ();
        // DIGITAL.GetSendInfo (...)
        // DIGITAL.ClearSend (...)
        // DIGITAL.ClearAllSends ();
        // DIGITAL.LoadSend (...)
        // DIGITAL.StartSend (...)

        // 13. DIGITAL DSP CAPTURED
        // DIGITAL.DefineParallelCapture (...);
        // DIGITAL.DefineSerialCapture (...);
        // DIGITAl.GetCaptureNames ();
        // DIGITAL.GetCaptureInfo (const StringS& Name);
        // DIGITAL.ClearCapture (const StringS& Name);
        // DIGITAL.ClearAllCaptures ();
        // DIGITAL.StartCapture (...);
        // DIGITAl.WaitForCapture (...);
        // DIGITAL.ReadCapture (...);
        // DIGITAL.ReadCaptureWordCount (...);

        // 14. DIGITAL SYNCHRONIZATION OF INSTRUMENTS
        // DIGITAL.ConnectSyncRefs ("NoMicroInstrPat");
        // StringS1D sync_refs = DIGITAL.GetSyncRefs ("NoMicroInstrPat");
        // DIGITAL.ConnectSyncRefTrigger (...);                              // not supported by MP1
        // DIGITAL.ConnectSyncRefClock (...);                                // not supported by MP1
        // DIGITAL.DisconnectSyncRefs ();
        // DIGITAL.DisconnectSyncRef (const StringS& SyncRef);
        // DIGITAL.GetSyncRefPinInfo (const StringS& SyncRef);
        // DIGITAL.ClearSyncRefTriggerLatch (const StringS& SyncRef);
        // DIGITAL.ConnectFlag (const DigitalFlagS& Flag, const StringS& SyncRef);
        // DIGITAL.DisconnectFlag (const DigitalFlagS& Flag);
        // DIGITAL.GetFlagSyncRef (const DigitalFlagS& Flag);

        // 15. DIGITAL MISCELLANEOUS
        // DIGITAL.SetTimeout (const FloatS& Timeout);
        // DIGITAL.GetTimeout ();
        // DIGITAL.SetInvalidFloatValue (...);
        // DIGITAL.SetInvalidIntegerValue (...);
        DIGITAL.ModifyLoopCounter ("ModifyCondLoopPat.CLoopA", 10);          // Property: MC_DATA
        DIGITAL.ModifyRepeatCounter ("ModifyRptPat.Repeat", 10);             // Property: MC_DATA
        DIGITAL.Initialize (all_pins);                                       // Property: INVALID_FLOAT, INVALID_INT, DIGIAL_INITIALIZE
        // DIGITAL.GetConstraints (...);
        // DIGITAL.CalibrateFixture (...);
        // DIGITAL.CalibrateTiming (...);

        SEQ.EndRecording();
    }
}
