#pragma once

// ***************************************************************************** 
// MP_Pattern.h
// ***************************************************************************** 

#include "support_lib/include/TS_Pattern.h"
#include "support_lib/mp_digital/pattern_support/MP_PatternLV.h"
#include "dev/UTLDigitalSupport.h"

/*
#if !defined(STAND_ALONE)
#include "UnisonDriver.h"
#include "MP_WFCompiler.h"
#endif // !defined(STAND_ALONE)

#include "UTL_PatternSupport.h"
#include "UTL_PatternLVSupport.h"
#include "UTLPatternTranslationSupport.h"
*/

class MP_Pattern : public TSPattern {
    public:
        MP_Pattern(unsigned int pId);
        ~MP_Pattern();

        virtual int SetupPatternTranslation(); 
             virtual int InitTranslation(int domain_index, int trans_index);
        virtual int CreateTranslator(int domain_index, int trans_index);
              virtual int TranslateDomain(int domain_index);
        virtual int Translate();
        virtual int TranslationComplete(int domain_index, int trans_index, boolean tras_error);
        virtual void DebugDump(FILE* file, int indent) const;
	virtual bool VerifyPattern(int hwType) const;

#if !defined(STAND_ALONE)
	void RemapPattern();
        bool Load(bool complete_load, int hwType);
        void NotifySyncRefMapping(int syncrefid, const std::vector<UTL_PatternTrigger>& patternTriggers);
	bool TranslationFailed() { return TranslateFailed; }
#endif



        //-------------------------------------------------------------------------
        // Returns the MP_PatternLV object that corresponds to the specified slice.
        //-------------------------------------------------------------------------
        MP_PatternLV* GetMPPatternLV(const UTLDigitalSlice& slice);

    private:
        // disallow default constructor and copy constructor
        MP_Pattern();
        MP_Pattern(const MP_Pattern&);

#if !defined(STAND_ALONE)
        MP_Pattern& operator=(const MP_Pattern&);
	static bool m_dumpLoadTimes;
#endif // !defined(STAND_ALONE)

        int                     tiPat_Id;               // unique ID
        UTLPatternSupport       utlpat;
	bool                    TranslateFailed;

        class SliceData {
        public:
            //SliceData() : list
            ~SliceData() {}

            //std::vector<int> pgidList;
        };
	void SetTranslationFailed() { TranslateFailed = true; }
};


class MP_PatternManager {
   public:
        ~MP_PatternManager();

        // returns singleton instance
        static MP_PatternManager * Instance(); 
        static void Clear(); 
        // get PatternExec instance for pId, or create one if necessary
        MP_Pattern * GetPattern(int pId);

        // sbadalya 157757 05-25-2015
        // Delete MP_Pattern by pId
        void DeletePattern(unsigned int pId);

#if !defined(STAND_ALONE)

        bool ModifyLoopCounter(UTL_ModCounterStruct const &inData, int hwType);
        bool ModifyRepeatCounter(UTL_ModCounterStruct const &inData, int hwType);
        UTL::UnsignedM  GetModifiedVecCount() {return s_ModifiedVec;}

#endif // !defined(STAND_ALONE)


   private:
        MP_PatternManager();

        static MP_PatternManager * m_instance;
#if !defined(STAND_ALONE)
        UTL::UnsignedM   s_ModifiedVec; 
#endif // !defined(STAND_ALONE)

        std::vector<MP_Pattern*>  m_patArray;
};









