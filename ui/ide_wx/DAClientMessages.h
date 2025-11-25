//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: DAClientMessages.h
// Created: Dec 1, 2010
// Description:
//  Communications classes for plot analysis and display tool  
// 
#ifndef DACLIENTMESSAGES_H
#define DACLIENTMESSAGES_H

#include <primitives.h>

#include <map>
#include <DASyntaxMode.h>

#include "include/sock_ipc.hxx"
#include <wx/window.h>
#include <wx/stopwatch.h>
#include <wx/thread.h>

#ifndef NDEBUG
#define NDEBUG
#endif
#include <boost/archive/binary_iarchive.hpp>
#include <boost/archive/binary_oarchive.hpp>

class IdeDebugDocument;
class DASocketRequest;

class DARequestThread : public wxThread
{
public:
    DARequestThread() {};
    // entry point for the thread - called by Run() and executes in the context
    // of this thread.
protected:
    virtual void * Entry();
};

const int MAX_PENDING_RESPONSES = 5; // this governs how many requests can be out at one time.
                                     // increasing this will improve pipelining, but reduce our
                                     // ability to interrupt the queue.
class DARequestQueue
{
public:
    static bool HandleResponse(std::istream &in);
    static void QueueRequest (DASocketRequest *request);
    static void DeleteRequest(DASocketRequest *request);
    static void QueueResponse (DASocketRequest *request);
    static void DeleteResponse(int handle);
    static void DeleteResponse(DASocketRequest *request);
    static int NumPendingRequests();
    static int NumPendingResponses();
    static bool HaveTotalviewResponses();
    static bool HaveSocketResponses();
    static bool GetFirstTotalviewRequest(DASocketRequest *&sr);
    static bool GetFirstSocketRequest(DASocketRequest *&sr);
    static bool SendOneRequest();
    static void ClearPendingRequests();
    static bool SendDebuggerCommand (int handle, std::string commandString); // helper function
    static void StartServiceLoop();
    static void StopServiceLoop();
    static void GarbageCollectRequests();
    static void GarbageCollectResponses();
};


class DASocketRequest
{
private:
    static signed int current_handle;
    int RequestHandle;
    wxStopWatch timer;

public:
    DASocketRequest();
    virtual ~DASocketRequest() {}
    int GetHandle();
    signed int GetTime();
    void SetTime();
    virtual bool SendRequest() { return true; };
    virtual bool ProcessResponse(boost::archive::binary_iarchive &/*in*/) { return true; };
    virtual bool IsTotalviewRequest() { return false; }
    virtual bool IsSocketRequest() { return false; }
};

class DataContents;
class DASVGetRequest : DASocketRequest
{
private:
    std::string SVName;
    std::pair<int,int> dataplot_sv_handle;
    std::string context;
    int cacheHandle;
    int mask;
    bool getFromCache;
    time_t timestamp;
    std::shared_ptr<DataContents> data; // handle to the container where the data will be placed.

public:
    DASVGetRequest(std::shared_ptr<DataContents> data_arg, const std::string & SVName_arg, const std::string & context_arg, int cacheHandle_arg, int mask_arg = 0x1, bool getFromCache_arg = false);
    DASVGetRequest(std::shared_ptr<DataContents> data_arg, const std::pair<int,int> & dataplot_sv_handle_arg, int cacheHandle_arg, int mask_arg = 0x1, bool getFromCache_arg = false);
    ~DASVGetRequest();
    bool SendRequest();
    static void DiscardResponse(boost::archive::binary_iarchive &in);
    bool ProcessResponse(boost::archive::binary_iarchive &in);
    bool IsTotalviewRequest();
    bool IsSocketRequest();
};

class DASVSetRequest : DASocketRequest
{
private:
    std::shared_ptr<DataContents> data;

public:
    DASVSetRequest(std::shared_ptr<DataContents> data_arg);
    bool SendRequest();
    static void DiscardResponse(boost::archive::binary_iarchive &in);
    bool ProcessResponse(boost::archive::binary_iarchive &in);
    bool IsTotalviewRequest() { return false; }
    bool IsSocketRequest() { return true; }
};

class DASyntaxModeGetRequest : DASocketRequest
{
private:
    wxEvtHandler *window; // this window gets notified when the response comes in
public:
    DASyntaxModeGetRequest(wxEvtHandler *window_arg = NULL);
    ~DASyntaxModeGetRequest();
    bool SendRequest();
    static void DiscardResponse(boost::archive::binary_iarchive &in);
    bool ProcessResponse(boost::archive::binary_iarchive &in);
    virtual bool IsTotalviewRequest() { return false; }
    virtual bool IsSocketRequest() { return true; }
};


class DASyntaxModeOperationRequest : DASocketRequest
{
public:
    enum Operation          // mirrors enum DASyntaxModeOperation
        {
            NoOperation = -1,
            DeletePlot = 0,
            DeleteWorkspace
        };
private:
    Operation m_op; // enum DASyntaxModeOperation
    int m_WorkspaceHandle;
    int m_PlotHandle;

public:
    DASyntaxModeOperationRequest(Operation op, int SyntaxModeWorkspaceHandle, int SyntaxModePlotHandle);
    DASyntaxModeOperationRequest();
    ~DASyntaxModeOperationRequest();
    bool SendRequest();
    static void DiscardResponse(boost::archive::binary_iarchive &in);
    bool ProcessResponse(boost::archive::binary_iarchive &in);
    virtual bool IsTotalviewRequest() { return false; }
    virtual bool IsSocketRequest() { return true; }
};

#endif

