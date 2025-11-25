#include "ScanGenDlg.h"
#include <qtextedit.h>

/* 
 *  Constructs a ScanGenDlg which is a child of 'parent', with the 
 *  name 'name' and widget flags set to 'f' 
 *
 *  The dialog will by default be modeless, unless you set 'modal' to
 *  TRUE to construct a modal dialog.
 */
ScanGenDlg::ScanGenDlg( QWidget* parent,  const char* name, bool modal, WFlags fl )
    : ScanDlgBase( parent, name, modal, fl )
{
}

/*  
 *  Destroys the object and frees any allocated resources
 */
ScanGenDlg::~ScanGenDlg()
{
    // no need to delete child widgets, Qt does it all for us
}

void ScanGenDlg::addMessage(const QString& msg)
{
	if (!this)
		return;

	QString txt(outputEdit->text());
	txt += msg;
	outputEdit->setText(txt);
}
