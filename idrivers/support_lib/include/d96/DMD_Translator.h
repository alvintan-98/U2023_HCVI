#ifndef DMD_TRANSLATOR_H
#define DMD_TRANSLATOR_H

// ***************************************************************************** 
// DMD_Translator.h - The Diamond translator class.
// ***************************************************************************** 

//#include "dev/UTL_PatternSupport.h"
#include "UTL_BaseTranslator.h"
#include <stack>
#include "DMD_PatternLV.h"

enum RecurseType {
   Subr_Recurse = 0,
   Loop_Recurse = 1,
   Main_Recurse = 2,
   Match_Recurse = 3
};


enum TranslationState {
   LV_TranslationNeeded,
   LV_TranslationInProgress,
   LV_TranslationDone
};

//enum TranslationType {
//   LV_CompleteTranslation,
//   LV_MicroInstrRpt,
//   LV_PatternVecData
//};


const int OPERAND_31_BIT_MAX = 0x7FFFFFFF;
const unsigned int MAX_LOOP_COUNT = 0x7FFFFFFF;
const unsigned int MIN_LOOP_COUNT = 2;


struct LoopStackStruct {
    LoopStackStruct(unsigned int instrEnum, unsigned int destInst, unsigned int loopCount, unsigned int loopStart, unsigned int loopEnd) : 
	srcInstrEnum(instrEnum), destInstr(destInst), loopCount(loopCount), loopStart(loopStart), loopEnd(loopEnd) {}
    unsigned int srcInstrEnum;
    unsigned int destInstr;
    unsigned int loopCount;    // Number of vectors for the current subroutine. Default to 0.
    unsigned int loopStart;    // loop start vector location
    unsigned int loopEnd;    // loop end vector location
};

enum D96MtdType {
    D96_SingleTimeDomain = 0,
    D96_MultiTimeDomain = 1
};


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

class DMD_Translator : public UTLBaseTranslator  {
    public:


        DMD_Translator (unsigned int tId, const UTLSrcPatVarSupport& source_LV, UTLInstrPatVarSupport& dest_LV);

        DMD_Translator (unsigned int tId); 

        virtual ~DMD_Translator() {};

	virtual int Translate();
        virtual int AddTranslatedLabel (int source_offset, const char* label_name);

        int CheckType2Instrs(unsigned int& instr, unsigned int& operand);
        int TranslateFlags(unsigned int value, int& set_flags);
        int TranslateCondition(unsigned int value);
        int TranslateComplete();
        bool ProcessError(int errorNum, int evo_line_number, char* errMsg, const std::string& errMsg2);
	virtual int Translate(UTL_TranslationType type, int loc);
	
	virtual int TranslateUserVector (int16_t* vector_data, 
					 int num_pins, 
		 			 const char* micro_instr, 
					 int& vector_id);

	virtual void ParallelTranslationCompete();
	void InitTranslation();
	void AddUODXrefMainEntry(int source_addr, int entry_type, int num_vecs, int new_end, int table_index);
	void ReportError(int offset, int& errNum, std::string& msg);

    private:

        int m_tId;      		// unique ID
	UTLInstrPatVarSupport _destLV;
	UTLSrcPatVarSupport   _srcLV;
	DMD_PatternLV*        _dest_dmdlv; 
	unsigned int          _destAddr;
	int                   numErrors;

	unsigned int           numSourceVecs;
	int                    numSlices;
	DMD_GlobalData         globalData;
	unsigned int           D96_LoopStart1[2];
	unsigned int           D96_LoopStart2[2];
	D96MtdType             mtdType;
	int                    dataRatio;


        bool                   prevInstIsEval;
	unsigned int           lastCondInstr;
        bool                   prevInstIsRptCpu;
	bool                   vectorHasLabel;
	bool                   containsDspSend;
	bool                   containsCapture;
	bool                   matchVectorResetNeeded;
	unsigned int           loopCPUstart;

	std::string            msg;
	std::map<const std::string, int> labelLookup;

	std::stack<LoopStackStruct> loopStack;
	unsigned int                loopLevel;
	unsigned int                loopCount;


        // Check loop restriction, up to 2 nested loops with 32-bit loop count supported.
        // loopNum is the higher 12-bit loop count.
        unsigned int CheckLoopHead(std::stack<LoopStackStruct> *pLoopStack, 
				   unsigned int loopInstr,
				   unsigned int loopCnt, 
				   unsigned int& pLoopLevel, 
				   int MaxNestedLoops, 
				   bool condLoop);

        bool CheckLoopEnd(std::stack<LoopStackStruct>& loopStack, unsigned int loopInstr, unsigned int loopCnt, unsigned int& pLoopLevel);
        // Add a loop to loop stack, assuming the upper 12-bit loop count and nested loop depth are already checked.
        // Return loop stack size which represents current loop depth after adding the specified loop.
        unsigned int AddLoop(std::stack<LoopStackStruct>& pLoopStack, unsigned int loopInstr, unsigned int loopDestInstr, unsigned int loopCount, unsigned int loopStart, unsigned int loopEnd);
        bool PopLoop(std::stack<LoopStackStruct>& pLoopStack, unsigned int& pLoopLevel);
        bool GetTopLoopCount(std::stack<LoopStackStruct>& pLoopStack, unsigned int& pLoopCount);

	int WriteDestBlock(int blockNumber, DMD_InstrData& microInstr);
	void ProcessBlockEnd(std::vector<DMD_InstrDataRec>& VecinstrRecord,
			     DMD_InstrData& microInstr,
			     int dataRatio,
			     int numLookAheadVecs);
	    

	DataRatioTransType TranslateRpt(UTLPatternMicroInstrData& micro, std::vector<DMD_InstrDataRec>& instrRecs);

        DataRatioTransType TranslateRptCpu(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, std::vector<DMD_InstrDataRec>& instrRecs);

	DataRatioTransType TranslateCond(UTLPatternMicroInstrData& micro, 
					 std::vector<unsigned int>& prevInsts,
					 bool& checkPrevNop,
					 std::vector<DMD_InstrDataRec>& instrRecs);

	DataRatioTransType TranslsateSetClrFlags(UTLPatternMicroInstrData& micro, std::vector<DMD_InstrDataRec>& instrRecs);

	DataRatioTransType TranslateMatchVector(UTLPatternMicroInstrData& micro, std::vector<DMD_InstrDataRec>& instrRecs);

	DataRatioTransType TranslateStartLoop(UTLPatternMicroInstrData& micro, 
					      std::vector<DMD_InstrDataRec>& instrRecs);


	DataRatioTransType TranslateStartLoopCpu(UTLPatternMicroInstrData& micro, std::vector<DMD_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateEndLoop(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<DMD_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateEndLoopCpu(UTLPatternMicroInstrData& micro, std::vector<DMD_InstrDataRec>& instrRecs);
        DataRatioTransType TranslateJumps(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts,  std::vector<unsigned int>& prevValues, bool& checkPrevNop, const std::vector<int>& blockMicros, std::vector<DMD_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateStop(UTLPatternMicroInstrData& micro, std::vector<DMD_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateStopKA(UTLPatternMicroInstrData& micro, std::vector<unsigned int>& prevInsts, bool& checkPrevNop, std::vector<DMD_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateMatchInstrs(unsigned int srcInstr, unsigned int operand, std::vector<DMD_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateType2Type4(UTLPatternMicroInstrData& micro, std::vector<DMD_InstrDataRec>& instrRecs);
	DataRatioTransType TranslateNop(UTLPatternMicroInstrData& micro, 
					bool containsScanPins,
					int scanChainLength,
					std::vector<unsigned int>& prevInsts, 
					std::vector<DMD_InstrDataRec>& instrRecs);
	
	void TranslateVecInstrData( int dataRatio,
				    DataRatioTransType transType,		       
				    std::vector<unsigned int>& prevInsts,
				    bool checkPrevNop,
				    std::vector<DMD_InstrDataRec>& VecinstrRecord,
				    bool containsDspCapture,
				    int & numExtraDestVecs,
				    DMD_InstrData& microInstr);

};


// We don't use this to access the translator but it 
// is needed for other things.

class DMD_TranslatorManager{
   public:
        ~DMD_TranslatorManager();

   private:
        DMD_TranslatorManager();

        static DMD_TranslatorManager * m_instance;
        std::vector<DMD_Translator*> m_translateArray;

};

#endif // DMD_TRANSLATOR_H
