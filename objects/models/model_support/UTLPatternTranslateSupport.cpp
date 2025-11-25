/***************************************************************************
	Copyright (C) LTX-Credence 2009. All rights reserved.

	Module:  UTL_PatternTranslateSupport.cpp

	Directory: /vobs/objects/models/model_objects

	Purpose: This file implements the UTL Pattern Translation 
                 class which is a wrapper for the Envision Translation object
		 class. 

	History:

        Compiled at: /vobs/src/4gl/class/UTLObjects as UTL_PatternTranslateSupport.cxx

 ***************************************************************************/
#if defined(STAND_ALONE)
#include <dev/UTLPatternTranslationSupport.h>
#include "include/dev/UTL_BaseWrapper.h"
#include <SAPatCompile/SAC_TestProg.hxx>
#else
#include <dev/UTL_ModelSupport.h>
#include <dev/UTLPatternSupport.h>
#include "include/dev/UTL_BaseWrapper.h"
#include <dev/UTLPatternTranslationSupport.h>
#include <TestProg.hxx>
#include <TestProg_TRIL.hxx>
#include <TestProg_Stage3.hxx>
#endif


#include <TIPattern.hxx>
#include <PatternLV.hxx>
#include <EV_Attr.hxx>
#include <Cpgid.hxx>

UTLPatternTranslate::
UTLPatternTranslate() : UTLBaseWrapper(UTLBaseWrapper::TRANSLATION)
{
}


UTLPatternTranslate::
UTLPatternTranslate(const unsigned int code ) : UTLBaseWrapper(UTLBaseWrapper::TRANSLATION, code)
{
}

UTLPatternTranslate::
UTLPatternTranslate(const UTLPatternTranslate &ot) : UTLBaseWrapper(ot)
{
}

UTLPatternTranslate::
~UTLPatternTranslate()
{
}

UTLPatternTranslate 
&UTLPatternTranslate:: operator = (const UTLPatternTranslate &ot)
{
    SetID(ot.GetID());
    return *this;
}

static TranslationObj *GetTranslationObj(unsigned int code)
{
   if (code >= 0) 
#if !defined(STAND_ALONE)
	return EV_CURTP->GetTranslationObj(code);
#else
       return SAC_TestProg::GetTranslationObj(code);
#endif // !defined(STAND_ALONE)
   return NULL;
}

// ----------------------------------------------------------------
// Initialize the objects needed for pattern translation
// ----------------------------------------------------------------
int UTLPatternTranslate::
InitTranslation()
{
  int status = -1;
  TranslationObj *transl_obj = GetTranslationObj(GetID());
  if (transl_obj != NULL) 
    status = transl_obj->InitTranslation();
  return status;
}


// ----------------------------------------------------------------
// Finish up the translation
// ----------------------------------------------------------------
void UTLPatternTranslate::
TranslationComplete(bool trans_error)
{
  int status = -1;
  TranslationObj *transl_obj = GetTranslationObj(GetID());
  if (transl_obj != NULL) 
    transl_obj->TranslationComplete(trans_error);
}

int UTLPatternTranslate::
GetNumDestPatternLVs() const
{
  int num_destlvs = 1;
  TranslationObj *transl_obj = GetTranslationObj(GetID());
  if (transl_obj)
    num_destlvs = transl_obj->GetNumDestLVs();
  
  return num_destlvs;
}


// May be more than 1 destination patternLV
UTLInstrPatVarSupport UTLPatternTranslate::GetDestPatternLV(int index) const
{
    TranslationObj *transl_obj = GetTranslationObj(GetID());
    if (transl_obj != NULL) {
       PatternLV *patlv = transl_obj->GetDestLV(index);
       if (patlv != NULL) { 
          EVO_TIPattern* tipat = patlv->GetParentObj();
          unsigned int patternlvid = patlv->GetPatternLVID();
          return UTLInstrPatVarSupport(patternlvid);
       }
    }
    return UTLInstrPatVarSupport();
}

// Only one source patternLV
UTLSrcPatVarSupport UTLPatternTranslate::GetSourcePatternLV() const
{
    TranslationObj *transl_obj = GetTranslationObj(GetID());
    if (transl_obj != NULL) {
       PatternLV *patlv = transl_obj->GetSourceLV();
       EVO_TIPattern* tipat = patlv->GetParentObj();
       return UTLSrcPatVarSupport(patlv->GetPatternLVID());
    }
    return UTLSrcPatVarSupport();
}







