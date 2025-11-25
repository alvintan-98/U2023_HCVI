//
// Copyright (C) Cohu 2020
//               ALL RIGHTS RESERVED
//
// Module: HSI_Pattern.h
// Created: Nov9, 2020
// Description:
//

#pragma once

#include "TS_Pattern.h"
#include "HSI_PatternLV.h"
#include "dev/UTLDigitalSupport.h"

struct UTL_ModCounterStruct;        // forward reference*/

class HSI_Pattern : public TSPattern
{
    public:
        HSI_Pattern(unsigned int pId);
        ~HSI_Pattern();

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
        // Returns the HSI_PatternLV object that corresponds to the specified slice.
        //-------------------------------------------------------------------------
        HSI_PatternLV* GetHSI2XPatternLV(const UTLDigitalSlice& slice);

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

	
	bool TranslationFailed() { return TranslateFailed; }
#endif
	
	UTLPatternSupport GetUTLPatternSupport() { return m_utlPat; }

    private:
        // disallow default constructor and copy constructor
        HSI_Pattern();
        HSI_Pattern(const HSI_Pattern&);

        int                     m_tiPatId;               // unique ID
        UTLPatternSupport       m_utlPat;
	bool                    TranslateFailed;

	void SetTranslationFailed() { TranslateFailed = true; }

#if !defined(STAND_ALONE)
	static bool m_dumpLoadTimes;
#endif
};

class HSI_PatternManager
{
    public:
        ~HSI_PatternManager();

        // returns singleton instance
        static HSI_PatternManager * Instance();
        static void Clear();

        // get PatternExec instance for pId, or create one if necessary
        HSI_Pattern * GetPattern(unsigned int pId);

        // Delete HSI_Pattern by pId
        void DeletePattern(unsigned int pId);

#if !defined(STAND_ALONE)

        // The following Modify*() functions are supported for user APIs
        bool ModifyLoopCounter(UTL_ModCounterStruct const &inData);
        bool ModifyRepeatCounter(UTL_ModCounterStruct const &inData);
        UTL::UnsignedM  GetModifiedVecCount() {return s_modifiedVec;}

#endif // !defined(STAND_ALONE)

    private:
        HSI_PatternManager();

        static HSI_PatternManager * m_instance;

#if !defined(STAND_ALONE)
        UTL::UnsignedM   s_modifiedVec;
#endif // !defined(STAND_ALONE)

        std::vector<HSI_Pattern*>  m_patArray;
};









