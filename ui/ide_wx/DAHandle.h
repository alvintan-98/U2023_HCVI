////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation   2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Peter Reiter (preiter)
// Module:      DAHandle.h
// Created:     Wednesday December 15, 2010
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              12/15/10       Initial implementation, preiter_UOX_132945
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/data_analysis/DAHandle.cpp
//
////////////////////////////////////////////////////////////////////////////////

#ifndef DAHANDLE_H
#define DAHANDLE_H

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#ifndef UNISON_VARS_H
#include <UnisonVars.h>
#endif
#include <cosmlib/thread_support/Mutex.h>
#include <vector>
#include <map>
#include <bitset>
#include <DAClientMessages.h>
#include "include/user/UnisonVars.h"
#include "include/strm.hxx"
#include "include/ltx_std.h"
#include <wx/window.h>
#include <wx/event.h>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
class DADatagroup;
class DataContents;
class DAHandle;

//
// the data types that can get gotten from test tool
enum DAVariableType
{
        Uninitialized_type = -1,
        SV_type = 0,
        int_type,
        double_type,
        char_type,
        bool_type,
        unsigned_type,
        MaxVariableTypes
};
enum DAHandleDataRequirements // this enum mirrors the DataTypes in DAMessageClasses.h
{
    DHFullData = 0,
    DHTabularThumbData = 1, // data thinned for a thumbnail for a tabular datagroup
    DHPlotThumbData = 2,    // data thinned for a thumbnail for a plot display
    DHMaxDataTypes
};

typedef std::bitset<DHMaxDataTypes> DHDataMask;
typedef std::pair<int,int> SyntaxHandle;
////////////////////////////////////////////////////////////////
// This class contains the actual data. This class will be written
// by two threads, so access to all of its data members are 
// governed by a mutex.
// 
class DataContents
{
public:
    DataContents();
    DataContents(const DataContents& other);
    // Dependencies are the Datagroups using this data handle. We track them so they can be notified (via
    // a flag) when the data gets updated.
    void AddDependency (int dependantHandle, int notifyHandle);
    void RemoveDependency (int dependantHandle);
    int GetDependency (int dependantHandle);

    bool GetData(DAHandleDataRequirements type, UTL::BasicVar &data_return);    // get data for the requested type
    void SetData(DAHandleDataRequirements type, const UTL::BasicVar &data_arg); // set the data
    bool HasValidData(DAHandleDataRequirements type);                           // true if data requirements are met
    bool FlagDataInvalid ();
    int GetCacheHandle();
    int GetRequestCacheHandle();
    void SetCacheHandle (int cacheHandle);
    void SetContext (const std::string &context_arg);
    std::string GetContext();
    void NotifyDependants(int status = 1);
    void GenerateNewCache();             // set the generateNewCache flag
    void GetSourceInfo(void *&data_ptr, std::string &ctype, std::string &size); 
    void SetSourceInfo(void *data_ptr, std::string ctype, std::string size); 
    void InitSourceInfo();
    bool SourceInfoValid();

private:
    bool generateNewCache;               // flag telling us to generate a new cache entry with the next request
    int cacheHandle;                     // handle into the utlrt sent data cache
    void *m_data_ptr;                    // utlrt pointer to the source data
    std::string m_ctype;                 // string representing the source type
    std::string m_size;                  // string representing the source size/dimensions (primitive types only)
    std::vector<UTL::BasicVar> data; 
    DHDataMask validData;                // mask of data types which are valid
    std::map<int,int> notifyList;        // A list of notifications to be posted which this data changes
                                         // this is in this class and not the datagroup class so that access
                                         // can be gated by the mutex
    std::string context;
    LTXC::Cosmos::Mutex data_mutex;      // this class is accessed from multiple threads, 
                                         // so access is governed by this mutex

};

////////////////////////////////////////////////////////////////
// This class contains the information required to retrieve
// the contents of a variable from utlrt. There are two types
// of variables we may need to retrieve.
// Debugger mode variables are selected using totalview. We fetch
// them by name, using totalview to determine the type and address
// (for primitive types) or by using totalview to determine the SV
// handle (for SVs). For debugger mode variables, we also remember
// the context (flow node and block) and the c++ context (file and 
// function name) to make sure we are getting the correct variable.
// Syntax mode variables are always SVs and we will be given the SV
// handle.
class DADataNullException : std::exception {};
class DAHandle
{
public:
    DAHandle();
    DAHandle(DAHandle &);
    DAHandle (const std::string & variableName_arg, const std::string & file_arg, int line_arg, int position_arg);
    DAHandle (const SyntaxHandle & plotSyntaxHandle_arg, const std::string & variableName_arg);
    ~DAHandle();
    
    static DAHandle *ObtainDAHandle(const std::string & variableName_arg, const std::string & file_arg, int line_arg, int position_arg);
    static DAHandle *ObtainDAHandle(const SyntaxHandle & plotSyntaxHandle_arg, const std::string & variableName_arg);
    
    void AddToList();      // add this handle to the global list of variables that get automatic updates
    void RemoveFromList(); // remove this handle from the global list of variables that get automatic updates
    bool IsInList();       // check if this handle from the global list of variables that get automatic updates
                           //   (it will be false for variables that were loaded from a file)
    //
    // send a request to utlrt to update this data
    static void RequestAllData();
    void GenerateRequest(int dependantHandle, bool getCachedValue);
    bool Editable();
    void GenerateSetRequest();

    std::string GetVariableName() { return variableName; }
    std::string GetFile() { return file; }
    int GetLine() { return line; }
    int GetPosition() { return position; }
    SyntaxHandle GetPlotSyntaxHandle() { return plotSyntaxHandle; }
    bool IsDebuggerMode() { return (plotSyntaxHandle == std::make_pair(-1,0)); }
    bool IsSyntaxMode() { return (plotSyntaxHandle != std::make_pair(-1,0)); }
    //
    // Dependencies are the Datagroups using this data handle. We track them so they can be notified (via
    // a flag) when the data gets updated.
    int AddDependency (int notifyHandle, DAHandleDataRequirements type); // returns handle
    void SetDependency (int dependantHandle, int notifyHandle, DAHandleDataRequirements type);
    void GetDependency (int dependantHandle, int &notifyHandle, DAHandleDataRequirements &type);
    void RemoveDependency (int dependantHandle);
    void Freeze(int dependantHandle);
    void Unfreeze(int dependantHandle);
    bool IsFrozen(int dependantHandle);
    bool GetData(int dependantHandle, UTL::BasicVar &data_return);    // get data for the dependant
    bool SetData(UTL::BasicVar data_return);                          // set full data
    bool HasValidData(int dependantHandle);                           // true if data requirement is met

protected:
    int GetVariableRequirementMask ();
    void InternalSetDependency (int dependantHandle, int notifyHandle, DAHandleDataRequirements type);
    void InternalGetDependency (int dependantHandle, int &notifyHandle, DAHandleDataRequirements &type);
    void InternalRemoveDependency (int dependantHandle);
    int GetCacheHandle();

    static std::set<DAHandle*> handleList;
    static int dependantIdx;   // used to generate unique handles for each dependant
    bool debuggerModeVar;      // true for debugger mode
    std::string variableName;  // utlrt name of the variable (debugger mode)
    std::string file;
    int line;
    int position;
    SyntaxHandle plotSyntaxHandle; // SV header for the variable (syntax mode)
    std::map<int,DAHandleDataRequirements> dataRequirements; // bit flags of data types required
    // plug-in requirements    // TBD
    std::shared_ptr<DataContents> data;         // data contents
    std::map<int,DAHandle*> frozenHandles;
}; // DAHandle */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // DAHANDLE_H
