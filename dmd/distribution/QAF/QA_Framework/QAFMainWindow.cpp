#include <QtGui>
#include <QMessageBox>
#include "QAFMainWindow.h"

std::string g_strUitTestName = "";
LoadBoard g_mapLoadBoard;

QAFMainWindow::QAFMainWindow(QWidget *parent) :
                                QMainWindow(parent),
                                m_ptrStatusBarLabel(new QLabel(tr("Ready")))
{
    setWindowTitle(tr("Automated QA Framework"));
    setWindowState(Qt::WindowMaximized);
    setToolButtonStyle(Qt::ToolButtonIconOnly);
    setMinimumWidth(240); 
    setGeometry(QDesktopWidget().availableGeometry());
    updateGeometry();
//    m_ptrStatusBarLabel = new QLabel(tr("Ready"));
    m_ptrStatusBar = statusBar();
    
    m_ptrStatusBar->addWidget(m_ptrStatusBarLabel, 1 );
            
    m_ptrGUIOptions = new QfcFileParser; 
    CreateWidgets();
    CreateEvents();
}

QAFMainWindow::~QAFMainWindow()
{
    delete m_ptrGUIOptions;
}

QfcFileParser *QAFMainWindow::GetGUIOptions() const
{
    return m_ptrGUIOptions;
}

void QAFMainWindow::CreateEvents()
{
     
    connect(m_ptrFilePath, SIGNAL(textChanged(const QString& )), this, SLOT(OnFilePathChanged()) );  //  File Path  changed  
    connect(m_ptrBrowseButton, SIGNAL(clicked()), this, SLOT(OnBrowseButtonClicked()) );   // Browse Button Clicked

}
void QAFMainWindow::
closeEvent(QCloseEvent *event)
{
    if (event->isAccepted()) {
        QMessageBox msgBox;
        msgBox.setIcon( QMessageBox::Question );
        msgBox.setText("Are you sure you want to quit?" );
        msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
        msgBox.setDefaultButton(QMessageBox::Yes);
    
        if (QMessageBox::Yes == msgBox.exec()) {
            exit(0); 
        } else {
            event->ignore();
        }
    }
    else {
        //std::cout << "Not Accepted" << std::endl;
    }
}

void QAFMainWindow::
CreateWidgets()
{
    //creating menus, toolbars and TabControl
    m_ptrMenu = new QAFMenu(0, this);
    m_ptrToolBar = new QAFToolBar(0, this);

// creating top widgets	
    m_ptrTestCaseDirLabel = new QLabel(tr("QA Framework Test Cases Directory"));
    m_ptrFilePath = new QLineEdit();
    m_ptrFilePath->setText(QDir::currentPath());	
    m_ptrFilePath->setFocus();

    
    m_ptrTestCaseDirLabel->setBuddy(m_ptrFilePath);
    
    m_ptrBrowseButton = new QAFPushButton(tr("..."));
    m_ptrBrowseButton->setEnabled(true);

// Don't change this priority

//creating table widgets
    m_ptrTabTable = new QAFTabWidget(0, this, 1);
    // m_ptrTable = new QAFTable(0, this);
//creating top tab widgets
    m_ptrTabWidget = new QAFTabWidget(0, this, 0);
    m_ptrTabWidget->setFixedHeight(130);

//creating bottom tab widgets
    m_ptrTabOutput = new QAFTabWidget(0, this, 2);


//creating splitter    
    CreateSplitter();
    
//laying out widgets
    QHBoxLayout* qaf_dir_layout = new QHBoxLayout();
    qaf_dir_layout->addWidget(m_ptrTestCaseDirLabel);
    qaf_dir_layout->addWidget(m_ptrFilePath);
    qaf_dir_layout->addWidget(m_ptrBrowseButton);

    QGridLayout* bottom_layout = new QGridLayout();
    bottom_layout->addWidget(m_ptrTabWidget, 0, 0);
    bottom_layout->addWidget(m_ptrSplitter, 1, 0);
    //bottom_layout->setColumnStretch(1, 1);
    
    QVBoxLayout* main_layout = new QVBoxLayout();
    main_layout->addLayout(qaf_dir_layout);
    main_layout->addLayout(bottom_layout);
    
        
    QWidget* w1 = new QWidget();
    w1->setLayout(main_layout);
    
    setCentralWidget(w1);
}

QAFTable* QAFMainWindow::GetQAFTable() const
{
  return m_ptrTabTable->GetTableTab();
}

void QAFMainWindow::
OnBrowseButtonClicked()
{
    QString qstrTestDirPath = QFileDialog::getExistingDirectory(this, tr("Select Directory"), m_ptrFilePath->text() /*"./"*/);
    if(!qstrTestDirPath.isEmpty())
        m_ptrFilePath->setText(qstrTestDirPath);
}

void QAFMainWindow::
OnFilePathChanged()
{
   ( (QAFTable*)m_ptrTabTable->currentWidget() )->SetTrilliumDir( m_ptrFilePath->text().toStdString() );
}

void QAFMainWindow::
CreateSplitter()
{
// adding splitters

        m_ptrSplitter = new QSplitter(Qt::Vertical);
        assert (0 != m_ptrSplitter);

//widget 1: tables
        QWidget* w1 = new QWidget();
        assert (0 != w1);
        QVBoxLayout* left_layout_1 = new QVBoxLayout();
        //left_layout_1->addWidget(m_ptrTable);
        left_layout_1->addWidget(m_ptrTabTable);
        w1->setLayout(left_layout_1);

//widget 2: output
        QWidget* w2 = new QWidget();
        assert (0 != w2);
        QVBoxLayout* left_layout_2 = new QVBoxLayout();
        left_layout_2->addWidget(m_ptrTabOutput);
        w2->setLayout(left_layout_2);

        m_ptrSplitter->addWidget(w1);
        m_ptrSplitter->addWidget(w2);


}

void QAFMainWindow::SetStatusBarLabelText(const QString &a_str, bool Force)
{
	m_ptrStatusBarLabel->setText(a_str);
	if (Force) {
		QMessageBox *msgBox = new QMessageBox(QMessageBox::Information, "", "", QMessageBox::NoButton);
		QTimer *msgBoxCloseTimer = new QTimer(this);
		msgBoxCloseTimer->setInterval(3);
		msgBoxCloseTimer->setSingleShot(true);
		connect(msgBoxCloseTimer, SIGNAL(timeout()), msgBox, SLOT(reject()));
		msgBoxCloseTimer->start();
		msgBox->setGeometry(3000, 2000, 0, 0);
		msgBox->exec();
	}
}

void QAFMainWindow::
SetCurrentFilePath ( const std::string &a_strFilePath)
{
    m_ptrFilePath->setText(tr(a_strFilePath.c_str()));
}

