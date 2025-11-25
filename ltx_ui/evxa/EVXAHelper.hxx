#ifndef EVXAHELPER_HXX
#define EVXAHELPER_HXX

#include <string>
#include <vector>
#include <map>
#include <pwd.h>
#include "../evxaSingle/StateNotificationSingle.hxx"
#include "../evxaSingle/EvxioStreamsClientSingle.hxx"
#include <sys/types.h>
#include <stdlib.h>

class EVXAHelper
{
public:
    EVXA::EVXAStatus getImaConfig();
    unsigned int getNumberOfModules();
    static EVXAHelper& getInstance();
    bool isSimNameReady(){ return m_bSimNameReady; }
    void prepSimNames(bool rm_link = false);
    std::string getSimName(int iModNum);
    void disconnect();
    EVXAStatus connect();
    void getStartEnvifCommand(char* command, char* simName, char* envifLine);
    bool isIma();
    
    std::string getModuleTesterPath(int id) const;
    std::string getHostTesterPath() const;

private:
    EVXAHelper();
    ~EVXAHelper();
    EVXAHelper(const EVXAHelper& source);
    EVXAHelper& operator=(const EVXAHelper& source);

    void createSim();
protected:
    std::vector<std::string> SimNamesVec;

    bool m_bConfigured;
    static int m_iConnected;
    bool m_bSimNameReady;
    bool m_deleteSymLink;
};

class TestheadConnectionSingle;
class EvxioStreamsClient;

//class UnisonEvxioStreamClient
class UnisonEvxioStreamClient : public EvxioStreamsClientSingle
{
public:
    UnisonEvxioStreamClient(char* tester_name, int headNum, EvxioStreamsClient* pEvxioStreamClient, int Id);
    virtual ~UnisonEvxioStreamClient();

    EvxioStreamsClient* m_pEvxioStreamClient;

    virtual void EvxioMessage(int responseNeeded, int responseAquired, const char *evxio_msg);
    virtual void EvxioMessageWithType(int responseNeeded, int responseAquired, const char *evxioMsg, MsgDeviceType devType);
    virtual void EvxioMessageWithTypeAndModule(int responseNeeded, int responseAquired, const char *evxio_msg, MsgDeviceType devType, int moduleNum);
    virtual void ErrorMessage(evx_err_msgrec errMsg);
    virtual void ErrorMessageAndModule(evx_err_msgrec errMsg, int moduleNum);
    virtual void ErrorResponseMessage(evx_err_recv_rec reply);
    virtual void ErrorResponseMessageAndModule(evx_err_recv_rec reply, int moduleNum);
protected:
    int m_Id;
}; //class UnisonEvxioStreamClient

class StreamSocket
{
public:  
    StreamSocket() :
      m_socket(-1),
      m_lastCount(0),
      m_errno(0) {};
    StreamSocket(int sock) : m_socket(sock), m_lastCount(0), m_errno(0) {};
    virtual ~StreamSocket() { close(); };
    
    virtual bool create();
    void close();
    int getSocketId() const { return m_socket; }
    int getLastCount() const { return m_lastCount; }
    int getLastError() const { return m_errno; }
    std::string getLastErrorString() const { return m_errStr; };
    
    static std::string host2IpAddress(const std::string &hostName);
protected:
    std::string getError() const;
    
    int m_socket;
    int m_lastCount;
    int m_errno;
    std::string m_errStr;

private:
    StreamSocket(const StreamSocket& source);
    StreamSocket& operator=(const StreamSocket& source);
};

class ServerSocket : public StreamSocket
{
public:  
    ServerSocket() : m_port(static_cast<unsigned short>(-1)) {};
    ServerSocket(unsigned short port) : m_port(port) {};
    virtual ~ServerSocket() {};
    
    void setPort(unsigned short port) { m_port = port; }
    unsigned short getPort() const { return m_port; }
    
    virtual bool create();
    
    bool listen(int pending = 1);
private:
    ServerSocket(const ServerSocket& source);
    ServerSocket& operator=(const ServerSocket& source);
    
    unsigned short m_port;
};

class ClientSocket : public StreamSocket
{
public:  
    ClientSocket() : m_port(static_cast<unsigned short>(-1)) {};
    ClientSocket(unsigned short port) : m_port(port) {};
    virtual ~ClientSocket() {};
    
    void setPort(unsigned short port) { m_port = port; }
    unsigned short getPort() const { return m_port; }
    
    bool connect(const std::string& hostName, bool noDelay = true);
    bool isConnected() const {
    return m_socket >= 0 ? true : false;
    };

private:
    ClientSocket(const ClientSocket& source);
    ClientSocket& operator=(const ClientSocket& source);
    
    unsigned short m_port;
};

#endif //EVXAHELPER_HXX

