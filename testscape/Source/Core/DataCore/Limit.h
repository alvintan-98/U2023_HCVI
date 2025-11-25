//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// Test Limit
// 
// Each Test Function in a sequence has a list of limits.  Each entry in the 
// list contains a set of min values, set of max values, unit enumeration, 
// and a comment.  Each limit has a name and index used to access the parameter 
// within the list.
//---------------------------------------------------------------------------

#ifndef Limit_H
#define Limit_H

#include "CoreEntry.h"
#include "UnitConvert.h"

#define NOLIMIT INVALID_FLOAT

class DATACORE_API StiLimit : public CObject
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    const CString& GetName (void) const {return m_name;}
    void SetName (const char*    in) {m_name = in;}
    void SetName (const CString& in) {m_name = in;}
    const CString& GetComment (void) const {return m_comment;}
    void SetComment (const char*    in) {m_comment = in;}
    void SetComment (const CString& in) {m_comment = in;}
    double GetMaximum (void) const;
    void SetMaximum (double in);
    double GetMinimum (void) const;
    void SetMinimum (double in);
    double GetDisplayMaximum (void) const;
    void SetDisplayMaximum (double in);
    double GetDisplayMinimum (void) const;
    void SetDisplayMinimum (double in);
    STI_UNITS GetUnits (void) const {return m_units;}
    void SetUnits (STI_UNITS in);
    STI_UNITS GetDisplayUnits (void) const;
    void SetDisplayUnits (STI_UNITS in) {m_displayUnits = in;}
    int   GetTestNumber (void) const {return m_testNumber;}
    void  SetTestNumber (int in)     {m_testNumber = in;}
    int   GetFailBin (void) const   {return m_failBin;}
    void  SetFailBin (int in)       {m_failBin = in;}
    void  ClearTestRecordKey (void) {m_testRecordKey = -1;}
    int   GetTestRecordKey (void)   {return m_testRecordKey;}
    void  SetTestRecordKey (int in) {m_testRecordKey = in;}

    static CString MakeValueString(double value, STI_UNITS units);
    static CString MakeFloatString(double value);
    static CString GetLongUnitString (STI_UNITS units, BOOL translateFormatUnits = FALSE);
    static CString GetShortUnitString(STI_UNITS units, BOOL translateFormatUnits = FALSE);
    static STI_UNITS GetUnitFromLongString (const CString& string);
    static STI_UNITS GetUnitFromShortString(const CString& string);

    StiLimit ();
    StiLimit (const StiLimit&);
    StiLimit& operator = (const StiLimit&);
    virtual ~StiLimit ();
    BOOL operator == (StiLimit&);

	// Serialization support items
//	DECLARE_SERIAL(StiLimit)
	void Serialize      (CArchive& ar); // Device Test Object
	void SerializeOldDLog (CArchive& ar);
	void SerializeDLog  (CArchive& ar);
	void SerializeComm  (CArchive& ar);

private:
    CString m_name;
    CString m_comment;
    double  m_minimum;
    double  m_maximum;
    int     m_testNumber;
    int     m_failBin;
    STI_UNITS m_units;
    STI_UNITS m_displayUnits;
    int     m_testRecordKey;
};
 
class StiMessageList;
class DATACORE_API StiLimitList : public CObject
{
public:
    void SetLeanLimitList(BOOL in) {m_leanLimitList = in;}
    BOOL GetLeanLimitList(void) const {return m_leanLimitList;}
    StiLimit& GetLimit (const CString& name);
    StiLimit& GetLimit (int index);
    StiLimit& GetLimit (POSITION pos) {return m_list.GetAt(pos);}
    int GetNumberOfLimits     (void) const {return m_list.GetCount();}
    void SetMessageList (StiMessageList* in) {m_messageList = in;}
    StiMessageList* GetMessageList (void) {return m_messageList;}
    POSITION GetHeadPosition (void) const {return m_list.GetHeadPosition();}
    StiLimit& GetNextLimit (POSITION& pos){return m_list.GetNext(pos);}
    void RemoveLimit (int index);
    void RemoveLimit (POSITION pos) {m_list.RemoveAt(pos);}
    BOOL LimitExists (const char*);
 
    StiLimitList ();
    StiLimitList (const StiLimitList&);
    StiLimitList& operator = (const StiLimitList&);
    virtual ~StiLimitList ();

    void MakeTraceMessage (const CString&);
	// Serialization support items
//	DECLARE_SERIAL(StiLimitList)
	void Serialize(CArchive& ar);

    int AddLimit (StiLimit&);
    int AddLimit (CString&, double min, double max);
    void SwapLimits (int, int);
    POSITION FindOrAddLimit (StiLimit&);
    POSITION FindLimit (UINT key);
    void Empty (void);

private:
    CList<StiLimit, StiLimit&> m_list;
    StiMessageList* m_messageList;
    POSITION m_lastKnownPosition;
    BOOL     m_leanLimitList;
    StiLimit m_badLimit;
};
 
#endif
