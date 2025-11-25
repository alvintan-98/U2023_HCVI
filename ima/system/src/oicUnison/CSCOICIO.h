#ifndef _CSC_OIC_IO_H_

#include <wx/wx.h>


BEGIN_DECLARE_EVENT_TYPES()
DECLARE_LOCAL_EVENT_TYPE(EVT_ADD_IO_TEXT, 102)
END_DECLARE_EVENT_TYPES();


namespace CSC {
namespace OIC {

struct EvxioMessageInfo
{
	EvxioMessageInfo(const char* pMess, int respNeeded = 0,
					 int respAquired = 0, int modNum = -1) :
		sMessage(pMess), iResponseNeeded(respNeeded),
		iResponseAquired(respAquired), iModuleNumber(modNum) {}

	std::string sMessage;
	int iResponseNeeded;
	int iResponseAquired;
	int iModuleNumber; // '-1' by default for non IMA
};

class IO : public wxTextCtrl
{
public:
	IO(wxWindow *parent, wxWindowID id, const wxString& value = "",
	  const wxPoint& pos = wxDefaultPosition, const wxSize& size =
	  wxDefaultSize, signed int style = 0, const wxValidator& validator =
	  wxDefaultValidator, const wxString& name = "OICIO", 
	  const unsigned int maxSize = 204800);
	virtual ~IO() {}


	void appendText(const std::string text, const wxColour& color = *wxBLACK);
	void clear();
	void setDisplayWidth() const;

private:
	IO(const IO& source);
	IO& operator=(IO& source);

	void flushCache();
	void onChar(wxKeyEvent &event);
	void onMinTimer(wxTimerEvent& event);
	void onAddTextToGUI(wxCommandEvent& event);
	void writeChar(char c);

	wxTimer m_minTimer;
	wxLongLong m_maxTimer;
	std::string m_cache;
	wxColor m_cacheColor;
	std::string m_userInput;
	bool m_bReadonly;

	static IO *m_instance;
	static size_t m_cacheSize;
	unsigned int m_maxSize;
	static unsigned int m_minTime;
	static unsigned int m_maxTime;

	enum {
		IdIo = wxID_HIGHEST + 4000,
		IdIoMinTimer,
	};

	DECLARE_EVENT_TABLE()
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_IO_H_
#endif //_CSC_OIC_IO_H_
