#include <QtGui>
#include <QMessageBox>
#include "QAFErrorCatch.h"


QAFErrorCatch::QAFErrorCatch()
{
    m_iSignalNum = 0;
}

QAFErrorCatch::QAFErrorCatch(int a_iSig) :
                                        m_iSignalNum(a_iSig)
{
    ;
}



QAFErrorCatch::~QAFErrorCatch()
{
    ;
}

void QAFErrorCatch::
ShowErroMessage(int a_iSigNum)
{
QMessageBox msgBox;
msgBox.setIcon( QMessageBox::Critical );
int ret;

    switch(a_iSigNum)
    {
        case 8:     msgBox.setText("Exception: Dividing to Zero." );
                    ret = msgBox.exec();
                    exit(1);
                
        case 11:    msgBox.setText("The program attempts to access to wrong address." );
                    ret = msgBox.exec();
                    exit(2);
        
        default: std::cout << "Segmentation fault !!!!!!!!" << std::endl;
                 exit(2);
    }

}


