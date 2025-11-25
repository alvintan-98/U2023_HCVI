#include <QtGui>
#include "QAFPushButton.h"


QAFPushButton::
QAFPushButton(QWidget *parent) :
           QPushButton(parent),
           m_strName(tr(""))
{

    CreateWidgets();
}

QAFPushButton::
QAFPushButton(const  QString &a_strName, QWidget *parent, bool a_bCheckable ) : 
    QPushButton(parent),
    m_strName(a_strName)
{

    setCheckable(a_bCheckable);
    CreateWidgets();
}
void QAFPushButton::
CreateWidgets()
{
    setText(m_strName);
    
    setMaximumWidth(85);
    setMinimumWidth(0);
    setDefault(true);
    setEnabled(false);
}

