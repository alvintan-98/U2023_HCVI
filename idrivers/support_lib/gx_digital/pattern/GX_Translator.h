#pragma once

#include "UTL_BaseTranslator.h"
#include "GX_PatternLV.h"
#include <stack>
class GX_InstrData;

namespace GXPat {
    enum RecurseType {
        Subr_Recurse = 0,
        Loop_Recurse = 1,
        Main_Recurse = 2,
        Match_Recurse = 3   // not supported in GX
    };
}

class GX_PatternLV;
class GX_InstrDataRec;

enum DataRatioTransType {
    DataRatioRepeat,
    DataRatioFirst,
    DataRatioLast,
    DataRatioTransError
};


const int GX_MIN_USEQ_VALUE = 20;
const int GX_MAX_USEQ_VALUE = 0xFFFF;


class GX_Translator : public UTLBaseTranslator
{

        struct LoopStackStruct {
            LoopStackStruct(unsigned int instrEnum, unsigned int loopCount, unsigned int loopStart, unsigned int loopEnd) : instrEnum(instrEnum), loopCount(loopCount), loopStart(loopStart), loopEnd(loopEnd) {}
            unsigned int instrEnum;
            unsigned int loopCount;    // Number of vectors for the current subroutine. Default to 0.
            unsigned int loopStart;    // loop start vector location
            unsigned int loopEnd;    // loop end vector location
        };



    public:
        GX_Translator (unsigned int tId, const UTLSrcPatVarSupport& source_LV, UTLInstrPatVarSupport& dest_LV);

        virtual ~GX_Translator() { m_labelLookup.clear();  m_retLookup.clear(); };

        virtual int Translate();

        virtual int Translate(UTL_TranslationType type, int loc);

        virtual int TranslateUserVector (int16_t* vector_data,
                                         int num_pins,
                                         const char* micro_instr,
                                         int& vector_id);
        virtual int AddTranslatedLabel (int source_offset, const char* label_name);
        virtual void ParallelTranslationCompete();

        bool ProcessError(int errorNum, int evoLineNumber, char* errMsg, const std::string& errMsg2);
        void InitTranslation();

    private:
        int                        m_tId;            // unique ID
	UTLPatternSupport          m_utlpat;
        UTLInstrPatVarSupport      m_destLV;
        UTLSrcPatVarSupport        m_srcLV;
        GX_PatternLV*              m_pDestGXLV;
        int                        m_destAddr;

	unsigned int               numSourceVecs;
	unsigned int               m_cycleCount;
        unsigned int               m_totalCycle;
	int                        numSlices;
	bool                       isMSPG;
	GX_GlobalData              globalData;
	GX_OPCODE::Opcode          GXLoopStart[2];
	GX_OPCODE::GXMtdType       mtdType;
	unsigned int               mspgSubLen;
	unsigned int               useqStartLoc;
	bool                       isEndUSeq;
	UTLPatternType             pattype;
	int                        dataRatio;

	std::stack<LoopStackStruct> loopStack;
	unsigned int                loopLevel;
	unsigned int                loopCount;
	unsigned int                loopStart;
	unsigned int                loopEnd;
	std::stack<unsigned int>    jsrStack;    // used to deal with nested JSRs
	unsigned int                jsrLevel;


	// The following variables are used in the translation loop
	bool                       vectorHasLabel;
	unsigned int               lastCondInstr;
	bool                       prevInstIsEval;
	bool                       isEval;
	bool                       prevInstrEndUseq;
	unsigned int               scanChainLength;

	std::string                msg;
	    
	int                        NumErrors;

        static const unsigned int    MAX_PAT_SEL_RAM_DEPTH = 256;

        struct LabelLookupStruct {
	    LabelLookupStruct(): labelType(0), srcAddr(-1)  {}
	    LabelLookupStruct(unsigned int type, unsigned int srcAddr) : labelType(type), srcAddr(srcAddr) {}
            unsigned int labelType;
            unsigned int srcAddr;
        };
        std::map<std::string, LabelLookupStruct> m_labelLookup;

        std::vector<unsigned int> m_retLookup;        // record RET address offset

        enum ERR_CODE
        {
            ERR_NONE,
            ERR_COND,
            ERR_END_LOOP,
            ERR_SET_RESET_FLAG,
            ERR_DSP_SEND,
            ERR_DSP_SEND_CYCLE,
            ERR_RSP_SEND,
            ERR_CAPTURE,
            ERR_DSP_INIT,
            ERR_LOOP_NEST,
            ERR_DSP_MISSING_INIT,
            ERR_RSP_MISSING_INIT,
            ERR_UNSUPPORTED_INST,
            ERR_OVERLAPPING_LOOPS,
            ERR_LOOP_COUNT,
            ERR_CLOOP_COUNT,
            ERR_REPEAT,
            ERR_SCAN_REPEAT,
            ERR_LOOPA_DUPLICATE,
            ERR_LOOPB_DUPLICATE,
            ERR_LOOPA_VECTOR_COUNT,
            ERR_LOOPB_VECTOR_COUNT,
            ERR_FLOG_CAPTURE,
            ERR_FLOG_DSP_SEND,
            ERR_FIRST_VECTOR,
            ERR_LOOP_CPU_NO_LOOP_COUNT,
            ERR_JUMP_IN_LOOP,
            ERR_JSR_IN_LOOP,
            ERR_CJSR_IN_LOOP,
            ERR_JSRI_IN_LOOP,
            ERR_CJSRI_IN_LOOP,
            ERR_RET_IN_LOOP,
            ERR_CRET_IN_LOOP,
            ERR_JMPKA_IN_LOOP,
            ERR_JSRM_IN_LOOP,
            ERR_CAPTURE_REFS,
            ERR_MINIMUM_LOOP_VECTORS,
            ERR_NESTED_END_LOOP_SPACING,
            ERR_MICRO_TYPE1_CONFLICT,
            ERR_MICRO_TYPE2_CONFLICT,
            ERR_PREVIOUS_2_LOOPEND,
            ERR_PREVIOUS_NOT_EVAL,
            ERR_KAP_EXCEED_MAX_VECTOR_COUNT,
            ERR_KAP_LESS_THAN_MIN_VECTOR_COUNT,
            ERR_SYNCREF_ONLY,
            ERR_LABEL_ON_INST,
            ERR_LABEL_ON_PREV_COND,
            ERR_JSRM_MSPG_CACHE,
            ERR_END_LOOP_MISMATCH,
            ERR_EXCEED_MAX_NESTED_LOOP,
            ERR_EXCEED_MAX_NESTED_LOOP_MSPG,
            ERR_EXCEED_MAX_JTC,
            ERR_EXCEED_MAX_NESTED_JSR,
            ERR_EXCEED_MAX_SEND_REF_WF,
            ERR_START_MS,
            ERR_MSPG_INIT,
            ERR_MSPG_SOT_MAX,
            ERR_END_MS,
            ERR_NO_JSR_LABEL_BEFORE_RET,
            ERR_JSR_LABEL_WO_RET,
            ERR_REPEAT_INDIRECT,
            ERR_REPEATI_TABLE_TOO_LARGE,
            ERR_MIN_TOTAL_SCAN_LEN_PER_PATTERN,
            ERR_MIN_MSPG_SUB_VEC,
            ERR_STOP_KA_IN_LOOP,
            ERR_FLAG_NOT_SUPPORT,
            ERR_FIRST_VEC,
            ERR_LAST_2_VEC,
            ERR_PREV_NOP,
            ERR_KAP_MULTIPLE_GWIDS,
	    ERR_INVALID_MTD_INSTR,
	    WRN_MTD_CJMP,
	    ERR_INVALID_MTD_RPT_VALUE,
	    ERR_KAP_MTD_FIRST_VEC_NOP,
	    ERR_KAP_MTD_CYCLES,
	    ERR_ALIGN_REF_NOT_SUPPORTED,
	    ERR_INVALID_MSPG_INSTR,
	    ERR_INVALID_USEQ_WAIT_USAGE,
	    ERR_INVALID_MSPG_STRUCTURE,
	    ERR_INVALID_MSPG_RPT_VALUE,
	    ERR_INVALID_KAP_RPT_VALUE,
	    ERR_INVALID_MSPG_JMP,
	    ERR_MSPG_WFTREFS,
	    ERR_MSPG_USEQ_PINS,
	    ERR_DATA_RATIO_ALIAS_ERR,
	    ERR_SELECT_WITH_NO_REFS,
	    ERR_MAX_PSELIDS_USED,
	    ERR_INVALID_USEQ_VALUE,
	    ERR_INVALID_INST_NOT_USEQ,
	    ERR_INVALID_PIN_REF_USEQ
        };

        enum {
           loopASeen = 1,  // Just random number to push on a stack to differential loops
           loopBSeen = 2,   // Just random number to push on a stack to differential loops
           loopCSeen = 3,   // Just random number to push on a stack to differential loops
           loopDSeen = 4,   // Just random number to push on a stack to differential loops
           loopESeen = 5,   // Just random number to push on a stack to differential loops
           loopFSeen = 6,   // Just random number to push on a stack to differential loops
           loopGSeen = 7,   // Just random number to push on a stack to differential loops
           loopHSeen = 7   // Just random number to push on a stack to differential loops
        };

        enum FLG_BIT_MASK
        {                                                         //(flag on | flag used)
            FLAG_F1_MASK    = 0x00000003,   //                0011       (0x1 |   0x2)
            FLAG_F2_MASK    = 0x0000000C,   //                1100     (0x4 |    0x8)
            FLAG_F3_MASK    = 0x00000030,   //             11 0000    (0x10 |   0x20)
            FLAG_CPU_MASK   = 0x00000300,   //        11 0000 0000   (0x100 |  0x200)
            FLAG_SEQF_MASK  = 0x00003000,   //      1100 0000 0000  (0x1000 | 0x2000)
            FLAG_MBSY_MASK    = 0x0000C000    // 1100 0000 0000 0000 (0x4000 | 0x8000)
        };

        enum CONSTANT
        {
            FLAG_ON = 0x1,
            FLAG_OFF = 0x2
        };

        int CheckType2Instrs(unsigned int &instr, unsigned int &operand, bool mspgPat, std::string& errMsg);
        int TranslateFlags(unsigned int value, unsigned int& set_flag);
        int TranslateCondition(unsigned int value, unsigned int *pOpCond);

        // Check loop restriction, up to 8 nested loops with 32-bit loop count supported.
        // loopNum is the higher 12-bit loop count.
        unsigned int CheckLoopHead(std::stack<LoopStackStruct> *pLoopStack, unsigned int loopCnt, unsigned int *pLoopLevel, int MaxNestedLoops, bool condLoop);
        bool CheckLoopEnd(std::stack<LoopStackStruct> *loopStack, unsigned int loopInstr, unsigned int loopCnt, unsigned int *pLoopLevel);
        //unsigned int CheckLoopStack(std::stack<LoopStackStruct> *pLoopStack);
        // Add a loop to loop stack, assuming the upper 12-bit loop count and nested loop depth are already checked.
        // Return loop stack size which represents current loop depth after adding the specified loop.
        unsigned int AddLoop(std::stack<LoopStackStruct> *pLoopStack, unsigned int loopInstr, unsigned int loopCount, unsigned int loopStart, unsigned int loopEnd);
        bool PopLoop(std::stack<LoopStackStruct> *pLoopStack, unsigned int *pLoopLevel);
        bool GetTopLoopCount(std::stack<LoopStackStruct> *pLoopStack, unsigned int *pLoopCount);
        // srcAddr is label source offset.
        unsigned int CheckJsr(std::stack<unsigned int> *pJsrStack, unsigned int *pJsrLevel);

        //void RegisterRegularLabel(unsigned int srcAddr);
        unsigned int RegisterLabel(std::string labelStr, unsigned int type, unsigned int srcAddr);
        void RegisterLabelType(std::vector<std::string > labelStr, unsigned int type);


        int WriteRPTiLookupTable();
        int WriteRetLookupTable();
	int WriteDestBlock(int dest_block_num, GX_InstrData& microInstr);
	void ReportError(int offset, int& errNum, std::string& msg);
	void CheckDataRatioAliasError(int blockStartVec, std::vector<int>& blockMicros);


	DataRatioTransType TranslateRpt(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs);

        DataRatioTransType TranslateRptCpu(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs);

	DataRatioTransType TranslateCond(UTLPatternMicroInstrData& micro, 
					 std::vector<unsigned int>& prevInsts,
					 int nextSrcInst,
					 bool& checkPrevNop,
					 std::vector<GX_InstrDataRec>& instrRecs);

	DataRatioTransType TranslsateSetClrFlags(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateStartLoop(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateStartLoopCpu(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateEndLoop(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<GX_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateEndLoopCpu(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs);
        DataRatioTransType TranslateJumps(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, const std::vector<int>& blockMicros, std::vector<GX_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateJmpSubr(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<GX_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateRetSubr(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<GX_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateStop(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateStopKA(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<GX_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateMatchInstrs(unsigned int srcInstr, unsigned int operand, std::vector<GX_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateStartUSeq(UTLPatternMicroInstrData& micro, std::vector<std::string> lastLabel, std::vector<GX_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateEndUSeq(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs, const std::vector<UTLPinListIdSupport>& pinListPerVec);

	DataRatioTransType TranslateSelect(UTLPatternMicroInstrData& micro,
					   int numDspRefs,
					   std::vector<GX_InstrDataRec>& instrRecs);
	
	DataRatioTransType TranslateType2Type4(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateNop(UTLPatternMicroInstrData& micro, std::vector<GX_InstrDataRec>& instrRecs);
	
	void TranslateVecInstrData( int dataRatio,
				    DataRatioTransType transType,		       
				    std::vector<unsigned int>& prevInsts,
				    bool checkPrevNop,
				    std::vector<GX_InstrDataRec>& VecinstrRecord,
				    bool containsDspSend,
				    bool containsRspSend,
				    bool containsDspCapture,
				    GX_InstrData& microInstr);

	void ProcessBlockEnd(std::vector<GX_InstrDataRec>& VecinstrRecord,
			     GX_InstrData& microInstr,
			     int dataRatio,
			     int numLookAheadVecs);

	bool CheckPatSeelect(std::vector<unsigned int>& patSelIdSupport, int blockSize);

};

class GX_TranslatorManager
{
    public:
        ~GX_TranslatorManager();


    private:
        GX_TranslatorManager();

        static GX_TranslatorManager * m_instance;
        std::vector<GX_Translator*> m_translateArray;
};

