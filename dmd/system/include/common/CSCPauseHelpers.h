#ifndef  _CSC_PAUSE_HELPERS_H_

#include "CSCPauseOnAPIInterface.h"

namespace CSC {

class PauseOff
{
public:
	PauseOff()
	  : m_pauseFlag(CSCPauseOnAPIInterface::getInstance()->getPauseOnFlag()) {
		CSCPauseOnAPIInterface::getInstance()->setPauseOnFlag(false);
	}
	~PauseOff() {
		CSCPauseOnAPIInterface::getInstance()->setPauseOnFlag(m_pauseFlag);
	}
																				
private:
	PauseOff(const PauseOff& source);
	PauseOff& operator=(const PauseOff& source);
																				
	bool m_pauseFlag;
};

class PauseDisable
{
public:
	PauseDisable(bool disable = true) {
		CSCPauseOnAPIInterface::getInstance()->enable(
		  disable == true ? false : true);
	}
	~PauseDisable() {
		CSCPauseOnAPIInterface::getInstance()->enable(true);
	}
																				
private:
	PauseDisable(const PauseDisable& source);
	PauseDisable& operator=(const PauseDisable& source);
																				
	bool m_pauseFlag;
};


} // namespace CSC

#define   _CSC_PAUSE_HELPERS_H_
#endif // _CSC_PAUSE_HELPERS_H_
