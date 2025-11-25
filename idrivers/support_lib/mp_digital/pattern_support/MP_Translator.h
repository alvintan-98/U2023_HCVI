
// ***************************************************************************** 
// MP_Translator.h - The Diamond translator class.
// ***************************************************************************** 
//MP1-HELP mixed MP/GX
#pragma once


#include "support_lib/include/UTL_BaseTranslator.h"
#include <stack>
#include "MP_PatternLV.h"

class MP_PatternLV;

enum DataRatioTransType {
    DataRatioRepeat,
    DataRatioFirst,
    DataRatioLast,
    DataRatioTransError
};


// ***************************************************************************** 
// The UTL_BaseTranslator class is an abstract base class that is used to define
// the basic methods and data of any Pattern Translator in the idriver layer.
// ***************************************************************************** 

class MP_Translator : public UTLBaseTranslator  {
    public:

        struct LoopStackStruct {
            LoopStackStruct(unsigned int instrEnum, unsigned int loopCount, unsigned int loopStart, unsigned int loopEnd) : instrEnum(instrEnum), loopCount(loopCount), loopStart(loopStart), loopEnd(loopEnd) {}
            unsigned int instrEnum;
            unsigned int loopCount;    // Number of vectors for the current subroutine. Default to 0.
            unsigned int loopStart;    // loop start vector location
            unsigned int loopEnd;    // loop end vector location
        };


        MP_Translator (unsigned int tId, const UTLSrcPatVarSupport& source_LV, UTLInstrPatVarSupport& dest_LV);

        virtual ~MP_Translator() {};

	virtual int Translate();

        int CheckType2Instrs(unsigned int& instr, unsigned int& operand);
        int TranslateFlags(unsigned int value, int& set_flags);
        int TranslateCondition(unsigned int value);
        bool TranslateAll();
        bool ProcessError(int errorNum, int evo_line_number, char* errMsg, const std::string& errMsg2, const std::string& errExtraMsg);
        UTLInstrPatVarSupport GetDestLV();
        UTLSrcPatVarSupport GetSrcLV();

	virtual int Translate(UTL_TranslationType type, int loc);
	
	virtual int TranslateUserVector (int16_t* vector_data, 
					 int num_pins, 
		 			 const char* micro_instr, 
					 int& vector_id);

	virtual void ParallelTranslationCompete();
	virtual int AddTranslatedLabel(int source_offset, const char* label_name);

	void InitTranslation();
	void AddUODXrefMainEntry(int source_addr, int entry_type, int num_vecs, int new_end, int table_index);
	bool GetAliasesUsed(int pinPgid, std::set<char>& aliases_used);
        bool CheckAliasesPerPin(int &status);
	bool CheckScanPin(int scan_pgid);
	bool CheckScanPins();
	
	MP_OPCODE::CondOpcode GetCLoopCondition(unsigned int srcInstr, 
						unsigned int srcAddr, 
						unsigned int patSize,
						int block, 
						int startBlockVec,
						std::vector<int>& blockMicros);


    private:

   int _tId;      		// unique ID
	UTLInstrPatVarSupport _destLV;
	UTLSrcPatVarSupport   _srcLV;
	MP_PatternLV*         _destMPlv; 
	int                   _destAddr;
	int                    NumErrors;

	unsigned int           numSourceVecs;
	int                    numSlices;
	MP_GlobalData          globalData;
	MP_OPCODE::Opcode      MPLoopStart1[2];
	MP_OPCODE::Opcode      MPLoopStart2[2];
	MPMtdType              mtdType;
	UTLPatternType         pattype;
	int                    dataRatio;


        bool                   prevInstIsEval;
	unsigned int           lastCondInstr;
	bool                   vectorHasLabel;
	bool                   InstIsCEndLoopSEQF;
	int                    dataRatioMult;
	bool                   nextRecordSetFCon;
	bool                   checkBranchInstrs;

	std::string            msg;

	std::stack<LoopStackStruct> loopStack;
	unsigned int                loopLevel;
	unsigned int                loopCount;
	unsigned int                loopStart;
	unsigned int                loopEnd;

        std::map<std::string, unsigned int> m_labelLookup;



        // Check loop restriction, up to 2 nested loops with 32-bit loop count supported.
        // loopNum is the higher 12-bit loop count.
        unsigned int CheckLoopHead(std::stack<LoopStackStruct> *pLoopStack, 
				   unsigned int loopInstr,
				   unsigned int loopCnt, 
				   unsigned int *pLoopLevel, 
				   int MaxNestedLoops, 
				   bool condLoop);

        bool CheckLoopEnd(std::stack<LoopStackStruct> *loopStack, unsigned int loopInstr, unsigned int loopCnt, unsigned int *pLoopLevel);
        // Add a loop to loop stack, assuming the upper 12-bit loop count and nested loop depth are already checked.
        // Return loop stack size which represents current loop depth after adding the specified loop.
        unsigned int AddLoop(std::stack<LoopStackStruct> *pLoopStack, unsigned int loopInstr, unsigned int loopCount, unsigned int loopStart, unsigned int loopEnd);
        bool PopLoop(std::stack<LoopStackStruct> *pLoopStack, unsigned int *pLoopLevel);
        bool GetTopLoopCount(std::stack<LoopStackStruct> *pLoopStack, unsigned int *pLoopCount);

	int WriteDestBlock(int blockNumber, MP_InstrData& microInstr);
	void ProcessBlockEnd(std::vector<MP_InstrDataRec>& VecinstrRecord,
			     MP_InstrData& microInstr,
			     int dataRatio,
			     int numLookAheadVecs);
	    

	DataRatioTransType TranslateRpt(UTLPatternMicroInstrData& micro, std::vector<MP_InstrDataRec>& instrRecs);

        DataRatioTransType TranslateRptCpu(UTLPatternMicroInstrData& micro, std::vector<MP_InstrDataRec>& instrRecs);

	DataRatioTransType TranslateCond(UTLPatternMicroInstrData& micro, 
					 std::vector<unsigned int>& prevInsts,
					 int nextSrcInst,
					 bool& checkPrevNop,
					 std::vector<MP_InstrDataRec>& instrRecs);

	DataRatioTransType TranslsateSetClrFlags(UTLPatternMicroInstrData& micro, std::vector<MP_InstrDataRec>& instrRecs);

	DataRatioTransType TranslateStartLoop(UTLPatternMicroInstrData& micro, 
					      int& block_number,
					      int& blockStartVec,
					      std::vector<int>& blockMicros,
					      std::vector<MP_InstrDataRec>& instrRecs);


	DataRatioTransType TranslateStartLoopCpu(UTLPatternMicroInstrData& micro, std::vector<MP_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateEndLoop(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<MP_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateEndLoopCpu(UTLPatternMicroInstrData& micro, std::vector<MP_InstrDataRec>& instrRecs);
        DataRatioTransType TranslateJumps(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, const std::vector<int>& blockMicros, std::vector<MP_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateStop(UTLPatternMicroInstrData& micro, std::vector<MP_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateStopKA(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<MP_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateMatchInstrs(unsigned int srcInstr, unsigned int operand, std::vector<MP_InstrDataRec>& instrRecs);
	DataRatioTransType TranslsateSinglePassMatch(UTLPatternMicroInstrData& micro, std::vector<MP_InstrDataRec>& instrRecs);
	
	DataRatioTransType TranslateType2Type4(UTLPatternMicroInstrData& micro, std::vector<MP_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateNop(UTLPatternMicroInstrData& micro, int scanChainLen, std::vector<MP_InstrDataRec>& instrRecs);
	
	void TranslateVecInstrData( int dataRatio,
				    DataRatioTransType transType,		       
				    std::vector<unsigned int>& prevInsts,
				    bool checkPrevNop,
				    std::vector<MP_InstrDataRec>& VecinstrRecord,
				    bool containsDspCapture,
				    MP_InstrData& microInstr);



        int TranslateFlags(unsigned int value, unsigned int& set_flag);
        int TranslateCondition(unsigned int value, unsigned int *pOpCond);

        std::map<std::string, unsigned int > labelLookup;
	void ReportError(int offset, int& errNum, std::string& msg);

};


