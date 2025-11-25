//-----------------------------------------------------------------------------
// LoopKapMatchTestEUTLIB.cpp
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

#include <RunTimeData.hxx>
#include <TIPattern.hxx>

// Unison includes

#define  UNIT_TEST
#include "GX_PatternLV.h"
#include "MP_PatternLV.h"
#include <DMD_PatternLV.h>
#include "CSCDPIN96PVB.h"


#include "XDB/Phoenix/derived/registers/PHX_MP1.h"

#include "UTL_ModelInterface.h"

class MP_PatternLV;
class GX_PatternLV;
using namespace std;

#include <unit_test/LtxUtso.h>

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
class modData_t
{
public:
    //   const char * label;
    unsigned int condition;
    unsigned int opCode;
    unsigned int operand;
};

bool packetRcvd = false;

modData_t *modDataPtr;
bool vldOpcodeError = false;
bool vldOperandError = false;
bool vldConditionError = false;
bool vldFCsettingError = false;
bool vldDCsettingError = false;
//bool vldVecOffsetError = false;
bool vldFramingError = false;

static const unsigned int FLAG_FRM_START = 0x400;
static const unsigned int FLAG_MATCH  = 0x01;
static const unsigned int FLAG_TCI =  0x04;
static const unsigned int FLAG_IFAIL = 0x08;
static const unsigned int FLAG_CPU =  0x10;
static const unsigned int FLAG_F1  =   0x20;
static const unsigned int FLAG_F2  =  0x40;
static const unsigned int FLAG_F3  =  0x80;
static const unsigned int FLAG_SEQF = 0x100;
static const unsigned int FLAG_CPU_BIT = 4;
static const unsigned int FLAG_F1_BIT  = 5;
static const unsigned int FLAG_F2_BIT  = 6;
static const unsigned int FLAG_F3_BIT  = 7;
static const unsigned int FLAG_SEQF_BIT = 8;
static const unsigned int FLAG_FRM_START_BIT = 9;

struct modData_t vldCloopCPUMatchOpcodes_DPIN[] = { // DP_Pattern1
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_MATCH | FLAG_TCI  }, // FAIL_SEQF, TC_OFF
    { 0x0, CSCDPIN96PVB::LoopStart1,998 },
    { 0x0, CSCDPIN96PVB::ClearFlag, FLAG_SEQF },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_F1 },
    { 0x0, CSCDPIN96PVB::LoopStart2, 498 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_F1_BIT },
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::LoopEnd2, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return, 98 },  // RPT MatchPipeline -- this need caculate value.
    { CSCDPIN96PVB::CondSeqF, CSCDPIN96PVB::LoopEnd1, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag,  FLAG_IFAIL | FLAG_TCI}, // Fail On TC_ON
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_MATCH | FLAG_TCI},
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag, FLAG_SEQF },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return, 98 },  // RPT MatchPipeline -- this need caculate value.
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { CSCDPIN96PVB::CondSeqF, CSCDPIN96PVB::Jump,  0x0 },  // CJMP index 4????.  MatchLabel
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag,  FLAG_IFAIL | FLAG_TCI}, // Fail On TC_ON
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return, 94 },  // RPT SendPipeline   D96 only PinUsage
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 }
};

// Mix_Pat_DPIN_GX (DPIN)
struct modData_t vldCloopCPUMatchOpcodes_DPIN_33M[] = { // DPIN mixed with GX 33M
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return, 190 },  // RPT SendPipeline, GX/D96 pin usage
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_F1 },
    { 0x0, CSCDPIN96PVB::LoopStart1,98 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_F1_BIT }, // 11
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::LoopEnd1,  0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_F2 },// 17
    { 0x0, CSCDPIN96PVB::LoopStart1,48 }, // CLOOPB 50
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_F2_BIT }, //25
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::LoopEnd1,  0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_F3 }, // 31
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_F3_BIT }, // 39
    { 0x0, CSCDPIN96PVB::Inc, 0x0 }, // Cond F3
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::Jump, 0x0}, 
    { 0x0, CSCDPIN96PVB::Inc, 0x0 }, // one vector after JMP
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag , FLAG_CPU },   //
    //{ 0x0, CSCDPIN96PVB::SetFlag ,FLAG_FRM_START },   // DPIN_MP programed this way.
    { 0x0, CSCDPIN96PVB::Inc, 0x0 }, //  LOOP CPU why not LoopStart1
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_CPU_BIT }, //52
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::Jump,  0x0},
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_MATCH | FLAG_TCI}, // FAIL_SEQF, TC_OFF
    { 0x0, CSCDPIN96PVB::LoopStart1,998 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag, FLAG_SEQF}, // 61
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return, 163 },  // RPT MatchPipeline. GX/D96 pin usage, GX 165,  DPIN is 85 . choose max.
    { CSCDPIN96PVB::CondSeqF, CSCDPIN96PVB::LoopEnd1, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag,  FLAG_IFAIL | FLAG_TCI}, // Fail On TC_ON
    { 0x0, CSCDPIN96PVB::Inc, 0x0 }, // 70
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_MATCH | FLAG_TCI}, // FAIL_SEQF, TC_OFF 72
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag, FLAG_SEQF}, // 75
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return, 163 }, // Rpt MatchPipeline  GX/D96 pin usage
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { CSCDPIN96PVB::CondSeqF, CSCDPIN96PVB::Jump,  0x0 },  // CJMP index 4????.  MatchLabel
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag,  FLAG_IFAIL | FLAG_TCI}, // Fail On TC_ON
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 }
    
};

// Mix_Pat_DPIN_MP  (DPIN),  Mix_Pat_DPIN_GX_MP (DPIN)
struct modData_t vldCloopCPUMatchOpcodes_DPIN_533M[] = { // DPIN mixed with MP 533M
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_F1 },  // 7
    { 0x0, CSCDPIN96PVB::FrmLoopHead1,98 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::FrmLoopHead2, 48 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_F1_BIT },
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::LoopEnd2, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_F1_BIT },
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::LoopEnd1,  0x0 }, //22
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_F2 }, //32
    { 0x0, CSCDPIN96PVB::FrmLoopHead1,48 }, // CLOOPB 50
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_F2_BIT },
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::LoopEnd1,  0x0 }, // 43
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_F3 }, // 52
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    // { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_F3_BIT }, // 70
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::Jump,  0x0}, // Cond F3
    { 0x0, CSCDPIN96PVB::Inc, 0x0 }, // CJUMP
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag , FLAG_CPU },   // loop_cpu 77
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_FRM_START }, // why not LoopStart1
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_CPU_BIT }, // 95
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::Jump , 0x0 },      // loopend
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_MATCH | FLAG_TCI}, // FAIL_SEQF, TC_OFF
    { 0x0, CSCDPIN96PVB::FrmLoopHead1,1998 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag, FLAG_SEQF},
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return ,28},  // RPT 30.
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { CSCDPIN96PVB::CondSeqF, CSCDPIN96PVB::LoopEnd1, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag,  FLAG_IFAIL | FLAG_TCI}, // Fail On TC_ON
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_MATCH | FLAG_TCI}, // FAIL_SEQF, TC_OFF
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag, FLAG_SEQF},
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return ,46},
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { CSCDPIN96PVB::CondSeqF, CSCDPIN96PVB::Jump,  0x0 },  // CJMP index 4????.  MatchLabel
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag,  FLAG_IFAIL | FLAG_TCI}, // Fail On TC_ON
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 }
    
};

struct modData_t vldCloopCPUMatchOpcodes_DPIN_MTD_17M[] = { //DPIN MTD 17M.  DPIN Mixed with GX.
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_F1 },
    { 0x0, CSCDPIN96PVB::FrmLoopHead1,98 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_F1_BIT }, //4
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::LoopEnd1, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_F2 },
    { 0x0, CSCDPIN96PVB::FrmLoopHead1,48 }, // CLOOPB 50
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_F2_BIT },
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::LoopEnd1, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_F3 }, // 15
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_F3_BIT },
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::Jump,  0x0},
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_CPU },
    { 0x0, CSCDPIN96PVB::SetFlag ,FLAG_FRM_START }, // loop_cpu  22
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_CPU_BIT }, //24
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::Jump,  0x0},      // loopend
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_MATCH | FLAG_TCI}, // FAIL_SEQF, TC_OFF
    { 0x0, CSCDPIN96PVB::FrmLoopHead1,498 },
    { 0x0, CSCDPIN96PVB::ClearFlag, FLAG_SEQF},
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return ,4},  // RPT 6.
    { CSCDPIN96PVB::CondSeqF, CSCDPIN96PVB::LoopEnd1, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag,  FLAG_IFAIL | FLAG_TCI}, // Fail On TC_ON
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_MATCH | FLAG_TCI}, // FAIL_SEQF, TC_OFF
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag, FLAG_SEQF},
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return, 7 },  // RPT 9 (MatchPipeline) -- this need caculate value.
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { CSCDPIN96PVB::CondSeqF, CSCDPIN96PVB::Jump,  0x0 },  // CJMP index 4?????.  MatchLabel
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag,  FLAG_IFAIL | FLAG_TCI}, // Fail On TC_ON
    { 0x0, CSCDPIN96PVB::Inc, 0x0 }
    
};

struct modData_t vldCloopCPUMatchOpcodes_DPIN_MTD_33M[] = { //DPIN MTD 33M.  DPIN Mixed with MP
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_F1 },
    { 0x0, CSCDPIN96PVB::FrmLoopHead1,98 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_F1_BIT }, // 11
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::LoopEnd1,  0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_F2 },// 17
    { 0x0, CSCDPIN96PVB::FrmLoopHead1,48 }, // CLOOPB 50
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_F2_BIT }, //25
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::LoopEnd1,  0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_F3 }, // 31
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_F3_BIT }, // 38
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::Jump, 0x0}, // Cond F3
    { 0x0, CSCDPIN96PVB::Inc, 0x0 }, // one vector after JMP
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag , FLAG_CPU },   //
    { 0x0, CSCDPIN96PVB::SetFlag ,FLAG_FRM_START },   // DPIN_MTD. 43
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_CPU_BIT }, //50
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::Jump,  0x0},
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_MATCH | FLAG_TCI}, // FAIL_SEQF, TC_OFF
    { 0x0, CSCDPIN96PVB::FrmLoopHead1,998 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag, FLAG_SEQF}, // 61
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return ,13},  // RPT 15.
    { CSCDPIN96PVB::CondSeqF, CSCDPIN96PVB::LoopEnd1, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag,  FLAG_IFAIL | FLAG_TCI}, // Fail On TC_ON
    { 0x0, CSCDPIN96PVB::Inc, 0x0 }, // 70
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_MATCH | FLAG_TCI}, // FAIL_SEQF, TC_OFF 72
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag, FLAG_SEQF}, // 75
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return ,22}, // Rpt 24
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { CSCDPIN96PVB::CondSeqF, CSCDPIN96PVB::Jump,  0x0 },  // CJMP index 4????.  MatchLabel
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag,  FLAG_IFAIL | FLAG_TCI}, // Fail On TC_ON
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 }
};

//    using namespace MP_OPCODE;
unsigned int matchFailFlag_mp = MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_MATCH|MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_TC;
unsigned int resetFlag_mp = MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_SEQF;
unsigned int failOnFlag_mp = MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_IFAIL | MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_TC;

//  MP_Pattern1
struct modData_t vldCloopCPUMatchOpcodes_MP[] = { // Instr Cloop, LOOP_CPU, Match.
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, matchFailFlag_mp}, // FAIL_SEQF, TC_OFF
    { 0x0, MP_OPCODE::FrameLoopStart1,1998 }, //CLOOPB 2000
    { 0x0, MP_OPCODE::CondClearFlag, resetFlag_mp}, // RESERFLAG(SEQF)
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Rpt, 128 },  // RPT MatchPipeline -- this need caculate value.
    { MP_OPCODE::SeqF, MP_OPCODE::CondLoopEnd1, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag,  failOnFlag_mp}, // Fail On TC_ON
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },  
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 }
};


// Mix_Pat_DPIN_MP  (MP),   Mix_Pat_DPIN_GX_MP (MP)
struct modData_t vldCloopCPUMatchOpcodes_MP_533M[] = { // MP mixed with DPIN/GX
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F1 },  // 7
    { 0x0, MP_OPCODE::FrameLoopStart1MTD,98 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::FrameLoopStart2MTD, 48 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::UserFlag1, MP_OPCODE::CondLoopEnd2, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::UserFlag1, MP_OPCODE::CondLoopEnd1,  0x0 }, //22
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F2 }, //31
    { 0x0, MP_OPCODE::FrameLoopStart1MTD,48 }, // CLOOPB 50   32
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::UserFlag2, MP_OPCODE::CondLoopEnd1,  0x0 }, // 42
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F3 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },  
    { MP_OPCODE::UserFlag3, MP_OPCODE::Jump,  0x4}, //69
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag , MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_CPU },   // loop_cpu 77 use setFlag,  not FrameLoopStart1
    { 0x0, MP_OPCODE::FrameLoopStart1MTD, 0xFFFFF },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::CPUFlag, MP_OPCODE::CondLoopEnd1 , 0xFFF },      // loopend 96
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, matchFailFlag_mp}, // FAIL_SEQF, TC_OFF 105
    { 0x0, MP_OPCODE::FrameLoopStart1MTD,1998 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag, resetFlag_mp}, // 110
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Rpt ,28},  // RPT 30.
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::SeqF, MP_OPCODE::CondLoopEnd1, 0x0 }, // 123
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag,  failOnFlag_mp}, // Fail On TC_ON
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, matchFailFlag_mp}, // FAIL_SEQF, TC_OFF 132
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag, resetFlag_mp}, // 137
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Rpt ,46},   // 145
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::SeqF, MP_OPCODE::Jump,  0x5 },  // CJMP index 4????.  MatchLabel 156
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag,  failOnFlag_mp}, // Fail On TC_ON
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 }
};


// Mix_Pat_Kap_GX_MP (MP)
struct modData_t vldCloopCPUMatchOpcodes_Kap_MP[] = { // MP mixed with DPIN/GX
    { 0x0, MP_OPCODE::CondSetFlag , MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_FRM_START },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
};

struct modData_t vldCloopCPUMatchOpcodes_Kap_MP_MTD[] = { // MP mixed with DPIN/GX
    { 0x0, MP_OPCODE::CondSetFlag , MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_FRM_START },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 }
};

struct modData_t vldCloopCPUMatchOpcodes_MP_MTD_33M[] = { // Instr Cloop, LOOP_CPU, Match.
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F1 },
    { 0x0, MP_OPCODE::FrameLoopStart1MTD,98 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::UserFlag1, MP_OPCODE::CondLoopEnd1,  0x0 }, // 10
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F2 },
    { 0x0, MP_OPCODE::FrameLoopStart1MTD,48 }, // CLOOPB 50
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::UserFlag2, MP_OPCODE::CondLoopEnd1,  0x0 }, //20
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F3 }, //25
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::UserFlag3, MP_OPCODE::Jump,  0x4}, //38 index starting 4
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_CPU },
    { 0x0, MP_OPCODE::FrameLoopStart1MTD, 0xFFFFF },   // loop_cpu
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::CPUFlag, MP_OPCODE::CondLoopEnd1 , 0xFFF },      // loopend 51
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, matchFailFlag_mp}, // FAIL_SEQF, TC_OFF
    { 0x0, MP_OPCODE::FrameLoopStart1MTD,998 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag, resetFlag_mp}, //59
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Rpt ,13},  // RPT 6.
    { MP_OPCODE::SeqF, MP_OPCODE::CondLoopEnd1, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag,  failOnFlag_mp}, // Fail On TC_ON
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, matchFailFlag_mp}, // FAIL_SEQF, TC_OFF 70
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag, resetFlag_mp}, //73
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Rpt ,22},
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::SeqF, MP_OPCODE::Jump,  0x5 },  // CJMP index 4????.  MatchLabel
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag,  failOnFlag_mp}, // Fail On TC_ON
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 }
    
};

struct modData_t vldCloopCPUMatchOpcodes_MP_MTD_533M[] = { // Instr Cloop, LOOP_CPU, Match.
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F1 },  // 7
    { 0x0, MP_OPCODE::FrameLoopStart1MTD,98 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::UserFlag1, MP_OPCODE::CondLoopEnd1,  0x0 }, //22
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F2 }, //31
    { 0x0, MP_OPCODE::FrameLoopStart1MTD,48 }, // CLOOPB 50   32
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::UserFlag2, MP_OPCODE::CondLoopEnd1,  0x0 }, // 42
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F3 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::UserFlag3, MP_OPCODE::Jump,  0x4}, //69
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag , MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_CPU },   // loop_cpu 77 use setFlag,  not FrameLoopStart1
    { 0x0, MP_OPCODE::FrameLoopStart1MTD, 0xFFFFF },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::CPUFlag, MP_OPCODE::CondLoopEnd1 , 0xFFF },      // loopend 96
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, matchFailFlag_mp}, // FAIL_SEQF, TC_OFF 105
    { 0x0, MP_OPCODE::FrameLoopStart1MTD,1998 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag, resetFlag_mp}, // 110
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Rpt ,28},  // RPT 30.
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::SeqF, MP_OPCODE::CondLoopEnd1, 0x0 }, // 123
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag,  failOnFlag_mp}, // Fail On TC_ON
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, matchFailFlag_mp}, // FAIL_SEQF, TC_OFF 132
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag, resetFlag_mp}, // 137
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Rpt ,46},   // 145
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::SeqF, MP_OPCODE::Jump,  0x5 },  // CJMP index 4????.  MatchLabel 156
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag,  failOnFlag_mp}, // Fail On TC_ON
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 }

};

unsigned int matchFailFlag = GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_MATCH|GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_TC;
unsigned int resetFlag = GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_SEQF;
unsigned int failOnFlag = GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_IFAIL | GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_TC;

// GX_Pattern1
struct modData_t vldCloopCPUMatchOpcodes_GX[] = { // Instr Cloop, LOOP_CPU, Match.
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, matchFailFlag}, // FAIL_SEQF, TC_OFF
    { 0x0, GX_OPCODE::FrameLoopStart,998 },
    { 0x0, GX_OPCODE::CondClearFlag, resetFlag},
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondRpt, 163 },  // RPT MatchPipeline -- this need caculate value.
    { GX_OPCODE::SeqF, GX_OPCODE::CondLoopEnd, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag,  failOnFlag}, // Fail On TC_ON
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, matchFailFlag}, // FAIL_SEQF, TC_OFF
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag, resetFlag},
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondRpt, 163 },  // RPT MatchPipeline -- this need caculate value.
    { 0x0, GX_OPCODE::Eval, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_SEQF_BIT },  // CJMP index 4????.  MatchLabel
    { GX_OPCODE::CondEval, GX_OPCODE::CondJump, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag,  failOnFlag}, // Fail On TC_ON
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondRpt, 190 }, // RPT SendPipeline ,  GX only PinUsage
    { 0x0, GX_OPCODE::Inc, 0x0 }
};


struct modData_t vldCloopCPUMatchOpcodes_GX_MTD_17M[] = { // Instr Cloop, LOOP_CPU, Match.
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F1 },
    { 0x0, GX_OPCODE::FrameLoopHead,98 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag1, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F2 },
    { 0x0, GX_OPCODE::FrameLoopHead,48 }, // CLOOPB 50
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag2, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F3 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Eval, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F3_BIT },
    { GX_OPCODE::CondEval, GX_OPCODE::CondJump,  0x0}, // 19
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_CPU },
    { 0x0, GX_OPCODE::FrameLoopHead , 0xFFFFF },   // loop_cpu
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::CPUFlag, GX_OPCODE::CondLoopEnd , 0xFFF },      // loopend
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, matchFailFlag}, // FAIL_SEQF, TC_OFF
    { 0x0, GX_OPCODE::FrameLoopHead,498 },
    { 0x0, GX_OPCODE::CondClearFlag, resetFlag}, //30
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondRpt ,4},  // RPT 6.
    { GX_OPCODE::SeqF, GX_OPCODE::CondLoopEnd, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag,  failOnFlag}, // Fail On TC_ON
    { 0x0, GX_OPCODE::CondSetFlag, matchFailFlag}, // FAIL_SEQF
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag, resetFlag}, //39
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondRpt, 7 },  // RPT 9 (MatchPipeline) -- this need caculate value.
    { 0x0, GX_OPCODE::Eval, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_SEQF_BIT },
    { GX_OPCODE::CondEval, GX_OPCODE::CondJump,  0x0 },  // CJMP index 4?????.  MatchLabel
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag,  failOnFlag}, // Fail On TC_ON
    { 0x0, GX_OPCODE::Inc, 0x0 }
};

struct modData_t vldCloopCPUMatchOpcodes_GX_MTD_33M[] = { // Instr Cloop, LOOP_CPU, Match.
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F1 },
    { 0x0, GX_OPCODE::FrameLoopHead,98 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag1, GX_OPCODE::CondLoopEnd,  0x0 }, //12
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F2 }, //17
    { 0x0, GX_OPCODE::FrameLoopHead,48 }, // CLOOPB 50
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag2, GX_OPCODE::CondLoopEnd,  0x0 }, //26
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F3 }, //31
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Eval, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F3_BIT }, //38
    { GX_OPCODE::CondEval, GX_OPCODE::CondJump,  0x0}, //39
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag , GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_CPU}, // loop_cpu 42
    { 0x0, GX_OPCODE::FrameLoopHead, 0xFFFFF},
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::CPUFlag, GX_OPCODE::CondLoopEnd , 0xFFF },      // loopend 51
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, matchFailFlag}, // FAIL_SEQF, TC_OFF 56
    { 0x0, GX_OPCODE::FrameLoopHead,998 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag, resetFlag}, // 59
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondRpt ,13},  // RPT 15. 64
    { GX_OPCODE::SeqF, GX_OPCODE::CondLoopEnd, 0x0 }, // 65
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag,  failOnFlag}, // Fail On TC_ON
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, matchFailFlag}, // FAIL_SEQF, TC_OFF 70
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag, resetFlag}, // 73
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondRpt ,22},  // Rpt 24. 77
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Eval, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_SEQF_BIT },
    { GX_OPCODE::CondEval, GX_OPCODE::CondJump,  0x0 },  // Cond SEQF, CJMP.  MatchLabel
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag,  failOnFlag}, // Fail On TC_ON
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 }
};

// Mix_Pat_DPIN_GX (GX)
struct modData_t vldCloopCPUMatchOpcodes_GX_33M[] = { // Instr Cloop, LOOP_CPU, Match.
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondRpt, 190 }, // RPT SendPipeline, GX/D96 pin usage
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F1 },
    { 0x0, GX_OPCODE::FrameLoopStart,98 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag1, GX_OPCODE::CondLoopEnd,  0x0 }, //12
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F2 }, //18
    { 0x0, GX_OPCODE::FrameLoopStart,48 }, // CLOOPB 50
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag2, GX_OPCODE::CondLoopEnd,  0x0 }, //27
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F3 }, //32
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Eval, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F3_BIT }, // COND F3   35
    { 0x0, GX_OPCODE::Inc, 0x0 }, 
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::CondEval, GX_OPCODE::CondJump,  0x0}, // 40
    { 0x0, GX_OPCODE::Inc, 0x0 }, //  <CJMP>
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag , GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_CPU}, // loop_cpu 43
    { 0x0, GX_OPCODE::FrameLoopStart, 0xFFFFF},
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::CPUFlag, GX_OPCODE::CondLoopEnd , 0xFFF },      // loopend 52
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, matchFailFlag}, // FAIL_SEQF, TC_OFF 57
    { 0x0, GX_OPCODE::FrameLoopStart,998 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag, resetFlag}, // 60
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondRpt, 163 },  // RPT MathPipeLine. GX/D96 pin usage
    { GX_OPCODE::SeqF, GX_OPCODE::CondLoopEnd, 0x0 }, // 66
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag,  failOnFlag}, // Fail On TC_ON
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, matchFailFlag}, // FAIL_SEQF, TC_OFF 71
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag, resetFlag}, // 74
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondRpt, 163 },  // Rpt Pipeline. 78
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Eval, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_SEQF_BIT },
    { GX_OPCODE::CondEval, GX_OPCODE::CondJump,  0x0 },  // Cond SEQF, CJMP.  MatchLabel
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag,  failOnFlag}, // Fail On TC_ON
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 }

};

// Mix_Pat_GX_MP (GX),  Mix_Pat_DPIN_GX_MP (GX)
struct modData_t vldCloopCPUMatchOpcodes_GX_533M[] = { // Instr Cloop, LOOP_CPU, Match. Mixed with MP
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F1 }, // 7
    { 0x0, GX_OPCODE::FrameLoopHead,98 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::FrameLoopHead, 48 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag1, GX_OPCODE::CondLoopEnd, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag1, GX_OPCODE::CondLoopEnd,  0x0 }, // 24
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F2 }, //33
    { 0x0, GX_OPCODE::FrameLoopHead,48 }, // CLOOPB 50
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag2, GX_OPCODE::CondLoopEnd,  0x0 }, //44
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F3 }, //53
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Eval, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F3_BIT }, // 71
    { GX_OPCODE::CondEval, GX_OPCODE::CondJump,  0},
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_CPU}, //77
    { 0x0, GX_OPCODE::FrameLoopHead , 0xFFFFF },   // loop_cpu
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::CPUFlag, GX_OPCODE::CondLoopEnd , 0xFFF },      // loopend 96
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, matchFailFlag}, // FAIL_SEQF, TC_OFF 105
    { 0x0, GX_OPCODE::FrameLoopHead,1998 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag, resetFlag},
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondRpt ,28},  // RPT 30. 120
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::SeqF, GX_OPCODE::CondLoopEnd, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag,  failOnFlag}, // Fail On TC_ON
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, matchFailFlag}, // FAIL_SEQF, TC_OFF
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag, resetFlag},
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondRpt ,46}, //145
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Eval, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_SEQF_BIT },
    { GX_OPCODE::CondEval, GX_OPCODE::CondJump,  0x0 },  // CJMP index 4????.  MatchLabel
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag,  failOnFlag}, // Fail On TC_ON
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 }
};


// Mix_Pat_Kap_GX_MP (GX)
struct modData_t vldCloopCPUMatchOpcodes_Kap_GX[] = { // Instr Cloop, LOOP_CPU, Match. Mixed with MP
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_FRM_START},
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
};

struct modData_t vldCloopCPUMatchOpcodes_Kap_GX_MTD[] = { // Instr Cloop, LOOP_CPU, Match. Mixed with MP
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_FRM_START}, //77
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
};

struct modData_t vldCloopCPUMatchOpcodes_GX_Nested_Loop_17M[] = { // Nested loop
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F1 },
    { 0x0, GX_OPCODE::FrameLoopHead,98 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag1, GX_OPCODE::CondLoopEnd,  0x0 }, //5
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F2 }, //8
    { 0x0, GX_OPCODE::FrameLoopHead,48 }, // CLOOPB 50
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag2, GX_OPCODE::CondLoopEnd,  0x0 }, //27
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F3 }, //15
    { 0x0, GX_OPCODE::FrameLoopHead,98 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F1 }, //21
    { 0x0, GX_OPCODE::FrameLoopHead,48 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag1, GX_OPCODE::CondLoopEnd,  0x0 }, //12
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F2 }, //18
    { 0x0, GX_OPCODE::FrameLoopHead,98 }, // CLOOPB 50
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag2, GX_OPCODE::CondLoopEnd,  0x0 }, //27
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F3 }, //32
    { 0x0, GX_OPCODE::FrameLoopHead,48 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F1 },
    { 0x0, GX_OPCODE::FrameLoopHead,98 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag1, GX_OPCODE::CondLoopEnd,  0x0 }, //12
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F2 }, //18
    { 0x0, GX_OPCODE::FrameLoopHead,48 }, // CLOOPB 50
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag2, GX_OPCODE::CondLoopEnd,  0x0 }, //27
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F3 }, //32
    { 0x0, GX_OPCODE::FrameLoopHead,98 },
    { 0x0, GX_OPCODE::FrameLoopHead,88 },
    { 0x0, GX_OPCODE::FrameLoopHead,78 },
    { 0x0, GX_OPCODE::FrameLoopHead,68 },
    { 0x0, GX_OPCODE::FrameLoopHead,58 },
    { 0x0, GX_OPCODE::FrameLoopHead,48 },
    { 0x0, GX_OPCODE::FrameLoopHead,38 },
    { 0x0, GX_OPCODE::FrameLoopHead,28 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
};

struct modData_t vldCloopCPUMatchOpcodes_GX_Nested_Loop_33M[] = { // Nested Lop.
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F1 },
    { 0x0, GX_OPCODE::FrameLoopHead,98 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag1, GX_OPCODE::CondLoopEnd,  0x0 }, //12
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F2 }, //18
    { 0x0, GX_OPCODE::FrameLoopHead,48 }, // CLOOPB 50
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag2, GX_OPCODE::CondLoopEnd,  0x0 }, //27
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F3 }, //32
    { 0x0, GX_OPCODE::FrameLoopHead,98 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F1 },
    { 0x0, GX_OPCODE::FrameLoopHead,48 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag1, GX_OPCODE::CondLoopEnd,  0x0 }, //12
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F2 }, //18
    { 0x0, GX_OPCODE::FrameLoopHead,98 }, // CLOOPB 50
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag2, GX_OPCODE::CondLoopEnd,  0x0 }, //27
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F3 }, //32
    { 0x0, GX_OPCODE::FrameLoopHead,48 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F1 },
    { 0x0, GX_OPCODE::FrameLoopHead,98 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag1, GX_OPCODE::CondLoopEnd,  0x0 }, //12
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F2 }, //18
    { 0x0, GX_OPCODE::FrameLoopHead,48 }, // CLOOPB 50
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag2, GX_OPCODE::CondLoopEnd,  0x0 }, //27
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F3 }, //32
    { 0x0, GX_OPCODE::FrameLoopHead,98 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::FrameLoopHead,88 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::FrameLoopHead,78 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::FrameLoopHead,68 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::FrameLoopHead,58 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::FrameLoopHead,48 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::FrameLoopHead,38 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::FrameLoopHead,28 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag3, GX_OPCODE::CondLoopEnd,  0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
};

// Mix_Pat_Scan_DPIN_GX (DPIN)
struct modData_t vldScanDpinGx_D96[] = { // Scan DPIN mixed with GX
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return, 8}, // <RPT 10>
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return, 38}, // <RPT 40>
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return, 58}, // <RPT 60>
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ScanRpt, 78}, // <ScanLength 80>
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ScanRpt, 78}, // <ScanLength 80>
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ScanRpt, 78}, // <ScanLength 80>
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 }
};

// Mix_Pat_Scan_DPIN_GX (GX)
struct modData_t vldScanDpinGx_GX[] = { // Scan DPIN mixed with GX
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::CondRpt, 8}, // <RPT 10>
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::CondRpt, 38}, // <RPT 40>
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::CondRpt, 58}, // <RPT 60>
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::CondRpt, 78}, // <ScanLength 80>
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::CondRpt, 78}, // <ScanLength 80>
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::CondRpt, 78}, // <ScanLength 80>
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 }
};

// Mix_Pat_Scan_DPIN (DPIN)
struct modData_t vldScanDpin_D96[] = { // Scan DPIN mixed with GX
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return, 8}, // <RPT 10>
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return, 38}, // <RPT 40>
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return, 58}, // <RPT 60>
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ScanRpt, 78}, // <ScanLength 80>
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
};

// Mix_Pat_Scan_DPIN (GX)
struct modData_t vldScanDpin_GX[] = { // Scan DPIN mixed with GX
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondRpt, 8}, // <RPT 10>
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondRpt, 38}, // <RPT 40>
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondRpt, 58}, // <RPT 60>
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondRpt, 78}, // <ScanLength 80>
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
};

// Mix_Pat_Scan_GX (DPIN)
struct modData_t vldScanGx_DPIN[] = { // Scan DPIN mixed with GX
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Return, 8}, // <RPT 10>
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Return, 38}, // <RPT 40>
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Return, 58}, // <RPT 60>
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Return, 62}, // <ScanLength 64>
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Return, 62}, // <ScanLength 64>
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
    { 0x0,CSCDPIN96PVB::Inc, 0x0 },
};

// Mix_Pat_Scan_GX (GX)
struct modData_t vldScanGx_GX[] = { // Scan DPIN mixed with GX
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::CondRpt, 8}, // <RPT 10>
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::CondRpt, 38}, // <RPT 40>
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::CondRpt, 58}, // <RPT 60>
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::CondRpt, 62}, // <ScanLength 64>
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::CondRpt, 62}, // <ScanLength64>
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
    { 0x0,GX_OPCODE::Inc, 0x0 },
};

static const int dpin_stream = 1;
static const int gx_stream = 2;
static const int mp_stream = 3;

void compareDpinStream(unsigned int *vldStream, unsigned int num_elements)
{
    IMPORT_UT_CONTEXT();
    // get # of opcodes for GX and MP
    int numOpCodes = num_elements;
    for (int ii = 0; ii < numOpCodes; ++ii) {
        unsigned int operand =    (*vldStream & DMDOperandMask);
        ++vldStream;
        // operand/opcode/cond in seond 32 bit word this is only for GX
        // and DPIN
        unsigned int opcode =     (*vldStream  &  DMDOpcodeMask);
        unsigned int condition =  ((*vldStream >> DMDCondShift) & DMDCondMask);
        ++vldStream;

        if( modDataPtr->opCode != opcode )
        {
            std::cout << "Line : " <<std::dec << ii ;
            std::cout << std::showbase << std::hex << " expected opCode ( " << modDataPtr->opCode << " ) != opcode ( " << std::showbase << std::hex<< opcode << " )" << endl;
            vldOpcodeError = true;
        }
        if( modDataPtr->operand != operand )
        {
            std::cout << "Line : " <<std::dec << ii ;
            std::cout << std::showbase << std::hex <<" expected operand ( " << modDataPtr->operand << " ) !=  operand ( " << operand << " )" << endl;
            vldOperandError = true;
        }
        if( modDataPtr->condition != condition)
        {
            std::cout << "Line : " <<std::dec << ii ;
            std::cout << std::showbase << std::hex <<" expected condition( " << modDataPtr->condition<< " ) != condition( " << condition << " )" << endl;
            vldConditionError = true;
        }
#if 0
        if( modDataPtr->fcsetting != fcsetting)
        {
            std::cout << std::showbase << std::hex << "expected fcsetting ( " << modDataPtr->fcsetting << " ) != fcsetting( " << fcsetting << " )" << endl;
            vldFCsettingError = true;
        }
        if( modDataPtr->dcsetting != dcsetting)
        {
            std::cout << std::showbase << std::hex << "expected dcsetting ( " << modDataPtr->dcsetting << " ) != dcsetting( " << dcsetting << " )" << endl;
            vldDCsettingError = true;
        }
#endif
                
        CHECK_EQUAL( modDataPtr->opCode, opcode);
        CHECK_EQUAL( modDataPtr->operand, operand);
        CHECK_EQUAL( modDataPtr->condition, condition);
                
        ++modDataPtr;
    }
    (*++vldStream);
    packetRcvd = true;
}

void compareMPStream(unsigned int *vldStream)
{
    IMPORT_UT_CONTEXT();
    const int MPOperandMask = 0xFFFFF;
    const int MPOpcodeShift = 24;
    const int MPOpcodeMask = 0x1F;
    const int MPCondShift = 29;
    const int MPCondMask = 0x7;
    const int MPDCShift = 21;
    const int MPDCMask = 0x3;

    // get # of opcodes
    int numOpCodes = (*vldStream & 0x000003fff) + 1; // zero based
    for (int ii = 0; ii < numOpCodes; ++ii) {
        ++vldStream;
        unsigned int operand =    (*vldStream &  MPOperandMask);
        unsigned int opcode =     ((*vldStream >> MPOpcodeShift) &  MPOpcodeMask);
        unsigned int condition =  ((*vldStream >> MPCondShift) & MPCondMask);
#if 0
        unsigned int operand =    (*vldStream & 0x000fffff);
        unsigned int fcsetting =  (*vldStream & 0x00300000);
        unsigned int dcsetting =  (*vldStream & 0x00c00000);
        unsigned int opcode =     (*vldStream & 0x1f000000);
        unsigned int condition =  ((*vldStream & 0xe0000000) >> 1);
#endif
        if( modDataPtr->opCode != opcode )
        {
            std::cout << "Line : " <<std::dec << ii ;
            std::cout << std::showbase << std::hex << " expected opCode ( " << modDataPtr->opCode << " ) != opcode ( " << opcode << " )" << endl;
            vldOpcodeError = true;
        }
        if( modDataPtr->operand != operand )
        {
            std::cout << "Line : " <<std::dec << ii ;
            std::cout << std::showbase << std::hex <<" expected operand ( " << modDataPtr->operand << " ) !=  operand ( " << operand << " )" << endl;
            vldOperandError = true;
        }
        if( modDataPtr->condition != condition)
        {
            std::cout << "Line : " <<std::dec << ii ;
            std::cout <<std::showbase << std::hex << " expected condition( " << modDataPtr->condition<< " ) != condition( " << condition << " )" << endl;
            vldConditionError = true;
        }
#if 0
        if( modDataPtr->fcsetting != fcsetting)
        {
            std::cout << std::showbase << std::hex << "expected fcsetting ( " << modDataPtr->fcsetting << " ) != fcsetting( " << fcsetting << " )" << endl;
            vldFCsettingError = true;
        }
        if( modDataPtr->dcsetting != dcsetting)
        {
            std::cout << std::showbase << std::hex << "expected dcsetting ( " << modDataPtr->dcsetting << " ) != dcsetting( " << dcsetting << " )" << endl;
            vldDCsettingError = true;
        }
#endif
                
        CHECK_EQUAL( modDataPtr->opCode, opcode);
        CHECK_EQUAL( modDataPtr->operand, operand);
        CHECK_EQUAL( modDataPtr->condition, condition);
                
        ++modDataPtr;
    }
    if( (*(++vldStream) & 0xf0000000) != 0xe0000000 )  // verify the end marker
    {
        std::cout << "end marker error ( " << std::showbase << std::hex << *vldStream << " )" << endl;
        vldFramingError = true;
    }
    (*++vldStream);
    packetRcvd = true;
}

void compareGXStream(unsigned int *vldStream)
{
    IMPORT_UT_CONTEXT();
    const int GXOperandMask = 0xFFFFF;
    const int GXOpcodeShift = 20;
    const int GXOpcodeMask = 0x1F;
    const int GXCondShift = 25;
    const int GXCondMask = 0x7;
    const int GXDCShift = 28;
    const int GXDCMask = 0x3;

    if ( ( *vldStream & 0xf0000000 ) != 0x60000000 )
        return;
    // get # of opcodes for GX and MP
    int numOpCodes = (*vldStream & 0x000003fff) + 1; // zero based
    for (int ii = 0; ii < numOpCodes; ++ii) {
        ++vldStream;
        // operand/opcode/cond in seond 32 bit word this is only for GX
        ++vldStream;
        unsigned int operand =    (*vldStream &  GXOperandMask);
        unsigned int opcode =     ((*vldStream >> GXOpcodeShift) &  GXOpcodeMask);
        unsigned int condition =  ((*vldStream >> GXCondShift) & GXCondMask);
#if 0
        unsigned int operand =    (*vldStream & 0x000fffff);
        unsigned int fcsetting =  (*vldStream & 0x00300000);
        unsigned int dcsetting =  (*vldStream & 0x00c00000);
        unsigned int opcode =     (*vldStream & 0x1f000000);
        unsigned int condition =  ((*vldStream & 0xe0000000) >> 1);
#endif
        if( modDataPtr->opCode != opcode )
        {
            std::cout << "Line : " <<std::dec << ii ;
            std::cout << std::showbase << std::hex <<" expected opCode ( " << modDataPtr->opCode << " ) != opcode ( " << opcode << " )" << endl;
            vldOpcodeError = true;
        }
        if( modDataPtr->operand != operand )
        {
            std::cout << "Line : " <<std::dec << ii ;
            std::cout << std::showbase << std::hex <<" expected operand ( " << modDataPtr->operand << " ) !=  operand ( " << operand << " )" << endl;
            vldOperandError = true;
        }
        if( modDataPtr->condition != condition)
        {
            std::cout << "Line : " <<std::dec << ii ;
            std::cout << std::showbase << std::hex <<" expected condition( " << modDataPtr->condition<< " ) != condition( " << condition << " )" << endl;
            vldConditionError = true;
        }
#if 0
        if( modDataPtr->fcsetting != fcsetting)
        {
            std::cout << std::showbase << std::hex << "expected fcsetting ( " << modDataPtr->fcsetting << " ) != fcsetting( " << fcsetting << " )" << endl;
            vldFCsettingError = true;
        }
        if( modDataPtr->dcsetting != dcsetting)
        {
            std::cout << std::showbase << std::hex << "expected dcsetting ( " << modDataPtr->dcsetting << " ) != dcsetting( " << dcsetting << " )" << endl;
            vldDCsettingError = true;
        }
#endif
                
        CHECK_EQUAL( modDataPtr->opCode, opcode);
        CHECK_EQUAL( modDataPtr->operand, operand);
        CHECK_EQUAL( modDataPtr->condition, condition);
                
        ++modDataPtr;
    }
    if( (*(++vldStream) & 0xf0000000) != 0xe0000000 )  // verify the end marker
    {
        std::cout << "end marker error ( " << std::showbase << std::hex << *vldStream << " )" << endl;
        vldFramingError = true;
    }
    (*++vldStream);
    packetRcvd = true;
}

// GX opcode
void vldCallback( unsigned int * vldStream, unsigned int len )
{
    IMPORT_UT_CONTEXT();
    static int count = 0;
    static bool testLong = FALSE;
    static int  startMicroInstrLoc = 0;
    int stream_type = 0;

    count++;
    switch (count) {
    case 1: // DPIN only
        modDataPtr = &vldCloopCPUMatchOpcodes_DPIN[0];
        stream_type = dpin_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN only Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    case 2: // MP only
        if ( ( *vldStream & 0xf0000000 ) != 0x60000000 ) {
            count--;
            return;
        }
        modDataPtr = &vldCloopCPUMatchOpcodes_MP[0];
        stream_type = mp_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: MP only Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;
    case 3: // GX only
        modDataPtr = &vldCloopCPUMatchOpcodes_GX[0];
        stream_type = gx_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: GX only Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    case 4: // DPIN_MP - DPIN
        modDataPtr = &vldCloopCPUMatchOpcodes_DPIN_533M[0];
        stream_type = dpin_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_MP - DPIN Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;
    case 5: // DPIN_MP - MP
        if ( ( *vldStream & 0xf0000000 ) != 0x60000000 ) {
            count--;
            return;
        }

        modDataPtr = &vldCloopCPUMatchOpcodes_MP_533M[0];
        stream_type = mp_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_MP - MP Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    case 6: // DPIN_GX - DPIN
        modDataPtr = &vldCloopCPUMatchOpcodes_DPIN_33M[0];
        stream_type = dpin_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX - DPIN Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    case 7: // DPIN_GX - GX
        modDataPtr = &vldCloopCPUMatchOpcodes_GX_33M[0];
        stream_type = gx_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX - GX Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;


    case 8: // Mix_Pat_Scan_DPIN_GX - DPIN
        modDataPtr = &vldScanDpinGx_D96[0];
        stream_type = dpin_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: Mix_Pat_Scan_DPIN_GX - D96 Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;

    case 9: // Mix_Pat_Scan_DPIN_GX - GX
        modDataPtr = &vldScanDpinGx_GX[0];
        stream_type = gx_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: Mix_Pat_Scan_DPIN_GX - GX Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;


    case 10: // Mix_Pat_Scan_DPIN
        modDataPtr = &vldScanDpin_D96[0];
        stream_type = dpin_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: Mix_Pat_Scan_DPIN Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;

    case 11: // Mix_Pat_Scan_DPIN
        modDataPtr = &vldScanDpin_GX[0];
        stream_type = gx_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: Mix_Pat_Scan_DPIN  GX Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;

    case 12: // Mix_Pat_Scan_GX
        modDataPtr = &vldScanGx_DPIN[0];
        stream_type = dpin_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: Mix_Pat_Scan_GX DPIN Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;


    case 13: // Mix_Pat_Scan_GX
        modDataPtr = &vldScanGx_GX[0];
        stream_type = gx_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: Mix_Pat_Scan_GX Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;


    case 14: // GX_MP - GX
        modDataPtr = &vldCloopCPUMatchOpcodes_GX_533M[0];
        stream_type = gx_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: GX_MP - GX Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    case 15: //GX_MP - MP
        if ( ( *vldStream & 0xf0000000 ) != 0x60000000 ) {
            count--;
            return;
        }

        modDataPtr = &vldCloopCPUMatchOpcodes_MP_533M[0];
        stream_type = mp_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: GX_MP - MP Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    case 16: // Kap_GX_MP - GX
        modDataPtr = &vldCloopCPUMatchOpcodes_Kap_GX[0];
        stream_type = gx_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: GX_MP - Kap_GX Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    case 17: //Kap_GX_MP - MP
        if ( ( *vldStream & 0xf0000000 ) != 0x60000000 ) {
            count--;
            return;
        }

        modDataPtr = &vldCloopCPUMatchOpcodes_Kap_MP[0];
        stream_type = mp_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: GX_MP - Kap_MP Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;

    case 18: // DPIN_GX_MP - DPIN
        modDataPtr = &vldCloopCPUMatchOpcodes_DPIN_533M[0];
        stream_type = dpin_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX_MP - DPIN Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    case 19: // DPIN_GX_MP - GX
        modDataPtr = &vldCloopCPUMatchOpcodes_GX_533M[0];
        stream_type = gx_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX_MP - GX Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    case 20: //DPIN_GX_MP - MP
        if ( ( *vldStream & 0xf0000000 ) != 0x60000000 ) {
            count--;
            return;
        }

        modDataPtr = &vldCloopCPUMatchOpcodes_MP_533M[0];
        stream_type = mp_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX_MP - MP Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
        // MTD pattern
    case 21: // MP_MTD - MP_33M
        if ( ( *vldStream & 0xf0000000 ) != 0x60000000 ) {
            count--;
            return;
        }

        modDataPtr = &vldCloopCPUMatchOpcodes_MP_MTD_33M[0];
        stream_type = mp_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: MP_MTD - MP 33M Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    case 22: //MP_MTD- MP_533M
        if ( ( *vldStream & 0xf0000000 ) != 0x60000000 ) {
            count--;
            return;
        }

        modDataPtr = &vldCloopCPUMatchOpcodes_MP_MTD_533M[0];
        stream_type = mp_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: MP_MTD - MP 533M Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;
    case 23: // GX_MTD - GX_33M
        modDataPtr = &vldCloopCPUMatchOpcodes_GX_MTD_33M[0];
        stream_type = gx_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: GX_MTD - GX 33M Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;
    case 24: // GX_MTD - GX_33M
        modDataPtr = &vldCloopCPUMatchOpcodes_GX_MTD_17M[0];
        stream_type = gx_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: GX_MTD - GX 17M Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    case 25: // DPIN_MP_MTD - DPIN_33M
        modDataPtr = &vldCloopCPUMatchOpcodes_DPIN_MTD_33M[0];
        stream_type = dpin_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_MP_MTD - DPIN 33M Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;
    case 26: // DPIN_MP_MTD - MP_533M
        if ( ( *vldStream & 0xf0000000 ) != 0x60000000 ) {
            count--;
            return;
        }

        modDataPtr = &vldCloopCPUMatchOpcodes_MP_MTD_533M[0];
        stream_type = mp_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_MP_MTD - MP 533M Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;
    case 27: //DPIN_GX_MTD - DPIN_17M
        modDataPtr = &vldCloopCPUMatchOpcodes_DPIN_MTD_17M[0];
        stream_type = dpin_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX_MTD - DPIN 17M Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;
    case 28: // DPIN_GX_MTD - GX_33M
        modDataPtr = &vldCloopCPUMatchOpcodes_GX_MTD_33M[0];
        stream_type = gx_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX_MTD - GX 33M Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;
    case 29: // GX_MP_MTD - GX_33M
        modDataPtr = &vldCloopCPUMatchOpcodes_GX_MTD_33M[0];
        stream_type = gx_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: GX_MP_MTD - GX 33M Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;
    case 30: // GX_MP_MTD - MP_533M
        if ( ( *vldStream & 0xf0000000 ) != 0x60000000 ) {
            count--;
            return;
        }

        modDataPtr = &vldCloopCPUMatchOpcodes_MP_MTD_533M[0];
        stream_type = mp_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: GX_MP_MTD - MP 533M Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;
    case 31: // Kap_GX_MP_MTD - GX_33M
        modDataPtr = &vldCloopCPUMatchOpcodes_Kap_GX_MTD[0];
        stream_type = gx_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: GX_MP_MTD - Kap_GX_MTD Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;


    case 32: // Kap_GX_MP_MTD - MP_533M
        if ( ( *vldStream & 0xf0000000 ) != 0x60000000 ) {
            count--;
            return;
        }

        modDataPtr = &vldCloopCPUMatchOpcodes_Kap_MP_MTD[0];
        stream_type = mp_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: GX_MP_MTD - Kap_MP_MTD Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;

    case 33: // DPIN_GX_MP_MTD - DPIN_17M
        modDataPtr = &vldCloopCPUMatchOpcodes_DPIN_MTD_17M[0];
        stream_type = dpin_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX_MP_MTD - DPIN 17M Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;
    case 34: //DPIN_GX_MP_MTD - GX_33M
        modDataPtr = &vldCloopCPUMatchOpcodes_GX_MTD_33M[0];
        stream_type = gx_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX_MP_MTD - GX 33M Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;
    case 35: // DPIN_GX_MP_MTD - MP_533M
        if ( ( *vldStream & 0xf0000000 ) != 0x60000000 ) {
            count--;
            return;
        }

        modDataPtr = &vldCloopCPUMatchOpcodes_MP_MTD_533M[0];
        stream_type = mp_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX_MP_MTD - MP 533M Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;
    case 36: // GX_Nested_Loop_MTD - GX_17M
        modDataPtr = &vldCloopCPUMatchOpcodes_GX_Nested_Loop_33M[0];
        stream_type = gx_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: GX_Nested_Loop_MTD - GX_17M Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    case 37: // GX_Nested_Loop_MTD - GX_17M
        modDataPtr = &vldCloopCPUMatchOpcodes_GX_Nested_Loop_17M[0];
        stream_type = gx_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: GX_Nested_Loop_MTD - GX_33M Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    default:
        break;
    }

    if (modDataPtr == NULL) {
        return;
    }
    if ( stream_type == dpin_stream ) {
        compareDpinStream(vldStream, len);
    }
    else if ( stream_type == mp_stream) {
        compareMPStream(vldStream);
    }
    else if ( stream_type == gx_stream ) {
        compareGXStream(vldStream);
    }
}

TEST(DPIN_GX_MP_LoopKapMatchVld1)
{

    BoolM flags;
    BoolM status;

    cout << "---------------------------------------------" << endl;
    cout << " Start of Micro Instruction Tests (VLD) - DPIN_GX_MP " << endl;
    cout << "---------------------------------------------" << endl;

    //UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    GX_PatternLV::testPortRegisterVldCallback( &vldCallback );
    MP_PatternLV::testPortRegisterVldCallback( &vldCallback );
    DMD_PatternLV::testPortRegisterVldCallback( &vldCallback );
    vldOpcodeError = false;
    vldOperandError = false;
    vldConditionError = false;
    vldDCsettingError = false;
    vldFCsettingError = false;
    vldFramingError = false;
    {
        UnitTestSetupObjects setupObjects1 ("DPTestGroup__0", "DPPatSetup1","Mask1", "pwt_levels1");
        CHECK (setupObjects1.Valid());
        if (!setupObjects1.Valid()) return;
        //DIGITAL.ExecutePattern(StringS("DPPatBurst1"));
    }
    {
        UnitTestSetupObjects setupObjects2 ("MPTestGroup__0", "MPPatSetup1","Mask1", "pwt_levels1");
        CHECK (setupObjects2.Valid());
        if (!setupObjects2.Valid()) return;
    }
    {
        UnitTestSetupObjects setupObjects3 ("GXTestGroup__0", "GXPatSetup1","Mask1", "pwt_levels1");
        CHECK (setupObjects3.Valid());
        if (!setupObjects3.Valid()) return;
    }
    {
        UnitTestSetupObjects setupObjects4 ("DPIN_MPTestGroup__0", "MixPatSetup_DPIN_MP","Mask1", "pwt_levels1");
        CHECK (setupObjects4.Valid());
        if (!setupObjects4.Valid()) return;
    }
    {
        UnitTestSetupObjects setupObjects5 ("DPIN_GXTestGroup__0", "MixPatSetup_DPIN_GX","Mask1", "pwt_levels1");
        CHECK (setupObjects5.Valid());
        if (!setupObjects5.Valid()) return;
		cout <<"--------------------------------------------------"<< endl;
		cout <<"Data Sequencer Negative Test For Mixed DPIN and GX"<< endl;
		cout <<"--------------------------------------------------"<< endl;
		PinML all_pins =  RunTime.GetActivePatternSetup().GetPatternPins();
		SEQ.BeginRecording ("NegTest");
		DIGITAL.SetVih (all_pins, 2.0);
		DIGITAL.SetVil (all_pins, 1.0); 
		// FloatM1D vih = DIGITAL.GetVih (all_pins);
		// FloatM1D vil = DIGITAL.GetVil (all_pins);
		DIGITAL.SetDriveMode (all_pins, DIGITAL_DRV_MODE_LOW);
		//DigitalDrvModeM1D drv_mode = DIGITAL.GetDriveMode (all_pins);
		SEQ.EndRecording();
		cout <<"----------------End-------------------------------"<< endl;
    }
    {
        UnitTestSetupObjects setupObjects6 ("GX_MPTestGroup__0", "MixPatSetup_GX_MP", "Mask1", "pwt_levels1");
        CHECK (setupObjects6.Valid());
        if (!setupObjects6.Valid()) return;
    }
    {
        UnitTestSetupObjects setupObjects7 ("DPIN_GX_MPTestGroup__0", "MixPatSetup_DPIN_GX_MP", "Mask1", "pwt_levels1");
        CHECK (setupObjects7.Valid());
        if (!setupObjects7.Valid()) return;
    }
    {
        UnitTestSetupObjects setupObjects8 ("MP_MTDTestGroup__0", "MPPatSetup1_MTD");
        CHECK (setupObjects8.Valid());
        if (!setupObjects8.Valid()) return;
    }
    {
        UnitTestSetupObjects setupObjects9 ("GX_MTDTestGroup__0", "GXPatSetup1_MTD");
        CHECK (setupObjects9.Valid());
        if (!setupObjects9.Valid()) return;
    }
    {
        UnitTestSetupObjects setupObjects10 ("DPIN_MP_MTDTestGroup__0", "MixPatSetup_DPIN_MP_MTD");
        CHECK (setupObjects10.Valid());
        if (!setupObjects10.Valid()) return;
    }
    {
        UnitTestSetupObjects setupObjects11 ("DPIN_GX_MTDTestGroup__0","MixPatSetup_DPIN_GX_MTD");
        CHECK (setupObjects11.Valid());
        if (!setupObjects11.Valid()) return;
    }
    {
        UnitTestSetupObjects setupObjects12 ("GX_MP_MTDTestGroup__0", "MixPatSetup_GX_MP_MTD");
        CHECK (setupObjects12.Valid());
        if (!setupObjects12.Valid()) return;
    }
    {
        UnitTestSetupObjects setupObjects13 ("DPIN_GX_MP_MTDTestGroup__0", "MixPatSetup_DPIN_GX_MP_MTD");
        CHECK (setupObjects13.Valid());
        if (!setupObjects13.Valid()) return;
    }
    {
        UnitTestSetupObjects setupObjects14 ("GX_Nested_Loop_MTDTestGroup__0", "GXPatSetup1_Nested_Loop_MTD");
        CHECK (setupObjects14.Valid());
        if (!setupObjects14.Valid()) return;
    }
}

struct modData_t vldPat_DPIN_GX_MP_Mod_Edit_DPIN[] = { // DPIN mixed with MP 533M
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_F1 },  // 7
    { 0x0, CSCDPIN96PVB::FrmLoopHead1,98 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::FrmLoopHead2, 48 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_F1_BIT },
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::LoopEnd2, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_F1_BIT },
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::LoopEnd1,  0x0 }, //22
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_F2 }, //32
    { 0x0, CSCDPIN96PVB::FrmLoopHead1,48 }, // CLOOPB 50
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_F2_BIT },
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::LoopEnd1,  0x0 }, // 43
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag , FLAG_CPU },   // loop_cpu 77
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_FRM_START }, // why not LoopStart1
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Eval, FLAG_CPU_BIT }, // 95
    { CSCDPIN96PVB::CondEval, CSCDPIN96PVB::Jump , 0x0 },      // loopend
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_MATCH | FLAG_TCI}, // FAIL_SEQF, TC_OFF
    { 0x0, CSCDPIN96PVB::FrmLoopHead1,1998 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag, FLAG_SEQF},
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return ,28},  // RPT 30.
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { CSCDPIN96PVB::CondSeqF, CSCDPIN96PVB::LoopEnd1, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag,  FLAG_IFAIL | FLAG_TCI}, // Fail On TC_ON
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::SetFlag, FLAG_MATCH | FLAG_TCI}, // FAIL_SEQF, TC_OFF
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag, FLAG_SEQF},
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return ,46},
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { CSCDPIN96PVB::CondSeqF, CSCDPIN96PVB::Jump,  0x0 },  // CJMP index 4????.  MatchLabel
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::ClearFlag,  FLAG_IFAIL | FLAG_TCI}, // Fail On TC_ON
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 }
};

// Mix_Pat_DPIN_GX_MP  GX
struct modData_t vldPat_DPIN_GX_MP_Mod_Edit_GX[] = { // Instr Cloop, Loop_Cpu, Match. Mixed With Mp
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F1 }, // 7
    { 0x0, GX_OPCODE::FrameLoopHead,98 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::FrameLoopHead, 48 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag1, GX_OPCODE::CondLoopEnd, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag1, GX_OPCODE::CondLoopEnd,  0x0 }, // 24
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F2 }, //33
    { 0x0, GX_OPCODE::FrameLoopHead,48 }, // CLOOPB 50
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::UserFlag2, GX_OPCODE::CondLoopEnd,  0x0 }, //44
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_CPU}, //77
    { 0x0, GX_OPCODE::FrameLoopHead , 0xFFFFF },   // loop_cpu
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::CPUFlag, GX_OPCODE::CondLoopEnd , 0xFFF },      // loopend 96
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, matchFailFlag}, // FAIL_SEQF, TC_OFF 105
    { 0x0, GX_OPCODE::FrameLoopHead,1998 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag, resetFlag},
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondRpt ,28},  // RPT 30. 120
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { GX_OPCODE::SeqF, GX_OPCODE::CondLoopEnd, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag,  failOnFlag}, // Fail On TC_ON
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondSetFlag, matchFailFlag}, // FAIL_SEQF, TC_OFF
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag, resetFlag},
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondRpt ,46}, //145
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Eval, GX_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_SEQF_BIT },
    { GX_OPCODE::CondEval, GX_OPCODE::CondJump,  0x0 },  // CJMP index 4????.  MatchLabel
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::CondClearFlag,  failOnFlag}, // Fail On TC_ON
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 },
    { 0x0, GX_OPCODE::Inc, 0x0 }
};

// Mix_Pat_DPIN_MP  (MP),   Mix_Pat_DPIN_GX_MP (MP)
struct modData_t vldPat_DPIN_GX_MP_Mod_Edit_MP[] = { // MP mixed with DPIN/GX
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F1 },  // 7
    { 0x0, MP_OPCODE::FrameLoopStart1MTD,98 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::FrameLoopStart2MTD, 48 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::UserFlag1, MP_OPCODE::CondLoopEnd2, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::UserFlag1, MP_OPCODE::CondLoopEnd1,  0x0 }, //22
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_F2 }, //31
    { 0x0, MP_OPCODE::FrameLoopStart1MTD,48 }, // CLOOPB 50   32
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::UserFlag2, MP_OPCODE::CondLoopEnd1,  0x0 }, // 42
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag , MP_OPCODE::SEQ_STAT_FLG::SEQ_STAT_FLG_CPU },   // loop_cpu 77 use setFlag,  not FrameLoopStart1
    { 0x0, MP_OPCODE::FrameLoopStart1MTD, 0xFFFFF },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::CPUFlag, MP_OPCODE::CondLoopEnd1 , 0xFFF },      // loopend 96
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, matchFailFlag_mp}, // FAIL_SEQF, TC_OFF 105
    { 0x0, MP_OPCODE::FrameLoopStart1MTD,1998 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag, resetFlag_mp}, // 110
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Rpt ,28},  // RPT 30.
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::SeqF, MP_OPCODE::CondLoopEnd1, 0x0 }, // 123
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag,  failOnFlag_mp}, // Fail On TC_ON
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, matchFailFlag_mp}, // FAIL_SEQF, TC_OFF 132
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag, resetFlag_mp}, // 137
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Rpt ,46},   // 145
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { MP_OPCODE::SeqF, MP_OPCODE::Jump,  0x4 },  // CJMP index 4????.  MatchLabel 156
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag,  failOnFlag_mp}, // Fail On TC_ON
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 }
};

void vldIncremalChangeCallback( unsigned int * vldStream, unsigned int len )
{
    IMPORT_UT_CONTEXT();
    static int count = 0;
    static bool testLong = FALSE;
    static int  startMicroInstrLoc = 0;
    int stream_type = 0;
    if (( *vldStream & 0xf0000000 ) == 0x90000000 ) return;

    count++;
    switch (count) {
    case 1: // DPIN_GX_MP - DPIN
        modDataPtr = &vldPat_DPIN_GX_MP_Mod_Edit_DPIN[0];
        stream_type = dpin_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX_MP after dekete DPIN Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    case 2: // DPIN_GX_MP - GX
        modDataPtr = &vldPat_DPIN_GX_MP_Mod_Edit_GX[0];
        stream_type = gx_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX_MP - after dekete  GX Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    case 3: //DPIN_GX_MP - MP
        if ( ( *vldStream & 0xf0000000 ) != 0x60000000 ) {
            count--;
            return;
        }

        modDataPtr = &vldPat_DPIN_GX_MP_Mod_Edit_MP[0];
        stream_type = mp_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX_MP - after dekete  MP Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    default:
        break;
    }

    if (modDataPtr == NULL) {
        return;
    }
    if ( stream_type == dpin_stream ) {
        compareDpinStream(vldStream, len);
    }
    else if ( stream_type == mp_stream) {
        compareMPStream(vldStream);
    }
    else if ( stream_type == gx_stream ) {
        compareGXStream(vldStream);
    }
}

void vldIncremalChangeOrigCallback( unsigned int * vldStream, unsigned int len )
{
    IMPORT_UT_CONTEXT();
    static int count = 0;
    static bool testLong = FALSE;
    static int  startMicroInstrLoc = 0;
    int stream_type = 0;
    if (( *vldStream & 0xf0000000 ) == 0x90000000 ) return;

    count++;
    switch (count) {
    case 1: // DPIN_GX_MP - DPIN
        modDataPtr = &vldCloopCPUMatchOpcodes_DPIN_533M[0];
        stream_type = dpin_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX_MP after dekete DPIN Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    case 2: // DPIN_GX_MP - GX
        modDataPtr = &vldCloopCPUMatchOpcodes_GX_533M[0];
        stream_type = gx_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX_MP - after dekete  GX Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    case 3: //DPIN_GX_MP - MP
        if ( ( *vldStream & 0xf0000000 ) != 0x60000000 ) {
            count--;
            return;
        }

        modDataPtr = &vldCloopCPUMatchOpcodes_MP_533M[0];
        stream_type = mp_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX_MP - after dekete  MP Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    default:
        break;
    }

    if (modDataPtr == NULL) {
        return;
    }
    if ( stream_type == dpin_stream ) {
        compareDpinStream(vldStream, len);
    }
    else if ( stream_type == mp_stream) {
        compareMPStream(vldStream);
    }
    else if ( stream_type == gx_stream ) {
        compareGXStream(vldStream);
    }
}

TEST(DPIN_GX_MP_IncEdit)
{

    cout << "---------------------------------------------" << endl;
    cout << " Start of Incremental Edit Tests (VLD) - DPIN_GX_MP " << endl;
    cout << "---------------------------------------------" << endl;

    GX_PatternLV::testPortRegisterVldCallback( &vldIncremalChangeCallback );
    MP_PatternLV::testPortRegisterVldCallback( &vldIncremalChangeCallback );
    DMD_PatternLV::testPortRegisterVldCallback( &vldIncremalChangeCallback );

    UnitTestSetupObjects setupObjects7 ("DPIN_GX_MPTestGroup__0", "MixPatSetup_DPIN_GX_MP", "Mask1", "pwt_levels1");
    CHECK (setupObjects7.Valid());
    if (!setupObjects7.Valid()) return;


    EVO_TIPattern *vpat = (EVO_TIPattern*) TR_FindSymbol ( "Mix_Pat_DPIN_GX_MP", EV_TI_PATTERN);
    CHECK(vpat != NULL);
    PatternLV* generic_patlv = vpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);
    int patid = vpat->GetTIPatternID();


    UTLPatternSupport utlpat(patid);
    const UTLDigitalSlice digSlice(0,1);

    // Get GX_PatternLV object
    unsigned int gx_digital_typeid = UTLPatternSupport::GetDigitalTypeId("GX");
    UTLPatternType GxPatType(GX_PAT, gx_digital_typeid, 1);
    UTLInstrPatVarSupport GX_utlpatlv = utlpat.GetTranslatedPatternVar(digSlice, GxPatType);

    GX_PatternLV* gxPatLV = GX_PatternLVManager::Instance()->GetPatternLV(GX_utlpatlv.GetID());
    CHECK(gxPatLV != NULL);


    // Get MP_PatternLV object
    unsigned int mp_digital_typeid = UTLPatternSupport::GetDigitalTypeId("MP");
    UTLPatternType MPPatType(MP_PAT, mp_digital_typeid, 8);
    const UTLDigitalSlice MPdigSlice(0,8);
     UTLInstrPatVarSupport MP_utlpatlv = utlpat.GetTranslatedPatternVar(MPdigSlice, MPPatType);

    MP_PatternLV* mpPatLV = MP_PatternLVManager::Instance()->GetPatternLV(MP_utlpatlv.GetID());
    CHECK(mpPatLV != NULL);


    // Get DMD_PatternLV object
    unsigned int dmd_digital_typeid = UTLPatternSupport::GetDigitalTypeId("D96");
    UTLPatternType DMDPatType(D96_PAT, dmd_digital_typeid, 1);
    UTLInstrPatVarSupport DMD_utlpatlv = utlpat.GetTranslatedPatternVar(digSlice, DMDPatType);

    DMD_PatternLV* dmdPatLV = DMD_PatternLVManager::Instance()->GetPatternLV(DMD_utlpatlv.GetID());
    CHECK(dmdPatLV != NULL);

    int origPatSize = 163;
    int dmdPatternSize = dmdPatLV->GetPatternSize();
    CHECK_EQUAL(dmdPatternSize, origPatSize);

    int mpPatternSize = mpPatLV->GetPatternSize();
    CHECK_EQUAL(mpPatternSize, origPatSize*8);

    int gxPatternSize = gxPatLV->GetPatternSize();
    CHECK_EQUAL(gxPatternSize, origPatSize);


    // Execute the pattern
    DIGITAL.TestPattern(StringS("Mix_Pat_DPIN_GX_MP"));


    // Delete 20 vectors starting at vector 51
    generic_patlv->DeleteVector(51, 20);

    // Execute the pattern  (compare micro-inst during load
    DIGITAL.TestPattern(StringS("Mix_Pat_DPIN_GX_MP"));

    // Check pattern size
    dmdPatternSize = dmdPatLV->GetPatternSize();
    CHECK_EQUAL(dmdPatternSize, origPatSize-20);

    mpPatternSize = mpPatLV->GetPatternSize();
    CHECK_EQUAL(mpPatternSize, (origPatSize-20)*8);

    gxPatternSize = gxPatLV->GetPatternSize();
    CHECK_EQUAL(gxPatternSize, origPatSize-20);

    // put the original pattern back (revert the pattern object to the original upf file contents).
    const char* upfPath = vpat->GetOrigEpfPathName();
    CHECK(upfPath != NULL);
    const char* unoPath = vpat->GetEvoPathName();
    CHECK(unoPath != NULL);
    const char* fileName = vpat->GetFileName();
    CHECK(fileName != NULL);
    EV_Cpgid cpgid = vpat->GetCpgid();
    const char* pgname = cpgid.GetName();

    int istatus = vpat->RemapPattern(upfPath, unoPath, fileName, pgname, 0);
    CHECK(istatus == 0);


    // change vld stream compare back to orig patterns.
    GX_PatternLV::testPortRegisterVldCallback( &vldIncremalChangeOrigCallback );
    MP_PatternLV::testPortRegisterVldCallback( &vldIncremalChangeOrigCallback );
    DMD_PatternLV::testPortRegisterVldCallback( &vldIncremalChangeOrigCallback );

    // Execute the pattern  (compare micro-inst during load
    DIGITAL.TestPattern(StringS("Mix_Pat_DPIN_GX_MP"));

    // Check pattern size

    dmdPatternSize = dmdPatLV->GetPatternSize();
    CHECK_EQUAL(dmdPatternSize, origPatSize);

    mpPatternSize = mpPatLV->GetPatternSize();
    CHECK_EQUAL(mpPatternSize, origPatSize*8);

    gxPatternSize = gxPatLV->GetPatternSize();
    CHECK_EQUAL(gxPatternSize, origPatSize);

}



//  MP_Pattern1
struct modData_t vldPat_MP_Mod_Edit_MP[] = { // Instr Cloop, LOOP_CPU, Match.
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, matchFailFlag_mp}, // FAIL_SEQF, TC_OFF
    { 0x0, MP_OPCODE::FrameLoopStart1,1998 }, //CLOOPB 2000
    { 0x0, MP_OPCODE::CondClearFlag, resetFlag_mp}, // RESERFLAG(SEQF)
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Rpt, 128 },  // RPT MatchPipeline -- this need caculate value.
    { MP_OPCODE::SeqF, MP_OPCODE::CondLoopEnd1, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag,  failOnFlag_mp}, // Fail On TC_ON
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 }
};



struct modData_t vldPat_MP_Mod_Edit2_MP[] = { // Instr Cloop, LOOP_CPU, Match.
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondSetFlag, matchFailFlag_mp}, // FAIL_SEQF, TC_OFF
    { 0x0, MP_OPCODE::FrameLoopStart1,1998 }, //CLOOPB 2000
    { 0x0, MP_OPCODE::CondClearFlag, resetFlag_mp}, // RESERFLAG(SEQF)
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Rpt, 128 },  // RPT MatchPipeline -- this need caculate value.
    { MP_OPCODE::SeqF, MP_OPCODE::CondLoopEnd1, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::CondClearFlag,  failOnFlag_mp}, // Fail On TC_ON
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 }
};

void vldMPIncrementalChangeCallback( unsigned int * vldStream, unsigned int len )
{
    IMPORT_UT_CONTEXT();
    static int count = 0;
    static bool testLong = FALSE;
    static int  startMicroInstrLoc = 0;
    int stream_type = 0;
    if (( *vldStream & 0xf0000000 ) == 0x90000000 ) return;

    count++;
    switch (count) {

    case 1: // MP_Pattern1 delete vectors
        if ( ( *vldStream & 0xf0000000 ) != 0x60000000 ) {
            count--;
            return;
        }

        modDataPtr = &vldPat_MP_Mod_Edit_MP[0];
        stream_type = mp_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: MP_Pattern - after delete  MP Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;

    case 2: // MP_Pattern1
        if ( ( *vldStream & 0xf0000000 ) != 0x60000000 ) {
            count--;
            return;
        }

        modDataPtr = &vldPat_MP_Mod_Edit2_MP[0];
        stream_type = mp_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: MP_Pattern1 - after insert  MP Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;

    case 3: //MP_Pattern1 orig pattern
        if ( ( *vldStream & 0xf0000000 ) != 0x60000000 ) {
            count--;
            return;
        }

        modDataPtr = &vldCloopCPUMatchOpcodes_MP[0];
        stream_type = mp_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: MP_Pattern1 orig  MP Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;


    default:
        break;
    }

    if (modDataPtr == NULL) {
        return;
    }
    if ( stream_type == mp_stream)
        compareMPStream(vldStream);
}

TEST(MP_IncEdit)
{

    cout << "---------------------------------------------" << endl;
    cout << " Start of Incremental Edit Tests (VLD) - MP Pattern " << endl;
    cout << "---------------------------------------------" << endl;

    MP_PatternLV::testPortRegisterVldCallback( &vldMPIncrementalChangeCallback);

    UnitTestSetupObjects setupObjects7 ("MPTestGroup__0", "MPPatSetup1", "Mask1", "pwt_levels1");
    CHECK (setupObjects7.Valid());
    if (!setupObjects7.Valid()) return;


    EVO_TIPattern *vpat = (EVO_TIPattern*) TR_FindSymbol ( "MP_Pattern1", EV_TI_PATTERN);
    CHECK(vpat != NULL);
    PatternLV* generic_patlv = vpat->GetGenericPatternLVI(0);
    CHECK(generic_patlv != NULL);
    int patid = vpat->GetTIPatternID();


    UTLPatternSupport utlpat(patid);

    // Get MP_PatternLV object
    unsigned int mp_digital_typeid = UTLPatternSupport::GetDigitalTypeId("MP");
    UTLPatternType MPPatType(MP_PAT, mp_digital_typeid, 8);
    const UTLDigitalSlice MPdigSlice(0,8);
    UTLInstrPatVarSupport MP_utlpatlv = utlpat.GetTranslatedPatternVar(MPdigSlice, MPPatType);

    MP_PatternLV* mpPatLV = MP_PatternLVManager::Instance()->GetPatternLV(MP_utlpatlv.GetID());
    CHECK(mpPatLV != NULL);


    int origPatSize = 42;
    int mpPatternSize = mpPatLV->GetPatternSize();
    CHECK_EQUAL(mpPatternSize, origPatSize*8);

    // Execute the pattern
    DIGITAL.TestPattern(StringS("MP_Pattern1"));

    cout << "---------------------------------------------" << endl;
    cout << " Delete vectors 6-10 - MP Pattern " << endl;
    cout << "---------------------------------------------" << endl;

    // Delete 4 vectors starting at vector 6
    generic_patlv->DeleteVector(6, 4);

    // Execute the pattern  (compare micro-inst during load
    DIGITAL.TestPattern(StringS("MP_Pattern1"));

    // Check pattern size
    mpPatternSize = mpPatLV->GetPatternSize();
    CHECK_EQUAL(mpPatternSize, (origPatSize-4)*8);

    // insert 8 vectors back into the pattern
    int istatus = generic_patlv->InsertVector(30,8);

    // set the aliases for the newly inserted vectors.
    std::string newVector = "11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111 HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH";
    for (int offset = 0; offset < 8; offset++) {
        bool status = generic_patlv->SetVectorAliases(30+offset, newVector);
        CHECK(status = true);
    }


    cout << "---------------------------------------------" << endl;
    cout << " Insert vectors 30-38- MP Pattern1 " << endl;
    cout << "---------------------------------------------" << endl;

    DIGITAL.TestPattern(StringS("MP_Pattern1"));


    // Check pattern size
    mpPatternSize = mpPatLV->GetPatternSize();
    //    CHECK_EQUAL(mpPatternSize, (origPatSize+4)*8);


    // put the original pattern back (revert the pattern object to the original upf file contents).
    const char* upfPath = vpat->GetOrigEpfPathName();
    CHECK(upfPath != NULL);
    const char* unoPath = vpat->GetEvoPathName();
    CHECK(unoPath != NULL);
    const char* fileName = vpat->GetFileName();
    CHECK(fileName != NULL);
    EV_Cpgid cpgid = vpat->GetCpgid();
    const char* pgname = cpgid.GetName();

    istatus = vpat->RemapPattern(upfPath, unoPath, fileName, pgname, 0);
    CHECK(istatus == 0);

    cout << "---------------------------------------------" << endl;
    cout << " Back to original pattern - MP Pattern1 " << endl;
    cout << "---------------------------------------------" << endl;

    // Execute the pattern  (compare micro-inst during load
    DIGITAL.TestPattern(StringS("MP_Pattern1"));

    // Check pattern size

    mpPatternSize = mpPatLV->GetPatternSize();
    //    CHECK_EQUAL(mpPatternSize, origPatSize*8);
}

namespace {

    //--------------------------------------------------------------------------
    class RedirectPrintf
    {
    public:
        RedirectPrintf(const char* outFile)
        {
            IMPORT_UT_CONTEXT();
            save_stdout = stdout;
            fp = fopen(outFile, "w");
            CHECK_ABORT_FAIL(fp != NULL);
            stdout = fp;
        }
        ~RedirectPrintf()
        {
            stdout = save_stdout;
            fclose(fp);
        }
    private:
        FILE *fp;
        FILE *save_stdout;
    };

    //--------------------------------------------------------------------------
    class CheckReport
    {
    public:
        CheckReport(const char* patsetup)
        {
            IMPORT_UT_CONTEXT();

            EVO_PatSetup* pat_setup = (EVO_PatSetup*)TR_FindSymbol(patsetup, EV_PAT_SETUP);
            CHECK_ABORT_FAIL(pat_setup != NULL);

            // For debugging just run the report without redirecting to file and/or checking gold file.
            static bool skipRedirect = !!::getenv("SKIP_REDIRECT");
            static bool skipCheck    = !!::getenv("SKIP_CHECK");

            std::stringstream reportName, goldName;
            reportName << "ResourceReport_" << patsetup << ".txt";
            goldName << reportName.str() << ".gold";

            if(!skipRedirect) {
                // Pattern report uses std::cout and is checked by this unit test.
                // RedirectCout constructor will re-direct cout to a file.
                // RedirectCout destructor will restore cout.
                RedirectCout rco(reportName.str().c_str());
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }
            else {
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }

            if(skipRedirect || skipCheck)
                return;

            // Check that the files match
            std::stringstream cmd;
            cmd << "diff -q " << reportName.str().c_str() << " " << goldName.str().c_str();
            CHECK(system(cmd.str().c_str()) == 0);
        }

    private:
        class RedirectCout
        {
        public:
            RedirectCout(const char* outFile)
            {
                fileOFS.open (outFile);
                backupSB = std::cout.rdbuf();
                std::streambuf *fileSB = fileOFS.rdbuf();
                std::cout.rdbuf(fileSB);
            }
            ~RedirectCout()
            {
                std::cout.rdbuf(backupSB);
                fileOFS.close();
            }
        private:
            std::streambuf *backupSB;
            std::ofstream fileOFS;
        };
    };
};

TEST(ResourceReportTest)
{
    cout << "---------------------------------------------" << endl;
    cout << " Start of Resource Report Test" << endl;
    cout << "---------------------------------------------" << endl;

    {
        UnitTestSetupObjects setupObjects1 ("DPTestGroup__0", "DPPatSetup1","Mask1", "pwt_levels1");
        CHECK(setupObjects1.Valid());
        DIGITAL.ExecutePattern(StringS("DPPatBurst1"));
        CheckReport("DPPatSetup1");
    }

    {
        UnitTestSetupObjects setupObjects2 ("MPTestGroup__0", "MPPatSetup1","Mask1", "pwt_levels1");
        CHECK(setupObjects2.Valid());
        CheckReport("MPPatSetup1");
    }

    {
        UnitTestSetupObjects setupObjects3 ("GXTestGroup__0", "GXPatSetup1","Mask1", "pwt_levels1");
        CHECK(setupObjects3.Valid());
        CheckReport("GXPatSetup1");
    }

    {
        UnitTestSetupObjects setupObjects4 ("DPIN_MPTestGroup__0", "MixPatSetup_DPIN_MP","Mask1", "pwt_levels1");
        CHECK(setupObjects4.Valid());
        DIGITAL.ExecutePattern(StringS("PatBurstDpinMp"));
        CheckReport("MixPatSetup_DPIN_MP");
    }

    {
        UnitTestSetupObjects setupObjects5 ("DPIN_GXTestGroup__0", "MixPatSetup_DPIN_GX","Mask1", "pwt_levels1");
        CHECK(setupObjects5.Valid());
        DIGITAL.ExecutePattern(StringS("PatBurstDpinGx"));
        CheckReport("MixPatSetup_DPIN_GX");
    }

    {
        UnitTestSetupObjects setupObjects6 ("GX_MPTestGroup__0", "MixPatSetup_GX_MP", "Mask1", "pwt_levels1");
        CHECK(setupObjects6.Valid());
        CheckReport("MixPatSetup_GX_MP");
    }

    {
        UnitTestSetupObjects setupObjects7 ("DPIN_GX_MPTestGroup__0", "MixPatSetup_DPIN_GX_MP", "Mask1", "pwt_levels1");
        CHECK(setupObjects7.Valid());
        DIGITAL.ExecutePattern(StringS("PatBurstDpinGxMp"));
        CheckReport("MixPatSetup_DPIN_GX_MP");
    }

    {
        UnitTestSetupObjects setupObjects8 ("MP_MTDTestGroup__0", "MPPatSetup1_MTD");
        CHECK(setupObjects8.Valid());
        CheckReport("MPPatSetup1_MTD");
    }

    {
        UnitTestSetupObjects setupObjects9 ("GX_MTDTestGroup__0", "GXPatSetup1_MTD");
        CHECK(setupObjects9.Valid());
        CheckReport("GXPatSetup1_MTD");
    }

    {
        UnitTestSetupObjects setupObjects10 ("DPIN_MP_MTDTestGroup__0", "MixPatSetup_DPIN_MP_MTD");
        CHECK(setupObjects10.Valid());
        DIGITAL.ExecutePattern(StringS("PatBurstDpinMpMtd"));
        CheckReport("MixPatSetup_DPIN_MP_MTD");
    }

    {
        UnitTestSetupObjects setupObjects11 ("DPIN_GX_MTDTestGroup__0","MixPatSetup_DPIN_GX_MTD");
        CHECK(setupObjects11.Valid());
        DIGITAL.ExecutePattern(StringS("PatBurstDpinGxMtd"));
        CheckReport("MixPatSetup_DPIN_GX_MTD");
    }

    {
        UnitTestSetupObjects setupObjects12 ("GX_MP_MTDTestGroup__0", "MixPatSetup_GX_MP_MTD");
        CHECK(setupObjects12.Valid());
        CheckReport("MixPatSetup_GX_MP_MTD");
    }

    {
        UnitTestSetupObjects setupObjects13 ("DPIN_GX_MP_MTDTestGroup__0", "MixPatSetup_DPIN_GX_MP_MTD");
        CHECK(setupObjects13.Valid());
        DIGITAL.ExecutePattern(StringS("PatBurstDpinGxMpMtd"));
        CheckReport("MixPatSetup_DPIN_GX_MP_MTD");
    }

    {
        UnitTestSetupObjects setupObjects14 ("GX_Nested_Loop_MTDTestGroup__0", "GXPatSetup1_Nested_Loop_MTD");
        CHECK(setupObjects14.Valid());
        CheckReport("GXPatSetup1_Nested_Loop_MTD");
    }
}

TEST(DebugDumpTest)
{
    cout << "---------------------------------------------" << endl;
    cout << " Start of Debug Dump Test" << endl;
    cout << "---------------------------------------------" << endl;

    RedirectPrintf rpf("DebugDumpTest.txt");
    UTL_BurstLoaderEvent(UTL_BL_DEBUG_DUMP, -1, 0); // Calls pattern allocator
    UTL_BurstLoaderEvent(UTL_BL_DEBUG_DUMP,  0, 0); // Calls burst loader with indentation 0
    UTL_BurstLoaderEvent(UTL_BL_DEBUG_DUMP,  2, 0); // Calls burst loader with indentation 2 (8 spaces)
    UTL_BurstLoaderEvent(UTL_BL_DEBUG_DUMP, -9, 0); // Calls burst loader with indentation 0
}

