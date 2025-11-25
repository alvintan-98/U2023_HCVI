#include "EditGenDlg.h"
#include "CommonConst.h"
#include <qlineedit.h>
#include <qspinbox.h>
#include <qmessagebox.h>

/* 
 *  Constructs a EditGenDlg which is a child of 'parent', with the 
 *  name 'name' and widget flags set to 'f' 
 *
 *  The dialog will by default be modeless, unless you set 'modal' to
 *  TRUE to construct a modal dialog.
 */
EditGenDlg::EditGenDlg( QWidget* parent,  const char* name, QString genName, int genAddr)
    : EditGenBase( parent, name, TRUE, 0)
{
	addrBox->setMinValue(0);
	addrBox->setMaxValue(MAX_GPIB_ADDR);

	if (genName.isEmpty()) {
		setCaption("Add generator");
		nameEdit->setText("New_generator");
		addrBox->setValue(0);
	} 
	else {
		setCaption("Edit generator");
		nameEdit->setText(genName);
		addrBox->setValue(genAddr);
	}
}

/*  
 *  Destroys the object and frees any allocated resources
 */
EditGenDlg::~EditGenDlg()
{
    // no need to delete child widgets, Qt does it all for us
}

void EditGenDlg::accept()
{
	if (nameEdit->text().isEmpty()) {
		QMessageBox::warning(this, caption(), "Please enter generator name", QMessageBox::Ok, 0); 
		nameEdit->setFocus();
	}
	else
		EditGenBase::accept();
}
