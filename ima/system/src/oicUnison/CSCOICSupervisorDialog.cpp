#include <string>
#include <errno.h>
#include <grp.h>
#include <pwd.h>
#include <shadow.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include "CSCOICSupervisorDialog.h"
#include <wx/dialog.h>
#include "CSCOICDefs.h"
#include "CSCOICFrame.h"
#include "CSCProductName.h"
#include <wx/statline.h>

using namespace CSC::OIC;

BEGIN_EVENT_TABLE(SupervisorDialog, wxDialog)
	EVT_TEXT_ENTER(IdSuperPass, SupervisorDialog::onEnter)
	EVT_BUTTON(wxID_OK, SupervisorDialog::onOK)
END_EVENT_TABLE()


bool SupervisorDialog::isDmdSup(const std::string& userName)
{
	bool isSup = false;
	std::string user(userName);
	if (user.empty() == true) 
	{
		char buf_passw[1024];
		int rc;
		struct passwd password;
		struct passwd *passEntry;

		rc = getpwuid_r(::getuid(), &password, buf_passw, 1024, &passEntry);

		if (passEntry == NULL)
		{
		   if (rc != 0)
			   errno = rc;
		}
		else
		{
			user = passEntry->pw_name;
		}
	}
	struct group groupEntry;
	struct group* grpptr = &groupEntry;
	struct group* tempGrpPtr;
	char grpbuffer[200];
	int  grplinelen = sizeof(grpbuffer);

	if ((getgrnam_r("dmdsup", grpptr, grpbuffer, grplinelen, &tempGrpPtr))!=0)
	{
	   //getgrnam_r() error.
	   return isSup;
	}
	else
	{
		if (grpptr != 0) 
		{
			for (char **members = grpptr->gr_mem; *members != 0 &&
					isSup == false; ++members) 
			{
			if (::strcmp(*members, user.c_str()) == 0) {
				isSup = true;
			}
		}
	}
	}
	return isSup;
}

void SupervisorDialog::onEnter(wxCommandEvent& event)
{
	wxCommandEvent e(wxEVT_COMMAND_BUTTON_CLICKED, wxID_OK);
	onOK(e);
}

void SupervisorDialog::onOK(wxCommandEvent& event)
{
	std::string userName =
	  dynamic_cast<wxTextCtrl*>(FindWindow(IdSuperName))->GetValue().c_str();
	std::string userPassword =
	  dynamic_cast<wxTextCtrl*>(FindWindow(IdSuperPass))->GetValue().c_str();
	if (userName.empty() == true) {
		::wxMessageBox("Please enter a login name.", errorString,
		  wxICON_ERROR|wxOK, Frame::getInstance());
		return;
	}
	if (userPassword.empty() == true) {
		::wxMessageBox("Please enter a password.", errorString,
		  wxICON_ERROR|wxOK, Frame::getInstance());
		return;
	}

	char buf_passw[1024];
	int rc;
	struct passwd password;
	struct passwd *passEntry;

	rc = getpwnam_r(userName.c_str(), &password, buf_passw, 1024, &passEntry);
	if (passEntry == NULL)
	{
		::wxMessageBox("Invalid login.", errorString,
		  wxICON_ERROR|wxOK, Frame::getInstance());
		dynamic_cast<wxTextCtrl*>(FindWindow(IdSuperName))->SetValue("");
		dynamic_cast<wxTextCtrl*>(FindWindow(IdSuperPass))->SetValue("");
		return;
	}
	std::string pwPasswd(passEntry->pw_passwd);
	if (pwPasswd == "x") {
		errno = 0;
		struct spwd *shadowPass = ::getspnam(userName.c_str());
		if (shadowPass != 0) {
			pwPasswd = shadowPass->sp_pwdp;
		} else if (errno != 0) {
            char szError[1024];
			std::string sysError("Error accessing shadow password file:\n");
			sysError += strerror_r(errno, szError, 1024);
			::wxMessageBox(sysError.c_str(), errorString, wxICON_ERROR|wxOK,
			  Frame::getInstance());
			return;
		}
	}
	std::string cryptPassword(crypt_r(userPassword.c_str(), pwPasswd.c_str(), &m_cryptData));
	if (cryptPassword != pwPasswd) {
		::wxMessageBox("Invalid password.", errorString,
		  wxICON_ERROR|wxOK, Frame::getInstance());
		dynamic_cast<wxTextCtrl*>(FindWindow(IdSuperPass))->SetValue("");
		return;
	}
	if (isDmdSup(userName) == false) {
		std::string error("User \"");
		error += userName;
		error += "\" is not a member of the " + CSC::DMD::PRODUCT_NAME;
		error += " supervisor group.";
		::wxMessageBox(error.c_str(), errorString, wxICON_ERROR|wxOK,
		  Frame::getInstance());
	}
	EndModal(wxID_OK);
}
