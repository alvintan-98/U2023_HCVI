#include <ctype.h>
#include "CSCOICIO.h"
#include <string>
#include "CSCOICDefs.h"
#include "CSCOICFrame.h"
#include "wx/thread.h"
#include "CSCOICTesterObjects.h"
#include "CSCOICHelper.h"
#include "CSCOICUserInputDlg.h"
#include <wx/dialog.h>
#include <wx/checkbox.h>
#include "wx/settings.h"
#if defined(_MSC_VER)
#include <wx/msw/winundef.h>
#endif

using namespace CSC::OIC;

DEFINE_EVENT_TYPE(EVT_ADD_IO_TEXT)

IO *IO::m_instance = 0;
size_t IO::m_cacheSize = 4 * 1024;
unsigned int IO::m_minTime = 150;
unsigned int IO::m_maxTime = 750;

const int SIZE = 1024;

BEGIN_EVENT_TABLE(IO, wxTextCtrl)
	EVT_CHAR(IO::onChar)
	EVT_COMMAND(wxID_ANY, EVT_ADD_IO_TEXT, IO::onAddTextToGUI)
	EVT_TIMER(IdIoMinTimer, IO::onMinTimer)
END_EVENT_TABLE()

IO::IO(wxWindow *parent, wxWindowID id, const wxString& value,
  const wxPoint& pos, const wxSize& size, signed int style,
  const wxValidator& validator, const wxString& name,
  const unsigned int maxSize)
  : wxTextCtrl(parent, id, value, pos, size, style, validator, name),
	m_cacheColor(*wxBLACK), m_maxSize(maxSize)
{
	m_bReadonly = (style & wxTE_READONLY) != 0;

	m_instance = this;
	m_minTimer.SetOwner(this, IdIoMinTimer);
	SetFont(wxFont(GetFont().GetPointSize(), wxMODERN, wxNORMAL,
	  wxNORMAL, 0, ""));
}

void IO::appendText(const std::string text, const wxColour& color)
{
		wxASSERT(wxThread::IsMain());

	// NOTE: wxTextCtrl core dumps on 8-bit characters.  Run through
	// the string and convert any 8-bit characters to a '^A' which
	// will be displayed in the control as an unprintable character
	// +--+
	// |00|
	// |01| icon.
	// +--+
	std::string t(text);
	for (std::string::iterator pos = t.begin(); pos != t.end(); ++pos) {
		if (static_cast<unsigned char>(*pos) > 127) {
			*pos = '';
		}
	}
	if (color != m_cacheColor) {
		flushCache();
		m_cacheColor = color;
	}
	m_cache += t;
	wxLongLong localTime = ::wxGetLocalTimeMillis();
	if (m_cache.length() >= m_cacheSize || (m_maxTimer.GetValue() > 0 &&
	  localTime.GetValue() > m_maxTimer.GetValue())) {
		flushCache();
	} else {
		m_minTimer.Start(m_minTime, wxTIMER_ONE_SHOT);

		if (m_maxTimer.GetValue() == 0) {
			wxLongLong localTime = ::wxGetLocalTimeMillis();
			m_maxTimer = localTime.GetValue() + m_maxTime;
		}
	}
}

void IO::clear()
{
	flushCache();
	Remove(0, GetLastPosition() + 1);
}

void IO::setDisplayWidth() const
{
	unsigned int width = GetClientSize().GetWidth();
	width -= wxSystemSettings::GetMetric(wxSYS_VSCROLL_X) + 1;
	width = (width / GetCharWidth()) - 1;

	TesterObjects::getProgram()->setRealTimeDatalogDisplayWidth(width);

}

void IO::flushCache()
{
	m_minTimer.Stop();
	m_maxTimer = 0;
	if (m_cache.empty() == false) {
		unsigned int maxSize = m_maxSize +
		  static_cast<unsigned int>(.1 * m_maxSize);
		unsigned int totalSize = GetLastPosition() + m_cache.length();
		if (totalSize > maxSize) {
			Remove(0, totalSize - m_maxSize);
			SetInsertionPoint(GetLastPosition());
		}
		SetForegroundColour(m_cacheColor);
		if(m_bReadonly) {
			SetInsertionPoint(GetLastPosition());
		}
		WriteText(m_cache.c_str());
		SetForegroundColour(*wxBLACK);
		signed int pos = GetLastPosition();
		SetInsertionPoint(pos);
		ShowPosition(pos);
		m_cache.clear();
	}
}

void IO::onChar(wxKeyEvent &event)
{
	if(m_bReadonly) {
		event.Skip();
		return;
	}

	int keyCode = event.GetKeyCode();
	if (m_userInput.empty() == false && keyCode == WXK_BACK) {
		m_userInput.erase(m_userInput.end() - 1);
		event.Skip();
	} else if (keyCode == WXK_RETURN) {
		writeChar('\n');

		char reply[SIZE];
		EVXAStatus status = TesterObjects::getInstance()->m_pThConnection->readln(m_userInput.c_str(),SIZE,reply);
		Helper::HandleErrorStatus(status,
								  TesterObjects::getInstance()->m_pThConnection->getStatusBuffer() );

		m_userInput.clear();
	} else if (::isprint(keyCode) != 0) {
		writeChar(static_cast<char>(keyCode));
		m_userInput += static_cast<char>(keyCode);
	}
 else
	{
		event.Skip();
	}
}

void IO::onAddTextToGUI(wxCommandEvent& event)
{
	EvxioMessageInfo* pMessInfo = (EvxioMessageInfo*)event.GetClientData();

	if (pMessInfo == NULL)
		return;

	if(!pMessInfo->iResponseAquired)
	{
		if(!pMessInfo->sMessage.empty())
			appendText(pMessInfo->sMessage);
	}

	if(pMessInfo->iResponseNeeded)
	{
		wxNotebook* nb = Frame::getInstance()->GetNotebook();
		for(size_t i = 0; i < nb->GetPageCount(); i++)
			if(nb->GetPage(i) == this)
			{
				nb->ChangeSelection(i);
				break;
			}

		UserInputDlg dlgUserInput(this, pMessInfo->iModuleNumber);
		dlgUserInput.ShowModal();
	}

	delete pMessInfo;
}

void IO::onMinTimer(wxTimerEvent& event)
{
	flushCache();
}

void IO::writeChar(char c)
{
	flushCache();
	SetInsertionPointEnd();
	WriteText(c);
	SetInsertionPointEnd();
	ShowPosition(GetLastPosition());
}

