//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: TranslationObj.hxx
// Created: Aug 29, 1994
// Description:
//
// Change Log:
//
// $Log$
//
//


#ifndef TRANSLATIONOBJ_HXX
#define TRANSLATIONOBJ_HXX

#ifndef PATTERNLV_HXX
#include <PatternLV.hxx>
#endif


//**************************************************************************************************
//* This object contains a list of translations steps that are required to translate a source
//* pattern of one type into a destination pattern of different type. Executing the Translate
//* method will cause each of the steps in the list to be performed. For example, to translate
//* a MM DPM pattern into a D50_FDM pattern (this is only for purspose of exampe, it can not
//* currently be done) the translation steps would be MM DPM to D50 DPM, and D50 Dpm to D50 FDM.
//**************************************************************************************************
class TranslationObj :public BaseSharedObject {
  public:

    //----------------------------------------------------------------------------------------------------
    // Constructor
    //----------------------------------------------------------------------------------------------------
    TranslationObj(unsigned int pId);

    TranslationObj();
    
    //----------------------------------------------------------------------------------------------------
    // Destructor
    //----------------------------------------------------------------------------------------------------
    ~TranslationObj();


    //----------------------------------------------------------------------------------------------------
    // Add a Translation Step. The new translation step will perform the translation of the PatternLV
    // pointed to by the source_lv into the PatternLV pointed to by the dest_lv(s), by using the specified
    // translation_setup object.
    //----------------------------------------------------------------------------------------------------
    void SetupTranslation (PatternLV* source_lv, int num_destlvs, PatternLV** dest_lv);

    //----------------------------------------------------------------------------------
    // Initialize the PatternLV objects to start the pattern translations. This include
    // Opening the Workspace, do the RecreateLV if needed, etc.  The return status will
    // be 0 if there are no errors, and non-zero if there were errors.
    //----------------------------------------------------------------------------------
    int InitTranslation();

    //----------------------------------------------------------------------------------------------------
    // Initializes the Dest PatternLVs for compile translation. 
    //----------------------------------------------------------------------------------------------------
    int SetupLVsForCompileTranslation();

    //----------------------------------------------------------------------------------------------------
    // This method destructs the BaseTranslationMethod object, and clears the pointer 
    // which are contained in the TranslationObject. This method will be called after
    // the pattern compile/translation is completed.
    //----------------------------------------------------------------------------------------------------
    void TranslationComplete(boolean trans_error);

    //----------------------------------------------------------------------------------------------------

    //----------------------------------------------------------------------------------------------------
    // Returns the source pattern name for the current translation step.
    //----------------------------------------------------------------------------------------------------
    const char* GetSourceName();
    
    //----------------------------------------------------------------------------------------------------
    // Returns the destination pattern name for the specified translation step.
    //----------------------------------------------------------------------------------------------------
    const char* GetDestName();
    
    //----------------------------------------------------------------------------------------------------
    // Returns a pointer to the source PatternLV object for the specified step.
    //----------------------------------------------------------------------------------------------------
    PatternLV* GetSourceLV() { return SourceLV.dref(); }
    PatternLV* GetSourceLV(PatternLV* dest_path);
    
    
    //----------------------------------------------------------------------------------------------------
    // Returns a pointer to the destination PatternLV object for the current step.
    //----------------------------------------------------------------------------------------------------
    PatternLV* GetDestLV(int index)  { return DestLV[index].dref(); }

    void SetDestLV(PatternLV* patlv, int index) { DestLV[index] = patlv; }

    unsigned int GetTranslationObjID() const  { return TranslationObjID; }

    unsigned int GetTIPatternID() const { return TIPatternID; }
  
    //----------------------------------------------------------------------------------------------------
    // Returns the number of destination lvs in the translation
    //----------------------------------------------------------------------------------------------------
    int GetNumDestLVs() { return DestLV.LargestDefined() +1; }
    
  private:
    PatternLVPtr        SourceLV;
    PatternLVArray      DestLV;

    unsigned int        TranslationObjID;
    unsigned int        TIPatternID;   // which pattern did the object creation.
    
};


#endif













