#ifndef _QAF_CHECKBOX_
#define _QAF_CHECKBOX_
#include <iostream>
#include <QCheckBox>
#include "QAFMainWindow.h"

class QAFMainWindow;
class QCheckBox;
class QString;

class QAFCheckBox :  public QCheckBox
{
    Q_OBJECT
public:
    QAFCheckBox(const QString &a_strName = "", const QString &a_strToolTip = "", QWidget *parent = 0);
    QAFCheckBox(QWidget *parent = 0);
    virtual ~QAFCheckBox() {;}

private:
    void CreateWidgets();
    QAFMainWindow *m_ptrMainWindow;
    QString m_strName;
    QString m_strToolTip;
       
};

#endif // _QAF_CHECKBOX_

