/****************************************************************************
** ui.h extension file, included from the uic-generated form implementation.
**
** If you wish to add, delete or rename functions or slots use
** Qt Designer which will update this file, preserving your code. Create an
** init() function in place of a constructor, and a destroy() function in
** place of a destructor.
*****************************************************************************/
#include "ppfxform.h"

#include <qstatusbar.h> 
#include <qtabbar.h> 
#include <qtextedit.h> 
#include <qprogressbar.h> 
#include <qlabel.h> 
#include <qframe.h> 
#include <qfile.h> 
#include <qdatetime.h> 
#include <qlayout.h> 

QLabel * statusLabel;
QProgressBar *progressBar;

void MainForm::init()
{
	this->setCaption("Fx1 Peek Poke (Feb 16, 2005)");
	QWidget *w = 0;
	QStatusBar *sBar;

	sBar = statusBar();
	statusLabel = new QLabel("Status",sBar, "status");
	statusLabel->setFrameShape(QFrame::Panel);
	statusLabel->setFrameShadow(QFrame::Raised);

	progressBar = new QProgressBar(sBar, "progress");
	sBar->addWidget(statusLabel, 7);	
	sBar->addWidget(progressBar, 3);

	w = tabWidget->currentPage();
	while ( (w = tabWidget->currentPage()) != NULL) {
		tabWidget->removePage(w);
		delete w;
	}

	w = new ppfxForm(tabWidget,"FXPP");
	w->setPalette(tabWidget->palette());
    tabWidget->addTab(w, "FX1 PeekPoke");

//// Text Editor Tab ////
	w = new QWidget();
	QGridLayout *editLayout = new QGridLayout(w); 
	QTextEdit *textEdit = new QTextEdit(w, "Edit");
	editLayout->addWidget(textEdit,0,0);
	
    QFile file( "test.seq" ); // Read the text from a file
    if ( file.open( IO_ReadOnly ) ) {
        QTextStream stream( &file );
        textEdit->setText( stream.read() );
    }

//// Exit Tab ////
	w = new QWidget();
	tabWidget->addTab(w, "  Exit  ");


}

void MainForm::destroy()
{
	QWidget *w = 0;
	delete statusLabel;
	delete progressBar;
	while ( (w = tabWidget->currentPage()) != NULL) {
		tabWidget->removePage(w);
		delete w;
	}
}

void MainForm::tabWidget_selected( const QString & txt)
{
	if (txt == "  Exit  ") {
		close();
	}
}
