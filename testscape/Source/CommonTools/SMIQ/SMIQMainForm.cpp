#include "SMIQMainForm.h"
#include "EditGenDlg.h"
#include "ScanGenDlg.h"
#include "GenForm.h"
#include "RefreshRateDialog.h"
#include "SMIQGenerator.h"
#include "CommonConst.h"
#include <qapplication.h>
#include <qstatusbar.h>
#include <qvbox.h>
#include <qaction.h>
#include <qcheckbox.h>
#include <qlineedit.h>
#include <qtextedit.h>
#include <qspinbox.h>
#include <qpushbutton.h>
#include <qmessagebox.h>
#include <qtimer.h>
#include <qtabwidget.h>
#include <qthread.h>
#include <qfile.h>

/* 
 *  Constructs a SMIQMainForm which is a child of 'parent', with the 
 *  name 'name' and widget flags set to 'f' 
 */
SMIQMainForm::SMIQMainForm( QWidget* parent,  const char* name, WFlags fl )
    : SMIQMainBase( parent, name, fl ), mScanDlg(NULL), mTmpFiles()
{

//    QVBox* vb = new QVBox( this );
//    vb->setFrameStyle( QFrame::StyledPanel | QFrame::Sunken );

//	tabWidget = new QTabWidget( vb );
//	setCentralWidget(vb);
	tabWidget->hide();
	mTimer = new QTimer( this);
	mTimerInterval = 100;
	if (refreshOnBox->isOn())
		mTimer->start(mTimerInterval);
	connect(mTimer, SIGNAL(timeout()), this, SLOT(onRefreshNowClick()));

    statusBar()->message( "Ready", 2000 );
	toolBar->hide();

	connect(genAddAction, SIGNAL(activated()), this, SLOT(onGenAddAction()));
	connect(genEditAction, SIGNAL(activated()), this, SLOT(onGenEditAction()));
	connect(genDeleteAction, SIGNAL(activated()), this, SLOT(onGenDeleteAction()));
	connect(genFindOneAction, SIGNAL(activated()), this, SLOT(onGenFindOneAction()));
	connect(genFindAllAction, SIGNAL(activated()), this, SLOT(onGenFindAllAction()));
	connect(refreshRateAction, SIGNAL(activated()), this, SLOT(onRefreshRateAction()));
//	connect(RefreshGroup, SIGNAL(selected(QAction*)), this, SLOT(onRefreshStateAction(QAction*)));

	connect(qApp, SIGNAL(aboutToQuit()), this, SLOT(WriteConfigFile()));
	connect(qApp, SIGNAL(aboutToQuit()), this, SLOT(CleanupFiles()));

	SMIQGenerator::InitGPIB();
	mStartAddr = 0;
	ReadConfigFile();
	if (tabWidget->count()) {
		tabWidget->show();
		// set minimum size, so that status displays are not stretched
		setGeometry(x(), y(), 50, 50);
	}
}

/*  
 *  Destroys the object and frees any allocated resources
 */
SMIQMainForm::~SMIQMainForm()
{
    // no need to delete child widgets, Qt does it all for us
	if (mScanDlg)
		delete mScanDlg;
}

/*
 * public slot
 */
void SMIQMainForm::helpIndex()
{
    qWarning( "SMIQMainForm::helpIndex() not yet implemented!" );
}

/*
 * public slot
 */
void SMIQMainForm::helpContents()
{
    qWarning( "SMIQMainForm::helpContents() not yet implemented!" );
}

/*
 * public slot
 */
void SMIQMainForm::helpAbout()
{
    qWarning( "SMIQMainForm::helpAbout() not yet implemented!" );
}

GenForm* SMIQMainForm::FindGenForm(int addr)
{
	int i;
	QWidget* w;
	GenForm* gf;
	for (i = 0; i < tabWidget->count(); ++i) {
		w = tabWidget->page(i);
		if (w->inherits("GenForm")) {
			gf = (GenForm*)w; 
			if (gf->generator()->addr() == addr) 
				return gf;
		}
	}
	return NULL;
}

GenForm* SMIQMainForm::CurGenForm()
{
	QWidget* actWidget = tabWidget->currentPage();
	if (actWidget && actWidget->inherits("GenForm")) 
		return (GenForm*)actWidget;
	else
		return NULL;
}

void SMIQMainForm::AddGenerator(const QString& name, int addr)
{
	GenForm* genForm = FindGenForm(addr);

	if (!genForm) {
		genForm = new GenForm(tabWidget, 0, 0, name, addr);
 	connect(qApp, SIGNAL(aboutToQuit()), this, SLOT(WriteConfigFile()));
		connect(genForm->generator(), SIGNAL(tmpFileCreated(const QString&)), this,
			SLOT(RegisterTmpFile(const QString&)));
		QString label;
		label.sprintf(name+" [ADDR %2d]", addr);
		tabWidget->addTab(genForm, label);
		tabWidget->showPage(genForm);
	}
	mStartAddr = addr + 1;
}

ScanGenDlg* SMIQMainForm::ShowScanDlg()
{
	mScanDlg = new ScanGenDlg(0);
	mScanDlg->okBtn->setText("Stop");
	int x = this->x() + (width() - mScanDlg->width())/2;
	int y = this->y() + (height() - mScanDlg->height())/2;
	mScanDlg->setGeometry(x, y, mScanDlg->width(), mScanDlg->height());

	disconnect( mScanDlg->okBtn, SIGNAL(clicked()));
	connect(mScanDlg->okBtn, SIGNAL(clicked()), this, SLOT(onStopScanBtnClick()));

	mScanDlg->show();
	return mScanDlg;
}

void SMIQMainForm::onGenAddAction()
{
	if (mScanDlg)
		return;

	EditGenDlg* addDlg = new EditGenDlg(this);

	if (addDlg->exec()) 
		AddGenerator(addDlg->nameEdit->text(), addDlg->addrBox->value());

	delete addDlg;

	if (tabWidget->count())
		tabWidget->show();
}

void SMIQMainForm::onGenDeleteAction()
{
	QWidget* actWidget = tabWidget->currentPage();
	GenForm* genForm = NULL;
	if (actWidget && actWidget->inherits("GenForm")) {
		genForm = (GenForm*)actWidget;
	}

	if (!genForm)
		return ;

	tabWidget->removePage(actWidget);
	if (!tabWidget->count())
		tabWidget->hide();
}

void SMIQMainForm::onGenEditAction()
{
	if (mScanDlg)
		return;

	GenForm* genForm = CurGenForm();

	if (!genForm)
		return ;

	EditGenDlg* editDlg = new EditGenDlg(0, 0, genForm->generator()->name(), genForm->generator()->addr());

	int oldAddr = genForm->generator()->addr();
	int newAddr;
	int confirmed = QMessageBox::No;
	QString msg;
	while (confirmed == QMessageBox::No) {
		confirmed = QMessageBox::Yes;
		if (editDlg->exec()) {
		    newAddr = editDlg->addrBox->value();
		    if ( oldAddr != newAddr) {
			if (genForm->generator()->isValid()) {
			    if (SMIQGenerator::IsAvailable(newAddr)) {
 				msg.sprintf("Change Address of Generator at GPIB address %d to %d?", oldAddr, newAddr);
				confirmed = QMessageBox::warning(this, "Change Address?", msg, 
				QMessageBox::Yes | QMessageBox::Default, QMessageBox::No);
			    }
			    else {
				msg.sprintf("Can not change address of generator at GPIB address %d to %d.\n", oldAddr, newAddr);
				msg += "Another device is using this address.";
				QMessageBox::warning(this, "Change GPIB Address", msg, QMessageBox::Ok | QMessageBox::Default, 0);
				confirmed = QMessageBox::No;
			    }
			}
			else {
			    confirmed = QMessageBox::Yes;
			}
		    }
		    if (confirmed == QMessageBox::Yes)
			genForm->updateGeneratorData(editDlg->nameEdit->text(), editDlg->addrBox->value());
		}
	}

	delete editDlg;
}

void SMIQMainForm::onGenFindOneAction()
{
	if (mScanDlg)
		return;

	tabWidget->hide();
	DisableGeneratorActions();

	ShowScanDlg();

	// mScanDlg is shown non-modal. 
	// Application event processing will be allowed in the loop, 
	// so mScanDlg can be deleted and become NULL on any iteration
	int i = 0;
	int genNo = 0;
	QString msg;
	QString genName;

	for (i = mStartAddr; mScanDlg && i <= MAX_GPIB_ADDR; i++) {
	    msg.sprintf("Scanning GPIB address %d\n",i);
	    mScanDlg->outputEdit->append(msg);
	    mScanDlg->outputEdit->scrollToBottom();
	    qApp->processEvents();
	    if (mScanDlg)
			mScanDlg->show();
	    qApp->processEvents();

	    if (SMIQGenerator::IsGenerator(i)) {
			msg.sprintf("Found generator at address %2d\n",i);
			mScanDlg->outputEdit->append(msg);
			mScanDlg->outputEdit->scrollToBottom();
		
			AddGenerator(genName.sprintf("Generator %d", i), i);
			genNo++;
			break;
			qApp->processEvents();
			if (mScanDlg)
			    mScanDlg->show();
			qApp->processEvents();
	    }
	}
	
	if (i > MAX_GPIB_ADDR)
		mStartAddr = 0;

	if (mScanDlg) {
	    delete mScanDlg;
	    mScanDlg = NULL;
	    EnableGeneratorActions();
	}

	if ( genNo == 0)
	{
		QMessageBox::warning(0, "Find generators", "No generators found.", 
			QMessageBox::Ok | QMessageBox::Default, 0);
	}

	if (tabWidget->count())
		tabWidget->show();

	SMIQGenerator::InitGPIB();
}

void SMIQMainForm::onGenFindAllAction()
{
	if (mScanDlg)
		return;

	tabWidget->hide();
	DisableGeneratorActions();

	ShowScanDlg();

	// mScanDlg is shown non-modal. 
	// Application event processing will be allowed in the loop, 
	// so mScanDlg can be deleted and become NULL on any iteration
	int i = 0;
	int genNo = 0;
	QString msg;
	QString genName;

	for (i = 0; mScanDlg && i <= MAX_GPIB_ADDR; i++) {
	    msg.sprintf("Scanning GPIB Address %d\n",i);
	    mScanDlg->outputEdit->append(msg);
	    mScanDlg->outputEdit->scrollToBottom();
	    qApp->processEvents();
	    if (mScanDlg)
		mScanDlg->show();
	    qApp->processEvents();

	    if (SMIQGenerator::IsGenerator(i)) {
			msg.sprintf("Found Generator at Address %2d\n",i);
			AddGenerator(genName.sprintf("Generator %d", i), i);
			genNo++;
			qApp->processEvents();
			if (mScanDlg)
			    mScanDlg->show();
			qApp->processEvents();
	    }
	}

	if (mScanDlg) {
	    delete mScanDlg;
	    mScanDlg = NULL;
	    EnableGeneratorActions();
	}

	if ( genNo == 0)
	{
		QMessageBox::warning(0, "Find generators", "No generators found.", 
			QMessageBox::Ok | QMessageBox::Default, 0);
	}

	if (tabWidget->count())
		tabWidget->show();

	SMIQGenerator::InitGPIB();
}

void SMIQMainForm::onStopScanBtnClick()
{
	delete mScanDlg;
	mScanDlg = NULL;
	EnableGeneratorActions();
}

void SMIQMainForm::DisableGeneratorActions()
{
    genAddAction->setEnabled(FALSE);
    genEditAction->setEnabled(FALSE);
    genFindOneAction->setEnabled(FALSE);
    genFindAllAction->setEnabled(FALSE);
	mTimer->stop();
}

void SMIQMainForm::EnableGeneratorActions()
{
    genAddAction->setEnabled(TRUE);
    genEditAction->setEnabled(TRUE);
    genFindOneAction->setEnabled(TRUE);
    genFindAllAction->setEnabled(TRUE);
	if (refreshOnBox->isOn())
		mTimer->start(mTimerInterval);
}

void SMIQMainForm::onRefreshRateAction()
{
	RefreshRateDialog* dlg = new RefreshRateDialog;

	dlg->refreshRateBox->setValue(mTimerInterval);
	if (dlg->exec()) 
		setRefreshRate(dlg->refreshRateBox->value());

	delete dlg;
}

void SMIQMainForm::setRefreshRate(int rate)
{
	mTimerInterval = rate;
}

void SMIQMainForm::onRefreshNowClick()
{
	GenForm* gf = CurGenForm();
	if (gf)
		gf->generator()->updateStatus();
}

void SMIQMainForm::onRefreshBoxClick(int state)
{
	if (QButton::On == state)
		mTimer->start(mTimerInterval);

	if (QButton::Off == state)
		mTimer->stop();

}

void SMIQMainForm::currentGenChanged(QWidget* w)
{
	if (w && w->inherits("GenForm")) 
		((GenForm*)w)->generator()->updateStatus();

}

void SMIQMainForm::WriteConfigFile()
{
	QString fn;
	fn.sprintf("%s.SMIQ", GetConfigDir());

	QFile cfgFile(fn);
	cfgFile.open(IO_WriteOnly);

	QTextStream cfgStream(&cfgFile);
	QWidget* w;
	SMIQGenerator* g;

	for (int i = 0; i < tabWidget->count(); ++i) {
		w = tabWidget->page(i);
		if (w->inherits("GenForm")) {
			g = ((GenForm*)w)->generator();
			cfgStream << g->name() << "=" << g->addr() << endl;
		}
	}		
	cfgFile.close();
}


void SMIQMainForm::ReadConfigFile()
{
	QString fn;
	fn.sprintf("%s.SMIQ", GetConfigDir());

	if (!QFile::exists(fn))
		return;

	QFile cfgFile(fn);
	cfgFile.open(IO_ReadOnly);

	if (!cfgFile.size())
		return;

	QTextStream cfgStream(&cfgFile);
	QString line;
	QString genName;
	QString genNoStr;
	int genNo;
	bool ok;
	int eqPos;

	while (!cfgStream.atEnd()) {
		line = cfgStream.readLine();
		eqPos = line.find('=');
		if (eqPos > -1) {
			genName = line.left(eqPos);
			genNoStr = line.right(line.length() - eqPos - 1);
			genNo = genNoStr.toInt(&ok);
			if (!genName.isEmpty() && ok)
				AddGenerator(genName, genNo);
		}
	}
	cfgFile.close();
}

void SMIQMainForm::CleanupFiles()
{
	for (QStringList::Iterator it = mTmpFiles.begin(); it != mTmpFiles.end(); ++it )
		QFile::remove(*it);
}

void SMIQMainForm::RegisterTmpFile(const QString& name)
{
	if (mTmpFiles.find(name) == mTmpFiles.end())
		mTmpFiles.append(name);
}
