#include "DutEEPromImpl.h"

#include <qmessagebox.h>
#include <qdatetime.h>
#include <qcheckbox.h>
#include <qradiobutton.h>
#include <qwidgetfactory.h>
#include <qlabel.h>
#include "WriteDutEEPromImpl.h"


/* 
 *  Constructs a DutEEPromImpl which is a child of 'parent', with the 
 *  name 'name' and widget flags set to 'f' 
 *
 *  The dialog will by default be modeless, unless you set 'modal' to
 *  TRUE to construct a modal dialog.
 */
DutEEPromImpl::DutEEPromImpl(  QWidget* parent,  const char* name, bool modal, WFlags fl )
    : DutEEProm( parent, name, modal, fl )
{
}

/*  
 *  Destroys the object and frees any allocated resources
 */
DutEEPromImpl::~DutEEPromImpl()
{
    // no need to delete child widgets, Qt does it all for us
}

/*
 * public slot
 */
void DutEEPromImpl::changeEEProm_clicked()
{

        QDialog *dutEEProm = new WriteDutEEPromImpl (0, this);
	        
        // Set up the dynamic dialog here

        if ( dutEEProm->exec() ) {
            // The user accepted, act accordingly
        }
	readFromDut();
        delete dutEEProm;
}

void DutEEPromImpl::changeEEProm_2_clicked()
{

        QDialog *dutEEProm = new WriteDutEEPromImpl (1, this);
	        
        // Set up the dynamic dialog here

        if ( dutEEProm->exec() ) {
            // The user accepted, act accordingly
        }
	readFromDut();
        delete dutEEProm;
}

void DutEEPromImpl::readFromDut()
{
	OnReadDut();

	companyInput->setText(m_company1);
	partNumberInput->setText (m_partNumber1);
	serialNumberInput->setText (m_serialNumber1);
	revisionInput->setText (m_revision1);
	dutEEPromStatus->setText (m_status1);
	programTimeInput->setText (m_programTime1);

	companyInput_2->setText(m_company2);
	partNumberInput_2->setText (m_partNumber2);
	serialNumberInput_2->setText (m_serialNumber2);
	revisionInput_2->setText (m_revision2);
	dutEEPromStatus_2->setText (m_status2);
	programTimeInput_2->setText (m_programTime2);

}


