#include <iostream>
#include <exception>
#include <signal.h>
#include <QApplication>
#include <QLabel>
#include <QWidget>
#include "QAFMainWindow.h"
#include "QAFErrorCatch.h"

class QtGui;
class QApplication;
class QLabel;

   
void SignalHandler(int a_iSigNum)
{
    QAFErrorCatch obError;
    obError.ShowErroMessage(a_iSigNum);
}
    

int main(int argc, char *argv [])
{

    signal(SIGSEGV, &SignalHandler);
    signal(SIGFPE, &SignalHandler);
    
   bool isKill = false;
   for( int ii = 0; ii < argc; ii++ )
   {
      if( strcmp( argv[ii], "-kill" ) == 0 )
      {
         //ii++;
         isKill = true;
      }
    }
    
    QApplication app(argc, argv);  
    QAFMainWindow *label = new QAFMainWindow();
    if( isKill){
        label->GetQAFMenu()->OnKillAllActionTriggered();
        app.quit();
        return 0;
    }
    
    label->show();
 
   return app.exec();
}


