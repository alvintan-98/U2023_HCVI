#ifndef WSVECTOR_DATA_OBJECTS_HXX
#define WSVECTOR_DATA_OBJECTS_HXX
    

/***************************************************************************
   Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

   Module:
      WSVectorDataObjects.hxx

   Created:
      3/29/93

   Purpose:

 	This file contains the classes used to store the differnt kinds of vector
	data. 

   History:
      4/6/93     GLT   Created.

 ***************************************************************************/

#include <stdio.h>

#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#if !defined(SAC_BASESYMBOL_HXX)
#include <SAPatCompile/SAC_BaseSymbol.hxx>
#endif

#if !defined(SAC_PGID_HXX)
#include <SAPatCompile/SAC_Pgid.hxx>
#endif

#else
// The object is to be build for use in shared memory

#ifndef PRIMITIVES_H
#include <primitives.h>
#endif

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

#endif // defined(STAND_ALONE)

#include <WSVectorDataTypes.h>


class EVP_PatternGroup;
/*************************************************************************
			VectorLevelsData
 *************************************************************************/

class VectorLevelsData {
  private:
    WSLevelsDataSturct levels;
	

  public:

    VectorLevelsData();
    VectorLevelsData(int num_pins, int16 default_value = 0);
	// Create VectorLevelsData using existing array of int16s. Use Zap first before calling the
	// destructor. The user is responsible for free memory pointed to by pin data since they
	// had it to start with.
    VectorLevelsData(int num_pins, int16* pin_data);
    ~VectorLevelsData();
    VectorLevelsData(const VectorLevelsData &obj);
    VectorLevelsData &operator=( const VectorLevelsData &obj);
    int16& operator[] (int index);
    int16 operator[] (int index) const;
    int operator== (const VectorLevelsData &obj);
    void ChangePinData (int number, int bit_on) { levels.data[number] = bit_on; }
    int GetPinData( int number) const;
    int GetNumPins() const { return levels.num_pins; }
    int16* GetArray() const { return levels.data; }

	// Zap should only be called if the pin data was passed in as a int16 array when the
	// object was constructed.
    void Zap() { levels.data = NULL; }

    const char* GetObjectDumpText() const;
    void DebugDump(FILE *file = stderr, int indent = 0) const;


};

#define VECTOR_LABEL_NOT_USED   -1
/*************************************************************************
		VectorLabelsData		
 *************************************************************************/

class VectorLabelsData  {
  private:
    WSLabelsDataStruct labels;
  public:
	
    ~VectorLabelsData();
    VectorLabelsData();
    VectorLabelsData(int label_id);
    VectorLabelsData(const VectorLabelsData &obj);
    VectorLabelsData &operator=( const VectorLabelsData &obj);
    int& operator[] (int index);
    int operator[] (int index) const;
    int operator== (const VectorLabelsData &obj);
    void AddLabelId(int id);
    void RemoveLabelId(int id);
    void RemoveLabelIds();
    int GetNumLabels ()	 const		{ return labels.num_labels; }
    int GetLabelId (int loc) const;
    void PreSize(int index);
    const char* GetObjectDumpText()const ;
    void DebugDump(FILE *file = stderr, int indent = 0) const;
};


/*************************************************************************
		VectorCommentData		
 *************************************************************************/

class VectorCommentData {
  private:
    WSCommentDataStruct  comments;

  public:
	
    VectorCommentData();
    VectorCommentData(const char* text, EV_VectorCommentType type = EV_COMMENT_AT_VECTOR);
    ~VectorCommentData();
    VectorCommentData(const VectorCommentData &obj);
    VectorCommentData &operator=( const VectorCommentData &obj);
    void UpdateNumTypeComment(EV_VectorCommentType type, int increment);
    int GetTypNumComment(EV_VectorCommentType type) const;
    int GetNumComments () const 	{ return comments.num_comments; }
    const char* GetCommentText (int index) const;
    EV_VectorCommentType GetCommentType (int index = 0) const;
    uintptr_t GetTypeType() const;
    void AddText(const char* text_line, EV_VectorCommentType type = EV_COMMENT_FOR_DUMMY_VECTOR);
    void AddComment (const char* comment_text, int single_line = FALSE, EV_VectorCommentType type = EV_COMMENT_FOR_DUMMY_VECTOR);
    void ChangeCommentText (const char* comment_text, int index =0, EV_VectorCommentType type = EV_COMMENT_FOR_DUMMY_VECTOR);
    void ChangeCommentType (EV_VectorCommentType type, int index = 0);
    void RemoveComment (int index, EV_VectorCommentType type = EV_COMMENT_AT_VECTOR );
    void RemoveComments ();
    void OutputCommentText (FILE *file = stderr) const;
    void DebugDump(FILE *file = stderr, int indent = 0) const;
};

#endif
