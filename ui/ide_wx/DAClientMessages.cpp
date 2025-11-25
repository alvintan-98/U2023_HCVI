//
// call this in TestTool to do writes to utlrt
//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: DAClientMessages.cpp
// Created: Dec 1, 2010
// Description:
//  Communications classes for DataAnalysis tool
// 


#ifndef DACLIENTMESSAGES_H
#include "DAClientMessages.h"
#endif

#include <time.h>
#include <ExternalVarSerializeSupport.h>

#include <boost/archive/binary_iarchive.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/serialization/map.hpp>
#include <boost/asio.hpp>

#include <DAMessageClasses.h>
#include <DAHandle.h>
#include <IdeDebugService.h>
#include <iostream>
#include <wx/thread.h>

// In Centos 6 GLIBC has its own implementation of sockets
// which leads to name conflict with wx' GSocket class.
// Based on wx forums recommendations we undef GSocket
// for Centos 6 only

#define GSocket GlibGSocket
#include <wx/socket.h>
#undef GSocket


#include <wx/wfstream.h>
wxMutex responseThreadReadyMutex;
static bool responseThreadReady = false;

using namespace std;
using namespace LTXC::Cosmos;
using namespace boost::archive;
const signed int ResponseTimeout = 1000;

//
// call this in TestTool to do writes to utlrt
SyntaxModeRegistry *DASyntaxModeRegistry = NULL;


std::ostream &operator << (std::ostream &ost, DARequestMessageHdr &msg)
{
    ost << "Handle:" << msg.RequestHandle << " port:" << msg.port << " type:" << msg.type;
    return ost;
}

std::ostream &operator << (std::ostream &ost, const DAResponseMessageHdr &msg)
{
    ost << "Handle:" << msg.RequestHandle << ", type=" << msg.requestType;
    return ost;
}

std::ostream &operator << (std::ostream &ost, const DASVGetRequestMsg &msg)
{
    ost << "Handle: (" << msg.hd.first << "," << msg.hd.second << ") CacheHandle:" << msg.CacheHandle << " mask=" << std::hex << msg.mask;
    return ost;
}
std::ostream &operator << (std::ostream &ost, const DASVGetResponseMsg &msg)
{
    ost << "Mask:" << std::hex << msg.mask << " SV:" << msg.var[0].GetText() << " status:" << msg.msg_status;
    return ost;
}

std::ostream &operator << (std::ostream &ost, const DASVSetRequestMsg &msg)
{
    ost << "Pointer:" << msg.ptr << " SV:" << msg.var.GetText();
    return ost;
}

std::ostream &operator << (std::ostream &ost, const DASVSetResponseMsg &msg)
{
    ost << "status:" << msg.msg_status;
    return ost;
}

std::ostream &operator << (std::ostream &ost, SyntaxModeEntry &sme)
{
    ost << "key=" << sme.GetKey() << " Header=" << sme.GetHdr();
    return ost;
}

std::ostream &operator << (std::ostream &ost, SyntaxModeRegistry &smr)
{
    ost << "SyntaxModeRegistry transactionCount=" << smr.GetTransactionCount() << endl;
    return ost;
}

std::ostream &operator << (std::ostream &ost, DASyntaxModeListRequestMsg &sml)
{
    ost << "DASyntaxModeListRequestMsg transactionCount=" << sml.transaction_count;
    return ost;
}

using boost::asio::ip::tcp;

class DASocketClient
{
private:
    static wxMutex & portMutex();
    static unsigned short port;
    static tcp::iostream *sock;

public:
    DASocketClient() 
    {
        // the first one through will create the socket
        if (sock == NULL)
        {
            try
            {
                STS sts;
                std::string tester_name = EV_NS(getenv ("LTX_TESTER"));
                ostringstream serviceFileStream;
                serviceFileStream << "/ltx/testers/" << tester_name << "/ports/" << (const char *)get_service_name (eDataAnalysis, sts);
                wxFile serviceFile(serviceFileStream.str().c_str());
                if (serviceFile.IsOpened())
                {
                    static char buffer[1024];
                    int size = serviceFile.Read(buffer, serviceFile.Length());
                    buffer[size] = '\0';
                    char hostname[128], portnum[128];
                    stringbuf *pbuf;
                    stringstream ss;
                    pbuf = ss.rdbuf();
                    pbuf->sputn (buffer, size+1);
                    ss.getline(hostname, 128);
                    ss.getline(portnum, 128);
                    sock = new tcp::iostream (hostname, portnum);
                }

                if (!sock || sock->fail()) throw std::runtime_error("");
            }
            catch (exception &e)
            {
                // nothing will work, we should shut down data analysis tool functionality
                // at this point
                if (sock) delete sock;
                sock = NULL;
                wxLogError (wxString("DASocketClient error creating socket") + e.what());
            }
        }
    }
    ~DASocketClient () {};
    static tcp::iostream *GetSock() { return sock; }
    static unsigned short GetResponsePort() { wxMutexLocker l(portMutex()); return port; }
    static void SetResponsePort (unsigned short port_arg) { wxMutexLocker l(portMutex()); port = port_arg; };
    static void flush() { if (sock) sock->flush(); }

};



void * DARequestThread::Entry()
{
    while (1)
    {
        if (DASocketClient::GetResponsePort() > 0)
            DARequestQueue::SendOneRequest();
        wxMilliSleep (50);
    }

    return 0;
}

tcp::iostream *DASocketClient::sock = NULL;
unsigned short DASocketClient::port = 0;

wxMutex & DASocketClient::portMutex()
{
    static wxMutex * instance = new wxMutex;
    return *instance;
}

// message handle for matching up requests with responses
signed int DASocketRequest::current_handle = 0;
    

namespace
{
    struct RequestQueueDataStruct
    {
        RequestQueueDataStruct()
            : thread(NULL)
            , s_requestQueueMutex(wxMUTEX_RECURSIVE)
            , s_requestQueueGarbageCollectionMutex(wxMUTEX_RECURSIVE)
            , s_responseQueueMutex(wxMUTEX_RECURSIVE)
            , s_responseQueueGarbageCollectionMutex(wxMUTEX_RECURSIVE)
        {}

        DARequestThread *thread;
        std::map<int,DASocketRequest*> requestQueue;  // unsent requests go into request queue
        std::vector<DASocketRequest*> requestQueueGarbageCollection;  // unsent requests go into request queue
        std::map<int,DASocketRequest*> responseQueue; // requests waiting for response go in response queue
        std::vector<DASocketRequest*> responseQueueGarbageCollection; // requests waiting for response go in response queue
        wxMutex s_requestQueueMutex;
        wxMutex s_requestQueueGarbageCollectionMutex;
        wxMutex s_responseQueueMutex;
        wxMutex s_responseQueueGarbageCollectionMutex;
    };
    RequestQueueDataStruct & RequestQueueData()
    {
        static RequestQueueDataStruct * instance = new RequestQueueDataStruct;
        return *instance;
    }
}

class DAResponseThread : public wxThread
{
public:
    DAResponseThread() {};
    ~DAResponseThread()
    {
    };

    virtual ExitCode Entry()
    {
        try
        {
            boost::asio::io_service io_service;
            unsigned int port = 0; // 0 causes the system to auto-select an unused port
            tcp::endpoint endpoint(tcp::v4(), port);
            tcp::acceptor acceptor(io_service, endpoint, false);
            port = acceptor.local_endpoint().port();
            DASocketClient::SetResponsePort(port);
            for (;;)
            {
                tcp::iostream stream;
                acceptor.accept(*stream.rdbuf());
                DARequestQueue::HandleResponse(stream);
            }
        }
        catch (std::exception& e)
        {
            std::cerr << e.what() << std::endl;
        }
        return 0;
    }
};

// 
// Launch threads to handle both sending requests to utlrt and handling responses
void
StartWxServer()
{
    // Prevent valgrind from considering these memory leaks
    static DAResponseThread *thread1 = NULL;
    static DARequestThread *thread2 = NULL;

    try
    {
        DASocketClient client; // instantiate the socket in the main thread

        thread1 = new DAResponseThread();
        thread1->Create();
        thread1->Run();

        thread2 = new DARequestThread();
        thread2->Create();
        thread2->Run();
    }
    catch (exception &e)
    {
        wxLogError (wxString("IdeFrame::OnServerStart exception:") + e.what());
    }
}

void DARequestQueue::
QueueRequest(DASocketRequest* rq)
{
    RequestQueueDataStruct & data = RequestQueueData();
    try
    {
        wxMutexLocker Lock(data.s_requestQueueMutex);    
        if (rq)
            data.requestQueue[rq->GetHandle()] = rq;
    }
    catch (exception &e)
    {
        wxLogError (wxString("DARequestQueue::QueueRequest exception:") + e.what());
    }
}

void DARequestQueue::
DeleteRequest(DASocketRequest* rq)
{
    RequestQueueData().requestQueue.erase (rq->GetHandle());
}

void DARequestQueue::
QueueResponse(DASocketRequest* rq)
{
    if (rq)
    {
        RequestQueueData().responseQueue[rq->GetHandle()] = rq;
        rq->SetTime();
    }
}

void DARequestQueue::
DeleteResponse(DASocketRequest* rq)
{
    if (rq)
        RequestQueueData().responseQueue.erase (rq->GetHandle());
}

// PAR - help, this is being called from the debugger. Move it to a proper API with the mutex
void DARequestQueue::
DeleteResponse(int handle)
{
    RequestQueueDataStruct & data = RequestQueueData();
    wxMutexLocker Lock(data.s_responseQueueMutex);    
    wxMutexLocker Lock2(data.s_requestQueueGarbageCollectionMutex);    
    if (data.responseQueue.count (handle))
    {
        data.responseQueueGarbageCollection.push_back(data.responseQueue[handle]);
        data.responseQueue.erase (handle);
    }
}


//
// cancel all of the requests currently in the queue,
// PAR - help, move this to a proper API in place of a static member function
void DARequestQueue::
ClearPendingRequests()
{
    RequestQueueDataStruct & data = RequestQueueData();
    {
        wxMutexLocker Lock(data.s_requestQueueMutex);    
        wxMutexLocker Lock2(data.s_requestQueueGarbageCollectionMutex);    
        //
        // clear all pending requests in the request queue. Don't delete the objects
        // here. Another thread might be using them. Instead, save them to be deleted later
        for (map<int,DASocketRequest*>::iterator r = data.requestQueue.begin(); r != data.requestQueue.end(); r++)
            if (r->second)
                data.requestQueueGarbageCollection.push_back(r->second);
        data.requestQueue.clear();
    }
    {
        wxMutexLocker Lock(data.s_responseQueueMutex);    
        wxMutexLocker Lock2(data.s_responseQueueGarbageCollectionMutex);    
        //
        // clear all pending responses in the response queue. Don't delete the objects
        // here. Another thread might be using them. Instead, save them to be deleted later
        for (map<int,DASocketRequest*>::iterator r = data.responseQueue.begin(); r != data.responseQueue.end(); r++)
            if (r->second)
                data.responseQueueGarbageCollection.push_back(r->second);
        data.responseQueue.clear();
    }
}

int DARequestQueue::
NumPendingRequests()
{
    return RequestQueueData().requestQueue.size();

}
int DARequestQueue::
NumPendingResponses()
{
    RequestQueueDataStruct & data = RequestQueueData();
    // only count responses in the queue less than 1 second
    int count = 0;
    for (map<int,DASocketRequest*>::iterator r = data.responseQueue.begin(); r != data.responseQueue.end(); ++r) // SPR 165210 invalid read
         if (r->second && r->second->GetTime() < ResponseTimeout)
             count++;
    return count;

}
bool DARequestQueue::
HaveTotalviewResponses()
{
    RequestQueueDataStruct & data = RequestQueueData();
    for (map<int,DASocketRequest*>::iterator r = data.responseQueue.begin(); r != data.responseQueue.end(); r++)
        if (r->second && r->second->IsTotalviewRequest() && r->second->GetTime() < ResponseTimeout)
            return true;
    return false;
}

bool DARequestQueue::
HaveSocketResponses()
{
    RequestQueueDataStruct & data = RequestQueueData();
    for (map<int,DASocketRequest*>::iterator r = data.responseQueue.begin(); r != data.responseQueue.end(); r++)
         if (r->second && r->second->IsSocketRequest() && r->second->GetTime() < ResponseTimeout)
             return true;
     return false;
}

bool DARequestQueue::
GetFirstTotalviewRequest(DASocketRequest *&sr)
{
    RequestQueueDataStruct & data = RequestQueueData();
    for (map<int,DASocketRequest*>::iterator firstRequest = data.requestQueue.begin(); firstRequest != data.requestQueue.end(); firstRequest++)
        if (firstRequest->second && firstRequest->second->IsTotalviewRequest())
        {
            sr = firstRequest->second;
            return true;
        }
    return false;
}

bool DARequestQueue::
GetFirstSocketRequest(DASocketRequest *&sr)
{
    RequestQueueDataStruct & data = RequestQueueData();
     for (map<int,DASocketRequest*>::iterator firstRequest = data.requestQueue.begin(); firstRequest != data.requestQueue.end(); firstRequest++)
         if (firstRequest->second && firstRequest->second->IsSocketRequest())
         {
             sr = firstRequest->second;
             return true;
         }
     return false;
}

//
// these are requests that were cancelled using ClearPendingRequests. We need
// to be careful when we delete them, because these objects are accessed from multiple
// threads and not protected by mutexes
void DARequestQueue::
GarbageCollectRequests()
{
    RequestQueueDataStruct & data = RequestQueueData();
    while (!data.requestQueueGarbageCollection.empty())
    {
        delete data.requestQueueGarbageCollection.back();
        data.requestQueueGarbageCollection.pop_back();
    }
}

//
// these are responses that were cancelled using ClearPendingRequests. We need
// to be careful when we delete them, because these objects are accessed from multiple
// threads and not protected by mutexes
void DARequestQueue::
GarbageCollectResponses()
{
    RequestQueueDataStruct & data = RequestQueueData();
    while (!data.responseQueueGarbageCollection.empty())
    {
        delete data.responseQueueGarbageCollection.back();
        data.responseQueueGarbageCollection.pop_back();
    }
}
//
// send the first request in the queue
bool DARequestQueue::
SendOneRequest()
{
    RequestQueueDataStruct & data = RequestQueueData();
    bool rval = false;
    DASocketRequest *sr = NULL;
    //bool startServiceLoop = false;
    //bool stopServiceLoop = true;
    {
        wxMutexLocker Lock(data.s_requestQueueMutex);
        wxMutexLocker Lock2(data.s_responseQueueMutex);

        int pendingRequests = NumPendingRequests();
        int pendingResponses = NumPendingResponses();
        if (pendingRequests > 0 && pendingResponses < MAX_PENDING_RESPONSES) // make sure there is at least one item in the queue
                                                                             // and we aren't waiting on too many responses
        {
            // There are pending totalview responses, only issue totalview requests
            if (pendingResponses > 0 && HaveTotalviewResponses())
                GetFirstTotalviewRequest(sr);

            // There are pending socket responses, only issue socket requests
            else if (pendingResponses > 0 && HaveSocketResponses())
                GetFirstSocketRequest(sr);
            else
            {
                // There are no pending responses, check for totalview requests first
                if (!GetFirstTotalviewRequest(sr))
                    // No totalview requests were found, look for a socket request
                    GetFirstSocketRequest(sr);
            }
            if (sr)
                DeleteRequest(sr); // remove request from the request queue
        }
    }

    //
    // we found a request to send
    if (sr != NULL)
    {
        // send the request, do not hold a mutex while sending
        // be careful, sr is not being protected by a mutex here
        if (sr->SendRequest())
        {           // request sent successfully
            wxMutexLocker Lock(data.s_responseQueueMutex);    
            QueueResponse (sr);
            rval = true;
        }
    }
    {
        wxMutexLocker Lock(data.s_requestQueueGarbageCollectionMutex);
        GarbageCollectRequests(); // this should be a safe time to delete cancelled requests
    }
    return rval;
}

// 
// take the incoming response, find the corresponding request in the queue and call the appropriate callback
bool DARequestQueue::
HandleResponse(istream &instream)
{
    RequestQueueDataStruct & data = RequestQueueData();
    bool status = false;
    DAResponseMessageHdr hdr;
    try
    {
//        while (instream.rdbuf()->in_avail() > 0 && !instream.fail())
        {
            DASocketRequest* rq = NULL;
            binary_iarchive in(instream);  // wrapper the input stream in a boost archive for deserialization
            in >> hdr;                     // read the header which contains the request handle
            {
                wxMutexLocker Lock(data.s_responseQueueMutex);    
                if (data.responseQueue.count(hdr.RequestHandle) > 0) // make sure the record exists before accessing it
                    rq = data.responseQueue[hdr.RequestHandle];
                DeleteResponse(rq);
            }
            if (rq)
            {
                try
            {
                status = rq->ProcessResponse(in);      // pass the input archive on to the message specific function
                }
                catch (exception &e)
                {
                    fprintf (stderr, "DASocketRequest::HandleResponse exception error: %s", e.what());
                }
                delete rq;                             // we are done with this now, delete it
            }
            else // oops, this record does not exist
            {    // we still need to read in the response to keep the socket in sync, but discard the data
                switch (hdr.requestType)
                {
                case DASVGetRequestType:          DASVGetRequest::DiscardResponse(in); break;
                case DASVSetRequestType:          DASVSetRequest::DiscardResponse(in); break;
                case DASyntaxModeListRequestType: DASyntaxModeGetRequest::DiscardResponse(in); break;
                case DASyntaxModeOperationRequestType: DASyntaxModeOperationRequest::DiscardResponse(in); break; // vkurkchi 07-09-2014 SPR 153973
                default: throw std::runtime_error ("unknown message received.");
                }
            }
        }
    }
    catch (exception &e)
    {
        fprintf (stderr, "DASocketRequest::HandleResponse exception error: %s", e.what());
    }
    {
        wxMutexLocker Lock(data.s_responseQueueGarbageCollectionMutex);
        GarbageCollectResponses(); // this should be a safe time to do garbage collection on the responses
    }
    return status;
}   

//
// this send an event to the debug service, which will process it and send our command for us
bool DARequestQueue::
SendDebuggerCommand (int handle, std::string commandString)
{
     bool rval = false;
     UnisonFrame * uframe = UnisonGetFrame();
     ewDocManager *docmgr = (uframe) ? uframe->GetDocManager() : NULL; 
     IdeDebugDocument *doc = (docmgr) ? (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE ) : NULL;
     IdeDebugView *view = (doc) ? (IdeDebugView *)doc->GetFirstView() : NULL;
     if (view)
     {
         wxCommandEvent event(wxEVT_COMMAND_TEXT_UPDATED, IDE_DEBUGGERCOMMAND);
         event.SetString (commandString.c_str());
         event.SetInt (handle);
         view->AddPendingEvent (event);
         rval = true;
    }
    return rval;
}

DASocketRequest::DASocketRequest() : RequestHandle(++current_handle) 
{ 
}

int DASocketRequest::GetHandle() 
{
    return RequestHandle; 
}

signed int DASocketRequest::
GetTime() 
{
    return timer.Time(); 
}

void DASocketRequest::
SetTime() 
{
    timer.Start(); 
}

DASVGetRequest::
DASVGetRequest(std::shared_ptr<DataContents> data_arg, const std::string &  SVName_arg, const std::string &  context_arg, int cacheHandle_arg, int mask_arg, bool getFromCache_arg) : 
    data(data_arg), SVName(SVName_arg), dataplot_sv_handle(std::make_pair(-1,0)), context(context_arg), 
    cacheHandle(cacheHandle_arg), mask(mask_arg), getFromCache(getFromCache_arg), timestamp(time(NULL)) 
{
    DARequestQueue::QueueRequest(this); // add to pending requests
};

DASVGetRequest::
DASVGetRequest(std::shared_ptr<DataContents> data_arg, const std::pair<int,int> & dataplot_sv_handle_arg, int cacheHandle_arg, int mask_arg, bool getFromCache_arg) : 
    data(data_arg), SVName(""), dataplot_sv_handle(dataplot_sv_handle_arg), context(""), 
    cacheHandle(cacheHandle_arg), mask(mask_arg), getFromCache(getFromCache_arg), timestamp(time(NULL)) 
{
    DARequestQueue::QueueRequest(this); // add to pending requests
};

DASVGetRequest::
~DASVGetRequest()
{
}

bool DASVGetRequest::
SendRequest()
{
    bool rval = false;
    if (dataplot_sv_handle.first != -1)
    {
        try
        {
            DARequestMessageHdr header;
            header.RequestHandle = GetHandle();
            header.port = DASocketClient::GetResponsePort();
            header.type = DASVGetRequestType;

            DASVGetRequestMsg msg;
            msg.hd = dataplot_sv_handle;
            msg.CacheHandle = cacheHandle;
            msg.mask = (DataTypeMask)mask;
            msg.getFromCache = getFromCache;

            tcp::iostream *sock = DASocketClient::GetSock();
            if (!sock)
                 throw runtime_error ("DASocketClient NULL socket");
            binary_oarchive oa(*sock);
            oa << header << msg;
            rval = true;
        }
        catch (std::exception &e)
        {
            string funcName = "DASVGetRequest::DASVGetRequest Exception error:";
        }
    }
    else if (SVName.length() > 0)
    {
        // the API for the utlrt function we are trying to call:
        //    proc debug_var { var_ tid_ dataFlags_ port_ getFromCache_ cacheHandle_ }
        ostringstream ss;
        ss << "debug_var " 
            << SVName << " " 
            << GetHandle() << " " 
            << mask << " " 
            << DASocketClient::GetResponsePort() << " " 
            << ((getFromCache) ? "true" : "false") << " "
            << cacheHandle;

        rval = DARequestQueue::SendDebuggerCommand(GetHandle(), ss.str());
    }
    return rval;
}

void DASVGetRequest::
DiscardResponse(binary_iarchive &in)
{
    DASVGetResponseMsg msg;
    in >> msg;
}

//
// Handle an incoming response to a SV Get request
bool DASVGetRequest::
ProcessResponse(binary_iarchive &in)
{
    DASVGetResponseMsg msg;
    in >> msg;                              // read in the message containing our SV
    //
    // We got back some valid data, set it into the data contents object associated with
    // this request message.
    if (data)
    {
        if (msg.msg_status == DAMsgNewDataAvailable || msg.msg_status == DAMsgDataFromCache)
        {
            data->FlagDataInvalid();
            data->SetCacheHandle (msg.CacheHandle);
            data->SetContext("");
            data->SetSourceInfo (msg.ptr, msg.ctype, msg.size);
            for (int dataTypeIdx = 0; dataTypeIdx < MaxDataTypes; dataTypeIdx++)
                if (msg.mask & (0x1 << dataTypeIdx))
                {
                    DAHandleDataRequirements type;
                    switch (dataTypeIdx)
                    {
                    case FullData: type = DHFullData; break;
                    case PlotThumbData: type = DHPlotThumbData; break;
                    case TabularThumbData: type = DHTabularThumbData; break;
                    }
                    data->SetData (type, msg.var[dataTypeIdx]);
                }
        }
        // restore this for msg unchanged, since we cleared it when
        // we sent the request
        if (msg.msg_status == DAMsgDataUnchanged)
            data->SetSourceInfo (msg.ptr, msg.ctype, msg.size);

        data->NotifyDependants(msg.msg_status);
        return true;
    }
    return false;
}

bool DASVGetRequest::
IsTotalviewRequest() 
{
    return(dataplot_sv_handle.first == -1 && SVName.length() > 0); 
}
bool DASVGetRequest::
IsSocketRequest() 
{
    return(dataplot_sv_handle.first != -1); 
}

DASVSetRequest::
DASVSetRequest(std::shared_ptr<DataContents> data_arg) : data(data_arg)
{
    DARequestQueue::QueueRequest(this); // add to pending requests
};

bool DASVSetRequest::
SendRequest()
{
    bool rval = false;
    try
    {
        DARequestMessageHdr header;
        header.RequestHandle = GetHandle();
        header.port = DASocketClient::GetResponsePort();
        header.type = DASVSetRequestType;

        DASVSetRequestMsg msg;
        data->GetSourceInfo (msg.ptr, msg.ctype, msg.size);
        data->GetData(DHFullData, msg.var);

        tcp::iostream *sock = DASocketClient::GetSock();
        if (!sock)
             throw runtime_error ("DASocketClient NULL socket");
        binary_oarchive oa(*sock);
        oa << header << msg;
        rval = true;
    }
    catch (std::exception &e)
    {
        string funcName = "DASVSetRequest::SendRequest";
        rval = false;
    }
    return rval;
}

//
// Handle an incoming response to a SV Get request
bool DASVSetRequest::
ProcessResponse(binary_iarchive &in)
{
    DASVSetResponseMsg msg;
    in >> msg;                              // read in the message containing our SV
    bool status = true;

    if (msg.msg_status == DAMsgFailedStatus)
    {
#ifdef DEBUG
        cout << "Set Failed!";
#endif
        status = false;
    }
    else if (msg.msg_status == DAMsgSuccess)
    {
#ifdef DEBUG
        cout << "Set Succeeded!";
#endif
    }
    return status;
}

void DASVSetRequest::
DiscardResponse(binary_iarchive &in)
{
    DASVSetResponseMsg msg;
    in >> msg;
}

DASyntaxModeGetRequest::
DASyntaxModeGetRequest(wxEvtHandler *window_arg) : window(window_arg)
{
    DARequestQueue::QueueRequest(this); // add to pending requests
}

DASyntaxModeGetRequest::
~DASyntaxModeGetRequest()
{
}

bool DASyntaxModeGetRequest::
SendRequest()
{
    bool rval = false;
    try
     {
         DARequestMessageHdr header;
         header.RequestHandle = GetHandle();
         header.port = DASocketClient::GetResponsePort();
         header.type = DASyntaxModeListRequestType;

         DASyntaxModeListRequestMsg msg;
         msg.transaction_count = (DASyntaxModeRegistry) ? DASyntaxModeRegistry->GetTransactionCount() : 0;

         tcp::iostream *sock = DASocketClient::GetSock();
         if (!sock)
              throw runtime_error ("DASocketClient NULL socket");
         binary_oarchive oa(*sock);
         oa << header << msg;
         rval = true;
     }
     catch (std::exception &e)
     {
         string funcName = "DASyntaxModeGetRequest::SendRequest Exception error:";
         rval = false;
     }
     return rval;
}


void DASyntaxModeGetRequest::
DiscardResponse(binary_iarchive &in)
{
    DASyntaxModeListResponseMsg msg;
    in >> msg;
}

//
// Handle an incoming response to a SV Get request
bool DASyntaxModeGetRequest::
ProcessResponse(binary_iarchive &in)
{
    DASyntaxModeListResponseMsg msg;
    in >> msg;                       // read in the message
    if (msg.msg_status == DAMsgNewDataAvailable && window)
    {
        wxCommandEvent event(wxEVT_COMMAND_TEXT_UPDATED, IDE_DASYNTAXMODELIST);
        event.SetClientData (new SyntaxModeRegistry(msg.smr));
        ((wxEvtHandler *)window)->AddPendingEvent (event);
        return true;
    }
    return false;
}

DASyntaxModeOperationRequest::
DASyntaxModeOperationRequest(Operation op, int SyntaxModeWorkspaceHandle, int SyntaxModePlotHandle) : 
    m_op(op), m_WorkspaceHandle(SyntaxModeWorkspaceHandle), m_PlotHandle(SyntaxModePlotHandle)
{
    DARequestQueue::QueueRequest(this); // add to pending requests
}

DASyntaxModeOperationRequest::
DASyntaxModeOperationRequest()
{
    DARequestQueue::QueueRequest(this); // add to pending requests
}

DASyntaxModeOperationRequest::
~DASyntaxModeOperationRequest()
{
}

bool DASyntaxModeOperationRequest::
SendRequest()
{
    bool rval = false;
    try
     {
         DARequestMessageHdr header;
         header.RequestHandle = GetHandle();
         header.port = DASocketClient::GetResponsePort();
         header.type = DASyntaxModeOperationRequestType;

         DASyntaxModeOperationRequestMessage msg;
         switch (m_op)
         {            
         case DeletePlot: msg.op = DASyntaxModeDeletePlot; break;
         case DeleteWorkspace: msg.op = DASyntaxModeDeleteWorkspace; break;
         case NoOperation:
         default:
             msg.op = DASyntaxModeNoOperation; 
         }
         msg.SyntaxModeWorkspaceHandle = m_WorkspaceHandle;
         msg.SyntaxModePlotHandle = m_PlotHandle;

         tcp::iostream *sock = DASocketClient::GetSock();
         if (!sock)
              throw runtime_error ("DASocketClient NULL socket");
         binary_oarchive oa(*sock);
         oa << header << msg;
         rval = true;
     }
     catch (std::exception &e)
     {
         string funcName = "DASyntaxModeOperationRequest::SendRequest Exception error:";
         rval = false;
     }
     return rval;
}


void DASyntaxModeOperationRequest::
DiscardResponse(binary_iarchive &in)
{
    DASyntaxModeOperationResponseMessage msg;
    in >> msg;
}

//
// Handle an incoming response to a SyntaxMode Operation request
bool DASyntaxModeOperationRequest::
ProcessResponse(binary_iarchive &in)
{
    DASyntaxModeOperationResponseMessage msg;
    in >> msg;                              // read in the message containing our SV

    if (msg.msg_status == DAMsgFailedStatus)
    {
//        cout << "Op Failed!";
    }
    else if (msg.msg_status == DAMsgSuccess)
    {
//        cout << "Op Succeeded!";
    }
    return true;
}
