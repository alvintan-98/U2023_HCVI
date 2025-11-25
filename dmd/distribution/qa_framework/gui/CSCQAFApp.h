#ifndef _CSC_QAF_APP_H_

#include <wx/wx.h>
#include <wx/app.h>

class MyApp : public wxApp
{
public:
	virtual bool OnInit();
	virtual int OnExit();

private:
	bool printHelp();
};

DECLARE_APP(MyApp)

#define  _CSC_QAF_APP_H_
#endif //_CSC_QAF_APP_H_
