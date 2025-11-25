#include <QtGui>
#include "QAFSyntaxHighlighter.h"


QAFSyntaxHighlighter::
QAFSyntaxHighlighter(QAFTextEdit *parent) :
                QSyntaxHighlighter(parent)
{
 
   //setCentral
}

QAFSyntaxHighlighter::~QAFSyntaxHighlighter()
{
   ;
}

void QAFSyntaxHighlighter::
highlightBlock ( const QString &text )
{
//     enum { NormalState = -1, InsideCStyleComment };
    
    int state = previousBlockState();
//     int start = 0;
    //int len = text.length();
    //int pos = 0;
     
     for (int i = 0; i < text.length(); ++i) {
    
        if(text.mid(i, 4) == "FAIL"){
            setFormat(i, text.length() - i, Qt::red);
//             break;
        }
        else if(text.mid(i, 7) == "Success"){
            setFormat(i, text.length() - i, Qt::green);
//             break;
        }
        else if(text.mid(i, 6) == " done "){
            setFormat(i, 6 /*text.length()*/, Qt::blue);
//             break;
        }
        else if(text.mid(i, 6) == " nTst "){
            setFormat(i, 6 /*text.length() - i*/, Qt::darkYellow);
//             break;
        }
        else if(text.mid(i, 6) == " Ptch "){
            setFormat(i, 6 /*text.length() - i*/, Qt::green);
//             break;
        }
        else if(text.mid(i, 6) == " ErrP "){
            setFormat(i, 6 /*text.length() - i*/, Qt::red);
//             break;
        }
        else if(text.mid(i, 6) == " Fail "){
            setFormat(i, 6 /*text.length() - i*/, Qt::red);
            //break;
        }


    }
    
/*    if (state == InsideCStyleComment)
        setFormat(start, text.length() - start, Qt::red);*/
    
    setCurrentBlockState(state);
}



