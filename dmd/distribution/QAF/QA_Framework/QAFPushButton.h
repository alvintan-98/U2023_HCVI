#ifndef _QAF_PUSHBUTTON_
#define _QAF_PUSHBUTTON_
#include <iostream>
#include <QPushButton>
#include "QAFMainWindow.h"

class QAFMainWindow;
class QPushButton;
class QString;

class QAFPushButton :  public QPushButton
{
    Q_OBJECT
public:
    QAFPushButton(const QString &a_strName = "", QWidget *parent = 0, bool a_bCheckable = false);
    QAFPushButton(QWidget *parent = 0);
    virtual ~QAFPushButton() {;}

private:
    void CreateWidgets();
    QAFMainWindow *m_ptrMainWindow;
    QString m_strName;
       
};

#endif // _QAF_PUSHBUTTON_

