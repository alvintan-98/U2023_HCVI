#ifndef WSVECTOR_DATA_TYPES_H
#define WSVECTOR_DATA_TYPES_H
    

/***************************************************************************
   Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

   Module:
      WSVectorDataTypes.h

   Created:
      3/29/93

   Purpose:

 	This file contains the types that are used for the WorkSpace classes.

   History:
      6/1/93     GLT   Created.

 ***************************************************************************/

#include "mtplib/evx_typedefs.hxx"

// The following defines are used to support the MultiState/MuxMode 
// patterns only
#define EV_COMMENT_NEW_VEC_BIT 0x4
#define EV_COMMENT_TYPE_MASK 0x3

// someone decided that this type should be capable of holding a pointer as well as these
// enum values. I'm forcing the enum to the proper number of bits by making one of the values
// hold an intptr_t type, but this should really be cleaned up in the future
enum EV_VectorCommentType {
        EV_COMMENT_FOR_DUMMY_VECTOR,
	EV_COMMENT_BEFORE_VECTOR = intptr_t(1), //has to start at 1, since the comment type 
	EV_COMMENT_AT_VECTOR = 2,	//will be encoded as first character of the
	EV_COMMENT_AFTER_VECTOR = 3,	//comment string, and 0 is a newline

	// The following types are to support MultiState/MuxMode pattern only
        // They should only be used by the EVP_VectorGroup class

        EV_COMMENT_NEW_VEC_DUMMY = 4,
	EV_COMMENT_NEW_VEC_BEFORE = 5,
	EV_COMMENT_NEW_VEC_AT = 6,
	EV_COMMENT_NEW_VEC_AFTER = 7
	};


/*************************************************************************
			WSLevelsDataStruct
 *************************************************************************/

struct WSLevelsDataSturct {
	int num_pins;
	int16* data;
	};

/*************************************************************************
		WSLabelsDataStruct		
 *************************************************************************/

struct WSLabelsDataStruct {
	int size;
	int num_labels;
	int *data;
	};


/*************************************************************************
		WSCommentDataStruct		
 *************************************************************************/
struct WSCommentDataStruct {
	int size;
	int num_comments;
        int num_before_comments;
        int num_after_comments;
        int num_at_comments;
	EV_VectorCommentType *comment_type;
	char** data;
    };


#endif
