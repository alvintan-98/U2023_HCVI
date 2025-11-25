#ifndef _CSC_DPIN96_VMC_OpCode_H_

namespace CSC {
namespace DMD {

enum DPIN96VMCOpCode {
	VMCNoOp = 0,
	Inc,
	Repeat,
	LoopStart1,
	FrmLoopHead1,
	LoopEnd1,
	LoopStart2,
	FrmLoopHead2,
	LoopEnd2,
	ScanRepeat,
	ScanInc,
	Jump,
	Trigger,
	Eval,
	CJump,
	SetFlag,
	ClearFlag,
        Exit = 31
};

enum DPIN96VMCCond {
    UnCond      = 0x0,
    ResumeTrig  = 0x1,
    CondSeqF    = 0x5,
    CondEval    = 0x7
};

inline unsigned int getJTCNumber(unsigned int operand) {
	unsigned int jtcNumber = operand & 0xF0000000;
	return jtcNumber >> 28;
}

inline void setJTCNumber(unsigned int& operand, unsigned int jtcNumber) {
	operand |= jtcNumber << 28;
}

inline unsigned long long getJumpTargetAddress(unsigned int operand) {
	unsigned int addr = operand & 0xFFFFFF;
	return static_cast<unsigned long long>(addr);
}

inline void setJumpTargetAddress(unsigned int& operand,
  unsigned long long address) {
	unsigned int target = address & 0xFFFFFF;
	operand |= target;
}

} // namespace DMD
} // namespace CSC

#define  _CSC_DPIN96_VMC_OpCode_H_
#endif //_CSC_DPIN96_VMC_OpCode_H_
