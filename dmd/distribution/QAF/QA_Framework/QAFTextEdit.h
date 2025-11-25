#ifndef _QAF_TEXTEDIT_
#define _QAF_TEXTEDIT_
#include <iostream>
#include <QTextEdit>
#include "QAFMainWindow.h"
#include "QAFSyntaxHighlighter.h"
// #include "QAFCommandLine.h"

class QAFMainWindow;
class QTextEdit;
class QString;
class QAFCommandLine;
class QAFSyntaxHighlighter;

class QAFTextEdit :  public QTextEdit
{
    Q_OBJECT
public:
    QAFTextEdit(QWidget *parent = 0, QAFMainWindow *a_ptr = 0);
    virtual ~QAFTextEdit(); //{;}
 
private slots:
    /*virtual*/ void OnHoldActionTriggered();

protected:
    virtual void keyPressEvent(QKeyEvent*);
    virtual void contextMenuEvent(QContextMenuEvent*);
    
private:
    void CreateWidgets();
    
    QAFMainWindow *m_ptrMainWindow;
    QAFCommandLine *m_ptrCmd;
    QAFSyntaxHighlighter *m_ptrHighlighter;
    bool m_bIsUpdate;
};

#endif // _QAF_TEXTEDIT_

