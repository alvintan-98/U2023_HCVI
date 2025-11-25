/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//---------------------------------------------------------------------------
// Test Program parameters, Parameters, and Test Function parameters
// 
// A Parameter object is used by test programs to perform user controlled logic.
// A Device Test Object contains a set of Parameters.
//---------------------------------------------------------------------------

#ifndef Parameter_H
#define Parameter_H

#include "CoreEntry.h"
#include "UnitConvert.h"

enum PARAMETER_TYPE
{
    PARMTYPE_BOOL,
    PARMTYPE_INT,
    PARMTYPE_FLOAT,
    PARMTYPE_STRING
};

class DATACORE_API StiParameter : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    const CString& GetName (void) const {return m_name;}
    void SetName (const char*    in) {m_name = in;}
    void SetName (const CString& in) {m_name = in;}
    const CString& GetComment (void) const {return m_comment;}
    void SetComment (const char*    in) {m_comment = in;}
    void SetComment (const CString& in) {m_comment = in;}
    PARAMETER_TYPE GetType (void) const {return m_type;}
    void SetType (PARAMETER_TYPE in) {m_type = in;}

    int  GetIntValue (void) const {return m_intValue;}
    void SetIntValue (int in)     {m_intValue = in;}
    double GetFloatValue (void) const {return m_floatValue;}
    void SetFloatValue (double in)     {m_floatValue = in;}
    const CString& GetStringValue (void) const {return m_stringValue;}
    void SetStringValue (const char*    in) {m_stringValue = in;}
    void SetStringValue (const CString& in) {m_stringValue = in;}
    STI_UNITS GetFloatUnits (void) const {return m_floatUnits;}
    void SetFloatUnits (STI_UNITS in)    {m_floatUnits = in;}

    StiParameter ();
    StiParameter (const StiParameter&);
    StiParameter& operator = (const StiParameter&);
    virtual ~StiParameter ();

	// Serialization support items
//	DECLARE_SERIAL(StiParameter)
	void Serialize(CArchive& ar);
    private:
    CString m_name;
    CString m_comment;
    PARAMETER_TYPE m_type;
    int     m_intValue;
    double  m_floatValue;
    STI_UNITS m_floatUnits;
    CString m_stringValue;
};
 
class StiMessageList;
class DATACORE_API StiParameterList : public CObject
{
    public:
    POSITION GetHeadPosition (void) {return m_list.GetHeadPosition();}
    StiParameter& GetNextParameter (POSITION& pos){return m_list.GetNext(pos);}
    StiParameter& GetParameter (const char*);
    StiParameter& GetParameter (int index);
    StiParameter& GetParameter (POSITION pos)  	{return m_list.GetAt(pos);}
    BOOL ParameterExists (const char*);
    void RemoveParameter (int index);
    void RemoveParameter (POSITION pos) {m_list.RemoveAt(pos);}
    int GetNumberOfParameters (void) const {return m_list.GetCount();}
    void Empty (void) {m_list.RemoveAll();}
    void SetMessageList (StiMessageList* in) {m_messageList = in;}
    StiMessageList* GetMessageList (void) {return m_messageList;}

    StiParameterList ();
    StiParameterList (const StiParameterList&);
    StiParameterList& operator = (const StiParameterList&);
    virtual ~StiParameterList ();

    void MakeTraceMessage (const CString&);
	// Serialization support items
//	DECLARE_SERIAL(StiParameterList)
	void Serialize(CArchive& ar);
    void SerializeTextIn  (CStdioFile& inFile);
    void SerializeTextOut (CStdioFile& outFile);
    void SaveAs (const CString& testObjectFileName);

    int AddParameter (StiParameter&);
    int AddParameter (const CString&);
    void SwapParameters (int, int);

    private:
    CList<StiParameter, StiParameter&> m_list;
    StiMessageList* m_messageList;

    StiParameter m_badParameter;
};
 
 
#endif
