#include "GenForm.h"
#include <qlabel.h>
#include <qlineedit.h>

/* 
 *  Constructs a GenForm which is a child of 'parent', with the 
 *  name 'name' and widget flags set to 'f' 
 */
GenForm::GenForm( QWidget* parent, const char* name, WFlags fl,
		QString genName, int genAddr)
    : GenBase( parent, name, fl ), mGenerator(genName, genAddr)
{
//	connect(refreshBtn, SIGNAL(clicked()), &mGenerator, SLOT(updateStatus()));
	connect(&mGenerator, SIGNAL(statusUpdated(const QPixmap&)), statusPixmap,
		SLOT(setPixmap(const QPixmap&)));
	statusPixmap->setBackgroundMode(Qt::NoBackground);
	UpdateForm();
	statusPixmap->setPixmap(mGenerator.statusDisplay());
}

/*  
 *  Destroys the object and frees any allocated resources
 */
GenForm::~GenForm()
{
    // no need to delete child widgets, Qt does it all for us
}

SMIQGenerator* GenForm::generator()
{
	return &mGenerator;
}

void GenForm::UpdateForm()
{
	QString title;

	setCaption(title.sprintf("Generator %s [%d]", mGenerator.name(), mGenerator.addr()));
	nameEdit->setText(mGenerator.name());
	addrEdit->setText(QString::number(mGenerator.addr()));
}

void GenForm::updateGeneratorData(const QString& genName, int genAddr)
{
	mGenerator.setName(genName);
	mGenerator.setAddr(genAddr);

	UpdateForm();
}


