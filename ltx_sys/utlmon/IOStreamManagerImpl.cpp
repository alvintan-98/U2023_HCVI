#include <unistd.h>
#include "IOStreamManagerImpl.h"
#include "include/io_desc.hxx"
#include "mtplib/generate_notification.hxx"
#include "uxi/UxiDefs.h"
#include "uii/UxiInternal.h"
using namespace std;
using namespace LTXC;

// in utlio.cxx
extern IO_DESC_LIST clientList[MAX_HEAD_NUM+1];
extern SOCK_IPC utlnicSock;
extern LWORD iotypeToDflt(EV_IO_TYPE io_type);
extern FILE *FileOpen(const char *filename);

extern char testerName[MAX_FNAME]; // in dsp_main.cxx

namespace {
    // only head 1 in clientList is used
    inline void notifyChange()
    {
        STS sts;
        sts.clear();
        GenerateStateNotification stnot(&utlnicSock, 1, sts);
        stnot.streamChange(sts);
    }
    inline int       getNumClients()               { return clientList[1].len(); }
    inline IO_DESC  *getClient(int idx)            { return clientList[1][idx]; }
    inline void      delClient(int idx)            { clientList[1].del(idx); notifyChange(); }
    inline void      appendClient(IO_DESC *client) { clientList[1].append(client); notifyChange(); }
    inline IO_DESC **getClientLoc(int idx)         { return static_cast<IO_DESC **>(static_cast<GEN_LIST &>(clientList[1])[idx]); }

    vector<EVXA_ULONG> dluserStreamMasks({ DLUSER0, DLUSER1, DLUSER2, DLUSER3, DLUSER4, DLUSER5, DLUSER6, DLUSER7, DLUSER8, DLUSER9 });

    Uxi::IOType convertToUxiType(EV_IO_TYPE type)
    {
        switch (type) {
            case EV_IO_TYPE_DATAVIEWER: return Uxi::IOType::DataViewer;
            case EV_IO_TYPE_FILE      : return Uxi::IOType::File;
            case EV_IO_TYPE_SOCKET    : return Uxi::IOType::Socket;
        }
        return Uxi::IOType::Socket;
    }

    EV_IO_TYPE convertToEVType(Uxi::IOType type)
    {
        switch (type) {
            case Uxi::IOType::DataViewer: return EV_IO_TYPE_DATAVIEWER;
            case Uxi::IOType::File      : return EV_IO_TYPE_FILE;
            case Uxi::IOType::Socket    : return EV_IO_TYPE_SOCKET;
        }
        return EV_IO_TYPE_SOCKET;
    }

    const vector<Uxi::StreamType> convertToUxiStreams (unsigned int streamList)
    {
        vector<Uxi::StreamType> rval;

        if (streamList & STDIN)         rval.push_back(Uxi::StreamType::Stdin);
        if (streamList & STDOUT)        rval.push_back(Uxi::StreamType::Stdout);
        if (streamList & STDERR)        rval.push_back(Uxi::StreamType::Stderr);
        if (streamList & BOOTUP_MSG)    rval.push_back(Uxi::StreamType::Bootup);
        if (streamList & SUM)           rval.push_back(Uxi::StreamType::Summary);
        if (streamList & WMAP)          rval.push_back(Uxi::StreamType::Wafermap);
        if (streamList & CHRTZ)         rval.push_back(Uxi::StreamType::Characterization);
        if (streamList & EXTVALIDATION) rval.push_back(Uxi::StreamType::ExtValidation);
        if (streamList & HWT)           rval.push_back(Uxi::StreamType::HardwareTool);
        if (streamList & DFLT_STRM)     rval.push_back(Uxi::StreamType::Default);
        if (streamList & EV_DLOG)       rval.push_back(Uxi::StreamType::Datalog);
        if (streamList & DLUSER0)       rval.push_back(Uxi::StreamType::UserDatalog0);
        if (streamList & DLUSER1)       rval.push_back(Uxi::StreamType::UserDatalog1);
        if (streamList & DLUSER2)       rval.push_back(Uxi::StreamType::UserDatalog2);
        if (streamList & DLUSER3)       rval.push_back(Uxi::StreamType::UserDatalog3);
        if (streamList & DLUSER4)       rval.push_back(Uxi::StreamType::UserDatalog4);
        if (streamList & DLUSER5)       rval.push_back(Uxi::StreamType::UserDatalog5);
        if (streamList & DLUSER6)       rval.push_back(Uxi::StreamType::UserDatalog6);
        if (streamList & DLUSER7)       rval.push_back(Uxi::StreamType::UserDatalog7);
        if (streamList & DLUSER8)       rval.push_back(Uxi::StreamType::UserDatalog8);
        if (streamList & DLUSER9)       rval.push_back(Uxi::StreamType::UserDatalog9);

        return rval;
    }

    unsigned int convertToStreamList(const vector<Uxi::StreamType> &streams)
    {
        unsigned int streamList = 0;

        for (auto it = streams.begin(); it != streams.end(); ++it)
        {
            switch (*it)
            {
            case Uxi::StreamType::Stdin:            streamList |= STDIN;         break;
            case Uxi::StreamType::Stdout:           streamList |= STDOUT;        break;
            case Uxi::StreamType::Stderr:           streamList |= STDERR;        break;
            case Uxi::StreamType::Bootup:           streamList |= BOOTUP_MSG;    break;
            case Uxi::StreamType::Summary:          streamList |= SUM;           break;
            case Uxi::StreamType::Wafermap:         streamList |= WMAP;          break;
            case Uxi::StreamType::Characterization: streamList |= CHRTZ;         break;
            case Uxi::StreamType::ExtValidation:    streamList |= EXTVALIDATION; break;
            case Uxi::StreamType::HardwareTool:     streamList |= HWT;           break;
            case Uxi::StreamType::Default:          streamList |= DFLT_STRM;     break;
            case Uxi::StreamType::Datalog:          streamList |= EV_DLOG;       break;
            case Uxi::StreamType::UserDatalog0:   streamList |= DLUSER0;       break;
            case Uxi::StreamType::UserDatalog1:   streamList |= DLUSER1;       break;
            case Uxi::StreamType::UserDatalog2:   streamList |= DLUSER2;       break;
            case Uxi::StreamType::UserDatalog3:   streamList |= DLUSER3;       break;
            case Uxi::StreamType::UserDatalog4:   streamList |= DLUSER4;       break;
            case Uxi::StreamType::UserDatalog5:   streamList |= DLUSER5;       break;
            case Uxi::StreamType::UserDatalog6:   streamList |= DLUSER6;       break;
            case Uxi::StreamType::UserDatalog7:   streamList |= DLUSER7;       break;
            case Uxi::StreamType::UserDatalog8:   streamList |= DLUSER8;       break;
            case Uxi::StreamType::UserDatalog9:   streamList |= DLUSER9;       break;
            }
        }

        return streamList;
    }

    IO_DESC* findClient(const std::string& ClientName, Uxi::IOType Type)
    {
        int numClients = getNumClients();
        for (int idx = 0; idx < numClients; ++idx)
        {
            IO_DESC *client = getClient(idx);
            if (client->CmpName(ClientName.c_str()) && client->GetType() == convertToEVType(Type))
                return client;
        }
        return nullptr;
    }

    void updateUtlrt(const string &ClientName, LTXC::Uxi::IOType Type, bool add)
    {
        // update utlrt if running
        try {
            unique_ptr<Uipc::RemoteServer>    utlrt(new Uipc::RemoteServer(testerName, "UtlProgramServer"));
            unique_ptr<Uii::UnisonifIoStream> ustrm(new Uii::UnisonifIoStream(*utlrt, "UnisonifIoStream"));
            if (add)
                ustrm->addClient(ClientName, static_cast<Uii::IOType>(Type));
            else
                ustrm->delClient(ClientName, static_cast<Uii::IOType>(Type));
        }
        catch (exception&) {}
    }
}

IOStreamManagerImpl::IOStreamManagerImpl(const std::string& testerName)
{
    AddDefaultDataViewer(testerName);
}


IOStreamManagerImpl::~IOStreamManagerImpl()
{
}

void IOStreamManagerImpl::AddClient(string &&ClientName, LTXC::Uxi::IOType Type, string &&Path)
{
    IO_DESC *client = findClient(ClientName, Type);
    if (client)
        throw runtime_error(__FUNCTION__ + string(" client exists"));

    client = new IO_DESC(ClientName.c_str(), Path.c_str());
    client->SetType(convertToEVType(Type));
    client->SetStrmList(iotypeToDflt(client->GetType()));

    if (Type == Uxi::IOType::File) { // open the file 
        FILE *file = FileOpen(client->GetName());
        if (file)
            client->SetFptr(file);
        else {
            delete client;
            throw runtime_error(__FUNCTION__ + string(" file open failed"));
        }
    }
    appendClient(client);

    // add to utlrt if running
    updateUtlrt(ClientName, Type, true);
}

void IOStreamManagerImpl::DeleteClient(string &&ClientName, LTXC::Uxi::IOType Type)
{
    int numClients = getNumClients();
    for (int idx = 0; idx < numClients; ++idx)
    {
        IO_DESC *client = getClient(idx);
        if (client->CmpName(ClientName.c_str()) && client->GetType() == convertToEVType(Type)) {
            delClient(idx);
            updateUtlrt(ClientName, Type, false); // delete from utlrt if running
            return;
        }
    }

    throw runtime_error(__FUNCTION__ + string(" client not found"));
}

vector<LTXC::Uxi::IOStreamSetup> IOStreamManagerImpl::GetClients()
{
    int numClients = getNumClients();
    vector<LTXC::Uxi::IOStreamSetup> rval(numClients);

    for (int idx = 0; idx < numClients; ++idx)
    {
        IO_DESC *client = getClient(idx);

        struct LTXC::Uxi::IOStreamSetup setup;
        setup.name    = client->GetName() ?: "";
        setup.type    = convertToUxiType(client->GetType());
        // to match EVXA, path is not used for files, files use name and sockets use path
        if (setup.type != LTXC::Uxi::IOType::File)
            setup.path    = client->GetPath() ?: "";
        else
            setup.path = "";
        setup.streams = convertToUxiStreams(client->GetStrmList());
        setup.module  = -1;
        rval[idx] = setup;
    }
    return rval;
}

vector<LTXC::Uxi::StreamType> IOStreamManagerImpl::GetStreams(string &&ClientName, LTXC::Uxi::IOType Type)
{
    IO_DESC* client = findClient(ClientName, Type);
    if (client)
        return convertToUxiStreams(client->GetStrmList());

    throw runtime_error(__FUNCTION__ + string(" client not found"));
}

void IOStreamManagerImpl::SetStreams(string &&ClientName, LTXC::Uxi::IOType Type, vector<LTXC::Uxi::StreamType> &&Types)
{
    IO_DESC* client = findClient(ClientName, Type);
    if (!client)
        throw runtime_error(__FUNCTION__ + string(" client not found"));

    unsigned int streamList = convertToStreamList(Types);
    if (streamList == DFLT_STRM)
        switch (Type) {
            case Uxi::IOType::File      : streamList = DFLT_FILE_STRM_LIST;   break;
            case Uxi::IOType::DataViewer: streamList = DFLT_DV_STRM_LIST;     break;
            case Uxi::IOType::Socket    : streamList = DFLT_SOCKET_STRM_LIST; break;
            default                     : streamList = ALLSTRMS;              break;
        }

    client->SetStrmList(streamList);
    notifyChange();
}


void IOStreamManagerImpl::SetDatalogDataviewerDestination(int32_t DatalogIndex , std::string &&DataviewerName )
{
    if (DatalogIndex < 0 || DatalogIndex > 9)
        throw runtime_error(" invalid datalog index");

    // if DataviewerName is already a client, make sure that the datalog stream for DatalogIndex is set
    IO_DESC* client = findClient(DataviewerName, Uxi::IOType::DataViewer);
    if (client) {
        unsigned int streamList = client->GetStrmList();
        streamList |= dluserStreamMasks[DatalogIndex];
        client->SetStrmList(streamList);
        notifyChange();
    }
    else
    {
        // if DataviewerName is not a client, add a new Dataviewer client with the stream for DatalogIndex set
        client = new IO_DESC(DataviewerName.c_str());
        client->SetType(EV_IO_TYPE_DATAVIEWER);
        client->SetStrmList(dluserStreamMasks[DatalogIndex]);
        appendClient(client);
        updateUtlrt(DataviewerName, Uxi::IOType::DataViewer, true);
    }
}

std::string IOStreamManagerImpl::GetDatalogDataviewerDestination(int32_t DatalogIndex )
{
    if (DatalogIndex < 0 || DatalogIndex > 9)
        throw runtime_error(" invalid datalog index");

    // find the last dataviewer client that has the stream for DatalogIndex set
    for (int idx = getNumClients() - 1; idx >= 0; --idx)
    {
        IO_DESC *client = getClient(idx);
        if (client->GetType() == EV_IO_TYPE_DATAVIEWER && (client->GetStrmList() & dluserStreamMasks[DatalogIndex]))
            return client->GetName();
    }
    return "";
}

void IOStreamManagerImpl::AddDefaultDataViewer(const std::string& testerName)
{
    std::string name("DataViewerDefault");

    if (findClient(name, Uxi::IOType::DataViewer)) // already exists
        return;

    IO_DESC *client = new IO_DESC(name.c_str());
    client->SetType(EV_IO_TYPE_DATAVIEWER);
    client->SetStrmList(iotypeToDflt(client->GetType()));
    appendClient(client);
}


#ifdef FRED
#include "IoStreamImpl.h"
#include "include/evxio_sts.h"
/*#include "include/cmds.h"
#include "include/io_cmds.h"*/

using namespace std;
using namespace LTXC;

extern LWORD evxioSetStrmImpl(const char *the_client, long unsigned int streamList, WORD head);
extern LWORD evxioGetStrmImpl(const char *the_client, long unsigned int& streamList, WORD head);
extern pid_t evxioGetClientPidImpl(const char *the_client, WORD head);
extern string getIoStatusError(unsigned int status);
extern Uxi::IoType EvIoTypeToUxi(EV_IO_TYPE eProg);
extern Uxi::IoFlush EvIoFlushToUxi(EV_IO_FLUSH eFlush);

extern IO_DESC_LIST clientList[MAX_HEAD_NUM+1];
extern SOCK_IPC utlnicSock;


IoStreamImpl::IoStreamImpl(const string &name) : name(name)
{
}


void IoStreamImpl::setStreams(const vector<Uxi::IoStreamType> &streams)
{
    unsigned int streamList = convertToStreamList(streams);

    unsigned int status = evxioSetStrmImpl(name.c_str(), streamList, 1);

    if (status)
        throw std::runtime_error(getIoStatusError(status));
}


vector<Uxi::IoStreamType> IoStreamImpl::getStreams()
{
    long unsigned int streamList;

    unsigned int status = evxioGetStrmImpl(name.c_str(), streamList, 1);
    if (status)
        throw std::runtime_error(getIoStatusError(status));

    vector<Uxi::IoStreamType> streams;

    if (streamList & STDIN)         streams.push_back(Uxi::STDIN);
    if (streamList & STDOUT)        streams.push_back(Uxi::STDOUT);
    if (streamList & STDERR)        streams.push_back(Uxi::STDERR);
    if (streamList & BOOTUP_MSG)    streams.push_back(Uxi::BOOTUP);
    if (streamList & SUM)           streams.push_back(Uxi::SUMMARY);
    if (streamList & WMAP)          streams.push_back(Uxi::WAFER_MAP);
    if (streamList & CHRTZ)         streams.push_back(Uxi::CHARACTERIZATION);
    if (streamList & EXTVALIDATION) streams.push_back(Uxi::EXT_VALIDATION);
    if (streamList & HWT)           streams.push_back(Uxi::HARDWARETOOL);
    if (streamList & DFLT_STRM)     streams.push_back(Uxi::DEFAULT);
    if (streamList & EV_DLOG)       streams.push_back(Uxi::DATALOG);
    if (streamList & DLUSER0)       streams.push_back(Uxi::USER_DATALOG_0);
    if (streamList & DLUSER1)       streams.push_back(Uxi::USER_DATALOG_1);
    if (streamList & DLUSER2)       streams.push_back(Uxi::USER_DATALOG_2);
    if (streamList & DLUSER3)       streams.push_back(Uxi::USER_DATALOG_3);
    if (streamList & DLUSER4)       streams.push_back(Uxi::USER_DATALOG_4);
    if (streamList & DLUSER5)       streams.push_back(Uxi::USER_DATALOG_5);
    if (streamList & DLUSER6)       streams.push_back(Uxi::USER_DATALOG_6);
    if (streamList & DLUSER7)       streams.push_back(Uxi::USER_DATALOG_7);
    if (streamList & DLUSER8)       streams.push_back(Uxi::USER_DATALOG_8);
    if (streamList & DLUSER9)       streams.push_back(Uxi::USER_DATALOG_9);

    return streams;
}


void IoStreamImpl::addStreams(const vector<Uxi::IoStreamType> &streams)
{
    unsigned int streamList = convertToStreamList(streams);

    WORD head = 1;// set head of interest

    int j;
    LWORD temp;

    if (clientList[head].len())// a list exists
    {
        // find the client
        for (j=0;j<clientList[head].len();j++)
        {
            std::string strName(clientList[head][j]->GetName());
            if (strName.compare(name.c_str()) == 0)
            {
                temp  = clientList[head][j]->GetStrmList();
                temp |= streamList;
                int result = clientList[head][j]->SetStrmList(temp);
                if (result == 0)    //OK
                {
                    STS sts;
                    sts.clear();

                    GenerateStateNotification stnot(&utlnicSock, head, sts);
                    stnot.streamChange(sts);

                    return;
                }
                else
                {
                    throw std::runtime_error(getIoStatusError(EVXIO_STS_LOCK_SET));
                }
            }
        }

        throw std::runtime_error(getIoStatusError(EVXIO_STS_NO_CLIENT));
    }

    throw std::runtime_error(getIoStatusError(EVXIO_STS_EMPTY));
}


void IoStreamImpl::deleteStreams(const vector<Uxi::IoStreamType> &streams)
{
    unsigned int streamList = convertToStreamList(streams);

    WORD head = 1;// set head of interest
    
    int j;
    LWORD temp;

    if (clientList[head].len())// a list exists
    {
        // find the client
        for (j=0;j<clientList[head].len();j++)
        {
            std::string strClientName(clientList[head][j]->GetName());
            if (strClientName.compare(name.c_str()) == 0)
            {
                temp  = clientList[head][j]->GetStrmList();
                temp &= ~(streamList);
                int result = clientList[head][j]->SetStrmList(temp);
                if (result == 0)   // OK
                {
                    STS sts;
                    sts.clear();

                    GenerateStateNotification stnot(&utlnicSock, head, sts);
                    stnot.streamChange(sts);

                    return;
                }
                else
                {
                    throw std::runtime_error(getIoStatusError(EVXIO_STS_LOCK_SET));
                }
            }
        }
        throw std::runtime_error(getIoStatusError(EVXIO_STS_NO_CLIENT));
    }
    throw std::runtime_error(getIoStatusError(EVXIO_STS_EMPTY));
}


LTXC::Uxi::IoType IoStreamImpl::getIoType()
{
    for (int i = 0; i < clientList[1].len(); ++i)
    {
        if (clientList[1][i]->CmpName(name.c_str()))
            return EvIoTypeToUxi(clientList[1][i]->GetType());
    }

    return Uxi::IO_TYPE_BEGIN;
}


LTXC::Uxi::IoFlush IoStreamImpl::getFlushType()
{
    for (int i = 0; i < clientList[1].len(); ++i)
    {
        if (clientList[1][i]->CmpName(name.c_str()))
            return EvIoFlushToUxi(clientList[1][i]->GetfType());
    }

    return Uxi::IO_FLUSH_BEGIN;
}


std::string IoStreamImpl::getPath()
{
    for (int i = 0; i < clientList[1].len(); ++i)
    {
        if (clientList[1][i]->CmpName(name.c_str()))
            return clientList[1][i]->GetPath();
    }

    return "";
}


int32_t IoStreamImpl::getPid()
{
    return evxioGetClientPidImpl(name.c_str(), 1);
}
#endif // FRED

