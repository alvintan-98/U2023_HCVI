#ifndef UOD_DMD_PATTERN_H
#define UOD_DMD_PATTERN_H

// ***************************************************************************** 
// DMD_Pattern.h
// ***************************************************************************** 



#if !defined(STAND_ALONE)
#include "DMD_WaveShapes.h"
#include "vector"
#include "set"
#endif // !defined(STAND_ALONE)

#include "TS_Pattern.h"
#include "DMD_PatternLV.h"

class DMD_Pattern : public TSPattern {
    public:
        DMD_Pattern(unsigned int pId);
        ~DMD_Pattern();

        virtual int SetupPatternTranslation(); 
	virtual int InitTranslation(int domain_index, int trans_index);
        virtual int CreateTranslator(int domain_index, int trans_index);
	virtual int TranslateDomain(int domain_index);
        virtual int Translate();
        virtual int TranslationComplete(int domain_index, int trans_index, boolean trans_error);
	virtual void DebugDump(FILE* file, int indent) const;
	virtual bool VerifyPattern(int hwType) const;

#if !defined(STAND_ALONE)
	void RemapPattern();
        bool Load(bool complete_load, int hwType);
	void NotifySyncRefMapping(int syncrefid, const std::vector<UTL_PatternTrigger>& patternTriggers);
	bool TranslationFailed() { return TranslateFailed; }
#endif

/* TODO:  Remove these once Chi is done with them */
        void SetScanConfigId(int id) { } ;
        int GetScanConfigId() const { return -1; }
/*   Remove these two methods */

	//-------------------------------------------------------------------------
	// Return corresponding source pattern offset for given tester pattern offset
	// for the specified digital slice.
	//-------------------------------------------------------------------------
	int GetGenericSourceOffset(const UTLDigitalSlice& slice, int dest_offset);

	//-------------------------------------------------------------------------
	// Return corresponding tester offset(es) for given source offset
	// for the specified digital slice.
	//-------------------------------------------------------------------------
	int GetGenericDestOffset(const UTLDigitalSlice& slice, int src_offset, int& destBeginOffset, int& destEndOffset);

	//-------------------------------------------------------------------------
	// Returns the DMD_PatternLV object that corresponds to the specified slice.
	//-------------------------------------------------------------------------
	DMD_PatternLV* GetDMDPatternLV(const UTLDigitalSlice& slice);

	std::map<unsigned int, int>& GetVecToOpcode() { return vecToOpcode; }

    private:
        // disallow default constructor and copy constructor
        DMD_Pattern();
        DMD_Pattern(const DMD_Pattern&);

#if !defined(STAND_ALONE)


        DMD_Pattern& operator=(const DMD_Pattern&);
#endif // !defined(STAND_ALONE)

        int			tiPat_Id;      		// unique ID
        UTLPatternSupport       utlpat;
	std::map<unsigned int, int> vecToOpcode;
	bool                    TranslateFailed;

	void SetTranslationFailed() { TranslateFailed = true; }
#if !defined(STAND_ALONE)
	static bool m_dumpLoadTimes;
#endif
};


class DMD_PatternManager {
   public:
        ~DMD_PatternManager();

        // returns singleton instance
        static DMD_PatternManager * Instance(); 
	static void Clear();

        // get PatternExec instance for pId, or create one if necessary
        DMD_Pattern * GetPattern(int pId);

        // sbadalya 157757 05-25-2015
        // Delete DMD_Pattern by pId
        void DeletePattern(unsigned int pId);

#if !defined(STAND_ALONE)

        bool ModifyLoopCounter(UTL_ModCounterStruct const &inData, int hwType);
        bool ModifyRepeatCounter(UTL_ModCounterStruct const &inData, int hwType);
        UTL::UnsignedM  GetModifiedVecCount() {return s_ModifiedVec;}

#endif // !defined(STAND_ALONE)


   private:
        DMD_PatternManager();

        static DMD_PatternManager * m_instance;
#if !defined(STAND_ALONE)
        UTL::UnsignedM   s_ModifiedVec; 
#endif // !defined(STAND_ALONE)

        std::vector<DMD_Pattern*>  m_patArray;
};

#endif // UOD_DMD_PATTERN_H









