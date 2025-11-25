#pragma once

//
// Copyright (C) LTX-Credence 2009.  ALL RIGHTS RESERVED
//
// Module: UTL_BaseTranslator.h
// 
// Directory: /vobs/objects/include
//
// Purpose:  This file is the UTL version of the basic translator 
//           that all translators inherit from.
//
//



//#include "dev/UTL_ModelSupport.h"
#include "dev/UTLPatternTranslationSupport.h"

#define EVP_GENERIC_TRANS_VirtualRptSplit 1
#define EVP_GENERIC_TRANS_ExpandAddVecs   2
#define EVP_GENERIC_TRANS_PreLoop         3
#define EVP_GENERIC_TRANS_PreEndLoop      4

#define EVP_TransSplitLDA   0
#define EVP_TransExpLastRpt 1
#define EVP_TransPadLstVec  2
#define EVP_TransRptCPU     3



// **************************************************************************************
// The  class is a base class that is used to define the 
// basic methods and data of any UTL Pattern Translator.
// **************************************************************************************

class UTLPatternLV;
class UTLBaseTranslator {
  public:


    virtual ~UTLBaseTranslator();
    
    // ------------------------------------------------------------------------------
    // Do a Full translation
    // ------------------------------------------------------------------------------
    virtual int Translate() = 0;

    // ------------------------------------------------------------------------------
    // Default method.
    // ------------------------------------------------------------------------------
    virtual int TranslateComplete() { return 0; }

    
#if !defined(STAND_ALONE)
    // ------------------------------------------------------------------------------
    // Do a partial translation for the specified vector
    // ------------------------------------------------------------------------------
    virtual int Translate(UTL_TranslationType type, int loc) = 0;

#endif

  // ------------------------------------------------------------------------------
  // Translates a user vector (source vector) at compile time.
  // ------------------------------------------------------------------------------
  virtual int TranslateUserVector (short* vector_data, 
				   int num_pins, 
				   const char* micro_instr, 
				   int& vector_id) = 0;

  // ------------------------------------------------------------------------------
  // ------------------------------------------------------------------------------
  virtual int AddTranslatedLabel(int source_offset, const char* label_name) = 0;


  // ------------------------------------------------------------------------------
  // Finish up translation, add extra vector if needed to make an even number of
  // vectors, cleanup objects, write the last block of the file.
  // ------------------------------------------------------------------------------
  virtual void ParallelTranslationCompete() = 0;

  // ------------------------------------------------------------------------------
  // Set the execMode in the base translation class.
  // ------------------------------------------------------------------------------
  void SetExecMode(int mode) { _execMode = mode; }
    
  protected:
     UTLBaseTranslator(unsigned int translator_id);


    // ------------------------------------------------------------------------------
    // Adds the labels at the SourceAddr to the DestLV at the DestAddr
    // ------------------------------------------------------------------------------
    int AddDestLabels(UTLPatternLV* sourcelv, UTLPatternLV* dest_lv, int dest_addr, int& label_index);


#if !defined(STAND_ALONE)
    // ------------------------------------------------------------------------------
    // Adds the MicroInstruction from the SourceAddr to the DestLV at the DestAddr 
    // ------------------------------------------------------------------------------
    int AddDestMicroInst(UTLPatternLV* sourcelv, UTLPatternLV* dest_lv, int partial_translation = 0);



#endif // !defined(STAND_ALONE)
 
private:
  // disallow default constructor and copy constructor
  UTLBaseTranslator();
  UTLBaseTranslator(const UTLBaseTranslator&);
  UTLBaseTranslator& operator=(const UTLBaseTranslator&);

  int                 _transId;               // my ID

protected:
  int                 _execMode;            // ExecMode of the translated pattern

  int                 _sourceAddr;          // address of the vector in the source load variation

  int                 _labelIndex;          // index of the label on this vector.
  
  int                 _vectors_added;       // temp storage, used to keep the number of vectors
                                            // that have been added so far by expansion
  int                 _partial_translation; // temp storage, true if partial translation

  
};



