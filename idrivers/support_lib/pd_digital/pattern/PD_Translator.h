#pragma once

#include "UTL_BaseTranslator.h"
#include "PD_PatternLV.h"
#include <stack>
class PD_InstrData;

namespace PDPat {
    enum RecurseType {
        Subr_Recurse = 0,
        Loop_Recurse = 1,
        Main_Recurse = 2,
        Match_Recurse = 3   // not supported in PD
    };
}

class PD_PatternLV;
class PD_InstrDataRec;


class PD_TranslationData {
 public:
    PD_TranslationData(std::vector<int>& pinList,
                       UTLPatternNamespaceSupport nameSpace);

    ~PD_TranslationData();
    
    // --------------------------------------------------------------------------------------
    // returns array of cellids for the specified vector offset. The pins which are not
    // in the pinList will have a cellid which is -1.
    // --------------------------------------------------------------------------------------
    std::vector<short int> GetVectorData(int offset, std::vector<std::vector< short int> >& vectorCellData);

    // --------------------------------------------------------------------------------------
    // Check vectorData in vectorCellData for valid aliases, then check to see if the data
    // can be compressed with previous vectors. Set compressData to true if vector is compressed
    // and false if it cannot be compressed with previous data. Set compareData to true if
    // the vector contains compare aliases. Return value is true if no alias errors, and false
    // if the vector contains invalid aliases.
    // --------------------------------------------------------------------------------------
    bool CheckVectorData(UTLSrcPatVarSupport srcLV,
                         int srcVector,
                         bool kapPattern,
                         std::vector< short int>& vectorCellData,
                         bool& compareData);

    void CheckVectorCompression(UTLPatternMicroInstrData& currentMicro,
                                int nextMicroInstr,
                                std::vector< short int>& vectorCellData,
                                bool& compressible,
                                bool& dataCompressed);

    
    // --------------------------------------------------------------------------------------
    // Returns the number of vectors that were compressed.
    // --------------------------------------------------------------------------------------
    int GetNumCompressedVecs() { return numVectors; }

    // --------------------------------------------------------------------------------------
    // Returns the repeat value for that represents the compressed vector (ie. 10, if 10
    // vectors with NOPs were compresseed).
    // --------------------------------------------------------------------------------------
    int GetRepeatValue() { return rptValue; }

    // --------------------------------------------------------------------------------------
    // Reset the data after a vector failed to compress.
    // --------------------------------------------------------------------------------------
    void ResetCompression (bool compressible, UTLPatternMicroInstrData& currentMicro, std::vector< short int>& vectorCellData);

 private:
    std::vector<short int>   cellIds;
    std::vector<int>         patPinList;
    int                      numVectors;
    int                      rptValue;
    UTLPatternNamespaceSupport patNameSpace;
    std::map<int, UTLAliasMapSupport> aliasMaps;
    std::map<int, std::map<short int, UTLAliasMapSupport::UTLAliasDirection> > aliasDirCache;
};



class PD_Translator : public UTLBaseTranslator
{

        struct LoopStackStruct {
            LoopStackStruct(unsigned int instrEnum, unsigned int loopCount, unsigned int loopStart, unsigned int loopEnd) : instrEnum(instrEnum), loopCount(loopCount), loopStart(loopStart), loopEnd(loopEnd) {}
            unsigned int instrEnum;
            unsigned int loopCount;    // Number of vectors for the current subroutine. Default to 0.
            unsigned int loopStart;    // loop start vector location
            unsigned int loopEnd;    // loop end vector location
        };



    public:
        PD_Translator (unsigned int tId, const UTLSrcPatVarSupport& source_LV, UTLInstrPatVarSupport& dest_LV);

        virtual ~PD_Translator() { m_labelLookup.clear();  m_retLookup.clear(); };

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
        void SetDomainIndex(int domain_index) {domainIndex = domain_index; }

    private:
        int                        m_tId;            // unique ID
	UTLPatternSupport          m_utlpat;
        UTLInstrPatVarSupport      m_destLV;
        UTLSrcPatVarSupport        m_srcLV;
        PD_PatternLV*              m_pDestPDLV;
        int                        m_destAddr;
        std::vector<int>           destPinList;
        int                        largestPgid;

	unsigned int               numSourceVecs;
	int                        numSlices;
	PD_GlobalData              globalData;
	PD_OPCODE::Opcode          PDLoopStart[2];
	PD_OPCODE::PDMtdType       mtdType;
	UTLPatternType             pattype;
	int                        dataRatio;
        int                        vectorBlockSize;
        std::vector<PDBlockData>   blockData;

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
        
        int srcBlockStartVec;
        int lastSrcVectorInBlock;
        int srcBlockSize;
        int domainIndex;
            

        std::vector<std::vector< short int> > srcVecCellData;
        std::vector<int> srcMicroIdData;
        std::vector<int> srcVectorIdData;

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
        bool enableCompression;

        enum ERR_CODE
        {
            ERR_NONE,
            ERR_COND,
            ERR_SET_RESET_FLAG,
            ERR_UNSUPPORTED_INST,
            ERR_LOOP_COUNT,
            ERR_CLOOP_COUNT,
            ERR_REPEAT,
            ERR_FIRST_VECTOR,
            ERR_JUMP_IN_LOOP,
            ERR_CRET_IN_LOOP,
            ERR_MICRO_TYPE2_CONFLICT,
            ERR_KAP_EXCEED_MAX_VECTOR_COUNT,
            ERR_KAP_LESS_THAN_MIN_VECTOR_COUNT,
            ERR_SYNCREF_ONLY,
            ERR_LABEL_ON_INST,
            ERR_LABEL_ON_PREV_COND,
            ERR_END_LOOP_MISMATCH,
            ERR_EXCEED_MAX_NESTED_LOOP,
            ERR_EXCEED_MAX_NESTED_JSR,
            ERR_JSR_LABEL_WO_RET,
            ERR_REPEATI_TABLE_TOO_LARGE,
            ERR_STOP_KA_IN_LOOP,
            ERR_FLAG_NOT_SUPPORT,
            ERR_LAST_2_VEC,
            ERR_PREV_NOP,
            ERR_KAP_MULTIPLE_GWIDS,
	    ERR_INVALID_MTD_INSTR,
	    WRN_MTD_CJMP,
	    ERR_KAP_MTD_FIRST_VEC_NOP,
	    ERR_KAP_MTD_CYCLES,
	    ERR_ALIGN_REF_NOT_SUPPORTED,
	    ERR_INVALID_KAP_RPT_VALUE,
	    ERR_DATA_RATIO_NOT_SUPPORTED,
            ERR_MAX_PATSIZE,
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

        int CheckType2Instrs(unsigned int &instr, unsigned int &operand, std::string& errMsg);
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
        int WritePD3xXref();

	int WriteDestBlock(int dest_block_num, 
                           int& dest_block_offset,
                           PD_InstrData& microInstr);
	void ReportError(int offset, int& errNum, std::string& msg);


	void TranslateRpt(UTLPatternMicroInstrData& micro, std::vector<PD_InstrDataRec>& instrRecs, int srcOffset =0);

        void TranslateRptCpu(UTLPatternMicroInstrData& micro, std::vector<PD_InstrDataRec>& instrRecs);

	void TranslateCond(UTLPatternMicroInstrData& micro, 
					 std::vector<unsigned int>& prevInsts,
					 int nextSrcInst,
					 bool& checkPrevNop,
					 std::vector<PD_InstrDataRec>& instrRecs);

	void TranslsateSetClrFlags(UTLPatternMicroInstrData& micro, std::vector<PD_InstrDataRec>& instrRecs);
	void TranslateStartLoop(UTLPatternMicroInstrData& micro, std::vector<PD_InstrDataRec>& instrRecs);
	void TranslateStartLoopCpu(UTLPatternMicroInstrData& micro, std::vector<PD_InstrDataRec>& instrRecs);
	void TranslateEndLoop(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<PD_InstrDataRec>& instrRecs);
	void TranslateEndLoopCpu(UTLPatternMicroInstrData& micro, std::vector<PD_InstrDataRec>& instrRecs);
        void TranslateJumps(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, const std::vector<int>& blockMicros, std::vector<PD_InstrDataRec>& instrRecs);
	void TranslateJmpSubr(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<PD_InstrDataRec>& instrRecs);
	void TranslateRetSubr(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<PD_InstrDataRec>& instrRecs);
	void TranslateStop(UTLPatternMicroInstrData& micro, std::vector<PD_InstrDataRec>& instrRecs);
	void TranslateStopKA(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<PD_InstrDataRec>& instrRecs);
	void TranslateMatchInstrs(unsigned int srcInstr, unsigned int operand, std::vector<PD_InstrDataRec>& instrRecs);

	
	void TranslateType2Type4(UTLPatternMicroInstrData& micro, std::vector<PD_InstrDataRec>& instrRecs);
	void TranslateNop(UTLPatternMicroInstrData& micro, std::vector<PD_InstrDataRec>& instrRecs, int srcOffset =0);
	
	void TranslateVecInstrData( std::vector<unsigned int>& prevInsts,
				    bool checkPrevNop,
				    std::vector<PD_InstrDataRec>& VecinstrRecord,
				    PD_InstrData& microInstr);

	void ProcessBlockEnd(std::vector<PD_InstrDataRec>& VecinstrRecord,
			     PD_InstrData& microInstr,
			     int numLookAheadVecs);


        int GetVectorBlockData(const UTLDigitalSlice& slice,
                               bool incBlkStartAddr,
                               int& block);

        int CheckForEndOfBlock(int& dest_block_num,
                               int& dest_block_offset,
                               int numLookAheadVecs,
                               int srcOffset,
                               PD_InstrData& microInstr);

        int GetLookAheadSrcInstr(const UTLDigitalSlice& slice,
                                 int& blockNumber, 
                                 int  blockOffset);

};



