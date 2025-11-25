/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

#include "mtplib/evx_typedefs.hxx"
#include "mtplib/mtp_boolean.h"
#include "dev/VirtArray.h"

class PatternLV;

#include "UTLWaveformSupport.h"

enum EVW_TValOutputMode {
    EVW_TValToAsciiFile,
    EVW_TValToMIF,
    EVW_TValToErrorTool
};

/* ***************************************************************************** */

struct EVw_TimeStatePair {
    int64 Time;
    UTL_StateType State;
    int32 Spare;		// seems a double can't start on a 32 bit boundary
    EVw_TimeStatePair &operator= (EVw_TimeStatePair &other) { Time = other.Time; State = other.State; return *this; }
    bool operator== (EVw_TimeStatePair &other) { return ((Time == other.Time && State == other.State)); }
    bool operator!= (EVw_TimeStatePair &other) { return (!operator==(other)); }
};

#define EVw_MAX_MARKERS 4

struct EVw_TimesetData {
    boolean Valid;
    int32 Spare;		// keeping everything on a 64 bit boundary
    EVw_TimeStatePair TSDrive[EVw_MAX_MARKERS];
    EVw_TimeStatePair TSCompare[EVw_MAX_MARKERS];
    bool operator== (EVw_TimesetData &other)
    {
	bool retval = true;
	if (!Valid || !other.Valid)
	    retval = false;
	else
	    for (int marker_idx = 0; marker_idx < EVw_MAX_MARKERS; marker_idx++)
		if ((TSDrive[marker_idx] != other.TSDrive[marker_idx]) || 
		    (TSCompare[marker_idx] != other.TSCompare[marker_idx]))
		    retval = false;
	return retval;
    }
    bool operator!= (EVw_TimesetData &other) {  return (!operator==(other)); }
    EVw_TimesetData &operator= (EVw_TimesetData &other)
    {
	Valid = other.Valid;
	for (int marker_idx = 0; marker_idx < EVw_MAX_MARKERS; marker_idx++)
	{
	    TSDrive[marker_idx] = other.TSDrive[marker_idx];
	    TSCompare[marker_idx] = other.TSCompare[marker_idx];
	}
	return *this;
    }
    void DebugDump (FILE *fout) const;
};

class EVw_TimesetArray {
     public:
	EVw_TimesetArray ();
	EVw_TimesetArray (const EVw_TimesetArray &);
	~EVw_TimesetArray ();

	EVw_TimesetArray &operator = (const EVw_TimesetArray &);

	void Config (int num_timesets);

	EVw_TimesetData *GetTimeset (int ts) const;
	EVw_TimesetData *GetData () const;
	int GetNumTimesets () const;
	void Print (FILE *fp, int indent) const;
	void Print_dbg () const;

	void Zap ();
     private:
	VIntArray Data;
};

class EVw_Timeset2dArray {
     public:
	EVw_Timeset2dArray ();
	EVw_Timeset2dArray (const EVw_Timeset2dArray &);
	~EVw_Timeset2dArray ();

	EVw_Timeset2dArray &operator = (const EVw_Timeset2dArray &);

	void Config (int num_pins, int num_timesets);
	void Config (int num_pins);

	boolean ValidPin (int pin) const;

	EVw_TimesetData *GetTimeset (int pin, int ts) const;
	EVw_TimesetData *GetData (int pin) const;
	EVw_TimesetArray *GetArray (int pin) const;
	int GetNumTimesets (int pin) const;

	void Print (FILE *fp, int indent) const;
	void Print_dbg () const;

	void Zap ();
     private:
	VInt2dArray Data;
};


/* ***************************************************************************** */
/* Support for timing validation */

struct EVw_TimingData {
    double Value;		/* floating point value */
// May17,04 When changing bit fields. Please make sure there are enough fields for all the elements in the enum.    
    UTL_StateType SType : 16;	/* state type */
    UTL_EdgeType EType 	: 8;
    unsigned int EdgeNum 	: 8;
    int32 Reg;			/* register used - reg_names in disguise */
    unsigned int Data0Mask      : 4;  /* To Store Data0Mask */
    unsigned int Data1Mask      : 4;  /* To Store Data1Mask*/
    unsigned int CCslot         : 8;  /* To Store slot number for period retrieve*/
    unsigned int MSDIEdgeType   : 8;  /* EVw_EdgeType in BaseTimingResolver.hxx */
    unsigned int spare          : 8; /* Spare Bits*/
};

class EVw_TValTiming {
     public:
	EVw_TValTiming ();
	EVw_TValTiming (const EVw_TValTiming &);
	~EVw_TValTiming ();

	EVw_TValTiming &operator = (const EVw_TValTiming &);

     private:
	int NumMarkers;
	VIntArray Data;
};

class EVw_TVPatTrans {
    public:
	EVw_TVPatTrans ();
	EVw_TVPatTrans (const EVw_TVPatTrans &);
	~EVw_TVPatTrans ();

	EVw_TVPatTrans &operator = (const EVw_TVPatTrans &);

	void PreSize (int max_pin);
	int GetNumTransitions (int pin) const;
	void InitPinTransition (int pin, int num_trans);
	void AddTransition (int pin, int from_id, int to_id);

	void DoTranslation (int pin, PatternLV *pat);
	boolean TranslationDone (int pin) const;

	boolean GetTransition (int pin, int num, int &from_id, int &to_id) const;
    private:
	VInt2dArray Arr;
	VIntArray Usage;
};

class EVw_TVPatTransArray {
    public:
	EVw_TVPatTransArray ();
	EVw_TVPatTransArray (const EVw_TVPatTransArray &);
	~EVw_TVPatTransArray ();

	EVw_TVPatTransArray &operator = (const EVw_TVPatTransArray &);

	EVw_TVPatTrans &operator [] (int pat_num);
	EVw_TVPatTrans *operator [] (int pat_num) const;


	boolean TranslateGCells (int pat_num, int pin);

	int NumPatterns () const;
	void Zap ();
	
	void AddPattern (PatternLV *pat);

	static EVw_TVPatTrans &GetNullTrans ();
    private:
	VIntPtrArray Trans;		/* Pointers to EVw_TVPatTrans for each pattern */
	VIntPtrArray PatLVs;		/* Pointers to the patterns */

	static EVw_TVPatTrans *NullTrans;
};


