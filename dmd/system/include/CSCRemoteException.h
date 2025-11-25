#ifndef  _CSC_REMOTE_EXCEPTION_H_

#include <sstream>

namespace CSC {
namespace Remote {

class Exception
/// The base class of all CSC::Remote exceptions. A description of a exception
/// can be retrieved with the CSC::Remote::Exception::getMessage member
/// function
{
public:
	Exception() {}
	Exception(const std::string& message)
	  : m_message(message) {}
	Exception(const Exception& source)
	  : m_message(source.m_message) {}
	virtual ~Exception() {}
	Exception& operator=(const Exception& source) {
		if (this != &source) {
			m_message = source.m_message;
		}
		return *this;
	}

	/// Set the exception message.
	void setMessage(const std::string message) { m_message = message; }
	/// Get the exception message.
	std::string getMessage() const { return m_message; }

private:
	std::string m_message;
};

class ConnectionLostException : public Exception
/// The connection to the Sapphire D test executive was lost while processing
/// a request. The failed request will be followed by a
/// CSC::Remote::Interface::onDisconnect() event.
{
public:
	ConnectionLostException()
	  : Exception("Connection lost") {}
	ConnectionLostException(const ConnectionLostException& source)
	  : Exception(source) {}
	virtual ~ConnectionLostException() {}
	ConnectionLostException& operator=(
	  const ConnectionLostException& source) {
		if (this != &source) {
			Exception::operator=(source);
		}
		return *this;
	}
};

class ConnectionRefusedException : public Exception
/// Unable to connect to the Sapphire D test executive. Either the test
/// executive is not running on the host or it refused the connection.
{
public:
	ConnectionRefusedException()
	  : Exception("Connection refused") {}
	ConnectionRefusedException(const std::string& host)
	  : Exception("Connection refused on host: " + host) {}
	ConnectionRefusedException(const std::string& host, unsigned short port) {
		std::ostringstream os;
		os << "Connection refused on host: " << host << "(port: " << port
		  << ")";
		setMessage(os.str());
	}
	ConnectionRefusedException(const ConnectionRefusedException& source)
	  : Exception(source) {}
	virtual ~ConnectionRefusedException() {}
	ConnectionRefusedException& operator=(
	  const ConnectionRefusedException& source) {
		if (this != &source) {
			Exception::operator=(source);
		}
		return *this;
	}
};

class FileAccessException : public Exception
/// An error occurred accessing a local file. The description of the error
/// is in the exception message.
{
public:
	FileAccessException()
	  : Exception("Error accessing file") {}
	FileAccessException(const std::string& path, const std::string& error)
	  : Exception("Error accessing file: " + path + ": " + error) {}
	FileAccessException(const FileAccessException& source)
	  : Exception(source) {}
	virtual ~FileAccessException() {}
	FileAccessException& operator=(const FileAccessException& source) {
		if (this != &source) {
			Exception::operator=(source);
		}
		return *this;
	}
};

class HostResolveException : public Exception
///
/// Unable to resolve a hostname.
{
public:
	HostResolveException()
	  : Exception("Unable to resolve host") {}
	HostResolveException(const std::string& host)
	  : Exception("Unable to resolve host: " + host) {}
	HostResolveException(const HostResolveException& source)
	  : Exception(source) {}
	virtual ~HostResolveException() {}
	HostResolveException& operator=(const HostResolveException& source) {
		if (this != &source) {
			Exception::operator=(source);
		}
		return *this;
	}
};

class InvalidArgumentException : public Exception
///
/// Invalid argument passed to member function.
{
public:
	InvalidArgumentException()
	  : Exception("Invalid Argument") {}
	InvalidArgumentException(const std::string& error)
	  : Exception("Invalid Argument: " + error) {}
	InvalidArgumentException(const InvalidArgumentException& source)
	  : Exception(source) {}
	virtual ~InvalidArgumentException() {}
	InvalidArgumentException& operator=(
	  const InvalidArgumentException& source) {
		if (this != &source) {
			Exception::operator=(source);
		}
		return *this;
	}
};

class NotConnectedException : public Exception
/// An attempt was made to send a request to the Sapphire D test executive
/// before a connection was established.
{
public:
	NotConnectedException()
	  : Exception("Not connected to test executive") {}
	NotConnectedException(const NotConnectedException& source)
	  : Exception(source) {}
	virtual ~NotConnectedException() {}
	NotConnectedException& operator=(const NotConnectedException& source) {
		if (this != &source) {
			Exception::operator=(source);
		}
		return *this;
	}
};

class RemoteForkException : public Exception
/// Attempt to start the Sapphire D test executive via connect() on a host
/// other than localhost.
{
public:
	RemoteForkException()
	  : Exception("Remote fork of test executive not supported") {}
	RemoteForkException(const RemoteForkException& source)
	  : Exception(source) {}
	virtual ~RemoteForkException() {}
	RemoteForkException& operator=(
	  const RemoteForkException& source) {
		if (this != &source) {
			Exception::operator=(source);
		}
		return *this;
	}
};

class SocketErrorException : public Exception
/// A read or write error occurred on one of the Sapphire D test executive
/// sockets. The description of the error is in the exception message. A
/// socket error will normally only occur if the connection to the Sapphire D
/// test executive is lost. This exception will usually be followed by the
/// CSC::Remote::Interface::onDisconnect() event.
{
public:
	SocketErrorException()
	  : Exception("Socket error") {}
	SocketErrorException(const std::string& error)
	  : Exception("Socket error: " + error) {}
	SocketErrorException(const SocketErrorException& source)
	  : Exception(source) {}
	virtual ~SocketErrorException() {}
	SocketErrorException& operator=(const SocketErrorException& source) {
		if (this != &source) {
			Exception::operator=(source);
		}
		return *this;
	}
};

class SystemErrorException : public Exception
/// Generic operating system error occurred. The description of the error is
/// in the exception message.
{
public:
	SystemErrorException()
	  : Exception("System error") {}
	SystemErrorException(const std::string sysCall, const std::string& error)
	  : Exception("System error: " + sysCall + ": " + error) {}
	SystemErrorException(const SocketErrorException& source)
	  : Exception(source) {}
	virtual ~SystemErrorException() {}
	SystemErrorException& operator=(const SystemErrorException& source) {
		if (this != &source) {
			Exception::operator=(source);
		}
		return *this;
	}
};

class TestExecutiveException : public Exception
/// An exception occurred while the Sapphire D test executive was processing
/// a request. The text of the Sapphire D text executive exception is in the
/// exception message.
{
public:
	TestExecutiveException()
	  : Exception("Test Executive error") {}
	TestExecutiveException(const std::string& error)
	  : Exception(error) {}
	TestExecutiveException(const SocketErrorException& source)
	  : Exception(source) {}
	virtual ~TestExecutiveException() {}
	TestExecutiveException& operator=(const TestExecutiveException& source) {
		if (this != &source) {
			Exception::operator=(source);
		}
		return *this;
	}
};

class UndefinedDmdEnvException : public Exception
///
/// The environment variable DMD is not defined.
{
public:
	UndefinedDmdEnvException()
	  : Exception("Environment variable \"DMD\" not defined") {}
	UndefinedDmdEnvException(const UndefinedDmdEnvException& source)
	  : Exception(source) {}
	virtual ~UndefinedDmdEnvException() {}
	UndefinedDmdEnvException& operator=(
	  const UndefinedDmdEnvException& source) {
		if (this != &source) {
			Exception::operator=(source);
		}
		return *this;
	}
};

} // namespace Remote
} // namespace CSC

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_REMOTE_EXCEPTION_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_REMOTE_EXCEPTION_H_
