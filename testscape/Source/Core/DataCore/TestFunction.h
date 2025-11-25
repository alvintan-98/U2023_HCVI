/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//---------------------------------------------------------------------------
// Test Function of a Sequence
// 
// A Test Function represents one test function within a sequence of test   
// functions.  A test function groups parameters and limits.
//---------------------------------------------------------------------------

#ifndef TestFunction_H
#define TestFunction_H

#include "CoreEntry.h"
#include "Parameter.h"
#include "Limit.h"
class StiMessageList;
class DATACORE_API StiTestFunction : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    const CString& GetName (void) const {return m_name;}
    void SetName (const char*    in) {m_name = in;}
    void SetName (const CString& in) {m_name = in;}
    const CString& GetDescription (void) const {return m_description;}
    void SetDescription (const char*    in) {m_description = in;}
    void SetDescription (const CString& in) {m_description = in;}
    const CString& GetNotes (void) const {return m_notes;}
    void SetNotes (const char*    in) {m_notes = in;}
    void SetNotes (const CString& in) {m_notes = in;}
    POSITION GetParmHeadPosition (void) {return m_parameters.GetHeadPosition();}
    StiParameter& GetNextParameter(POSITION& pos){return m_parameters.GetNextParameter(pos);}
    StiParameter& GetParameter (const CString& name) {return m_parameters.GetParameter(name);}
    StiParameter& GetParameter (int index);
    StiParameterList& GetParameterList (void) {return m_parameters;}
    BOOL ParameterExists (const char* name) {return m_parameters.ParameterExists(name);}
    int GetNumberOfParameters (void) const {return m_parameters.GetNumberOfParameters();}
    POSITION GetLimitHeadPosition (void) {return m_limits.GetHeadPosition();}
    StiLimit&     GetNextLimit (POSITION& pos){return m_limits.GetNextLimit(pos);}
    StiLimit&     GetLimit     (const CString& limit) {return m_limits.GetLimit(limit);}
    StiLimit&     GetLimit     (int index);
    StiLimitList& GetLimitList (void) {return m_limits;}
    int GetNumberOfLimits     (void) const {return m_limits.GetNumberOfLimits();}
    BOOL GetEnabled (void) const {return m_enabled;}
    void SetEnabled (BOOL in) {m_enabled = in;}
    void AddLimit (StiLimit& limit)                       {m_limits.AddLimit(limit);}
    void AddLimit (CString& name, double min, double max) {m_limits.AddLimit(name, min, max);}
    void SwapLimits (int i1, int i2) {m_limits.SwapLimits(i1, i2);}
    void RemoveLimit (int index) {m_limits.RemoveLimit(index);}
    void AddParameter (StiParameter& parm)                                           {m_parameters.AddParameter(parm);}
//    void AddParameter (CString& name, double value, PARM_TYPE type = PARMTYPE_FLOAT) {m_parameters.AddParameter(name, value, type);}
//    void AddParameter (CString& name, int    value, PARM_TYPE type = PARMTYPE_INT)   {m_parameters.AddParameter(name, value, type);}
    void SwapParameters (int i1, int i2)     {m_parameters.SwapParameters(i1, i2);}
    void RemoveParameter (int index) {m_parameters.RemoveParameter(index);}
    void SetMessageList (StiMessageList* in) {m_messageList = in;
                                              m_parameters.SetMessageList(in);
                                              m_limits.SetMessageList(in);}
    StiMessageList* GetMessageList (void) {return m_messageList;}

    StiTestFunction ();
    StiTestFunction (const CString&);
    StiTestFunction (const StiTestFunction&);
    StiTestFunction& operator = (const StiTestFunction&);
    virtual ~StiTestFunction ();

    void MakeTraceMessage (const CString&);
	// Serialization support items
//	DECLARE_SERIAL(StiTestFunction)
	void Serialize(CArchive& ar);
    private:
    CString m_name;
    CString m_description;
    CString m_notes;
    BOOL m_enabled;
    StiParameterList m_parameters;
    StiLimitList m_limits;
    StiMessageList* m_messageList;

    StiLimit m_badLimit;
    StiParameter m_badParameter;
};

class DATACORE_API StiTestSequence : public CObject
{
    public:
    POSITION GetHeadPosition (void) {return m_list.GetHeadPosition();}
    StiTestFunction& GetNextTestFunction(POSITION& pos){return m_list.GetNext(pos);}
    StiTestFunction& GetTestFunction (const char* name);
    StiTestFunction& GetTestFunction (int index);
    StiTestFunction& GetTestFunction (POSITION pos) {return m_list.GetAt(pos);}
    int  TestFunctionIndex  (const char* name);
    BOOL TestFunctionExists (const char* name);
    void RemoveTestFunction (int index);
    void RemoveTestFunction (POSITION pos) {m_list.RemoveAt(pos);}
    int GetNumberOfTestFunctions (void) const {return m_list.GetCount();}
    void Empty (void) {m_list.RemoveAll();}
    void SetMessageList (StiMessageList* in) {m_messageList = in;}
    StiMessageList* GetMessageList (void) {return m_messageList;}
    StiParameter& GetParameter (const CString& name, const CString& parm);
    StiParameter& GetParameter (int index, int parm);
    StiLimit&     GetLimit     (const CString& name, const CString& limit);
    StiLimit&     GetLimit     (int index, int limit);

    StiTestSequence ();
    StiTestSequence (const StiTestSequence&);
    StiTestSequence& operator = (const StiTestSequence&);
    virtual ~StiTestSequence ();

    void MakeTraceMessage (const CString&);
	// Serialization support items
//	DECLARE_SERIAL(StiTestSequence)
	void Serialize(CArchive& ar);
    void SerializeTextIn  (CStdioFile& inFile);
    void SerializeTextOut (CStdioFile& outFile);

    BOOL AddTestFunction (StiTestFunction&);
    BOOL AddTestFunction (const CString&);
    void SwapTestFunctions (int, int);

    private:
    CList<StiTestFunction, StiTestFunction&> m_list;
    StiMessageList* m_messageList;

    StiTestFunction m_badTestFunction;  // Return when test function index or name is bad.
    StiLimit        m_badLimit;         // Return when test function index or name is bad.
};

#endif
