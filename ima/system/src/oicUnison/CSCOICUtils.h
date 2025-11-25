#ifndef _CSC_OIC_UTILS_H_

#include "wx/wx.h"

namespace CSC {
namespace OIC {

inline void lockGui() {
	if (wxThread::IsMain() == false) {
		::wxMutexGuiEnter();
	}
}

inline void unlockGui() {
	if (wxThread::IsMain() == false) {
		::wxMutexGuiLeave();
	}
}

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_UTILS_H_
#endif //_CSC_OIC_UTILS_H_
