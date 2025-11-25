#include "WriteDutEEPromImpl.h"

#include <qmessagebox.h>
#include <qdatetime.h>
#include <qcheckbox.h>
#include <qradiobutton.h>
#include <qwidgetfactory.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qdatetime.h>
#include <qmessagebox.h>

#include "MSVSDefs.h"
#include "FlashHeader.h"
#include "IDriver.h"


/* 
 *  Constructs a DutEEPromImpl which is a child of 'parent', with the 
 *  name 'name' and widget flags set to 'f' 
 *
 *  The dialog will by default be modeless, unless you set 'modal' to
 *  TRUE to construct a modal dialog.
 */
WriteDutEEPromImpl::WriteDutEEPromImpl( int num, QWidget* parent,  const char* name, bool modal, WFlags fl )
    : WriteDutEEProm( parent, name, modal, fl )
{
	m_EEPromNumber = num;

	OnReadDut();
	
	if (num == 0)
	{
        	companyInput->setText(m_company1);
	        partNumberInput->setText (m_partNumber1);
       		serialNumberInput->setText (m_serialNumber1);
	        revisionInput->setText (m_revision1);
	        versionInput->setText (m_version1);
		lastProgramTime->setText (m_programTime1);
	}
	else
	{
        	companyInput->setText(m_company2);
	        partNumberInput->setText (m_partNumber2);
	        serialNumberInput->setText (m_serialNumber2);
	        revisionInput->setText (m_revision2);
	        versionInput->setText (m_version2);
		lastProgramTime->setText (m_programTime2);
	}

}

/*  
 *  Destroys the object and frees any allocated resources
 */
WriteDutEEPromImpl::~WriteDutEEPromImpl()
{
    // no need to delete child widgets, Qt does it all for us
}

/*
 * public slot
 */
void WriteDutEEPromImpl::writeDut()
{

	m_company = companyInput->text ();
	m_partNumber = partNumberInput->text ();

	m_revision = revisionInput->text();
	m_serialNumber = serialNumberInput->text();
	m_version = versionInput->text();

	QDateTime date = QDateTime::currentDateTime();

	m_programTime = date.toString ("MM-dd-yyyy hh:mm:ss");

	int writeStatus = ChangeDutEEProm (m_EEPromNumber);

	if (writeStatus)
	{
		char msg[64];
		sprintf(msg, "Dut EEProm %d Write Failed",  (m_EEPromNumber+1));
		QMessageBox::information (this, "Dut EEProm Write", msg);
    	}
	accept ();

}



