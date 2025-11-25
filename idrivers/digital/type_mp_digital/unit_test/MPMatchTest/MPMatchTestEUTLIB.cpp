//-----------------------------------------------------------------------------
// MPMatchTestEUTLIB.cpp
//-----------------------------------------------------------------------------

#include <RunTimeData.hxx>

// Unison includes
#include <dev/UTLDigitalSupport.h>

#define  UNIT_TEST 
#include "MP_PatternLV.h"

#include "XDB/Phoenix/derived/registers/PHX_MP1.h"

class MP_PatternLV;
using namespace std;

#include <unit_test/LtxUtso.h>

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
class modData_t 
{
public:
   unsigned int condition;
   unsigned int opCode;
   unsigned int dcsetting;
   unsigned int fcsetting;
   unsigned int operand;
};

bool packetRcvd = false;
const unsigned int opINC       =  0x00000000;
const unsigned int opRPTI      =  0x01000000;
const unsigned int opRPT       =  0x02000000;
const unsigned int opscanRPTI  =  0x03000000;
const unsigned int opscanRPT   =  0x04000000;
const unsigned int opHALT      =  0x05000000;
const unsigned int opHALTFAIL  =  0x06000000;
const unsigned int opSetFlag   =  0x07000000;
const unsigned int opResetFlag =  0x08000000;
const unsigned int opTrigger   =  0x09000000;
const unsigned int opJump      =  0x0A000000;
const unsigned int opJumpKA    =  0x0B000000;
const unsigned int opLOOP1     =  0x0c000000;
const unsigned int opLOOP1E    =  0x0d000000;
const unsigned int opLOOP2     =  0x0e000000;
const unsigned int opLOOP2E    =  0x0f000000;
const unsigned int opSPMatch   =  0x10000000;

const unsigned int opCondCPU   =  0x10000000;
const unsigned int opCondSEQF  =  0x20000000;
const unsigned int opCondF1    =  0x30000000;
const unsigned int opCondF2    =  0x40000000;
const unsigned int opCondF3    =  0x50000000;

const unsigned int opDCon      =  0xc00000;  //  bits 23|22  set to 11 for DC setting
const unsigned int opFCoff     =  0x200000;  //  bits 21|20  set to 10 
const unsigned int opFCon      =  0x300000;  //  bits 21|20  set to 11

                                          // bits   8 7654 3210
const unsigned int flagCPU     =  0x10;   // bit 4       1 0000
const unsigned int flagF1      =  0x20;   // bit 5      10 0000
const unsigned int flagF2      =  0x40;   // bit 6     100 0000
const unsigned int flagF3      =  0x80;   // bit 7    1000 0000
const unsigned int flagSEQF    =  0x100;  // bit 8  1 0000 0000

const unsigned int flagTC      =    0x4;    // bit 2
const unsigned int flagFAIL    =    0x8;    // bit 3
const unsigned int flagFAILandTC =  0xc;

// pattern specific values


modData_t *modDataPtr;
bool vldOpcodeError = false;
bool vldOperandError = false;
bool vldConditionError = false;
bool vldFCsettingError = false;
bool vldDCsettingError = false;
bool vldFramingError = false;


       struct modData_t vldInstrMatchLoopOpcodes[] = { // InstrMatchLoop
          { 0x0, opINC, 0x0, 0x0, 0x0 }, 
          { 0x0, opSetFlag, 0x0, 0x0, flagFAILandTC},  // 0x0700000c  <TC_OFF, FAIL_OFF>
          { 0x0, opLOOP1, 0x0, opFCoff, 0x3 },  // 0x0c200003   <CLOOPA 5>  FC bits 21|20 set to 10 = 2
          { 0x0, opINC, 0x0, 0x0, 0x0 }, 
          { 0x0, opResetFlag, 0x0, 0x0, flagSEQF},  // 0x8000100 <RESETFLAG SEQF>
          { 0x0, opINC, 0x0, 0x0, 0x0 }, 
          { 0x0, opRPT, 0x0, 0x0, 0x5e },   // 0x200005e  <RPT 96>  wait for SEQF to clear
          { opCondSEQF, opLOOP1E, 0x0, 0x0, 0x0 },   // 0x4d000000 <CENDLOOPA SEQF>  
          { 0x0, opINC, 0x0, 0x0, 0x0 },   
          { 0x0, opResetFlag, 0x0, opFCon, flagFAILandTC},   // 0xB00000c  <TC_ON, FAIL_ON>. FC bits 21|20 set to 11
          { 0x0, opINC, 0x0, 0x0, 0x0 },
          { opCondSEQF, opJump, 0x0, 0x0, 0x4},  // <COND SEQF> followed by <CJMP index>
          { 0x0, opINC, 0x0, 0x0, 0x0 },
          { 0x0, opRPT, 0x0, 0x0, 0x256},  // <RPT 600> 
          { 0x0, opJump, 0x0, 0x0, 0x5 },     // <JMP pass>  
          { 0x0, opINC, 0x0, 0x0, 0x0 },
          { 0x0, opHALTFAIL, 0x0, 0x0, 0x0 },  // <STOP_FAIL>
          { 0x0, opINC, 0x0, 0x0, 0x0 }
       };

       struct modData_t vldInstrSPMatchOpcodes[] = { // InstrSPMatch
          { 0x0, opINC, 0x0, 0x0, 0x0 }, 
          { 0x0, opSPMatch, 0x0, 0x0, 0x0},  // 0x10000000  <SPMatch CMP>
          { 0x0, opRPT, 0x0, 0x0, 0x0 },     // 0x02000000  <RPT 2> 
          { 0x0, opINC, 0x0, 0x0, 0x0 } 
       };

       struct modData_t vldInstrSPMatchFailOpcodes[] = { // InstrSPMatchFail
          { 0x0, opINC, 0x0, 0x0, 0x0 }, 
          { 0x0, opSPMatch, 0x0, 0x0, 0x0},  // 0x10000000  <SPMatch CMP>
          { 0x0, opRPT, 0x0, 0x0, 0x2 },     // 0x02000000  <RPT 4> 
          { 0x0, opINC, 0x0, 0x0, 0x0 } 
       };

       struct modData_t vldInstrSPMatch2Opcodes[] = { // InstrSPMatch2
          { 0x0, opINC, 0x0, 0x0, 0x0 }, 
          { 0x0, opSPMatch, 0x0, 0x0, 0x0},  // 0x10000000  <SPMatch CMP_DRV>
          { 0x0, opRPT, 0x0, 0x0, 0x0 },     // 0x02000000  <RPT 2> 
          { 0x0, opINC, 0x0, 0x0, 0x0 } 
       };


void vldCallback( unsigned int * vldStream, unsigned int len )
{
   IMPORT_UT_CONTEXT();

   static int count = 0;
   bool hasDummyVectors = false;

   // only interested in OPCODE packets at this time
   if ( ( *vldStream & 0xf0000000 ) == 0x60000000 ) 
   {
   count++;
   switch (count) {
     case 1:
       modDataPtr = &vldInstrMatchLoopOpcodes[0];
       cout << "--------------------------------------" << endl;
       cout << " Comparing VLD instruction: Match Loop" << endl;
       cout << "--------------------------------------" << endl;
       break;
     case 2:
       modDataPtr = &vldInstrSPMatchOpcodes[0];
       cout << "------------------------------------------"<< endl;
       cout << " Comparing VLD instructions: SPMatch Pass" << endl;
       cout << "-----------------------------------------" << endl;
       hasDummyVectors = true; // pattern has dummy vectors to meet the minimum vector requirement.
       break;
     case 3:
       modDataPtr = &vldInstrSPMatchFailOpcodes[0];
       cout << "-----------------------------------------"<< endl;
       cout << " Comparing VLD instructions: SPMatch Fail" << endl;
       cout << "-----------------------------------------" << endl;
       break;
     case 4:
       modDataPtr = &vldInstrSPMatch2Opcodes[0];
       cout << "-----------------------------------------"<< endl;
       cout << " Comparing VLD instructions: SPMatch2    " << endl;
       cout << "-----------------------------------------" << endl;
       hasDummyVectors = true; // pattern has dummy vectors to meet the minimum vector requirement.
       break;
     case 5:
       modDataPtr = &vldInstrSPMatchOpcodes[0];
       cout << "-----------------------------------------"<< endl;
       cout << " Comparing VLD instructions: PatSPMatch_CMP " << endl;
       cout << "-----------------------------------------" << endl;
       hasDummyVectors = true; // pattern has dummy vectors to meet the minimum vector requirement.
       break;
     case 6:
       modDataPtr = &vldInstrSPMatch2Opcodes[0];
       cout << "-----------------------------------------"<< endl;
       cout << " Comparing VLD instructions: PatSPMatch_CMP_DRV " << endl;
       cout << "-----------------------------------------" << endl;
       hasDummyVectors = true; // pattern has dummy vectors to meet the minimum vector requirement.
       break;
     default: 
       break;
   }
      // get # of opcodes
      int numOpCodes = (*vldStream & 0x000003fff) + 1; // zero based
      for (int ii = 0; ii < numOpCodes; ++ii) 
      {
         ++vldStream;
         unsigned int operand =    (*vldStream & 0x000fffff);
         unsigned int fcsetting =  (*vldStream & 0x00300000);
         unsigned int dcsetting =  (*vldStream & 0x00c00000);
         unsigned int opcode =     (*vldStream & 0x1f000000);
         unsigned int condition =  ((*vldStream & 0xe0000000) >> 1);

         bool skipCheck(hasDummyVectors && ii > 3);

         if( !skipCheck && modDataPtr->opCode != opcode )
         {
	    std::cout << std::showbase << std::hex << "expected opCode[" << ii << "] = " << modDataPtr->opCode << " != opcode ( " << opcode << " )" << endl;
            vldOpcodeError = true;
            CHECK(vldOpcodeError==false);
         }
	 if( !skipCheck && modDataPtr->operand != operand )
	 {
	    std::cout << std::showbase << std::hex << "expected operand[" << ii << "] = " << modDataPtr->operand << " != operand ( " << operand << " )" << endl;
            vldOperandError = true;
            CHECK(vldOperandError==false);
         }
         if( !skipCheck && modDataPtr->condition != condition)
         {
	    std::cout << std::showbase << std::hex << "expected condition[" << ii << "] = " << modDataPtr->condition << " != condition ( " << condition << " )" << endl;
            vldConditionError = true;
            CHECK(vldConditionError==false);
         }
         if( !skipCheck && modDataPtr->fcsetting != fcsetting)
         {
	    std::cout << std::showbase << std::hex << "expected fcsetting[" << ii << "] = " << modDataPtr->fcsetting << " != fcsetting ( " << fcsetting << " )" << endl;
            vldFCsettingError = true;
            CHECK(vldFCsettingError==false);
         }
         if( !skipCheck && modDataPtr->dcsetting != dcsetting)
         {
	    std::cout << std::showbase << std::hex << "expected dcsetting[" << ii << "] = " << modDataPtr->dcsetting << " != dcsetting ( " << dcsetting << " )" << endl;
            vldDCsettingError = true;
            CHECK(vldDCsettingError==false);
         }
         ++modDataPtr;
      }
      if( (*(++vldStream) & 0xf0000000) != 0xe0000000 )  // verify the end marker
      {
         std::cout << "end marker error ( " << std::showbase << std::hex << *vldStream << " )" << endl;
         vldFramingError = true;
            CHECK(vldFramingError==false);
      }
      (*++vldStream);
   }
   packetRcvd = true;
}

//------------------------------------------------------------------------------
//  Tests
//------------------------------------------------------------------------------

TEST(MPMatchNeg)
{
    cout << "---------------------------------------" << endl;
    cout << " Start of MP Match Negative Test " << endl;
    cout << "---------------------------------------" << endl;

    UnitTestSetupObjects setupObjects("TestGroup_SPMATCH_Modes", "Mask1", "pwt_levels1", "PatternSetup_SPMATCH_Modes");
    CHECK(setupObjects.Valid());

    DIGITAL.SetTimeout(1);

    DIGITAL.ExecutePattern(StringS("PatternBurst_SPMATCH_CMP_CMP"));     // should be OK
    DIGITAL.ExecutePattern(StringS("PatternBurst_SPMATCH_CMP_CMP_DRV")); // should give error
    DIGITAL.ExecutePattern(StringS("PatternBurst_SPMATCH_CMP_DRV_CMP")); // should give error
}

TEST(MPMatchVld1)
{
    cout << "---------------------------------------" << endl;
    cout << " Start of Match Instruction Tests (VLD) " << endl;
    cout << "---------------------------------------" << endl;

    MP_PatternLV::testPortRegisterVldCallback( &vldCallback );
    vldOpcodeError = false;
    vldOperandError = false;
    vldConditionError = false;
    vldDCsettingError = false;
    vldFCsettingError = false;
    vldFramingError = false;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
    CHECK(setupObjects.Valid());
    {
       DIGITAL.SetTimeout(60);
       PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
       packetRcvd = false; 
       DIGITAL.ExecutePattern(StringS("InstrMatchLoop"));
           
       int timeout = clock();
       while (packetRcvd == false) {
            if ( (clock() - timeout) > 10 ) {
                cout << "No vld packet" << std::endl;
                ++modDataPtr;
                break;
            }
       }
    }
}

TEST(SPMatchMode) 
{
    UTL::Pattern pat("InstrSPMatchPass");
    int patid = pat.GetIdentifier();
    UTLPatternSupport utlpat(patid);
    const UTLDigitalSlice digSlice(0,8);
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("MP");
    UTLPatternType patType(MP_PAT, digital_typeid, 8);
    UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(digSlice, patType);

    MP_PatternLV* mpPatLV = MP_PatternLVManager::Instance()->GetPatternLV(utlpatlv.GetID());
    CHECK(mpPatLV != NULL);
    
    MPSPMatchMode_t spmode  = mpPatLV->GetSPMatchMode();
    CHECK(spmode == MP_SPMatchCMP);

    UTL::Pattern pat2("InstrMatchLoop");
    int patid2 = pat2.GetIdentifier();
    UTLPatternSupport utlpat2(patid2);
    UTLInstrPatVarSupport utlpatlv2 = utlpat2.GetTranslatedPatternVar(digSlice, patType);

    MP_PatternLV* mpPatLV2 = MP_PatternLVManager::Instance()->GetPatternLV(utlpatlv2.GetID());
    CHECK(mpPatLV2 != NULL);
    
    MPSPMatchMode_t spmode2  = mpPatLV2->GetSPMatchMode();
    CHECK(spmode2 == MP_SPMatchNone);

    UTL::Pattern pat3("InstrSPMatch2");
    int patid3 = pat3.GetIdentifier();
    UTLPatternSupport utlpat3(patid3);
    UTLInstrPatVarSupport utlpatlv3 = utlpat3.GetTranslatedPatternVar(digSlice, patType);

    MP_PatternLV* mpPatLV3 = MP_PatternLVManager::Instance()->GetPatternLV(utlpatlv3.GetID());
    CHECK(mpPatLV3 != NULL);
    
    MPSPMatchMode_t spmode3  = mpPatLV3->GetSPMatchMode();
    CHECK(spmode3== MP_SPMatchCMP_DRV);
}
