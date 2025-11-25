#include <QtGui>
#include <qregexp.h>
#include <qapplication.h>
#include <qtoolbar.h>
#include <qtoolbutton.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qstatusbar.h>
#include <qprinter.h>
#include <qpicture.h>
#include <qpainter.h>
#include <qfiledialog.h>
#include <qsvggenerator.h>
#include <qprintdialog.h>
#include <qfileinfo.h>

#include "NhcMainWindow.h"

int main (int argc, char **argv)
{
    QApplication a(argc, argv);

    MainWin w;
    w.resize(540,400);
    w.show();

    int rv = a.exec();
    return rv;
}
