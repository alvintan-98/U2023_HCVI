#include <fstream>
#include <QtGui>
#include <stdlib.h> 
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <unistd.h>
#include <signal.h>
#include <grp.h> 
#include "QAFCommandLine.h"

SandboxProcess::SandboxProcess(QObject * parent) : QProcess( parent )
{
    setupChildProcess();
} 
                                                
 void SandboxProcess::setupChildProcess()
 {
     // Drop all privileges in the child process, and enter
     // a chroot jail.
#if defined Q_OS_UNIX
     ::setgroups(0, 0);
     ::chroot("/etc/safe");
     ::chdir("./");
     ::setgid(/*safeGid*/500);
     ::setuid(/*safeUid*/500);
     ::umask(0);
#endif
 }
 
QAFCommandLine::QAFCommandLine( QAFTextEdit *a_ptrEdit )
                                                        : m_strCmdLine(""),
                                                          m_strAppend(""),
                                                          m_strHomeDir(getenv( "HOME" )),
                                                          m_ptrTextEdit(a_ptrEdit)
                                                          
{
    setHostID();
    process = new SandboxProcess( m_ptrTextEdit );
    
}

QAFCommandLine::~QAFCommandLine()
{
    delete  process; 
}

int QAFCommandLine::CdCommand(std::string a_str)
{
//     std::cout << a_str.c_str() << std::endl;
    if (2 == a_str.size())
        return chdir(m_strHomeDir.c_str());
        
    return chdir(a_str.substr(3, a_str.size()).c_str());
}
int QAFCommandLine::QAFSystemCall( const std::string &a_strCommand )
{
    if( a_strCommand.empty() ) return 0;
    static std::string BEG_TCSH( "/bin/tcsh -c \"" );
    static std::string END_TCSH( "\"" );
    std::string comm( BEG_TCSH + a_strCommand + END_TCSH );
    return system( comm.c_str() );
}

int QAFCommandLine::ShellCommandBetter(std::string a_strCommand)
{
    int iStatus = 0;
    static std::string BEG_TCSH1( "/bin/tcsh -c \"" );
    static std::string END_TCSH1( "\"" );

    std::string strCmd(BEG_TCSH1 + a_strCommand + END_TCSH1);
   
          process->start( "/bin/sh", QStringList() << "-c" << strCmd.c_str() << (char *)0 );
          process->closeWriteChannel();
         if( !process->waitForFinished() ){
            m_strAppend = "process failed: " +  process->errorString().toStdString();   // ERROR
            qDebug() << "process failed: " << process->errorString();
            iStatus = 1;
        }
        else{
            QString readAll = process->readAll();
            m_strAppend = readAll.toStdString();
        }
        
    return iStatus;        
}

int QAFCommandLine::ShellCommand(std::string a_str, QStringList a_Arg, bool a_bIsIndex)
{
 int iStatus = 0;
       
        if (!a_bIsIndex)
           process->start(a_str.c_str());
        else
          process->start(a_str.c_str(), a_Arg);

          process->closeWriteChannel();
        
        if( !process->waitForFinished() ){
            m_strAppend = "process failed: " +  process->errorString().toStdString();   // ERROR
            qDebug() << "process failed: " << process->errorString();
            iStatus = 1;
        }
        else{
            QString readAll = process->readAll();
            m_strAppend = readAll.toStdString();
        }
        
    return iStatus;        
}

int QAFCommandLine::AliasCommand(std::string a_str)   //  TODO function whish is going to read and do command from alias.txt file 
{
 a_str = "";
 int iStatus = 0;
//     
//     std::ifstream aliasFile("/u/amartiro/alias.txt");
// 
//     if ( aliasFile) {
//         while ( !aliasFile.eof() || (line != a_str.c_str()) ) {
//             aliasFile >> line ;
//        }
//     }
//     else {
//         std::cout << "Can't open log file !!!" << std::endl;
//         iStatus = 1; // Error
//     }
  
    return iStatus;
}

int QAFCommandLine::SetCommandLine(const std::string &a_strCmd)
{
  int iStatus = 0;
  m_strCmdLine = a_strCmd;
    
  m_strCmdLine.erase(0, m_strHostName.size());
  
     if (!m_strCmdLine.empty())
        return 1;
  
    if ( m_strCmdLine.substr(0, 2) == "cd"  ){
       CdCommand(m_strCmdLine);
       iStatus = 1;
    }
    else{
        if ( m_strCmdLine.substr(0, m_strCmdLine.find_first_of(' ')) == "ll"  ){
            m_strCmdLine = "ls -l --color=tty" + m_strCmdLine.substr(2, m_strCmdLine.size());
        }
        else if ( m_strCmdLine.substr(0, m_strCmdLine.find_first_of(' ')) == "l."  ){
            m_strCmdLine = "ls -d .* --color=tty" + m_strCmdLine.substr(2, m_strCmdLine.size());
            iStatus = 0;
        }
        else if ( m_strCmdLine.substr(0, m_strCmdLine.find_first_of(' ')) == "ct" ){                                 // TODO this part doesn't work yet
            std::cout << "cleartool " << m_strCmdLine.c_str() << std::endl;
        }
        else if ( m_strCmdLine == "views"  ){
            m_strCmdLine = "cleartool lsview | grep `whoami`";
        }
/*        else if ( m_strCmdLine.substr(0, m_strCmdLine.find_first_of(' ')) ==  "target" ){
            
            kk =0;
            std::string strCMD = m_strCmdLine.substr(0, m_strCmdLine.find_first_of(' '));
            std::string strTargetName = m_strCmdLine.substr(strCMD.size(), m_strCmdLine.size());
            setenv("OLD_NAME", getenv("TARGET_NAME"), 1);
            setenv("TARGET_NAME", strTargetName.c_str(), 1);
            setenv("NEW_NAME", getenv("TARGET_NAME"), 1);
            ShellCommand("/bin/sh", QStringList() << "-c" << "source" <<  "/u/build/source/ccase_env_variables.source.linux" <<(char *)0, true);

            //ShellCommand("/u/build/source/ccase_env_variables.source.linux");
            //m_strCmdLine = "source /u/build/source/ccase_env_variables.source.linux";
        }
        else if ( m_strCmdLine.substr(0, m_strCmdLine.find_first_of(' ')) == "tester" ){
           
            std::string strCMD = m_strCmdLine.substr(0, m_strCmdLine.find_first_of(' '));
            std::string strTesterName = m_strCmdLine.substr(strCMD.size(), m_strCmdLine.size());
            setenv("OLD_NAME", getenv("TESTER"), 1);
            setenv("TESTER", strTesterName.c_str(), 1);
            setenv("NEW_NAME", getenv("TESTER"), 1);
            //m_strCmdLine = "source ~build/source/ccase_env_variables.source.linux";
            m_strCmdLine = "source /u/build/source/ccase_env_variables.source.linux";
        }*/
        
        ShellCommand("/bin/sh", QStringList() << "-c" << m_strCmdLine.c_str() <<(char *)0, true);
        iStatus = 0;
        
    }
    
   return iStatus;
}

int QAFCommandLine::Example(const char *cmd)
{
    int stat = 0;
    pid_t pid;
    struct sigaction sa, savintr, savequit;
    sigset_t saveblock;
    if (cmd == NULL)
        return(1);
    sa.sa_handler = SIG_IGN;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigemptyset(&savintr.sa_mask);
    sigemptyset(&savequit.sa_mask);
    sigaction(SIGINT, &sa, &savintr);
    sigaction(SIGQUIT, &sa, &savequit);
    sigaddset(&sa.sa_mask, SIGCHLD);
    sigprocmask(SIG_BLOCK, &sa.sa_mask, &saveblock);
    if ((pid = fork()) == 0) {
        sigaction(SIGINT, &savintr, (struct sigaction *)0);
        sigaction(SIGQUIT, &savequit, (struct sigaction *)0);
        sigprocmask(SIG_SETMASK, &saveblock, (sigset_t *)0);
        //execl("/bin/sh", "sh", "-c", cmd, (char *)0);
        process->start("/bin/sh", QStringList() << "-c" << cmd /*<< (char*)0*/ );
        QString readAll = process->readAll();
        m_strAppend = readAll.toStdString();
  
        _exit(127);
    }
    if (pid == -1) {
        stat = -1; /* errno comes from fork() */
       m_strAppend = "process failed: " +  process->errorString().toStdString();   // ERROR
       qDebug() << "process failed: " << process->errorString();
    } 
    else if( !process->waitForFinished() ){
            m_strAppend = "process failed: " +  process->errorString().toStdString();   // ERROR
            qDebug() << "process failed: " << process->errorString();
            stat = 1;
    }
        
    sigaction(SIGINT, &savintr, (struct sigaction *)0);
    sigaction(SIGQUIT, &savequit, (struct sigaction *)0);
    sigprocmask(SIG_SETMASK, &saveblock, (sigset_t *)0);
    
    return(stat);
}

void QAFCommandLine::setHostID()
{
char hostID[HOST_NAME_MAX];
    if ( gethostname( hostID, sizeof(hostID) ) == 0){
        m_strHostName = hostID;
        m_strHostName.append("% ");
    }
    else 
        m_strHostName = "Error : Can't find host ID ";

}

