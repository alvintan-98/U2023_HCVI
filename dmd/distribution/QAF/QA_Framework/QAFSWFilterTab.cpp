#include <fstream>
#include <QtGui>
#include "QAFSWFilterTab.h"

QAFSWFilterTab::
QAFSWFilterTab(QWidget *parent, QAFMainWindow *a_ptr) : QWidget(parent)
{
  
    m_ptrMainWindow = a_ptr;
    CreateWidgets();
    
}
void QAFSWFilterTab::
CreateWidgets()
{
    
    m_ptrSWFilter = new QComboBox();
    m_ptrSWFilter->setFixedWidth(65);
    m_ptrSWFilter->addItem(tr("x.x.x"));
    m_ptrSWFilter->addItem(tr("1.3.0"));
    m_ptrSWFilter->addItem(tr("1.3.1"));
    m_ptrSWFilter->addItem(tr("1.3.2"));
    m_ptrSWFilter->addItem(tr("1.4.0"));
    m_ptrSWFilter->addItem(tr("1.4.1"));
    m_ptrSWFilter->addItem(tr("1.5.0"));
    m_ptrSWFilter->addItem(tr("1.5.1"));
    m_ptrSWFilter->addItem(tr("1.5.2"));
    m_ptrSWFilter->addItem(tr("1.5.3"));
    m_ptrSWFilter->addItem(tr("2.0.0"));
    m_ptrSWFilter->addItem(tr("2.1.0"));
    m_ptrSWFilter->setToolTip(tr("Select SW Version being tested ex:1.5.2"));
    
    
    QHBoxLayout* sw_filter_layout = new QHBoxLayout;
    sw_filter_layout->addWidget(m_ptrSWFilter);
    sw_filter_layout->addStretch();
    
    setLayout(sw_filter_layout);
}
