#include "evxa/TestheadConnection.hxx"
#include "evxa/ProgramControl.hxx"
#include "IOStreamManagerImpl.h"
#include "common.h"
#include <sys/param.h>
#include <unistd.h>

extern TestheadConnection* testheadConnection;
extern ProgramControl*     programControl;

using namespace std;
using namespace LTXC;

namespace {
    const int DisplayValue = 1;
    const int ImmediateColumn  = 1;
    const int BufferedColumn   = 2;
    const int MAX_DLOG_COLUMNS = 10;

    std::set<LTXC::Uxi::StreamType> GetNoneAsciiDatalogs()
    {
        std::set<LTXC::Uxi::StreamType> notDlogAsciis;
        for (int ii = 0; ii < MAX_DLOG_COLUMNS; ++ii)
        {
            // use programControl to find the Datalog's method type.  i.e. {UnisonDatalog:ASCII, UnisonDatalog:STDFV4, UnisonRITdb:File, UnisonRITdb:Stream}
            string value = safeString(programControl->getDatalogString(ii, ImmediateColumn, DisplayValue));
            // if value is empty, try checking with "BufferedColumn"
            if (value.empty())
                value = safeString(programControl->getDatalogString(ii, BufferedColumn, DisplayValue));
            if (value != "" && value != "UnisonDatalog:ASCII")
            {
                switch (ii)
                {
                    case 0:
                        notDlogAsciis.emplace(LTXC::Uxi::StreamType::UserDatalog0);
                    break;
                    case 1:
                        notDlogAsciis.emplace(LTXC::Uxi::StreamType::UserDatalog1);
                    break;
                    case 2:
                        notDlogAsciis.emplace(LTXC::Uxi::StreamType::UserDatalog2);
                    break;
                    case 3:
                        notDlogAsciis.emplace(LTXC::Uxi::StreamType::UserDatalog3);
                    break;
                    case 4:
                        notDlogAsciis.emplace(LTXC::Uxi::StreamType::UserDatalog4);
                    break;
                    case 5:
                        notDlogAsciis.emplace(LTXC::Uxi::StreamType::UserDatalog5);
                    break;
                    case 6:
                        notDlogAsciis.emplace(LTXC::Uxi::StreamType::UserDatalog6);
                    break;
                    case 7:
                        notDlogAsciis.emplace(LTXC::Uxi::StreamType::UserDatalog7);
                    break;
                    case 8:
                        notDlogAsciis.emplace(LTXC::Uxi::StreamType::UserDatalog8);
                    break;
                    case 9:
                        notDlogAsciis.emplace(LTXC::Uxi::StreamType::UserDatalog9);
                    break;
                }
            }
        }
        return notDlogAsciis;
    }
}

extern void errorExit(const char* file, int line, const char* message);


IOStreamManagerImpl::IOStreamManagerImpl(const string&       testerName,
                                         TestheadConnection* testheadConnection)
    : testerName(testerName)
    , testheadConnection(testheadConnection)
{
}


IOStreamManagerImpl::~IOStreamManagerImpl()
{
}


void IOStreamManagerImpl::AddClient(string&& ClientName, Uxi::IOType Type, string&& Path)
{
    testheadConnection->clearStatus();
    testheadConnection->addClient((char*)ClientName.c_str(), UxiIoTypeEvxa(Type), DFLT_FLUSH, DFLT_STRM, const_cast<char*>(Path.c_str()));
    throwIfStatusNotOk(testheadConnection);
}


void IOStreamManagerImpl::DeleteClient(string&& ClientName, Uxi::IOType Type)
{
    testheadConnection->clearStatus();
    testheadConnection->deleteClient((char*)ClientName.c_str(), UxiIoTypeEvxa(Type));
    throwIfStatusNotOk(testheadConnection);
}


vector<Uxi::IOStreamSetup> IOStreamManagerImpl::GetClients()
{
    testheadConnection->clearStatus();

    int numClients = testheadConnection->getNumClients();
    throwIfStatusNotOk(testheadConnection);
    
    // for the clients, we only want to allow UserDatalog's that have UnisonDatalog::ASCII to be published
    auto nonAsciiDatalogs = GetNoneAsciiDatalogs();

    vector<Uxi::IOStreamSetup> clients;
    for (int i = 0; i < numClients; ++i)
    {
        char        clientName[MAX_CLIENT_NAME] = "";
        EV_IO_TYPE  io_type;
        EV_IO_FLUSH io_flush;
#if UNISON_RELEASE >= 1703
        unsigned int streams;
#else
        unsigned long streams;
#endif
        char socket_cmd[MAXPATHLEN];

        testheadConnection->getClient(i, clientName, &io_type, &io_flush, &streams, socket_cmd);
        throwIfStatusNotOk(testheadConnection);

        // for DataViewer types and Uxi2EXVABridgeClient, ensure that only UnisonDatalog:ASCII datalogs are propagated
        auto currentStreamList = EvxaStreamListUxi(streams);
        std::vector<Uxi::StreamType> updatedStreamList;
        for (auto const& stream : currentStreamList)
            if (!nonAsciiDatalogs.contains(stream))
                updatedStreamList.push_back(stream);

        auto uxiIOType = EvxaIoTypeUxi(io_type);
        if (clientName != BRIDGE_CLIENT_NAME)
        {
            Uxi::IOStreamSetup setup = {clientName, uxiIOType, socket_cmd, updatedStreamList, -1};
            clients.push_back(setup);
        }

        // update streams in Unison with updated stream list
        if (uxiIOType == Uxi::IOType::DataViewer || (clientName != NULL && std::string(clientName) == BRIDGE_CLIENT_NAME))
            SetStreams(clientName, uxiIOType, std::move(updatedStreamList));
    }

    return clients;
}

vector<Uxi::StreamType> IOStreamManagerImpl::GetStreams(string&& ClientName, Uxi::IOType Type)
{
    testheadConnection->clearStatus();

    unsigned long streams = testheadConnection->getStreams((char*)ClientName.c_str(), UxiIoTypeEvxa(Type));
    throwIfStatusNotOk(testheadConnection);

    return EvxaStreamListUxi(streams);
}


void IOStreamManagerImpl::SetStreams(string&& ClientName, Uxi::IOType Type, vector<Uxi::StreamType>&& Types)
{
    testheadConnection->clearStatus();
    testheadConnection->setStreams((char*)ClientName.c_str(),
                                   UxiIoTypeEvxa(Type),
                                   UxiStreamListEvxa(Types));

    throwIfStatusNotOk(testheadConnection);
}

std::vector<LTXC::Uxi::StreamType> userDatalogStreams({Uxi::StreamType::UserDatalog0,
                                                       Uxi::StreamType::UserDatalog1,
                                                       Uxi::StreamType::UserDatalog2,
                                                       Uxi::StreamType::UserDatalog3,
                                                       Uxi::StreamType::UserDatalog4,
                                                       Uxi::StreamType::UserDatalog5,
                                                       Uxi::StreamType::UserDatalog6,
                                                       Uxi::StreamType::UserDatalog7,
                                                       Uxi::StreamType::UserDatalog8,
                                                       Uxi::StreamType::UserDatalog9});
void IOStreamManagerImpl::SetDatalogDataviewerDestination(int32_t DatalogIndex , std::string &&DataviewerName )
{
    if (DatalogIndex < 0 || DatalogIndex > 9)
        throw runtime_error(" invalid datalog index");

    std::vector<LTXC::Uxi::IOStreamSetup> clients = GetClients();

    for (auto const& client : clients)
    {
        // find the client with the name DataviewerName
        if (client.name == DataviewerName)
        {
            
            // if the stream is not already in the list, add it
            if (std::find(client.streams.begin(), client.streams.end(), userDatalogStreams[DatalogIndex]) == client.streams.end())
            {
                std::vector<LTXC::Uxi::StreamType> newStreamList = client.streams;
                newStreamList.push_back(userDatalogStreams[DatalogIndex]);
                std::string moveForSetStreams(DataviewerName);
                SetStreams(move(moveForSetStreams), Uxi::IOType::DataViewer, std::move(newStreamList));
            }
            return;
        }
    }
    // if DataviewerName is not a client, add a new Dataviewer client with the stream for DatalogIndex set
    std::string moveForAddClient(DataviewerName);
    AddClient(move(moveForAddClient), Uxi::IOType::DataViewer, "");
    std::string moveForSetStreams(DataviewerName);
    SetStreams(move(moveForSetStreams), Uxi::IOType::DataViewer, {userDatalogStreams[DatalogIndex]});
}

std::string IOStreamManagerImpl::GetDatalogDataviewerDestination(int32_t DatalogIndex )
{
    if (DatalogIndex < 0 || DatalogIndex > 9)
        throw runtime_error(" invalid datalog index");

    std::vector<LTXC::Uxi::IOStreamSetup> clients = GetClients();

    // find the last dataviewer client that has the stream for DatalogIndex set
    for (int idx = clients.size() - 1; idx >= 0; --idx)
    {
        if (std::find(clients[idx].streams.begin(), clients[idx].streams.end(), userDatalogStreams[DatalogIndex]) != clients[idx].streams.end() &&
            clients[idx].name != BRIDGE_CLIENT_NAME)
            return clients[idx].name;
    }
    return "";
}

EV_IO_TYPE IOStreamManagerImpl::UxiIoTypeEvxa(Uxi::IOType uxiIO)
{
    EV_IO_TYPE evxaIo = EV_IO_TYPE_SOCKET;

    switch (uxiIO)
    {
    case Uxi::IOType::DataViewer: evxaIo = EV_IO_TYPE_DATAVIEWER; break;
    case Uxi::IOType::File: evxaIo = EV_IO_TYPE_FILE; break;
    case Uxi::IOType::Socket: evxaIo = EV_IO_TYPE_SOCKET; break;
    default: evxaIo = EV_IO_TYPE_SOCKET; break; //???
    }

    return evxaIo;
}

Uxi::IOType IOStreamManagerImpl::EvxaIoTypeUxi(EV_IO_TYPE evxaIo)
{
    Uxi::IOType uxiIo;

    switch (evxaIo)
    {
    case EV_IO_TYPE_FILE: uxiIo = Uxi::IOType::File; break;
    case EV_IO_TYPE_DATAVIEWER: uxiIo = Uxi::IOType::DataViewer; break;
    case EV_IO_TYPE_SOCKET: uxiIo = Uxi::IOType::Socket; break;
    default: uxiIo = Uxi::IOType::Socket; break; //???
    }

    return uxiIo;
}


vector<Uxi::StreamType> IOStreamManagerImpl::EvxaStreamListUxi(long unsigned int streamList)
{
    vector<Uxi::StreamType> streams;

    if (streamList & STDIN)
        streams.push_back(Uxi::StreamType::Stdin);
    if (streamList & STDOUT)
        streams.push_back(Uxi::StreamType::Stdout);
    if (streamList & STDERR)
        streams.push_back(Uxi::StreamType::Stderr);
    if (streamList & BOOTUP_MSG)
        streams.push_back(Uxi::StreamType::Bootup);
    if (streamList & SUM)
        streams.push_back(Uxi::StreamType::Summary);
    if (streamList & WMAP)
        streams.push_back(Uxi::StreamType::Wafermap);
    if (streamList & CHRTZ)
        streams.push_back(Uxi::StreamType::Characterization);
#if UNISON_RELEASE >= 510
    if (streamList & EXTVALIDATION)
        streams.push_back(Uxi::StreamType::ExtValidation);
#endif //ENVISION
    if (streamList & HWT)
        streams.push_back(Uxi::StreamType::HardwareTool);
    if (streamList & DFLT_STRM)
        streams.push_back(Uxi::StreamType::Default);
    if (streamList & EV_DLOG)
        streams.push_back(Uxi::StreamType::Datalog);
    if (streamList & DLUSER0)
        streams.push_back(Uxi::StreamType::UserDatalog0);
    if (streamList & DLUSER1)
        streams.push_back(Uxi::StreamType::UserDatalog1);
    if (streamList & DLUSER2)
        streams.push_back(Uxi::StreamType::UserDatalog2);
    if (streamList & DLUSER3)
        streams.push_back(Uxi::StreamType::UserDatalog3);
    if (streamList & DLUSER4)
        streams.push_back(Uxi::StreamType::UserDatalog4);
    if (streamList & DLUSER5)
        streams.push_back(Uxi::StreamType::UserDatalog5);
    if (streamList & DLUSER6)
        streams.push_back(Uxi::StreamType::UserDatalog6);
    if (streamList & DLUSER7)
        streams.push_back(Uxi::StreamType::UserDatalog7);
    if (streamList & DLUSER8)
        streams.push_back(Uxi::StreamType::UserDatalog8);
    if (streamList & DLUSER9)
        streams.push_back(Uxi::StreamType::UserDatalog9);

    return streams;
}

long unsigned int IOStreamManagerImpl::UxiStreamListEvxa(vector<Uxi::StreamType> StreamType)
{
#if UNISON_RELEASE >= 1709
    EVXA_ULONG streamList = 0;
#else
    unsigned long streamList = 0;
#endif

    for (vector<Uxi::StreamType>::iterator it = StreamType.begin(); it != StreamType.end(); ++it)
    {
        switch (*it)
        {
        case Uxi::StreamType::Stdin: streamList |= STDIN; break;
        case Uxi::StreamType::Stdout: streamList |= STDOUT; break;
        case Uxi::StreamType::Stderr: streamList |= STDERR; break;
        case Uxi::StreamType::Bootup: streamList |= BOOTUP_MSG; break;
        case Uxi::StreamType::Summary: streamList |= SUM; break;
        case Uxi::StreamType::Wafermap: streamList |= WMAP; break;
        case Uxi::StreamType::Characterization: streamList |= CHRTZ; break;
        case Uxi::StreamType::ExtValidation:
#if UNISON_RELEASE >= 510
            streamList |= EXTVALIDATION;
#endif //ENVISION
            break;
        case Uxi::StreamType::HardwareTool: streamList |= HWT; break;
        case Uxi::StreamType::Default: streamList |= DFLT_STRM; break;
        case Uxi::StreamType::Datalog: streamList |= EV_DLOG; break;
        case Uxi::StreamType::UserDatalog0: streamList |= DLUSER0; break;
        case Uxi::StreamType::UserDatalog1: streamList |= DLUSER1; break;
        case Uxi::StreamType::UserDatalog2: streamList |= DLUSER2; break;
        case Uxi::StreamType::UserDatalog3: streamList |= DLUSER3; break;
        case Uxi::StreamType::UserDatalog4: streamList |= DLUSER4; break;
        case Uxi::StreamType::UserDatalog5: streamList |= DLUSER5; break;
        case Uxi::StreamType::UserDatalog6: streamList |= DLUSER6; break;
        case Uxi::StreamType::UserDatalog7: streamList |= DLUSER7; break;
        case Uxi::StreamType::UserDatalog8: streamList |= DLUSER8; break;
        case Uxi::StreamType::UserDatalog9: streamList |= DLUSER9; break;
        case Uxi::StreamType::UserDatalog: break;
        }
    }
    return streamList;
}
