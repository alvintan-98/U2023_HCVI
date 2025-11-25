#ifndef _CSC_OIC_REMOTE_INPUT_HANDLER_H_

#include "wx/thread.h"

namespace CSC {
namespace OIC {

class RemoteInputHandler : public wxThread
{
public:
	RemoteInputHandler() 
	  : wxThread(wxTHREAD_JOINABLE) {}
	virtual ~RemoteInputHandler() {}

private:
	RemoteInputHandler(const RemoteInputHandler& source);
	RemoteInputHandler& operator=(RemoteInputHandler& source);

	virtual ExitCode Entry();
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_REMOTE_INPUT_HANDLER_H_
#endif //_CSC_OIC_REMOTE_INPUT_HANDLER_H_
