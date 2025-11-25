#ifndef  _CSC_OIC_REMOTE_INTERFACE_H_

#include "CSCRemoteInterface.h"

namespace CSC {
namespace OIC {

class RemoteInterface : public Remote::Interface
{
public:
	static RemoteInterface *getInstance() {
		if (m_instance == 0) {
			m_instance = new RemoteInterface;
		}
		return m_instance;
	}

	static void unload() {
		delete m_instance;
		m_instance = 0;
	}

    virtual void FixtureCalCompleted();

	//virtual void onTestExecState(Remote::TestExecState state);


private:
	RemoteInterface();
	virtual ~RemoteInterface();
	RemoteInterface(const RemoteInterface& source);
	RemoteInterface& operator=(const RemoteInterface& source);

	Remote::RunStatus m_runStatus;
	static RemoteInterface *m_instance;

};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_REMOTE_INTERFACE_H_
#endif //_CSC_OIC_REMOTE_INTERFACE_H_
