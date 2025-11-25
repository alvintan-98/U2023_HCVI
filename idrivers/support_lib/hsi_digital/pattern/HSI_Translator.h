#pragma once

#include "UTL_BaseTranslator.h"
#include "HSI_PatternLV.h"
#include <stack>
class HSI_PatternLV;

enum hsiBlockStatus {
    hsiBlockEmpty,
    hsiPartialBlock,
    hsiBlockFull
};

class HSI_TranslationData {
 public:
    HSI_TranslationData(std::vector<int>& pinList,
                          UTLPatternNamespaceSupport nameSpace);

    ~HSI_TranslationData();
    
    // --------------------------------------------------------------------------------------
    // ProcessRptData - adds data for vectors that are repeated into the outputData array
    // --------------------------------------------------------------------------------------
    bool ProcessRptData(int& destAddr, std::vector<std::vector<bool>>& vectorBits, int& vstart, bool& outputDataFull);

    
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
                         int& destAddr, 
                         std::vector< short int>& vectorCellData,
                         bool containsRpt,
                         std::vector<std::vector<bool>>& vectorBits,
                         bool& dataOutputFull);

    // --------------------------------------------------------------------------------------
    // Add an element to the output data vector for all pins. Return true if the block is full.
    // --------------------------------------------------------------------------------------
    hsiBlockStatus AddOutputData(std::vector<std::vector< unsigned int> >& destVecData, int&blockSize, bool partialData = false);

    // ------------------------------------------------------------------------------
    // copy the data from destVecData into vectorBits
    // ------------------------------------------------------------------------------
    void copyVectorBits(std::vector<std::vector< unsigned int> >& destVecData, std::vector<std::vector<bool>>& vectorBits);

 private:
    std::vector<unsigned int>  outputData;
    std::vector<int>         patPinList;
    unsigned int             bitMask;
    int                      numVectors;
    UTLPatternNamespaceSupport patNameSpace;
    std::map<int, UTLAliasMapSupport> aliasMaps;
    std::map<int, std::map<short int, UTLAliasMapSupport::UTLAliasInfo> > aliasInfoCache;
    int                      largestPgid;
};

struct loopDataType {
    loopDataType(int start, int rpt): loopStart(start), numVecs(0), rptValue(rpt) {}
    unsigned int  loopStart;
    unsigned int  numVecs;
    unsigned int  rptValue;
};


class HSI_Translator : public UTLBaseTranslator
{



    public:
        HSI_Translator (unsigned int tId, const UTLSrcPatVarSupport& source_LV, UTLInstrPatVarSupport& dest_LV);

        virtual ~HSI_Translator() {};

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
        HSI_PatternLV*             m_pDestHSI2XLV;
        int                        m_destAddr;
        int                        m_destBlockSize;
        HSI_GlobalData             m_globalData;
        std::vector<int>           destPinList;
        int                        largestPgid;

        int                        genBlockStartVec;
        int                        genLastVectorInBlock;
        int                        drBlockStartVec;
        int                        drLastVectorInBlock;

	unsigned int               numSourceVecs;
	int                        numSlices;
	UTLPatternType             pattype;
	int                        dataRatio;
        int                        domainIndex;
        HSI2XMtdType               mtdType;
        int                        loopNum;
        std::vector<loopDataType>  patLoops;
        std::vector<HSISubPatType> subPats;

        std::vector<std::vector< short int> > srcVecCellData;
        std::vector<int> genMicroIdData;
        std::vector<std::vector< unsigned int> > destVecData;
        std::vector<HSI2XBlockData>   blockData;

	// The following variables are used in the translation loop
        std::string                msg;
	int                        NumErrors;
        int                        loopStartLoc;


        enum ERR_CODE
        {
            ERR_NONE,
            ERR_UNSUPPORTED_INST,
            ERR_LOOP_COUNT,
            ERR_CLOOP_COUNT,
            ERR_REPEAT,
	    ERR_ALIGN_REF_NOT_SUPPORTED,
	    ERR_DSP_REF_NOT_SUPPORTED,
	    ERR_REGSEND_REF_NOT_SUPPORTED,	    
            ERR_CAPTURE_REF_NOT_SUPPORTED,
            ERR_INVALID_PATTERN_SIZE,
            ERR_INVALID_KAP_PATTERN_SIZE,
            ERR_INTERNAL_ERROR,
            ERR_NESTED_LOOPS_NOT_SUPPORTED,
            ERR_INVALID_LOOP_START_LOC,
            ERR_INVALID_LOOP_SIZE,
            ERR_INVALID_LOOP_VALUE,
            ERR_INVALID_NUM_LOOPS,
            WARNING_AUTOFILL_VECS,
            ERR_INVALID_PATTERN_TYPE,
            ERR_INVALID_KAP_INSTR,
            ERR_INVALID_DATA_RATIO,
            ERR_INVALID_LABEL_LOC, 
       };



	int OutputBlockData(HSI_TranslationData& transData, 
                            int& dest_block_num, 
                            int& dest_block_offset, 
                            bool outputBlockFull, 
                            bool partialData);

	int WriteDestBlock(int dest_block_num, int& dest_block_offset);
	void ReportError(int offset, int& errNum, std::string& msg);

        int GetGenBlockInstr(int& blaock);
        int GetDRVectorBlockData(int& block);

	int TranslateMicroInsructions(int srcMicroAddr, 
                                      bool mixedInstr,
                                      HSI_TranslationData& transData, 
                                      UTLPatternMicroInstrData& micro, 
                                      int& dest_block_num, 
                                      int& dest_block_offset, 
                                      bool partialData,
                                      std::vector<std::vector<bool>>& vectorBits,
                                      bool kapPat);

	int TranslateRpt(int& destAddr, 
                          HSI_TranslationData& transData, 
                          UTLPatternMicroInstrData& micro, 
                          int& dest_block_num, 
                          int& dest_block_offset, 
                          bool partialData,
                          std::vector<std::vector<bool>>& vectorBits);

	void TranslateNop(UTLPatternMicroInstrData& micro);
	void TranslateStartLoop(int srcMicroAddr, UTLPatternMicroInstrData& micro);
	void TranslateEndLoop(int srcMicroAddr,UTLPatternMicroInstrData& micro);

        int expandKapPattern(int& dest_block_num, 
                             int& dest_block_offset, 
                             HSI_TranslationData& transData);

        int expandKapPattern();

        void AddHSIXrefEntry(int sourceAddr, int endAddr);

        int WriteHSIXref();

};

class HSI_TranslatorManager
{
    public:
        ~HSI_TranslatorManager();


    private:
        HSI_TranslatorManager();

        static HSI_TranslatorManager * m_instance;
        std::vector<HSI_Translator*> m_translateArray;
};

