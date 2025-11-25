////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation   2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Peter Reiter (preiter)
// Module:      DAHandle.cpp
// Created:     Wednesday December 15, 2010
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              12/15/10       Initial implementation, preiter_UOX_132945
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <DAHandle.h>
#include <IdeIds.h>
#include <wx/window.h>
#include <wx/event.h>
#include <vector>
#include <DAMessageClasses.h>
using namespace std;

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

DataContents::DataContents() : data(DHMaxDataTypes), validData(0), cacheHandle(-1), generateNewCache(false)
{
}

DataContents::DataContents(const DataContents& other) : data(other.data), validData(other.validData), cacheHandle(other.cacheHandle), generateNewCache(false)
{
}

void DataContents::
AddDependency (int dependantHandle, int notifyHandle) // for posting notify events to plots using this data
{
    LTXC::Cosmos::Mutex::Lock Lock(data_mutex);
    notifyList[dependantHandle] = notifyHandle;
}

void DataContents::
RemoveDependency (int dependantHandle)
{
    LTXC::Cosmos::Mutex::Lock Lock(data_mutex);
    if (notifyList.count(dependantHandle))
        notifyList.erase(dependantHandle);
}

int DataContents::
GetDependency (int dependantHandle)
{
    LTXC::Cosmos::Mutex::Lock Lock(data_mutex);
    if (notifyList.count(dependantHandle))
        return notifyList[dependantHandle];
    else
        return -1;
}

// get data for the requested type
bool DataContents::
GetData(DAHandleDataRequirements type, UTL::BasicVar &data_return)
{
    bool rval = true;
    LTXC::Cosmos::Mutex::Lock Lock(data_mutex);    
    if ((validData[type]) && data[type].Valid())
        data_return = data[type];
    else if ((validData[DHFullData]) && data[DHFullData].Valid())
        data_return = data[DHFullData];
    else
        rval = false;
    return rval;
}

// Set the data. Note: we are protecting only a single set with the lock, watch out
// for side effects if we have to write multiple data types and some other thread
// sneaks reads in between.
void DataContents::
SetData(DAHandleDataRequirements type, const UTL::BasicVar &data_arg)
{
    LTXC::Cosmos::Mutex::Lock Lock(data_mutex);
    data[type] = data_arg;  // store the data
    validData.set(type); // flag the data as valid
    generateNewCache = false;
}

bool DataContents::
FlagDataInvalid ()
{
    LTXC::Cosmos::Mutex::Lock Lock(data_mutex); 
    bool rval = (validData != 0); // return true if data was previously valid
    validData = 0;
    return rval;
}


#include <IdeDebugService.h>
#include "UnisonEnums.h"
#include "UnisonDriversCommon.h"
#include "UnisonGlobals.h"
#include "UnisonVars.h"
#include "UnisonObjectsCommon.h"
#include "UnisonStructs.h"
#include "UnisonObjects.h"
#include "UnisonApplicationDrivers.h"
#include "UnisonBIFs.h"
#include "MethodInterface.h"
#include "typeinfo"
#include "include/Test.hxx"
#include "mtplib/expr_fundemental_type.hxx"
#include "include/expr.hxx"
#include "include/symtab.hxx"

void DataContents::
NotifyDependants(int status)
{
    int eventId;
    switch (status)
    {
    case DAMsgOutOfContext:
        // only notify if the data changed from valid to invalid
        if (!FlagDataInvalid())
            return;
        eventId = IDE_DACONTEXT;     // flag the plot to update
        break;
    case DAMsgNewDataAvailable:
    case DAMsgDataFromCache:
        eventId = IDE_DADATA;        // flag the plot to update
        break;
    case DAMsgUnsupportedType:
        eventId = IDE_DABADVARIABLE; // flag the plot to remove this variable
        break;
    case DAMsgFailedStatus:
    case DAMsgCacheInvalid:
    case DAMsgDataUnchanged:
    case DAMsgUnknown:
        return;
    }
    LTXC::Cosmos::Mutex::Lock Lock(data_mutex);    
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    for (std::map<int,int>::iterator notifyListIter = notifyList.begin(); notifyListIter != notifyList.end(); notifyListIter++)
    {
        wxCommandEvent event(wxEVT_COMMAND_TEXT_UPDATED, eventId);
        event.SetInt(notifyListIter->first);        // the usage handle
        event.SetExtraLong(notifyListIter->second); // references the plot to be notified
        // get the common notify frame
        if (frame)
            frame->AddPendingEvent (event);
    }
}

void DataContents::
GenerateNewCache ()
{
    LTXC::Cosmos::Mutex::Lock Lock(data_mutex); 
    generateNewCache = true;
}

int DataContents::
GetCacheHandle()
{
    LTXC::Cosmos::Mutex::Lock Lock(data_mutex);    
    return cacheHandle;
}

int DataContents::
GetRequestCacheHandle()
{
    // if the user has requested that we generate a new cache entry
    // (presumably because we want to preserve the old cache for freezing 
    // the data), we send back a -1 as the cacheHandle so that the request
    // will generate a new entry.
    LTXC::Cosmos::Mutex::Lock Lock(data_mutex);    
    if (generateNewCache)
        return -1;
    else
        return cacheHandle;
}

void DataContents::
SetCacheHandle (int cacheHandle_arg)
{
    LTXC::Cosmos::Mutex::Lock Lock(data_mutex);  
    cacheHandle = cacheHandle_arg;
}

std::string DataContents::
GetContext()
{
    LTXC::Cosmos::Mutex::Lock Lock(data_mutex);    
    return context;
}

void DataContents::
SetContext(const std::string &context_arg)
{
    LTXC::Cosmos::Mutex::Lock Lock(data_mutex);    
    context = context_arg;
}

// true if all data requirements are met
bool DataContents::
HasValidData(DAHandleDataRequirements type)
{
    bool rval = false;
    LTXC::Cosmos::Mutex::Lock Lock(data_mutex);    
    
    // if we have the full data we are good
    if (validData[DHFullData] && data[DHFullData].Valid())
        rval = true;
    else if (validData[type] && data[type].Valid())
        rval = true;
    return rval;
}

void DataContents::
SetSourceInfo(void *data_ptr, std::string ctype, std::string size)
{
    LTXC::Cosmos::Mutex::Lock Lock(data_mutex);    

    m_data_ptr = data_ptr;
    m_ctype = ctype;
    m_size = size;
}

void DataContents::
GetSourceInfo(void *&data_ptr, std::string &ctype, std::string &size)
{
    LTXC::Cosmos::Mutex::Lock Lock(data_mutex);    

    data_ptr = m_data_ptr;
    ctype = m_ctype;
    size = m_size;
}

void DataContents::
InitSourceInfo()
{
    SetSourceInfo (NULL, "", "");
}

bool DataContents::
SourceInfoValid()
{
    LTXC::Cosmos::Mutex::Lock Lock(data_mutex);    
    return (m_data_ptr != NULL);
}

std::set<DAHandle*> DAHandle::handleList;
int DAHandle::dependantIdx = 0; // this is a handle used to refer to a particular 
                                // usage of a particular data handle, it is unique 
                                // across all DAHandle dependants

//------------------------------------------------------------------------------
DAHandle::DAHandle() : 
debuggerModeVar(false),
variableName(),
file(),
line(-1),
position(-1),
plotSyntaxHandle(std::make_pair(-1,0))
{
    data = std::make_shared<DataContents>();
} // DAHandle::DAHandle */

//
// copy constructor for creating frozen handles,
// do not add this to the handleList, we do not want this handle generating automatic requests
DAHandle::DAHandle(DAHandle &other) : 
debuggerModeVar(other.debuggerModeVar),
variableName(other.variableName),
file(other.file),
line(other.line),
position(other.position),
plotSyntaxHandle(other.plotSyntaxHandle)
{
    data = std::make_shared<DataContents>(*other.data);
}


DAHandle::DAHandle (const std::string & variableName_arg, const std::string & file_arg, int line_arg, int position_arg) :
debuggerModeVar(true),
variableName(variableName_arg),
file(file_arg),
line(line_arg),
position(position_arg),
plotSyntaxHandle(std::make_pair(-1,0))
{
    data = std::make_shared<DataContents>();
}

DAHandle::DAHandle (const SyntaxHandle & plotSyntaxHandle_arg, const std::string & variableName_arg) : 
debuggerModeVar(false),
variableName(variableName_arg),
file(),
line(-1),
position(-1),
plotSyntaxHandle(plotSyntaxHandle_arg)
{
    data = std::make_shared<DataContents>();
}

DAHandle *DAHandle::
ObtainDAHandle(const std::string & variableName_arg, const std::string & file_arg, int line_arg, int position_arg)
{
    for (set<DAHandle*>::iterator handleListIter = handleList.begin(); handleListIter != handleList.end(); handleListIter++)
    {
        if ((*handleListIter)->IsDebuggerMode() && (*handleListIter)->GetVariableName() == variableName_arg)
            return (*handleListIter);
    }
    DAHandle *rval = new DAHandle (variableName_arg, file_arg, line_arg, position_arg);
    rval->AddToList();
    return rval;
}

DAHandle *DAHandle::
ObtainDAHandle(const SyntaxHandle & plotSyntaxHandle_arg, const std::string & variableName_arg)
{
    for (set<DAHandle*>::iterator handleListIter = handleList.begin(); handleListIter != handleList.end(); handleListIter++)
    {
        if ((*handleListIter)->IsSyntaxMode() && (*handleListIter)->GetPlotSyntaxHandle() == plotSyntaxHandle_arg)
            return (*handleListIter);
    }
    DAHandle *rval = new DAHandle (plotSyntaxHandle_arg, variableName_arg);
    rval->AddToList();
    return rval;
}

void  DAHandle::
AddToList()      // add this handle to the global list of variables that get automatic updates
{
    handleList.insert(this);
}

void  DAHandle::
RemoveFromList() // remove this handle from the global list of variables that get automatic updates
{
    if (handleList.count(this))
    handleList.erase(this);
}

bool DAHandle::
IsInList()
{
    return (handleList.count(this) != 0);
}

int DAHandle::
GetVariableRequirementMask ()
{
    DHDataMask req;
    // warning, this only works if the bits in DAHandleDataRequirements match the bits in
    // DataType (in DAMessageClasses.h), decouple them
    for (std::map<int,DAHandleDataRequirements>::iterator dataRequirementsIter = dataRequirements.begin();
          dataRequirementsIter != dataRequirements.end(); dataRequirementsIter++)
        req.set (dataRequirementsIter->second);
    return (int)req.to_ulong();
}

//------------------------------------------------------------------------------
DAHandle::~DAHandle()
{
    RemoveFromList();
} // DAHandle::~DAHandle

int DAHandle::
GetCacheHandle()
{
    if (!data)
         throw DADataNullException(); // shouldn't ever happen
    return data->GetCacheHandle();
}

//////////////////////////////////////////////////////////////////////////////////////////
// These APIs are implemented in DataContents, but wrappered here as a convenience.
//
// Dependencies are the Datagroups using this data handle. 
void DAHandle::
SetDependency (int dependantHandle, int notifyHandle, DAHandleDataRequirements type)
{
    if (frozenHandles.count(dependantHandle))
        frozenHandles[dependantHandle]->InternalSetDependency (dependantHandle, notifyHandle, type);
    else
        InternalSetDependency (dependantHandle, notifyHandle, type);
}

void DAHandle::
InternalSetDependency (int dependantHandle, int notifyHandle, DAHandleDataRequirements type)
{
    if (!data)
        throw DADataNullException(); // shouldn't ever happen
    data->AddDependency(dependantHandle, notifyHandle);
    //
    // set the data requirements for this dependency
    dataRequirements[dependantHandle] = type;
}

int DAHandle::
AddDependency (int notifyHandle, DAHandleDataRequirements type)
{
    SetDependency (dependantIdx, notifyHandle, type);
    return dependantIdx++;
}

void DAHandle::
GetDependency (int dependantHandle, int &notifyHandle, DAHandleDataRequirements &type)
{
    if (frozenHandles.count(dependantHandle))
        frozenHandles[dependantHandle]->InternalGetDependency (dependantHandle, notifyHandle, type);
    else
        InternalGetDependency (dependantHandle, notifyHandle, type);
}

void DAHandle::
InternalGetDependency (int dependantHandle, int &notifyHandle, DAHandleDataRequirements &type)
{
    if (!data)
        throw DADataNullException(); // shouldn't ever happen
    
    if (dataRequirements.count(dependantHandle))
        type = dataRequirements[dependantHandle];
    notifyHandle = data->GetDependency(dependantHandle);
}

void DAHandle::
RemoveDependency (int dependantHandle)
{
    if (frozenHandles.count(dependantHandle))
         frozenHandles[dependantHandle]->InternalRemoveDependency (dependantHandle);
     else
         InternalRemoveDependency (dependantHandle);
    if (dataRequirements.size() == 0 && frozenHandles.size() == 0)
        delete this; // no more dependants, delete the object
}

void DAHandle::
InternalRemoveDependency (int dependantHandle)
{
    if (!data)
         throw DADataNullException(); // shouldn't ever happen
    data->RemoveDependency(dependantHandle);
    dataRequirements.erase(dependantHandle); // remove data requirements
}

void DAHandle::
RequestAllData()
{
    for (set<DAHandle*>::iterator handleListIter = handleList.begin(); handleListIter != handleList.end(); handleListIter++)
    {
        (*handleListIter)->GenerateRequest(-1, false);
    }
}


void DAHandle::
GenerateRequest(int dependantHandle, bool getCachedValue)
{
    //
    // PAR TBD - add code to make sure that the debugger/service loop is active before issuing request.
    if (frozenHandles.count(dependantHandle))
    {
        frozenHandles[dependantHandle]->GenerateRequest (dependantHandle, true); // frozen handles always come from the cache
    }
    else
    {
        data->InitSourceInfo();
        int variableRequirement = GetVariableRequirementMask();
        if (variableRequirement)
        {
            if (debuggerModeVar && variableName.length() > 0)
            {
                new DASVGetRequest(data, variableName, data->GetContext(), data->GetRequestCacheHandle(), GetVariableRequirementMask(), getCachedValue);
            }
            if (!debuggerModeVar && plotSyntaxHandle.first != -1)
            {
                new DASVGetRequest(data, plotSyntaxHandle, data->GetRequestCacheHandle(), GetVariableRequirementMask(), getCachedValue);
            }
        }
    }
}

bool DAHandle::
Editable()
{
    return (data && data->SourceInfoValid());
}

void DAHandle::
GenerateSetRequest()
{
    if (data && data->SourceInfoValid())
        new DASVSetRequest (data);
}

// get data for the requested type
bool DAHandle::
GetData(int dependantHandle, UTL::BasicVar &data_return)
{
    if (frozenHandles.count(dependantHandle) && frozenHandles[dependantHandle])
    {
        return frozenHandles[dependantHandle]->GetData (dependantHandle, data_return);
    }
    else if (data && dataRequirements.count(dependantHandle))
    {
        DAHandleDataRequirements type = dataRequirements[dependantHandle];
        return data->GetData(type, data_return);
    }
    return false;
}

// get data for the requested type
bool DAHandle::
SetData(UTL::BasicVar newValue)
{
    if (data)
    {
        data->FlagDataInvalid();
        data->SetData(DHFullData, newValue);
        return true;
    }
    return false;
}


// true if data requirement is met
bool DAHandle::
HasValidData(int dependantHandle)
{
    if (frozenHandles.count(dependantHandle) && frozenHandles[dependantHandle])
    {
        return frozenHandles[dependantHandle]->HasValidData (dependantHandle);
    }
    else if (data && dataRequirements.count(dependantHandle))
    {
        DAHandleDataRequirements type = dataRequirements[dependantHandle];
        return data->HasValidData(type);
    }
    return false;
}

void DAHandle::
Freeze (int dependantHandle)
{
    if (frozenHandles.count(dependantHandle) != 0) // it's already frozen, unfreeze it first, 
                                                   // which will update to the new cache handle
    {
        Unfreeze (dependantHandle);
    }
    DAHandle *handle = NULL;
    int cacheHandle = GetCacheHandle(); // this handle represents the data we want to preserve

    //
    // search the existing frozen handles to see if any of them already have this handle
    for (std::map<int,DAHandle*>::iterator frozenHandlesIter = frozenHandles.begin(); 
        frozenHandlesIter != frozenHandles.end(); frozenHandlesIter++)
        if (frozenHandlesIter->second->GetCacheHandle() == cacheHandle)
            handle = frozenHandlesIter->second;

    if (handle == NULL)
        handle = new DAHandle(*this);
    //
    // move the dependency for this dependantHandle from the original handle to this one
    int notifyHandle = -1;
    DAHandleDataRequirements type;
    GetDependency (dependantHandle, notifyHandle, type);
    handle->InternalSetDependency (dependantHandle, notifyHandle, type);
    InternalRemoveDependency (dependantHandle);

    // initialize the original cacheHandle so that it does not modify the cache
    data->GenerateNewCache();
    frozenHandles[dependantHandle] = handle;
}

void DAHandle::
Unfreeze(int dependantHandle)
{
    if (frozenHandles.count(dependantHandle) && frozenHandles[dependantHandle])
    {
        // move the dependency for this dependantHandle from the original handle to this one
        int notifyHandle;
        DAHandleDataRequirements type;
        frozenHandles[dependantHandle]->InternalGetDependency (dependantHandle, notifyHandle, type);
        InternalSetDependency (dependantHandle, notifyHandle, type);
        //
        // remove the dependency from the frozen DAHandle, if it has no more
        // dependencies, delete it.
        frozenHandles[dependantHandle]->InternalRemoveDependency (dependantHandle);
        if (frozenHandles[dependantHandle]->dataRequirements.size() == 0)
            delete frozenHandles[dependantHandle];
        frozenHandles.erase(dependantHandle);
    }
}

bool DAHandle::
IsFrozen (int dependantHandle)
{
    return (frozenHandles.count(dependantHandle) != 0);
}

//==============================================================================
