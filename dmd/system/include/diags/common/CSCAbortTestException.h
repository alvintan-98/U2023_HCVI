
#if !defined( __ABORTTESTEXCEPTION_H__ )
#define __ABORTTESTEXCEPTION_H__ 

#include "string"


namespace CSC {
    namespace Diag {

	class AbortTestException {

	public:
	    AbortTestException ( const std::string& msgArg ) : 
		m_msg ( msgArg ) { }

	    const std::string& getMsg ( ) { return m_msg; }

	private:
	    std::string m_msg;
	};

	class MaxFailAbortTestException {

	public:
	    MaxFailAbortTestException ( const std::string& msgArg ) : 
		m_msg ( msgArg ) { }

	    const std::string& getMsg ( ) { return m_msg; }

	private:
	    std::string m_msg;
	};

	class HwFailedAbortTestException {

	public:
	    HwFailedAbortTestException ( const std::string& msgArg ) : 
		m_msg ( msgArg ) { }

	    const std::string& getMsg ( ) { return m_msg; }

	private:
	    std::string m_msg;
	};

    } // Diag
} // CSC

#endif
