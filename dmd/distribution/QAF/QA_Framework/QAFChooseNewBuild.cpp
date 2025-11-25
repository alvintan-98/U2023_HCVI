#include <iostream>
#include <fstream>
#include <QtGui>
#include <dirent.h>
#include "QAFChooseNewBuild.h"
#include "RunTest.h"
#include "QfcFileParser.h"
#include "QAFCommandLine.h"
#include "QAFTextEdit.h"

QAFChooseNewBuild::
QAFChooseNewBuild(QWidget *parent) : 
                                    QDialog(parent),
                                    m_ptrCommand(new QAFCommandLine(0)),
                                    m_ptrBuildVersionPath(""),
                                    m_iErrorStatus(-1)
{
    setWindowTitle(tr("Create New Build"));
    setModal(true);
    setSizeGripEnabled(true);
    
    CreateWidgets();
    CreateEvents();
    
    resize(100,250);
    m_dlgSize = size();
}

QAFChooseNewBuild::~QAFChooseNewBuild()
{
    delete m_ptrCommand;
}

void QAFChooseNewBuild::
CreateWidgets()
{
// Build Versions Combo Box
    m_ptrBuildVersions = new QComboBox();
    m_ptrBuildVersions->setEditable(true);
    m_ptrBuildVersions->setMaxVisibleItems(10);	
    m_ptrBuildVersions->setWindowTitle("BuildVersion");	
   
    m_ptrBuildVersionLabel = new QLabel(tr("Build Version"));
    m_ptrBuildVersionLabel->setBuddy(m_ptrBuildVersions);

    FindFiles( m_ptrBuildVersions, "/opt/ltx/releases/" );
    
 // View list ComboBox
    m_ptrViewList = new QComboBox();
    
    m_ptrViewListLabel = new QLabel(tr("View list"));
    m_ptrViewListLabel->setBuddy(m_ptrViewList);
    
    FillOutViews(m_ptrViewList);
    
//  Stage List Combo Box
//     m_ptrStageList = new QComboBox();
//     m_ptrStageListLabel = new QLabel(tr("Stage"));
//     m_ptrStageListLabel->setBuddy(m_ptrStageList);
// 
//     m_ptrStageList->addItem(tr("1"));
//     m_ptrStageList->addItem(tr("3"));

// Create Buttons
    
    m_ptrCreateButton = new QAFPushButton(tr("Create"));
    m_ptrCreateButton->setEnabled(true);
//     m_ptrCreateButton->setDefault(true);
     
    m_ptrCancelButton = new QAFPushButton(tr("Cancel"));
    m_ptrCancelButton->setEnabled(true);
    m_ptrCancelButton->setDefault(false);
    
    m_ptrCheckStatus = new QAFPushButton(tr("Show Status"), 0,true);
    m_ptrCheckStatus->setEnabled(true);
    
    
// Create EditBox

    m_ptrEditBuildStatus = new QAFTextEdit();
    m_ptrEditBuildStatus->setReadOnly(true);
//     m_ptrEditBuildStatus->setAlignment(Qt::AlignRight);
    m_ptrEditBuildStatus->hide();
    
//     Creating Layouts
    QHBoxLayout *b_layout = new QHBoxLayout();
    b_layout->addWidget(m_ptrBuildVersionLabel);
    b_layout->addStretch();
    b_layout->addWidget(m_ptrBuildVersions);
    b_layout->addWidget(m_ptrCheckStatus);
    
    QHBoxLayout *v_layout = new QHBoxLayout();
    v_layout->addWidget(m_ptrViewListLabel);
    v_layout->addStretch();
    v_layout->addWidget(m_ptrViewList);
    
/*    QHBoxLayout *s_layout = new QHBoxLayout();
//     s_layout->addWidget(m_ptrStageListLabel);
    s_layout->addStretch();
    s_layout->addWidget(m_ptrStageList);*/
    
    QHBoxLayout *buttons_layout = new QHBoxLayout();
    buttons_layout->addStretch();
    buttons_layout->addWidget(m_ptrCreateButton);
    buttons_layout->addWidget(m_ptrCancelButton);
    buttons_layout->addStretch();
    
   
    QVBoxLayout *top_layout = new QVBoxLayout();
    top_layout->addLayout(b_layout);
    top_layout->addLayout(v_layout);
    //top_layout->addLayout(s_layout);
    top_layout->addLayout(buttons_layout);
    top_layout->addWidget(m_ptrEditBuildStatus);
    
    setLayout(top_layout);
    
}
void QAFChooseNewBuild::
CreateEvents()
{
    connect (m_ptrCancelButton, SIGNAL(clicked()), this, SLOT(OnCancelButtonClicked()));
    connect (m_ptrCreateButton, SIGNAL(clicked()), this, SLOT(OnCreateButtonClicked()));
    connect (m_ptrCheckStatus, SIGNAL(clicked()), this, SLOT(OnCheckStatusButtonClicked()));
    connect (m_ptrBuildVersions, SIGNAL(currentIndexChanged(int)), this, SLOT(OnBuildVersionsCurrentIndexChanged()));    //
    connect (m_ptrViewList, SIGNAL(currentIndexChanged(int)), this, SLOT(OnViewListCurrentIndexChanged()));
//     connect (m_ptrStageList, SIGNAL(currentIndexChanged(int)), this, SLOT(OnStageListCurrentIndexChanged()));
}

template< class T >
void QAFChooseNewBuild::FindFiles(T *a_ptrObject, const char *a_cDirName)
{
    DIR *dir = opendir(a_cDirName);
    
    if ( dir ){
        
        struct dirent *env;
        while ( (env = readdir(dir)) != NULL )
        {
//             std::cout << env->d_name << std::endl;
            a_ptrObject->addItem(env->d_name);
        }
    }
    else{
        std::cout << "Error opening directory " << dir << std::endl;
    }
    
    (void) closedir(dir);
}

template< class T >
void QAFChooseNewBuild::FillOutViews(T *a_ptrObject)
{
    m_ptrCommand->ShellCommand("/bin/sh", QStringList() << "-c" << "cleartool lsview | grep `whoami` | awk \'{ if ( $1 == \"*\") {print  $2;}else {print $1;}}\' " <<(char *)0, true);
    
    char cViews[LINE_MAX];
    strcpy(cViews, m_ptrCommand->GetAppendString().c_str());
    char *token = strtok(cViews, "\n");
    while ( token != NULL )
    {
        a_ptrObject->addItem(token);
        token = strtok(NULL, "\n");
    }

}

void QAFChooseNewBuild::
OnCancelButtonClicked()
{
    reject();
}

void QAFChooseNewBuild::
OnCreateButtonClicked()
{
       m_iErrorStatus = ChooseBuild();
        accept();
}

int QAFChooseNewBuild::ChooseBuild() const
{
   int iStatus = m_ptrCommand->QAFSystemCall( "set_os " + m_ptrBuildVersions->currentText().toStdString() );
//    std::cout << "OK.   " << m_iErrorStatus << "\t" << m_ptrBuildVersions->currentText().toStdString() << "\t\t" << iStatus << std::endl; 
    if ( iStatus == 0 )
    {
        setenv("OLD_NAME", getenv("TARGET_NAME"), 1);
        setenv("TARGET_NAME", m_ptrBuildVersions->currentText().toStdString().c_str(), 1);
        setenv("NEW_NAME", getenv("TARGET_NAME"), 1);
        std::string cmd = "source ~build/source/ccase_env_variables.source.linux";
        iStatus = m_ptrCommand->QAFSystemCall( cmd );
     }
    else{
      QMessageBox msgBoxError;
      std::string errMessage = "Unable to find release /opt/ltx/releases/" + m_ptrBuildVersions->currentText().toStdString();
      msgBoxError.setIcon(QMessageBox::Critical);
      msgBoxError.setText( errMessage.c_str() );
      msgBoxError.exec();
    }
    
    return iStatus;
}

// void *SetView(void *arg)    //  
// {
//     QAFCommandLine *ptr = new QAFCommandLine(0);
//     
//     delete ptr;
//  return 0;
// }

void QAFChooseNewBuild::
OnViewListCurrentIndexChanged()
{
// ----------------------------------------------  TODO ----------------------------------------
//     int result;
//     pthread_t thread1;
//     result = pthread_create(&thread1, NULL, &SetView, this );
//          
//         if (result != 0) {
//         std::cout << "Creating the first thread" << std::endl;
//         return;
//     }
// ----------------------------------------------------------------------------------------------
}

// void QAFChooseNewBuild::
// OnStageListCurrentIndexChanged()     // TODO esi kisata
// {
// 
// }

void QAFChooseNewBuild::
OnBuildVersionsCurrentIndexChanged()
{
    m_iErrorStatus = ChooseBuild();
    if (!m_ptrEditBuildStatus->isHidden())
        AppendTextEdit(m_iErrorStatus);
}

void QAFChooseNewBuild::
AppendTextEdit(int a_iStatus)
{
    m_ptrEditBuildStatus->clear();
    m_ptrCommand->ShellCommandBetter("status" /*-art*/);

    QTextCursor cursor(m_ptrEditBuildStatus->textCursor());
    cursor.movePosition(QTextCursor::Start);
    
    QTextBlockFormat blockFormat = cursor.blockFormat();

    if (!a_iStatus){
        blockFormat.setAlignment(Qt::AlignRight);
        blockFormat.setRightMargin(100);
        cursor.setBlockFormat(blockFormat);
        QTextCharFormat textCharFormat;
        textCharFormat.setFont(QFont("Times", 10, QFont::Bold));
        cursor.insertText(m_ptrCommand->GetAppendString().c_str(), textCharFormat);
        //m_ptrEditBuildStatus->append(m_ptrCommand->GetAppendString().c_str());
        m_ptrEditBuildStatus->setAlignment(Qt::AlignRight);
        m_ptrEditBuildStatus->setTabStopWidth(10);
        cursor.movePosition(QTextCursor::Start);
        cursor.insertBlock();
        
    }
    else{
        //cursor.setBlockFormat(blockFormat);
        std::string strErr =  "Unable to find release /opt/ltx/releases/" + m_ptrBuildVersions->currentText().toStdString();
        cursor.insertText(strErr.c_str());
//         m_ptrEditBuildStatus->append(strErr.c_str());
        cursor.insertBlock();
    }

}

void QAFChooseNewBuild::
OnCheckStatusButtonClicked()
{
    if (m_ptrCheckStatus->isChecked()) {
        m_ptrEditBuildStatus->show();
        m_ptrCheckStatus->setText(tr("Hide Status"));
        resize(500, 600);
        m_iErrorStatus = ChooseBuild();
        AppendTextEdit(m_iErrorStatus);
    }
    else {
        m_ptrEditBuildStatus->hide();
        m_ptrEditBuildStatus->clear();
        m_ptrCheckStatus->setText(tr("Show Status"));
        resize(m_dlgSize);
    }

}

std::string QAFChooseNewBuild::
GetBuildVersion() const 
{
  std::string strBuldVersion = "";
    if ( m_iErrorStatus == 0 ){
           strBuldVersion = getenv("TARGET_NAME");  
    }
    else{
        strBuldVersion = "";    
    }
    
    
  return strBuldVersion;   //m_ptrBuildVersions->currentText().toStdString();
}

std::string QAFChooseNewBuild::
GetViewName() const 
{
    return m_ptrViewList->currentText().toStdString();
}

// std::string QAFChooseNewBuild::
// GetStageName() const 
// {
//     return m_ptrStageList->currentText().toStdString();
// }

std::string QAFChooseNewBuild::
GetBuildVersionPath() const
{
    m_ptrBuildVersionPath = "/opt/ltx/releases/" + GetBuildVersion() + "/working/i686_linux_2.6.9/Stage3.TRIL.FX1/trillium/";
    return m_ptrBuildVersionPath;
}



