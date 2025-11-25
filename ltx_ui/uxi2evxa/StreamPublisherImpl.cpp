#include "evxa/TestheadConnection.hxx"
#include "evxa/ProgramControl.hxx"
#include "StreamPublisherImpl.h"
#include "common.h"
#include "evxa/MutexSupport.hxx"
#include "comm_utils/TraceLog.h"
#include <unistd.h>
#include <iostream> //??
#include <algorithm>
#include <sys/param.h>

extern TestheadConnection* testheadConnection;
extern ProgramControl*     programControl;

using namespace std;
using namespace LTXC;

extern void errorExit(const char* file, int line, const string& message);
extern bool isInstrumentedBuild();

static vector<Uxi::ConsoleDetails> consoleMessages;
static unsigned int                maxMessages = 1000;

namespace { // for debugging

    const std::string datalogPrefix    = "DLUSER";
    const int         MAX_DLOG_COLUMNS = 10;
    const int         DisplayValue     = 1;
    const int         ImmediateColumn  = 1;
    const int         BufferedColumn   = 2;

    string methodName(const string& prettyFunc)
    {
        size_t space     = prettyFunc.find(" ");
        size_t begin     = (space == string::npos ? 0 : space + 1);
        size_t openParen = prettyFunc.rfind("(");
        size_t end       = (openParen == string::npos) ? -1 : (openParen - begin);

        return prettyFunc.substr(begin, end);
    }

    void Trace(const string& pretty_function, const string& message = "")
    {
        string method = methodName(pretty_function);
        stgcore::CommUtils::TraceLog::info("") << method << " : " << message << endl;
    }

    unsigned long convertDlogMethodStringToEnum(std::string const& dlogString)
    {
        if (dlogString == "DLUSER0")
            return DLUSER0;
        if (dlogString == "DLUSER1")
            return DLUSER1;
        if (dlogString == "DLUSER2")
            return DLUSER2;
        if (dlogString == "DLUSER3")
            return DLUSER3;
        if (dlogString == "DLUSER4")
            return DLUSER4;
        if (dlogString == "DLUSER5")
            return DLUSER5;
        if (dlogString == "DLUSER6")
            return DLUSER6;
        if (dlogString == "DLUSER7")
            return DLUSER7;
        if (dlogString == "DLUSER8")
            return DLUSER8;
        if (dlogString == "DLUSER9")
            return DLUSER9;
        return -1;
    }
}

#if UNISON_RELEASE > 184
static Uxi::StreamType convert(int devNum)
{
    switch (devNum)
    {
    case DEV_STDIN:
        return Uxi::StreamType::Stdin;
    case DEV_STDOUT:
        return Uxi::StreamType::Stdout;
    case DEV_STDERR:
        return Uxi::StreamType::Stderr;
    case DEV_BOOTUP_MSG:
        return Uxi::StreamType::Bootup;
    case DEV_SUM:
        return Uxi::StreamType::Summary;
    case DEV_WMAP:
        return Uxi::StreamType::Wafermap;
    case DEV_CHRTZ:
        return Uxi::StreamType::Characterization;
#if UNISON_RELEASE > 440
    case DEV_EXTVALIDATION:
        return Uxi::StreamType::ExtValidation;
#endif
    case DEV_HWT:
        return Uxi::StreamType::HardwareTool;
    case DEV_EV_DLOG:
        return Uxi::StreamType::Datalog;
    case DEV_DLUSER:
        return Uxi::StreamType::UserDatalog;
    default:
        return Uxi::StreamType::Default;
    }
}
#endif

namespace {

    // Add the default dataviewer, this is a requirement for utlrt
    void AddDefaultDataviewer(TestheadConnection* testheadConnection)
    {
        const char* default_name         = "DataViewerDefault";
        bool        defaultAlreadyExists = false;


        testheadConnection->clearStatus();
        int numClients = testheadConnection->getNumClients();
        if (testheadConnection->getStatus() != EVXAStatus::OK)
            errorExit(__FILE__, __LINE__, testheadConnection->getStatusBuffer());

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
            char path[MAXPATHLEN];
            testheadConnection->getClient(i, clientName, &io_type, &io_flush, &streams, path);
            if (testheadConnection->getStatus() != EVXAStatus::OK)
                errorExit(__FILE__, __LINE__, testheadConnection->getStatusBuffer());
            //
            // default dataview exists, return
            if (strncmp(clientName, default_name, strlen(default_name)) == 0)
            {
                defaultAlreadyExists = true;
                break;
            }
        }
        if (!defaultAlreadyExists)
        {
            testheadConnection->clearStatus();
            testheadConnection->addClient(const_cast<char*>(default_name), EV_IO_TYPE_DATAVIEWER, DFLT_FLUSH, DFLT_STRM, const_cast<char*>(""));
            if (testheadConnection->getStatus() != EVXAStatus::OK)
                errorExit(__FILE__, __LINE__, testheadConnection->getStatusBuffer());
        }
    }
}

StreamPublisherImpl::StreamPublisherImpl(const string&       inTesterName,
                                         TestheadConnection* testheadConnection)
    : EvxioStreamsClient(const_cast<char*>(inTesterName.c_str()), 1)
    , testerName(inTesterName)
    , testheadConnection(testheadConnection)
{
    Connect(); // Connect to EVXA
}

StreamPublisherImpl::~StreamPublisherImpl()
{
}

//
// Establish connection to evxa
void StreamPublisherImpl::Connect()
{
    if (getEvxioSocketId() != -1)
        return; // We've already connected, no need to do it again

    const int TimeOut = 600; // 60 seconds
    string    errorMsg;
    int       i;
    for (i = 0; i < TimeOut; ++i)
    {
        if (getStatus() == EVXA::OK)
            break;

        errorMsg = getStatusBuffer();

        usleep(100000);

        // Never timeout if we are being run in an instrumented build
        if (isInstrumentedBuild())
            i = 0;
    }

    if (i >= TimeOut) // Not errorExit!! throw !! ??
        errorExit(__FILE__, __LINE__, errorMsg);

    for (i = 0; i < TimeOut; ++i)
    {
        if (ConnectEvxioStreams(testheadConnection, const_cast<char*>(BRIDGE_CLIENT_NAME.c_str())) == EVXA::OK)
            break;

        usleep(100000);
    }

    if (i >= TimeOut)
        errorExit(__FILE__, __LINE__, getStatusBuffer());

    // for the Uxi2EvxaBridgeClient, we only want to allow UserDatalog's that have UnisonDatalog::ASCII to be published
    unsigned long ioStreamList = (STDOUT | BOOTUP_MSG | STDERR | SUM | WMAP | CHRTZ | EXTVALIDATION | HWT | STDIN | EV_DLOG);
    for (int ii = 0; ii < MAX_DLOG_COLUMNS; ++ii)
    {
        // use programControl to find the Datalog's method type.  i.e. {UnisonDatalog:ASCII, UnisonDatalog:STDFV4, UnisonRITdb:File, UnisonRITdb:Stream}
        string value = safeString(programControl->getDatalogString(ii, ImmediateColumn, DisplayValue));
        // if value is empty, try checking with "BufferedColumn"
        if (value.empty())
            value = safeString(programControl->getDatalogString(ii, BufferedColumn, DisplayValue));
        if (value == "UnisonDatalog:ASCII" || value == "")
        {
            unsigned long dlogMethodValue = convertDlogMethodStringToEnum(datalogPrefix + std::to_string(ii));
            if (dlogMethodValue != (unsigned)-1)
                ioStreamList = (ioStreamList | dlogMethodValue);
        }
    }

    testheadConnection->setStreams((char*)BRIDGE_CLIENT_NAME.c_str(),
                                   EV_IO_TYPE_SOCKET, ioStreamList);

    // Add the default dataviewer, this is a requirement for utlrt
    AddDefaultDataviewer(testheadConnection);
}

void StreamPublisherImpl::Subscribe(const LTXC::Uxi::StreamCallback& Subscriber, string&& ClientName)
{
    lock_guard<mutex> lock(mtx);

    Connect();
    subscribers.push_back(Subscriber);
}

void StreamPublisherImpl::Unsubscribe(const LTXC::Uxi::StreamCallback& Subscriber)
{
    lock_guard<mutex> lock(mtx);

    auto subIter = std::find(subscribers.begin(), subscribers.end(), Subscriber);
    if (subIter != subscribers.end())
        subscribers.erase(subIter);
}

vector<Uxi::ConsoleDetails> StreamPublisherImpl::GetHistory()
{
    // Protecting consoleMessages
    lock_guard<mutex> lock(mtx);
    return consoleMessages;
}

#if UNISON_RELEASE > 184
void StreamPublisherImpl::EvxioMessageWithTypeAndModule(int responseNeeded, int responseAquired, const char* evxio_msg, MsgDeviceType devType, int moduleNum)
{
    Trace(__PRETTY_FUNCTION__, evxio_msg);
    LTXC::Uxi::TimestampData timestamp {createTimestampData()};

    // if the size of consoleMessages vector is greater than max amount of messages,
    // erase up to maxMessages + 1
    if (consoleMessages.size() > maxMessages)
        consoleMessages.erase(consoleMessages.begin(), consoleMessages.begin() + (consoleMessages.size() - maxMessages) + 1);

    // push messages onto console messages
    consoleMessages.push_back({evxio_msg, 0, static_cast<bool>(responseNeeded), -1, convert(devType.Val()), timestamp});

    for (auto sub = subscribers.begin(); sub != subscribers.end();)
    {
        try
        {
            sub->Message(timestamp, evxio_msg, 0, responseNeeded, -1, convert(devType.Val()));
            ++sub;
        }
        catch (LTXC::Uipc::CommsException&) // bad subscriber
        {
            sub = subscribers.erase(sub);
        }
        catch (std::exception&)
        {
        }
    }
}
#else
void StreamPublisherImpl::EvxioMessage(int responseNeeded, int responseAquired, char* evxio_msg)
{
    LTXC::Uxi::TimestampData timestamp {createTimestampData()};

    // if the size of consoleMEssages vector is greater than max amount of messages,
    // erase up to maxMessages + 1
    if (consoleMessages.size() > maxMessages)
        consoleMessages.erase(consoleMessages.begin(), consoleMessages.begin() + (consoleMessages.size() - maxMessages) + 1);

    // push messages onto console messages
    consoleMessages.push_back({evxio_msg, 0, responseNeeded, -1, Uxi::StreamType::STDOUT, timestamp});

    for (auto sub = subscribers.begin(); sub != subscribers.end();)
    {
        try
        {
            sub->Message(timestamp, evxio_msg, 0, responseNeeded, -1, Uxi::StreamType::STDOUT);
            ++sub;
        }
        catch (LTXC::Uipc::CommsException&) // bad subscriber
        {
            sub = subscribers.erase(sub);
        }
        catch (std::exception&)
        {
        }
    }
}
#endif

fd_set StreamPublisherImpl::getSockets()
{
    lock_guard<mutex> lock(mtx);

    fd_set fds;
    FD_ZERO(&fds);

    int sock = getEvxioSocketId();
    if (sock != -1)
        FD_SET(sock, &fds);

    return fds;
}

void StreamPublisherImpl::handleSockets(const fd_set& fds)
{
    unique_lock<mutex> lock(mtx);

    if (FD_ISSET(getEvxioSocketId(), &fds))
        (void)streamsRespond(); // Should unlock ??
}

void StreamPublisherImpl::Response(string&& ResponseMsg, int32_t MessageSerialNumber, int32_t Module)
{
#if UNISON_RELEASE >= 420
    Trace(__PRETTY_FUNCTION__, ResponseMsg);
    lock_guard<mutex> lock(mtx);

    if (EvxioResponseAndModule(ResponseMsg.c_str(), -1) != EVXAStatus::OK)
        throw runtime_error(getStatusBuffer());

    Trace(__PRETTY_FUNCTION__, "After evxa call");

    // when responding to a message, remove the responseNeeded flag from the message history
    for (auto iter = consoleMessages.rbegin(); iter != consoleMessages.rend(); ++iter)
    {
        if (iter->responseNeeded)
        {
            iter->responseNeeded = false;
            break;
        }
    }
    // notify subscribers of response
    LTXC::Uxi::TimestampData timestamp {createTimestampData()};
    for (auto sub = subscribers.begin(); sub != subscribers.end();)
    {
        try
        {
            sub->Response(timestamp, ResponseMsg, MessageSerialNumber, Module);
            ++sub;
        }
        catch (LTXC::Uipc::CommsException&) // bad subscriber
        {
            sub = subscribers.erase(sub);
        }
        catch (std::exception&)
        {
        }
    }

#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

string StreamPublisherImpl::ReadInput(string&& Prompt)
{
    Trace(__PRETTY_FUNCTION__, Prompt);
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    char reply[1024] = {0};
    programControl->readln(Prompt.c_str(), 1023, reply);

    throwIfStatusNotOk(programControl);
    return reply;
}

void StreamPublisherImpl::WriteOutput(vector<LTXC::Uxi::StreamType>&& Streams, string&& Message)
{
    Trace(__PRETTY_FUNCTION__, Message);
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->writeln(UxiStreamListEvxa(Streams), Message.c_str());
    throwIfStatusNotOk(programControl);
}

long unsigned int StreamPublisherImpl::UxiStreamListEvxa(vector<LTXC::Uxi::StreamType> StreamType)
{
#if UNISON_RELEASE >= 1709
    EVXA_ULONG streamList = 0;
#else
    long unsigned int streamList = 0;
#endif

    for (vector<LTXC::Uxi::StreamType>::iterator it = StreamType.begin(); it != StreamType.end(); ++it)
    {
        switch (*it)
        {
        case LTXC::Uxi::StreamType::Stdin: streamList |= STDIN; break;
        case LTXC::Uxi::StreamType::Stdout: streamList |= STDOUT; break;
        case LTXC::Uxi::StreamType::Stderr: streamList |= STDERR; break;
        case LTXC::Uxi::StreamType::Bootup: streamList |= BOOTUP_MSG; break;
        case LTXC::Uxi::StreamType::Summary: streamList |= SUM; break;
        case LTXC::Uxi::StreamType::Wafermap: streamList |= WMAP; break;
        case LTXC::Uxi::StreamType::Characterization: streamList |= CHRTZ; break;
        case LTXC::Uxi::StreamType::ExtValidation:
#if UNISON_RELEASE >= 510
            streamList |= EXTVALIDATION;
#endif //ENVISION
            break;
        case LTXC::Uxi::StreamType::HardwareTool: streamList |= HWT; break;
        case LTXC::Uxi::StreamType::Default: streamList |= DFLT_STRM; break;
        case LTXC::Uxi::StreamType::Datalog: streamList |= EV_DLOG; break;
        case LTXC::Uxi::StreamType::UserDatalog0: streamList |= DLUSER0; break;
        case LTXC::Uxi::StreamType::UserDatalog1: streamList |= DLUSER1; break;
        case LTXC::Uxi::StreamType::UserDatalog2: streamList |= DLUSER2; break;
        case LTXC::Uxi::StreamType::UserDatalog3: streamList |= DLUSER3; break;
        case LTXC::Uxi::StreamType::UserDatalog4: streamList |= DLUSER4; break;
        case LTXC::Uxi::StreamType::UserDatalog5: streamList |= DLUSER5; break;
        case LTXC::Uxi::StreamType::UserDatalog6: streamList |= DLUSER6; break;
        case LTXC::Uxi::StreamType::UserDatalog7: streamList |= DLUSER7; break;
        case LTXC::Uxi::StreamType::UserDatalog8: streamList |= DLUSER8; break;
        case LTXC::Uxi::StreamType::UserDatalog9: streamList |= DLUSER9; break;
        case LTXC::Uxi::StreamType::UserDatalog: break;
        }
    }
    return streamList;
}
