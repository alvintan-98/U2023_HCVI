#if !defined(USERSCOPE_H_INCLUDED)
#define USERSCOPE_H_INCLUDED
#pragma once
/////////////////////////////////////////////////////////////////////////////
// UserScope.h

#include <visa.h>

/////////////////////////////////////////////////////////////////////////////

class CUserScope
{
public:
	CUserScope();
	~CUserScope();

	BOOL open_session(int gpib_address); // return TRUE if session already open
	BOOL close_session(); // no error checking, just attempt to close session if any

	ViStatus get_last_error(PSTR description, int description_size) const; // please provide a valid buffer for 256 chars or more

	// Send command to scope
	BOOL write(PCSTR command);

	// Load scope setup from file, allow some time for settling
	BOOL recall_setup(PCSTR path, unsigned short wait_milliseconds);

	// Display text on the scope screen
	BOOL display_screen_text(int label_no, PCSTR text);

	// Make screen shot, write to file
	BOOL hardcopy(PCSTR path);

private:
	ViSession m_rm;
	ViStatus  m_status;
	ViChar    m_buffer[256];

public:
	ViSession m_vi; // User test functions should use this public member to call TekVISA API's

};

/////////////////////////////////////////////////////////////////////////////
#endif // !defined(USERSCOPE_H_INCLUDED)
