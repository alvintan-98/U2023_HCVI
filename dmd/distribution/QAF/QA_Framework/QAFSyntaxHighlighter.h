#ifndef _QAF_SYNTAX_HIGHLIGHTER
#define _QAF_SYNTAX_HIGHLIGHTER

#include <iostream>
// #include <QTextEdit>
#include <QSyntaxHighlighter>
#include "QAFTextEdit.h"

class QSyntaxHighlighter;
class QAFTextEdit;

class QAFSyntaxHighlighter :  public QSyntaxHighlighter
{
    Q_OBJECT
public:
    QAFSyntaxHighlighter(QAFTextEdit *parent = 0);
    virtual ~QAFSyntaxHighlighter(); //{;}
    
    virtual void highlightBlock ( const QString &text );

private:
    
};

#endif // _QAF_SYNTAX_HIGHLIGHTER

