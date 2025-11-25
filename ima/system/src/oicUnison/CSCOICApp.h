#ifndef _CSC_OIC_APP_H_

#include <wx/wx.h>
#include <wx/app.h>
#include "CSCOICYieldFrame.h"
#include "CSCOICBinFrame.h"

namespace CSC {
namespace OIC {

class App : public wxApp
{
public:
	virtual bool OnInit();
	virtual int OnExit();

	YieldFrame *getYieldDisplay() { return m_yieldDisplay; }
	BinFrame *getHardBinDisplay() { return m_hardBinDisplay; }
	BinFrame *getSoftBinDisplay() { return m_softBinDisplay; }

private:

	YieldFrame *m_yieldDisplay;
	BinFrame *m_hardBinDisplay;
	BinFrame *m_softBinDisplay;
};

} // namespace OIC
} // namespace CSC

DECLARE_APP(CSC::OIC::App)

#define  _CSC_OIC_APP_H_
#endif //_CSC_OIC_APP_H_
