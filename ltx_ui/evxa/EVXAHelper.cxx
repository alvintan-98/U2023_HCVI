#include <unistd.h>
#include <strings.h>

#include <map>
#include <list>
#include <pwd.h>
#include <math.h>
#include <errno.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <dirent.h>
#include <sstream>
#include <stdlib.h>

#include "EVXAHelper.hxx"
#include "EVXAClientHelper.hxx"
#include <sys/types.h>
#include "EvxioStreamsClient.hxx"

int EVXAHelper::m_iConnected = 0;


EVXAHelper::EVXAHelper() : 
    m_bConfigured(false),
    m_bSimNameReady(false),
    m_deleteSymLink(false)
{
}

EVXAHelper::~EVXAHelper()
{
}

EVXAHelper& EVXAHelper::getInstance()
{
    static EVXAHelper helper;
    return helper;
}

EVXAStatus EVXAHelper::getImaConfig()
{
    return EVXA::OK;
}

std::string EVXAHelper::getSimName(int iModNum)
{ 
    std::string str("");
    return str;
}

unsigned int EVXAHelper::getNumberOfModules() 
{
    unsigned int numModules = 0;
    return numModules;
}

bool EVXAHelper::isIma()
{
    bool bIsIma = false;
    return bIsIma;
}

std::string EVXAHelper::getModuleTesterPath(int id) const
{
    std::string ret;
    return ret;
}

std::string EVXAHelper::getHostTesterPath() const
{
    std::string ret;
    return ret;
}

void EVXAHelper::prepSimNames(bool rm_link)
{
    m_deleteSymLink = rm_link;
    createSim();

    m_bSimNameReady = true;
    return;
}


EVXAStatus EVXAHelper::connect()
{
    return EVXA::OK;
}

void EVXAHelper::disconnect()
{
}

void EVXAHelper::getStartEnvifCommand(char* command, char* simName, char* envifLine)
{
    char* target_name = getenv("TARGET_NAME");

    strcpy(command, "set_os ");
    strcat(command, target_name);

    strcat(command, ";target ");
    strcat(command, target_name);

    char* tester_name = getenv("TESTER");

    strcat(command, ";tester ");
    strcat(command, (tester_name ? tester_name : "FX1"));

    strcat(command, ";imaEnvifStarter ");
    strcat(command, "-t ");
    strcat(command, simName);
    strcat(command, " -e \\\"");
    strcat(command, envifLine);
    strcat(command, "\\\"");
}

void EVXAHelper::createSim()
{
    const char* exe_name = "imaTesterDirSetup";
    std::string options("");
    if (m_deleteSymLink == true) {
	options += ("-rmlink");
	options += " ";
    }

    
    if (options.size() > 0) {
	int opt_len = options.size();
	int exe_len = strlen(exe_name);
	char *command = new char[opt_len + exe_len + 4];
	sprintf(command, "%s %s", exe_name, options.c_str());
	system(command);
	delete []command;
    }
    else
	system(exe_name);
}

// implementation of class PrmHolder
template <typename Key, typename T>
class PrmHolder
{
public:
    typedef std::map<Key, T> front_type;

    void push_back(const Key& id, const T& val)
    {
        typename std::map<Key, std::list<T> >::iterator it = m_map.find(id);
        if(it != m_map.end()) {
            std::list<T>& lst = (*it).second;
            lst.push_back(val);
        }
        else {
            std::list<T> lst;
            lst.push_back(val);
            m_map.insert(typename std::map<Key,
                std::list<T> >::value_type(id, lst));
        }
    }

    front_type front() const
    {
        front_type ret;

        typename std::map<Key, std::list<T> >::const_iterator it = m_map.begin();
        for(; it != m_map.end(); ++it) {
            const std::list<T>& lst = (*it).second;
            ret.insert(typename std::map<Key,
                T>::value_type((*it).first, lst.front()));
        }
        return ret;
    }

    void pop_front()
    {
        typename std::map<Key, std::list<T> >::iterator it = m_map.begin();
        for(; it != m_map.end();) {
            std::list<T>& lst = (*it).second;
            lst.pop_front();

            //if list of values is empty, remove key and
            //value from map
            if(lst.size() == 0) {
                m_map.erase(it++);
            }
            else {
                ++it;
            }
        }
    }

    bool isKeyExist(const Key& id) const
    {
        return m_map.find(id) != m_map.end();
    }

    size_t size() const
    {
        return m_map.size();
    }

    void clear()
    {
        m_map.clear();
    }

    int keySize(const Key& id)
    {
        typename std::map<Key, std::list<T> >::iterator it = m_map.find(id);
        if (it != m_map.end()) {
            std::list<T>& lst = (*it).second;
            return lst.size();
        }
        else {
	    return 0;
	}
    }

    bool areKeysEqual()
    {
	int msize = m_map.size();
	unsigned int eq_size = 0;
	bool first = true;
	for (int ii=0; ii<msize; ii++) {
	    typename std::map<Key, std::list<T> >::iterator it = m_map.find(ii);
	    if(it != m_map.end()) {
		std::list<T>& lst = (*it).second;
		unsigned int lsize = lst.size();
		if (first == true) {
		    first = false;
		    eq_size = lsize;
		}
		if (lsize != eq_size) {
		    return false;
		}
	    }
	}
	return true;
    }

private:
    std::map<Key, std::list<T> > m_map;
};

// implementation of class UnisonEvxioStreamClient

UnisonEvxioStreamClient::UnisonEvxioStreamClient(char* tester_name, int headNum, EvxioStreamsClient* pEvxioStreamClient, int Id)
    : EvxioStreamsClientSingle(tester_name, headNum),
      m_pEvxioStreamClient(pEvxioStreamClient),
      m_Id(Id)
{
}

UnisonEvxioStreamClient::~UnisonEvxioStreamClient()
{
}

void UnisonEvxioStreamClient::EvxioMessage(int responseNeeded, int responseAquired, const char *evxio_msg)
{
    m_pEvxioStreamClient->EvxioMessage(responseNeeded, responseAquired, evxio_msg);
}

void UnisonEvxioStreamClient::EvxioMessageWithType(int responseNeeded, int responseAquired, const char *evxioMsg, MsgDeviceType devType)
{
    m_pEvxioStreamClient->EvxioMessageWithType(responseNeeded, responseAquired, evxioMsg, devType);
}

void UnisonEvxioStreamClient::EvxioMessageWithTypeAndModule(int responseNeeded, int responseAquired, const char *evxio_msg, MsgDeviceType devType, int moduleNum)
{
    m_pEvxioStreamClient->EvxioMessageWithTypeAndModule(responseNeeded, responseAquired, evxio_msg, devType, -1);
}

void UnisonEvxioStreamClient::ErrorMessage(evx_err_msgrec errMsg)
{
    m_pEvxioStreamClient->ErrorMessage(errMsg);
}

void UnisonEvxioStreamClient::ErrorMessageAndModule(evx_err_msgrec errMsg, int moduleNum)
{
    m_pEvxioStreamClient->ErrorMessageAndModule(errMsg, -1);
}

void UnisonEvxioStreamClient::ErrorResponseMessage(evx_err_recv_rec reply)
{
    m_pEvxioStreamClient->ErrorResponseMessage(reply);
}

void UnisonEvxioStreamClient::ErrorResponseMessageAndModule(evx_err_recv_rec reply, int moduleNum)
{
    m_pEvxioStreamClient->ErrorResponseMessageAndModule(reply, -1);
}

// Implementation of StreamSocket class

static const std::string noSocket = "StreamSocket: need to create socket";

bool StreamSocket::create()
{
	m_errStr.clear();
	m_errno = 0;
	if ((m_socket = ::socket(PF_INET, SOCK_STREAM, 0)) < 0) {
		m_errno = errno;
		m_errStr = "StreamSocket::create::socket():";
		m_errStr += getError();
	}
	return m_errno == 0 ? true : false;
}

void StreamSocket::close()
{
	if (m_socket >= 0) {
		::close(m_socket);
	}
	m_socket = -1;
}
std::string StreamSocket::getError() const
{
    char szError[1024];
	std::string error;
	error = strerror_r(m_errno, szError, 1024);
	return error;
}

std::string StreamSocket::host2IpAddress(const std::string &hostName)
{
	std::string ipAddress;

	char buf_host[1024];
	int rc, err;
	struct hostent hbuf;
	struct hostent *h;

	rc = gethostbyname_r(hostName.c_str(), &hbuf, buf_host, 1024, &h, &err);

	if (0 != rc || NULL == h)
	{
        perror("StreamSocket::host2IpAddress : gethostbyname_r");
	}
	else
	{
		// NOTE:  This only works for IPv4 addresses.
		char *ip = h->h_addr;
		for (int i = 0; i < h->h_length; ++i, ++ip)
		{
			char buf[32];
			unsigned char c = *ip;
			unsigned int n = (unsigned int)c;
			sprintf(buf, "%u", n);
			if (i > 0)
			{
				ipAddress += '.';
			}
			ipAddress += buf;
		}
	}
	return ipAddress;
}

// Implementation of ServerSocket class

bool ServerSocket::create()
{
	m_errno = 0;
	int val = 1;
	if (StreamSocket::create() == true) {
		if (::setsockopt(m_socket, SOL_SOCKET, SO_REUSEADDR, &val, sizeof val)
		  < 0) {
			m_errno = errno;
			m_errStr = "StreamSocket::setsockopt::socket():";
			m_errStr += getError();
		}
		return m_errno == 0 ? true : false;    
	} else {
		return false;
	}
}

bool ServerSocket::listen(int pending)
{
	m_errStr.clear();
	if (m_port == static_cast<unsigned short>(-1)) {
		m_errno = EINVAL;
		m_errStr = "invalid port number";
		return false;
	}
	if (create() != true)  {
		return false;
	}
	struct sockaddr_in serv_addr;
	::memset(&serv_addr, 0, sizeof(serv_addr));
	serv_addr.sin_family = AF_INET;
	serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
	bool bound = false;
	errno = 0;
	serv_addr.sin_port = htons(m_port);
	if (::bind(m_socket, (const struct sockaddr *)&serv_addr,
		   sizeof(serv_addr)) < 0) {
		m_errStr = "ServerSocket::listen::bind():";
	} else {
		bound = true;
	}
	if (bound == true && ::listen(m_socket, pending) < 0) {
		m_errStr = "ServerSocket::listen::listen():";
	}
	m_errno = errno;
	if (m_errStr.empty() == false) {
        char szError[1024];
		m_errStr += strerror_r(errno, szError, 1024);
		close();
	}
    if (m_port == 0)
    {
        m_port = serv_addr.sin_port;
    }
	return m_errStr.empty();
}
// Implementation of ClientSocket class

bool ClientSocket::connect(const std::string& hostName, bool noDelay)
{
	m_errno = 0;
	m_errStr.clear();
	std::string ipAddress = host2IpAddress(hostName);
	if (ipAddress.empty() == true) {
		m_errno = EINVAL;
		m_errStr = "cannot resolve host: ";
		m_errStr += hostName;
		return false;
	}
	if (m_port == static_cast<unsigned short>(-1)) {
		m_errno = EINVAL;
		m_errStr = "invalid port number";
		return false;
	}
	if (create() != true)  {
		return false;
	}
	struct sockaddr_in serv_addr;
	::memset(&serv_addr, 0, sizeof(serv_addr));
	serv_addr.sin_family = AF_INET;
	::inet_aton(ipAddress.c_str(), &serv_addr.sin_addr);
	errno = 0;
	serv_addr.sin_port = htons(m_port);
	if (::connect(m_socket, (const struct sockaddr *)&serv_addr,
	  sizeof(serv_addr)) < 0) {
		m_errStr = "ClientSocket::connect():";
		m_errno = errno;
	}

	if (m_errStr.empty() == false) {
		m_errStr += getError();
		close();
	} else if (noDelay == true) {
		int opt = 1;
		::setsockopt(m_socket, 6, 1, &opt, sizeof(opt));
	}
	return m_errStr.empty();
}
