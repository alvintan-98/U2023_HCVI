//
// Copyright (C) LTX-Credence 2012
//               ALL RIGHTS RESERVED
//
// Module: GX_Pattern.h
// Created: Dec 18, 2012
// Description:
//

#pragma once

#include "TS_Pattern.h"
#include "GX_PatternLV.h"
#include "dev/UTLDigitalSupport.h"

struct UTL_ModCounterStruct;        // forward reference*/

class GX_Pattern : public TSPattern
{
    public:
        GX_Pattern(unsigned int pId);
        ~GX_Pattern();

        virtual int SetupPatternTranslation();
        virtual int InitTranslation(int domain_index, int trans_index);
        virtual int CreateTranslator(int domain_index, int trans_index);
        virtual int TranslateDomain(int domain_index);
        virtual int Translate();
        virtual int TranslationComplete(int domain_index, int trans_index,  boolean trans_error = false);
        virtual void DebugDump(FILE* file, int indent) const;
	virtual bool VerifyPattern(int hwType) const;

#if !defined(STAND_ALONE)
	void RemapPattern();
        bool Load(bool completeLoad);
        void NotifySyncRefMapping(int syncRefId, const std::vector<UTL_PatternTrigger>& patternTriggers);
        // Returns the GX_PatternLV object that corresponds to the specified slice.
        //-------------------------------------------------------------------------
        GX_PatternLV* GetGXPatternLV(const UTLDigitalSlice& slice);
	
	bool TranslationFailed() { return TranslateFailed; }
#endif
	
	UTLPatternSupport GetUTLPatternSupport() { return m_utlPat; }

    private:
        // disallow default constructor and copy constructor
        GX_Pattern();
        GX_Pattern(const GX_Pattern&);

        /*int                     m_pId;                  // unique ID
        GX_GlobalData      m_globalTransData;
        int                     m_scanConfigId;         // scan config object
        bool m_debugPrint;
        bool m_scanDebugPrint;
        bool m_printAddrOnly;*/

        int                     m_tiPatId;               // unique ID
        UTLPatternSupport       m_utlPat;
	bool                    TranslateFailed;

        //-------------------------------------------------------------------------
        // Return corresponding source pattern offset for given tester pattern offset
        // for the specified digital slice.
        //-------------------------------------------------------------------------
        //int GetGenericSourceOffset(const UTLDigitalSlice& slice, int dest_offset);

        //-------------------------------------------------------------------------
        // Return corresponding tester offset(es) for given source offset
        // for the specified digital slice.
        //-------------------------------------------------------------------------
        //int GetGenericDestOffset(const UTLDigitalSlice& slice, int src_offset, int& destBeginOffset, int& destEndOffset);
        //-------------------------------------------------------------------------

	void SetTranslationFailed() { TranslateFailed = true; }

#if !defined(STAND_ALONE)
	static bool m_dumpLoadTimes;
#endif
};

class GX_PatternManager
{
    public:
        ~GX_PatternManager();

        // returns singleton instance
        static GX_PatternManager * Instance();
        static void Clear();

        // get PatternExec instance for pId, or create one if necessary
        GX_Pattern * GetPattern(unsigned int pId);

        // sbadalya 157757 05-25-2015
        // Delete GX_Pattern by pId
        void DeletePattern(unsigned int pId);

#if !defined(STAND_ALONE)

        // The following Modify*() functions are supported for user APIs
        bool ModifyLoopCounter(UTL_ModCounterStruct const &inData);
        bool ModifyRepeatCounter(UTL_ModCounterStruct const &inData);
        UTL::UnsignedM  GetModifiedVecCount() {return s_modifiedVec;}

#endif // !defined(STAND_ALONE)

    private:
        GX_PatternManager();

        static GX_PatternManager * m_instance;

#if !defined(STAND_ALONE)
        UTL::UnsignedM   s_modifiedVec;
#endif // !defined(STAND_ALONE)

        std::vector<GX_Pattern*>  m_patArray;
};









