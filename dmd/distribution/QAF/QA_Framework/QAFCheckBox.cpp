#include <QtGui>
#include "QAFCheckBox.h"

QAFCheckBox::
QAFCheckBox(QWidget *parent) :
           QCheckBox(parent),
           m_strName(tr("")),
           m_strToolTip(tr(""))
{
    CreateWidgets();
}

QAFCheckBox::
QAFCheckBox(const  QString &a_strName,const QString &a_strToolTip, QWidget *parent) : 
    QCheckBox(parent),
    m_strName(a_strName),
    m_strToolTip(a_strToolTip)
{

	CreateWidgets();
}
void QAFCheckBox::
CreateWidgets()
{
 	setText(m_strName);
	setCheckable(true);
	setChecked(false);
	setToolTip(m_strToolTip);
}

