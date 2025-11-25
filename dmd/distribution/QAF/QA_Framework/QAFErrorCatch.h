#ifndef _ERROR_CATCH_
#define _ERROR_CATCH_

#include <QMainWindow>
#include <iostream> 
#include "QAFMainWindow.h"

class QAFErrorCatch
{
public:

    QAFErrorCatch();
    explicit QAFErrorCatch(int a_iSig);
    ~QAFErrorCatch();
    
    void ShowErroMessage(int a_iSigNum);


private:
   
  int m_iSignalNum;
 
 };

#endif // _ERROR_CATCH_

