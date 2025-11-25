
#pragma once

// ***************************************************************************** 
// XS_Pattern.h
// ***************************************************************************** 

#include "TS_Pattern.h"
#include "XS_PatternLVSupport.h"
#include "XS_PatternLV.h"

class XS_PatternLV;

class XS_SplitPatMicroInsts;
class XS_Pattern : public TSPattern {
public:
    XS_Pattern(unsigned int pId);
    ~XS_Pattern();

    virtual int SetupPatternTranslation();
	virtual int InitTranslation(int domain_index, int trans_index);
    virtual int CreateTranslator(int domain_index, int trans_index);
    virtual int Translate();
    virtual int TranslationComplete(int domain_index, int trans_index, boolean trans_error);
	virtual int TranslateDomain(int domain_index);
	int GetPatternId() { return m_pId; }

	//-------------------------------------------------------------------------------------------------
	// Returns the KeepAlive pattern multiplier across all slices
	//-------------------------------------------------------------------------------------------------
	int GetKapMultiplier (UTLPatternType pat_type, int min_kap_counts, int rpt_pipeline);
	
	//-------------------------------------------------------------------------------------------------
	// Resets the KeepAlive pattern multiplier for recomputation across all segments.
	//-------------------------------------------------------------------------------------------------
	void ResetKapMultiplier () {KapMultiplier = -1; }

	//-------------------------------------------------------------------------------------------------
	//-------------------------------------------------------------------------------------------------
	virtual void DebugDump(FILE* file, int indent) const;
	virtual bool VerifyPattern(int hwType) const;

#if !defined(STAND_ALONE)
	void RemapPattern();
    bool Load(UTL::SITE site, bool complete_load);
    bool LoadSlice (UTL::SITE site, UTLDigitalSlice slice, bool complete_load);
    static int GetGenericPatternInfo (UTL::Pattern& pat, int& uno_line_num, int32_t CpmPid, int32_t DpmPid, int32_t CpmOffs, int32_t DpmOffs);
    static bool GetScanInfo (int32_t DpmPid, int32_t DpmOffs, int tc, int& scanBit, int& scanRegister, UTLDigitalSlice slice);
    void NotifySyncRefMapping(int syncRefId, const std::vector<UTL_PatternTrigger>& resources);
	// Returns the XS_PatternLV object that corresponds to the specified slice.
	// -------------------------------------------------------------------------
	XS_PatternLV* GetXSPatternLV(const UTLDigitalSlice& slice, UTLPatternSupport& utlpat);
	bool TranslationFailed() { return TranslateFailed; }

#endif // !defined(STAND_ALONE)

	static void SerializeName(std::string name, std::vector<int>& serialized_data);
	static std::string DeserializeName(const std::vector<int>& serialized_data, int& vindex);

private:
    // disallow default constructor and copy constructor
    XS_Pattern();
    XS_Pattern(const XS_Pattern&);
    XS_Pattern& operator=(const XS_Pattern&);
    int			m_pId;      		// unique ID
    bool m_debugPrint;
    XS_SplitPatMicroInsts* SplitData;               // used for pattern translation
    int KapMultiplier;
    std::map<int,XSGenericPatXref> XSXref;               // xsxref per domain
    bool                    TranslateFailed;

    void SetTranslationFailed() { TranslateFailed = true; }

};





class XS_PatternManager{
   public:
        ~XS_PatternManager();

        // returns singleton instance
        static XS_PatternManager * Instance(); 
        static void Clear();

        // get Pattern instance for pId, or create one if necessary
        XS_Pattern * GetPattern(unsigned int pId);
        // get Pattern by name, return NULL if not found
        XS_Pattern * GetPattern(const std::string &patternName);

        // sbadalya 157757 05-25-2015
        // Delete XS_Pattern by pId
        void DeletePattern(unsigned int pId);
   private:
        XS_PatternManager();

        static XS_PatternManager * m_instance;
        std::vector<XS_Pattern*>  m_patArray;
};























