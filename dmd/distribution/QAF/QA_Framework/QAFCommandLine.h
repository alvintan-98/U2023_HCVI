#ifndef _COMMAND_LINE_
#define _COMMAND_LINE_

#include <QMainWindow>
#include <QProcess>
#include <iostream>
#include <stdlib.h> 
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h> 
#include <signal.h>
#include <grp.h> 
#include "QAFTextEdit.h"

class QObject;
class QProcess;
class QAFTextEdit;

 class SandboxProcess : public QProcess
 {
 
    public:
    SandboxProcess( QObject * parent = 0 );
    ~SandboxProcess() { ; } 
    
      
    protected:
      void setupChildProcess();

 };

class QAFCommandLine : public QObject{

    //Q_OBJECT
    public:
        explicit QAFCommandLine( QAFTextEdit *a_ptrEdit);
        virtual ~QAFCommandLine();  
        
        int SetCommandLine(const std::string &a_strCmd);
        void setHostID();
        
        std::string GetCmdLine()      { return m_strCmdLine; }
        std::string GetHostName()     { return m_strHostName; }
        std::string GetAppendString() { return m_strAppend; }
        int ShellCommand(std::string a_str, QStringList a_Arg = "", bool a_bIsIndex = false);
        int QAFSystemCall( const std::string &a_strCommand );
        int ShellCommandBetter(std::string a_strCommand);
        
    private:    
        std::string m_strCmdLine;
        std::string m_strHostName;
        std::string m_strAppend;
        std::string m_strHomeDir;
        QAFTextEdit *m_ptrTextEdit;
        SandboxProcess *process;
        int CdCommand(std::string a_str);
        int AliasCommand(std::string a_str);
        int Example(const char *cmd);
};


#endif  // _COMMAND_LINE_


