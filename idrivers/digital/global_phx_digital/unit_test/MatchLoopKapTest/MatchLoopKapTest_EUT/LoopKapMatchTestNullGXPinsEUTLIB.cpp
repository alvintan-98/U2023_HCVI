//-----------------------------------------------------------------------------
// MPMicroInstrTestLIB.cpp
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

#include <RunTimeData.hxx>

// Unison includes

#define  UNIT_TEST
#include "GX_PatternLV.h"
#include "MP_PatternLV.h"
#include <DMD_PatternLV.h>
#include "CSCDPIN96PVB.h"


#include "XDB/Phoenix/derived/registers/PHX_MP1.h"

class MP_PatternLV;
class GX_PatternLV;
 using namespace std;

#include <unit_test/LtxUtso.h>

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // <add local helpers here>
}

bool IsEUT()
{
    static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
    return eut;
}

void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName))
    {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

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
#if 0
struct modData_t vldNoMicroOpcodes[] = { // InstrNoMicro
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 }
};
struct modData_t vldRptOpcodes[] = { // InstrRpt
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opRPT, 0x0, 0x0, 0xffffe },  // 0x020ffffe <RPT 1048576>
    { 0x0, opRPT, 0x0, 0x0, 0x0 },  // 0x02000000  <RPT 2>
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opRPT, 0x0, 0x0, 0x1e23e },   // 0x0201e23e  <RPT 123454>
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 }
};

struct modData_t vldInstrFlagOpcodes[] = { // InstrFlags
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opRPT, 0x0, 0x0, 0x1 },  // 0x02000001  <RPT 3>
    { 0x0, opLOOP1, 0x0, 0x0, 0x2 },  // 0x0c000002   <CLOOPA 4>
    { opCondF1, opLOOP1E, 0x0, 0x0, 0x0 },  // 0x6d000000 <CENDLOOPA F1>
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opLOOP1, 0x0, 0x0, 0x1 },   // 0xc0000001  <CLOOPB 3>  if no nesting uses Loop1Start
    { opCondF2, opLOOP1E, 0x0, 0x0, 0x0 },   // 0x8d000000 <CENDLOOPB F2>  if no nesting uses Loop1End
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opLOOP1, 0x0, 0x0, 0x5 },   // 0xc0000005 <CLOOPA 7>
    { opCondF3, opLOOP1E, 0x0, 0x0, 0x0 },   // 0xad000000 <CENDLOOPA F3>
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 }
};

struct modData_t vldInstrLoopABOpcodes[] = { // InstrLoopAB
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opLOOP1, 0x0, 0x0, 0x0 },  // 0xc0000000   <LOOPA 2> first loop seen uses Loop1Start
    { 0x0, opLOOP1E, 0x0, 0x0, 0x0 },  // 0xd0000000  <ENDLOOPA>
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opRPT, 0x0, 0x0, 0x5 },    // 0x02000005  <RPT 7>
    { 0x0, opLOOP1, 0x0, 0x0, 0x6 },  // 0xc0000006   <LOOPB 8> first loop seen uses Loop1Start
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opLOOP2, 0x0, 0x0, 0x1 },   // 0xe0000001  <LOOPA 3>  2nd loop seen uses Loop2Start
    { 0x0, opLOOP2E, 0x0, 0x0, 0x0 },  // 0xf0000000  <ENDLOOPA>
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opLOOP1E, 0x0, 0x0, 0x0 },  // 0xd0000000  <ENDLOOPB>
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opHALT, 0x0, 0x0, 0x0 } // 0x60000000 <STOP_IDLE>
};

struct modData_t vldInstrCLoopABOpcodes[] = { // InstrCLoopAB
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opResetFlag, 0x0, 0x0, flagF1},  // 0x08000020  <ResetFlag(F1)>
    { 0x0, opLOOP1, 0x0, 0x0, 0x1 },  // 0x0c000001   <CLOOPB 3>
    { opCondF1, opLOOP1E, 0x0, 0x0 },  // 0x6d000000 <CENDLOOPB F1>
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opSetFlag, 0x0, 0x0, flagF2 },  // 0x07000040  <SetFlag(F2)>
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opLOOP1, 0x0, 0x0, 0x15F8E},  // 0x0c000003   <CLOOPA 90000>
    { opCondF2, opLOOP1E, 0x0, 0x0, 0x0 },  // 0x8d000000 <CENDLOOPA F2>
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opSetFlag, 0x0, 0x0, flagF3},  // 0x07000080  <SetFlag(F3)>
    { 0x0, opLOOP1, 0x0, 0x0, 0x1869E},   // 0x0c000008  <CLOOPB 100000>
    { opCondF3, opLOOP1E, 0x0, 0x0, 0x0 },   // 0xad000000 <CENDLOOPB F3>
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 }
};

struct modData_t vldInstrJumpLocalOpcodes[] = { // InstrJumpLocal
    { 0x0, opJump, 0x0, 0x0, 0x4 },   // 0xa000004 JUMP index=4
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opRPT,  0x0, 0x0, 0x1F2 },  // <RPT 500>
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opJump, 0x0, 0x0, 0x5 },   // 0xa000005 JUMP index=5
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opRPT,  0x0, 0x0, 0x3 },   // <RPT 5>
    { 0x0, opJump, 0x0, 0x0, 0x6 },   // 0xa000006 JUMP index=6
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opRPT,  0x0, 0x0, 0x8 },   // <RPT 10>
    { 0x0, opRPT,  0x0, 0x0, 0x3 },   // <RPT 5>
    { 0x0, opRPT,  0x0, 0x0, 0x1 },   // <RPT 3>
    { 0x0, opHALT, 0x0, 0x0, 0x0 }   // 0x050000000  <HALT>
};

struct modData_t vldInstrJumpLocal2Opcodes[] = { // InstrJump2Local
    { 0x0, opJump, 0x0, 0x0, 0x4 },    // 0xa000004 JUMP index=4
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opRPT,  0x0, 0x0, 0x1F2 },  //  <RPT 500>
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opJump, 0x0, 0x0, 0x5 },    // 0xa000005 JUMP index=5
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opRPT,  0x0, 0x0, 0xF8 },   //  <RPT 250>
    { 0x0, opRPT,  0x0, 0x0, 0x3 },    //  <RPT 5>
    { 0x0, opJump, 0x0, 0x0, 0x6 },    // 0xa000006 JUMP index=6
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opRPT,  0x0, 0x0, 0x8 },    // <RPT 10>
    { 0x0, opRPT,  0x0, 0x0, 0x3 },    // <RPT 5>
    { 0x0, opRPT,  0x0, 0x0, 0x1 },    // <RPT 3>
    { 0x0, opHALT, 0x0, 0x0, 0x0 }     // 0x050000000  <HALT>
};

struct modData_t vldInstrCJumpOpcodes[] = { // InstrCJump
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opRPT,  0x0, 0x0, 0x6 },   // 0x02000006   < RPT 8 >
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opSetFlag, 0x0, 0x0, flagF1 },  // 0x07000020  <SetFlag(F1)>
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { opCondF1, opJump, 0x0, 0x0, 0x4 },   // 0x6a000004 CJMP index=4
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opSetFlag, 0x0, 0x0, flagF2 },  // 0x07000040  <SetFlag(F2)>
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { opCondF2, opJump, 0x0, 0x0, 0x5 },   // 0x8a000005 CJMP index=5
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opSetFlag, 0x0, 0x0, flagF3 },  // 0x07000080  <SetFlag(F3)>
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { opCondF3, opJump, 0x0, 0x0, 0x6 },   // 0xaa000006 JUMP index=6
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opINC,  0x0, 0x0, 0x0 },
    { 0x0, opINC,  0x0, 0x0, 0x0 }
};

struct modData_t vldInstrCaptOpcodes[] = { // InstrCapt
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, opDC, 0x0, 0x0 },  //  0x00c00000  <NEXT>
    { 0x0, opINC, opDC, 0x0, 0x0 },  //  0x00c00000  <NEXT>
    { 0x0, opJump, opDC, 0x0, 0x4 },  // 0x0ac00004   <NEXT, JUMP 4>
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 }
};

struct modData_t vldRpt2Opcodes[] = { // InstRpt2
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opRPTI, 0x0, 0x0, 0x0},    // 0x100000000  <RPT 1048577> index 0 in the RPTI table
    { 0x0, opRPTI, 0x0, 0x0, 0x1 },   // 0x100000001  <RPT 1234567> index 1 in the RPTI table
    { 0x0, opRPTI, 0x0, 0x0, 0x0 },   // 0x100000000  <RPT 1048577> index 0 in the RPTI table
    { 0x0, opINC, 0x0, 0x0, 0x0 },   //
    { 0x0, opINC, 0x0, 0x0, 0x0 },   // 0x100000000  <RPT 1048577>  index 0 in the RPTI table
    { 0x0, opRPTI, 0x0, 0x0, 0x1 },   // 0x100000001  <RPT 1234567>  index 1 in the RPTI table
    { 0x0, opHALT, 0x0, 0x0, 0x0 }
};

struct modData_t vldLoopCPUOpcodes[] = { // InstrLoopCPU
    { 0x0, opSetFlag, 0x0, 0x0, flagCPU},  // 0x07000010  <LoopCPU>
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { opCondCPU, opJump, 0x0, 0x0, 0x4 },   // 0x2a000004 CJMP on CPU to index=4
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opINC, 0x0, 0x0, 0x0 }
};

struct modData_t vldRptCPUOpcodes[] = { // InstrRptCPU
    { 0x0, opSetFlag, 0x0, 0x0, flagCPU},  // internal SetFlag(CPU)
    { opCondCPU, opRPTI, 0x0, 0x0, 0x2 },    //  translates to <RPT 0xFFFFFFFF>  index 2 in the RPI table
    { 0x0, opINC, 0x0, 0x0, 0x0 },
    { 0x0, opRPT, 0x0, 0x0, 0x8 },  // 0x02000008  <RPT 10>
    { 0x0, opINC, 0x0, 0x0, 0x0 }
};

struct modData_t vldCloopCPUMatchOpcodes_DPIN[] = { // Instr Cloop, LOOP_CPU, Match.
    { 0x0, opINC, 0x0,  },
    { 0x0, opINC, 0x0,  },
    { 0x0, SeqMatch, 0x0 }
};
#endif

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

struct modData_t vldCloopCPUMatchOpcodes_DPIN[] = { // DPIN only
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
    { 0x0, CSCDPIN96PVB::Return, 94}, // RPT SendPipeline, D96 PinUsage
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 }
};

struct modData_t vldCloopCPUMatchOpcodes_DPIN_33M[] = { // DPIN mixed with GX 33M
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Inc, 0x0 },
    { 0x0, CSCDPIN96PVB::Return, 190 },  // RPT SendPipeline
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
    { 0x0, CSCDPIN96PVB::Eval, FLAG_F3_BIT }, // 35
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
    { 0x0, CSCDPIN96PVB::Return, 163 },  // RPT MatchPipeline. GX 165,  DPIN is 100. choose max.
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
    { 0x0, CSCDPIN96PVB::Return, 163 }, // Rpt MatchPipeline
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
    //      { 0x0, CSCDPIN96PVB::Inc, 0x0 },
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
    { 0x0, CSCDPIN96PVB::Return ,7 },  // RPT 9 (MatchPipeline) -- this need caculate value.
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
    { 0x0, MP_OPCODE::FrameLoopStart1MTD , 0XFFFFF },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
    { 0x0, MP_OPCODE::Inc, 0x0 },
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
    { 0x0, MP_OPCODE::FrameLoopStart1MTD , 0xFFFFF },   // loop_cpu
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
    case 3: // DPIN_MP - DPIN
        modDataPtr = &vldCloopCPUMatchOpcodes_DPIN_533M[0];
        stream_type = dpin_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_MP - DPIN Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;
    case 4: // DPIN_MP - MP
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
    case 5: // DPIN_GX - DPIN
        modDataPtr = &vldCloopCPUMatchOpcodes_DPIN_33M[0];
        stream_type = dpin_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX - DPIN Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    case 6: //GX_MP - MP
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
    case 7: //Kap_GX_MP - MP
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

    case 8: // DPIN_GX_MP - DPIN
        modDataPtr = &vldCloopCPUMatchOpcodes_DPIN_533M[0];
        stream_type = dpin_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX_MP - DPIN Instructions " << endl;
        cout << "-------------------------------------------------" << endl;
        break;
    case 9: //DPIN_GX_MP - MP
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
    case 10: // MP_MTD - MP_33M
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
    case 11: //MP_MTD- MP_533M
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
    case 12: // DPIN_MP_MTD - DPIN_33M
        modDataPtr = &vldCloopCPUMatchOpcodes_DPIN_MTD_33M[0];
        stream_type = dpin_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_MP_MTD - DPIN 33M Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;
    case 13: // DPIN_MP_MTD - MP_533M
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
    case 14: //DPIN_GX_MTD - DPIN_17M
        modDataPtr = &vldCloopCPUMatchOpcodes_DPIN_MTD_17M[0];
        stream_type = dpin_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX_MTD - DPIN 17M Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;
    case 15: // GX_MP_MTD - MP_533M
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

    case 16: // Kap_GX_MP_MTD - MP_533M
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

    case 17: // DPIN_GX_MP_MTD - DPIN_17M
        modDataPtr = &vldCloopCPUMatchOpcodes_DPIN_MTD_17M[0];
        stream_type = dpin_stream;
        cout << "-------------------------------------------------" << endl;
        cout << " Comparing VLD instruction: DPIN_GX_MP_MTD - DPIN 17M Instructions " << endl;
        cout << "-------------------------------------------------" << endl;

        break;
    case 18: // DPIN_GX_MP_MTD - MP_533M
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
        UnitTestSetupObjects setupObjects13 ("GX_Nested_Loop_MTDTestGroup__0", "GXPatSetup1_Nested_Loop_MTD");
        CHECK (setupObjects13.Valid());
        if (!setupObjects13.Valid()) return;
    }
}

