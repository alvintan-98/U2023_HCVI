#include <QtGui>
#include "QAFTextEdit.h"
#include "QAFCommandLine.h"
#include "qtermwidget.h"

class QTermWidget;

QAFTextEdit::
QAFTextEdit(QWidget *parent, QAFMainWindow *a_ptr) :
           QTextEdit(parent),
           m_ptrCmd(new QAFCommandLine(this)),
           m_bIsUpdate(false)
{
    
    m_ptrMainWindow = a_ptr;
    CreateWidgets();
    //append(m_ptrCmd->GetHostName().c_str());
    setCurrentFont(QFont("Times", 10, QFont::Bold));
    setLineWrapMode(QTextEdit::NoWrap);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    
    m_ptrHighlighter = new QAFSyntaxHighlighter(this);
    //setCentral
}

void QAFTextEdit::
keyPressEvent(QKeyEvent* k)
{  
    if ( k->key() == Qt::Key_Enter or k->key() == Qt::Key_Return ) {
        
        QTextCursor lCursor = textCursor();
        lCursor.movePosition(QTextCursor::PreviousCharacter, QTextCursor::MoveAnchor, 0);
        lCursor.movePosition(QTextCursor::StartOfLine, QTextCursor::KeepAnchor, 0);

        QString line = lCursor.selectedText();
        
        if ( !m_ptrCmd->SetCommandLine(line.toStdString()) )
        {
           append(m_ptrCmd->GetAppendString().c_str());
        }
        
        append(m_ptrCmd->GetHostName().c_str());
      }
     else{
         QTextEdit::keyPressEvent(k);
     }

}

 void QAFTextEdit::
 contextMenuEvent(QContextMenuEvent *event)
 {
    if (m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetHoldButton()->isEnabled())
    {
        QMenu *menu = createStandardContextMenu();
        QAction *ptrHoldAction = new QAction(this);
//         ptrHoldAction->setText(tr("Turn update on"));
        
        if (m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetHoldButton()->isChecked())
        {
            ptrHoldAction->setText(tr("Turn update on"));
            m_bIsUpdate = true;
        }
        else
        {
            ptrHoldAction->setText(tr("Turn update off"));
            m_bIsUpdate = false;
        }
    
        ptrHoldAction->setToolTip(tr("Hold log tab updating"));
        menu->addAction(ptrHoldAction);
        //...
        connect(ptrHoldAction, SIGNAL(triggered()), this, SLOT(OnHoldActionTriggered()));         // Hold
        
        menu->exec(event->globalPos());
        
        delete ptrHoldAction;
        delete menu;
    } 
   
}

void QAFTextEdit::
OnHoldActionTriggered()
{
    if(!m_bIsUpdate)
    {
       killTimer(m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetTimer().timerId());
       m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->
       SetButtonTextState(m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetHoldButton(), "Turn update on", true);
       //m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetHoldButton()
    }
    else
    {
        m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->StartTimer(1000);
        m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->
        SetButtonTextState(m_ptrMainWindow->GetQAFFilterTabs()->GetRunTestTab()->GetHoldButton(), "Turn update off", false);

    }

}

QAFTextEdit::~QAFTextEdit()
{
    delete m_ptrCmd;  
}

void QAFTextEdit::
CreateWidgets()
{
}

