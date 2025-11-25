//
// Copyright (C) LTX-Credence 2013
//               ALL RIGHTS RESERVED
//
// Module: HSI_PatternLV.h
// Created: Jan 21, 2013
// Description:
//

#pragma once

// *****************************************************************************
// HSI_PatternLV.h
// *****************************************************************************

#include <UnisonDriver.h>
#include "TS_PatternSupport.h"

#include <vector>


#if MAKE_HSI_DIGITAL
#if !defined(STAND_ALONE)
    #include "HSI_WFCompiler.h"
    #include "HSI_PatHwAccess.h"
#endif // !defined(STAND_ALONE)
#endif

class HSI_Pattern;


enum HSI_PatternLVStatus {
    HSI_StaleVectors  =		0x1,      // Need servicing on vector loader 
    HSI_NeedsPartialDataLoad =  0x2,      // Need to get vector data for dirty pins
    HSI_NeedsFullDataLoad =     0x4,      // Need to get vector data for all pins
    HSI_NeedsDataLoad =         0x6,      // Need to get data to add to the HSI2x daaset
    HSI_InitialLoad =           0x1000,   // This bit will be set if this is the first load or load after complete re-translation
    HSI_VectorDataStale =       (HSI_StaleVectors | HSI_NeedsDataLoad),
    HSI_NeedsReload = (HSI_NeedsFullDataLoad | HSI_StaleVectors | HSI_InitialLoad),
 
};


// Pattern content type value for HSI_PatternLV objects. Value is 4 because
// of old EV_PatternType value to keep the binary files the same.
const unsigned int HSI_PAT = 4;


#define HSI_BLOCK_VECTOR_COUNT    8192
#define HSI_RPTI_LOOKUP_LEN        1000
#define HSI_MAX_20_BIT_VALUE        0xFFFFF
#define HSI_MAX_31_BIT_VALUE        0x7FFFFFFF

#define MIN_HSI_KAP_VEC_COUNT      32
#define HSI_MAX_SEND_REF_WAVEFORM  128  /* 7 bits */

#define MAX_UINT_64_BIT_VALUE    0xFFFFFFFFFFFFFFFFULL
#define MAX_UINT_32_BIT_VALUE    0xFFFFFFFF

#define ENDIAN_BIT_FIELD(a,b,c,d,e,f,g,h,i,j,k,l,m)     m; l; k; j; i; h; g; f; e; d; c; b; a;
#define HSI_MSPG_MATCH_PIPELINE 95

//#define DEBUG_HSI_PATTERNLV 1



enum HSI_WSComponetType {
    HSI_WS_PIN_DATA
 };


// define the order of each group of data stored in TS Blocks
enum HSI__WSGlobalType {
    HSI_WS_LAST_BLOCK_SECTION,
    HSI_WS_PATTERN_SIZE = 0,
    HSI_GLOBAL_DATA_SIZE,
    HSI_GLOBAL_DATA,
    HSI_REVISION_DATA_SIZE,
    HSI_REVISION_DATA,
    HSI_XREF_SIZE,
    HSI_XREF_DATA,
    HSI_WS_BLOCK_DATA_SIZE,
    HSI_WS_BLOCK_DATA,
    HSI_SUB_PAT_DATA_SIZE,
    HSI_SUB_PAT_DATA,
    HSI_LAST_DATA_SECTION
};

enum HSI2XMtdType {
    HSI_SingleTimeDomain = 0,
    HSI_MultiTimeDomain = 1
};


class HSI2XRevNumber : public TSRevNumber {
 public:
    HSI2XRevNumber();
    ~HSI2XRevNumber();
    virtual void InitializeRevisionChangeData();
    virtual void ClearFileRevisions();

 private:
};



struct HSI2XBlockData {
    HSI2XBlockData(): offset(0), size(0) {}
    HSI2XBlockData(int boffset, int bsize): offset(boffset), size(bsize) {}
    int offset;
    int size;
};

struct HSISubPatType {
    HSISubPatType(): startWord(0), numWords(0), rptValue(0) {}
    HSISubPatType(unsigned int start, unsigned int numWds, unsigned int rpt): startWord(start), numWords(numWds), rptValue(rpt) {}
    unsigned int startWord;
    unsigned int numWords;
    unsigned int rptValue;
};


struct HSI_ModLoopData {
    unsigned int endLoopOffset;
    unsigned int condition;
};

class HSI_GlobalData
{
    private:
        union  HSI_Flags // TODO: replace union with class
        {
            unsigned int all;
            // global flags will be saved in TSBlockData at the end of vector translation
            struct GlobalFlags {
                unsigned int patternVecsPadded :  1;
                unsigned int SpareBits         : 31;      // Extra
            } HSI2X;

            void Clear() { all = 0; }
        };

    protected:
        HSI_Flags    m_flags;

    public:
        HSI_GlobalData();
        virtual ~HSI_GlobalData();

        // Returns true if the pattern was padded.
        bool IsPatternPadded() { return (m_flags.HSI2X.patternVecsPadded == 1); }
        void SetPatternPadded() { m_flags.HSI2X.patternVecsPadded = 1; }

        void Serialize(unsigned int *buf, bool bWrite = false);
        unsigned int GetBufSize();

        void print();

        void DebugDump(FILE* file, int indent);

    private:
        HSI_GlobalData(const HSI_GlobalData& obj);
        HSI_GlobalData& operator = (const HSI_GlobalData& obj);

        unsigned int m_bytesRead;

};


class HSI_ucVld;
class HSI_PatternLV
{

    typedef std::vector<std::vector<unsigned char> > DataLookUpTable;  // TODO: remove it once it is provided in Stinger

    public:
        HSI_PatternLV(int patlvid);

        virtual ~HSI_PatternLV();

        //-------------------------------------------------------------------------------------------------------
        // Returns name of the pattern object.
        //-------------------------------------------------------------------------------------------------------
        const std::string GetName() const;

        //-------------------------------------------------------------------------------------------------------
        // Return the pattern type for this pattern.
        //-------------------------------------------------------------------------------------------------------
        UTLPatternType GetPatternType() const;

        //-------------------------------------------------------------------------------------------------------
        // Return the number of vectors for this pattern.
        //-------------------------------------------------------------------------------------------------------
        int GetPatternSize() const { return m_patternSize; }

        //-------------------------------------------------------------------------------------------------------
	// Reloads the contents of the object from the upf file.
        //-------------------------------------------------------------------------------------------------------
	void RemapPattern();

        //-------------------------------------------------------------------------------------------------------
        // Returns the Parent object of this PatternLV.
        //-------------------------------------------------------------------------------------------------------
        HSI_Pattern* GetParent();

        //-------------------------------------------------------------------------------------------------------
        // Returns the Id for this Pattern  object.
        //-------------------------------------------------------------------------------------------------------
        int GetPatternLVId() { return m_patLVId; }


        //-------------------------------------------------------------------------------------------------------
        // Dump contents of the object.
        //-------------------------------------------------------------------------------------------------------
        void DebugDump(FILE* file, int indent);

        //-------------------------------------------------------------------------------------------------------
        // Convert the Xref Data into a stream of ints.
        //-------------------------------------------------------------------------------------------------------
        void SerializeXrefData(std::vector<int>& data) const;

        //-----------------------------------------------------------------------------
        //  Calculate the size (in ints) of the buffer needed to store the serialized this object.
        //-----------------------------------------------------------------------------
        unsigned int GetXrefSerializedSize(void) const;

        //-----------------------------------------------------------------------------
        //  Create Xref data for stream of ints.
        //-----------------------------------------------------------------------------
        unsigned int DeserializeXref(const std::vector<int>& data);

        //-------------------------------------------------------------------------------------------------------
        //-------------------------------------------------------------------------------------------------------
        const std::map<int, std::vector<UTL_PatternTrigger> > & GetSyncRefMapping() const { return m_syncRefMapping; }

        void InitTranslation();

	//-----------------------------------------------------------------------------
	// Return srcOffset(s) corresponding to tester offset
	//-----------------------------------------------------------------------------
        int GetSrcOffset(int pd3xOffset, int& srcBeginOffset, int& srcEndOffset);

	//-----------------------------------------------------------------------------
	// Return corresponding tester offset(es) for given source offset
	//-----------------------------------------------------------------------------
	int GetGenericDestOffset(int src_offset, int& destBeginOffset, int& destEndOffset);

        //-----------------------------------------------------------------------------
        // Get the global trans data.
        //-----------------------------------------------------------------------------
        int GetGlobalData();

#if !defined(STAND_ALONE)

        //-------------------------------------------------------------------------------------------------------
        // Returns the parallel pattern ID of this load variation
        //-------------------------------------------------------------------------------------------------------
        int GetPID() const;
        
        //-------------------------------------------------------------------------------------------------------
        // Set the parallel PID
        //-------------------------------------------------------------------------------------------------------
        void SetPID(int pid);

        //-------------------------------------------------------------------------------------------------------
        // Sets status bits for Pattern Loading.
        //-------------------------------------------------------------------------------------------------------
        void SetLoaderStatus(int bits);

        //-------------------------------------------------------------------------------------------------------
        // Reset status bits for Pattern Loading.
        //-------------------------------------------------------------------------------------------------------
        void ResetLoaderStatus(int bits);

        //-------------------------------------------------------------------------------------------------------
        // Return Loader status flags
        //-------------------------------------------------------------------------------------------------------
        int GetLoaderStatus() { return m_loaderStatus; }

        //-------------------------------------------------------------------------------------------------------
        // TODO:  Move support down from Envision layer.
        // Reset status bits for Pattern Loading.
        //-------------------------------------------------------------------------------------------------------
        void MarkPatternForReload();

        //-----------------------------------------------------------------------------
        // Do all the pin setup that requires filtering for compile type, hardware type,
        // and null pins.
        //-----------------------------------------------------------------------------
        void  SetupPins(UTLSrcPatVarSupport &utlSrcPat, std::vector<int> &validPins, int &largestPgid, UTL::PinML& nPins);

        //-----------------------------------------------------------------------------
        // Read in label information from pattern memory
        //-----------------------------------------------------------------------------
        void FillLabel();
        
        //-----------------------------------------------------------------------------
        // returns false if any of the pins are not HSI2X pins.
        //-----------------------------------------------------------------------------
        bool ValidatePins();

        //-----------------------------------------------------------------------------
        // Load a slice of the pattern.
        //-----------------------------------------------------------------------------
        bool LoadSlice(UTLDigitalSlice slice, bool completeLoad);
        bool AddPatternToSequence(StringS seqName, bool firstInSeq, bool lastSeqEntry);

        // Load SyncRef micro instructions
        bool LoadSyncRefs();


        //-----------------------------------------------------------------------------
        // update the loop count in hardware
        //-----------------------------------------------------------------------------
        void UpdateLoopCount(UTLDigitalSlice slice,
			     unsigned int vecAddr, 
			     const std::vector<unsigned int>& siteValues);


        bool IsKapPattern() const;

	// The following are support methods for HUTs


	static HSI_PatternLV* GetPatternLV(std::string patName, UTLDigitalSlice digSlice);
	void ClearPatternMemory();

	double GetTimeLoadVecData() const { return m_timeLoadVecData; }
	double GetTimeLoadOpCodes() const { return m_timeLoadOpCodes; }

	int GetNumUSeqPins() const;
	UTL::StringS GetUSeqPinName(int useqPinIndex) const;
	UTL::PinML GetUSeqPins(int useqPinIndex) const;

	// Get the vector data for a pgid from the src pattern that correspond to the
	// specified destination blockNum. 
	
	void DisplayVerifyErrors(const std::vector<unsigned int>& expectedData, const std::vector<unsigned int>& actualData);
	bool VerifyPattern(UTLDigitalSlice slice);

        std::vector<int> GetDirtyPins() { return m_dirityPins; }
        void SetDirtyPins(std::vector<int> dirtyPins) { m_dirityPins = dirtyPins; }
        void ForcePatternReload();

        int GetNumSubPats() {  return subPatData.size(); }
        HSISubPatType GetSubPatData(int subPatIndex);
 
#endif // !defined(STAND_ALONE)


	static unsigned int getNumActiveSites();


        void SetPid(int pid) { m_PId = pid; }
        int GetPId() { return m_PId; }
        void DumpOpc(UTLDigitalSlice &slice, FILE* file, int indent);

        void SetDataRatio(unsigned int ratio) { m_dataRatio = ratio; }

        void  AddSectionUsed(int sectid) { m_revNumber.AddSectionUsed(sectid); }
        void  AddBlockSectionUsed(int sectid) { m_revNumber.AddBlockSectionUsed(sectid); }
        void SetRevNumberFromContents() { m_revNumber.SetRevNumberFromContents(); }
        int  GetFileRevisionNumber() { return m_revNumber.GetFilePatRevsion(); }
        void SerializeRevNumberData(std::vector<unsigned int>& outData) { m_revNumber.Serialize(outData); }
        void SetupRevisionDataForWrite(int revNumber);
        void SetupRevisionDataForRead(int revNumber);
        int  GetBlockSectionRev(int sectid) { return m_revNumber.GetFileBlockSectionRevision(sectid); }
        int  GetSectionRev(int sectid) { return m_revNumber.GetFileSectionRevision(sectid); }
        bool ContainsValidData() { return m_validData; }
        bool IsPatternPadded() { return m_globalData.IsPatternPadded(); }

        // testing ports
        static void testPortRegisterVldCallback( void (*callback)(unsigned int *, unsigned int) );
        static void callbackVldTest( unsigned int *, unsigned int );

        enum HSI_DiagSetupFlags {
            HSI_DIAG_FLAG_VIRGIN   = 0x00,
            HSI_DIAG_FLAG_LOAD_OPC = 0x01
        };

        static unsigned int GetDiagSetupFlags();
        static void SetDiagSetupFlags(unsigned int flags);
	static void EnableMTDMatch() { m_enable_mtd_match = true; }
	static bool GetMTDMatchEnableFlag() { return m_enable_mtd_match; }

        static bool                 m_debugPrint;
        static bool                 m_printAddrOnly;
        static bool                 m_debugRptLoopCount;
        static bool                 m_debugDumpVld;
	static bool                 m_dumpLoadTimes;
	static bool                 m_enable_mtd_match;
	static bool                 m_singleThreadPatLoad;
	static bool                 m_verifyPat;

    protected:
        int m_patLVId;

	friend class HSI_Translator;
    private:
        UTLInstrPatVarSupport       m_patLV;
        HSI_GlobalData              m_globalData;
        std::vector<unsigned int>   m_blockBackgroundIds;   // the array of  default background vector IDs indexed by blocks
        int                         m_loaderStatus;
        unsigned int                m_dataRatio;
        int                         m_patternSize;

        std::map<int, std::vector<UTL_PatternTrigger> >    m_syncRefMapping;
	std::vector<unsigned int> m_modify_to_mjsr;            // list of source vectors that need to be changed from JSR to MJSR
        HSI2XRevNumber                 m_revNumber;         // revision numbers of gx translation
        bool                        m_validData;         // set to false if construtor or remap fails and read contains invalid data.
        std::vector<HSI2XBlockData>    blockData;           // workspace block info (tmp ??)
        TSPatternAddrXref*          m_genericToHSI2XXref; // Xref lookup between generci pat and PD3x pattern
        std::vector<int>            m_dirityPins;         // pins modified to partial translation/load
        std::vector<HSISubPatType>  subPatData;           // sub pattern list

	bool ReadFileData();
	void Clear();


#if !defined(STAND_ALONE)
        bool m_dmaUsed;
	unsigned int numActiveSites;

        HSI_PatternLV& operator=(const HSI_Pattern&);

        //-----------------------------------------------------------------------------
	// Get the lvectorIds and pSelIds from the src pattern that correspond to the
	// specified destination blockNum.
        //-----------------------------------------------------------------------------
	void GetSrcIds(UTLDigitalSlice slice,
		       int blockNum,
		       int blockOffset,
		       int blockSize,
		       UTLSrcPatVarSupport utlSrcPat,
		       bool completeLoad,
		       std::vector<int>& lvectorIds,
		       std::vector<unsigned int>& pSelIds);
	    


	double m_timeLoadVecData;
	double m_timeLoadOpCodes;


 #endif // !defined(STAND_ALONE)

	//-------------------------------------------------------------------------------------------------------
	// Set the number of vectors for this pattern.
	//-------------------------------------------------------------------------------------------------------
	void SetPatternSize(int pattern_size) { m_patternSize = pattern_size; }

        //-------------------------------------------------------------------------------------------------------
        // Add entry to the Generic to PD3x Xref object
        //-------------------------------------------------------------------------------------------------------
        void AddHSI2XXrefEntry(int srcVecEnd, int compressedAddr, int expEndAddr);




        static void (*testPort)( unsigned int * vldStream, unsigned int len );

        int m_PId;            // pid
        bool modLoadSize;     // load size is changed for PatAllocator unit test
        static unsigned int DiagSetupFlags;
        int64_t m_PatternLoadTransactionCount;

};

class HSI_PatternLVManager {
    public:
        ~HSI_PatternLVManager();

        // returns singleton instance
        static HSI_PatternLVManager * Instance();


        // get PatternLV instance for plvid, or create one if necessary. 
	// Note: if there are no HSI2X pins used by this pattern on the tester
	// the method will return NULL.
        HSI_PatternLV * GetPatternLV(const UTLInstrPatVarSupport& instVar);

	// Returns the HSI_PatternLV object for the patlvid, if one
	// does not exist it is created even if there are no HSI2X filtered
	// pins (the tester contains HSI2X baoards to the HSI2X Translation).
        HSI_PatternLV * GetPatternLVForTranslation(const UTLInstrPatVarSupport& instVar);

        // get PatternLV object for the specified pid
        HSI_PatternLV* GetPatternLV(int pid);

        // update the m_PidArray lookup to add this patternlv
        void SetPid(int pid, HSI_PatternLV* patlv);

        // sbadalya 157757 05-26-2015
        // remove the patternlv object from the manager and destruct
        // the HSI_PatternLV object.
        void DeletePatternLV(unsigned int patlvid);

    private:
        HSI_PatternLVManager();
        std::vector<bool> m_loadedSlots;

        static HSI_PatternLVManager * m_pInstance;
        std::vector<HSI_PatternLV*>  m_patlvidArray;    // Indexed by PatternLVID, using separate parallel and scan LVId.
        std::vector<HSI_PatternLV*>  m_PidArray;        // Indexed by PID
};

#if !defined(STAND_ALONE)
#define DUMP_VLD 0

#if DUMP_VLD
#include <fstream>
#include <iostream>
#endif

#endif // STAND_ALONE









