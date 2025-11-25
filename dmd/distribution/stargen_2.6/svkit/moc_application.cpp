/****************************************************************************
** RemoteHostWindow meta object code from reading C++ file 'application.h'
**
** Created: Wed Jul 19 07:50:02 2006
**      by: The Qt MOC ($Id: qt/src/moc/moc.y   2.3.0   edited 2001-02-20 $)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#if !defined(Q_MOC_OUTPUT_REVISION)
#define Q_MOC_OUTPUT_REVISION 9
#elif Q_MOC_OUTPUT_REVISION != 9
#error "Moc format conflict - please regenerate all moc files"
#endif

#include "application.h"
#include <qmetaobject.h>
#include <qapplication.h>



const char *RemoteHostWindow::className() const
{
    return "RemoteHostWindow";
}

QMetaObject *RemoteHostWindow::metaObj = 0;

void RemoteHostWindow::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(QMainWindow::className(), "QMainWindow") != 0 )
	badSuperclassWarning("RemoteHostWindow","QMainWindow");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString RemoteHostWindow::tr(const char* s)
{
    return qApp->translate( "RemoteHostWindow", s, 0 );
}

QString RemoteHostWindow::tr(const char* s, const char * c)
{
    return qApp->translate( "RemoteHostWindow", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* RemoteHostWindow::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) QMainWindow::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    typedef void (RemoteHostWindow::*m1_t0)(int);
    typedef void (QObject::*om1_t0)(int);
    typedef void (RemoteHostWindow::*m1_t1)();
    typedef void (QObject::*om1_t1)();
    m1_t0 v1_0 = &RemoteHostWindow::showAddress;
    om1_t0 ov1_0 = (om1_t0)v1_0;
    m1_t1 v1_1 = &RemoteHostWindow::deleteItem;
    om1_t1 ov1_1 = (om1_t1)v1_1;
    QMetaData *slot_tbl = QMetaObject::new_metadata(2);
    QMetaData::Access *slot_tbl_access = QMetaObject::new_metaaccess(2);
    slot_tbl[0].name = "showAddress(int)";
    slot_tbl[0].ptr = (QMember)ov1_0;
    slot_tbl_access[0] = QMetaData::Public;
    slot_tbl[1].name = "deleteItem()";
    slot_tbl[1].ptr = (QMember)ov1_1;
    slot_tbl_access[1] = QMetaData::Public;
    metaObj = QMetaObject::new_metaobject(
	"RemoteHostWindow", "QMainWindow",
	slot_tbl, 2,
	0, 0,
#ifndef QT_NO_PROPERTIES
	0, 0,
	0, 0,
#endif // QT_NO_PROPERTIES
	0, 0 );
    metaObj->set_slot_access( slot_tbl_access );
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    return metaObj;
}


const char *SvHelpWindow::className() const
{
    return "SvHelpWindow";
}

QMetaObject *SvHelpWindow::metaObj = 0;

void SvHelpWindow::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(QMainWindow::className(), "QMainWindow") != 0 )
	badSuperclassWarning("SvHelpWindow","QMainWindow");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString SvHelpWindow::tr(const char* s)
{
    return qApp->translate( "SvHelpWindow", s, 0 );
}

QString SvHelpWindow::tr(const char* s, const char * c)
{
    return qApp->translate( "SvHelpWindow", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* SvHelpWindow::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) QMainWindow::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    typedef void (SvHelpWindow::*m1_t0)(bool);
    typedef void (QObject::*om1_t0)(bool);
    typedef void (SvHelpWindow::*m1_t1)(bool);
    typedef void (QObject::*om1_t1)(bool);
    typedef void (SvHelpWindow::*m1_t2)();
    typedef void (QObject::*om1_t2)();
    typedef void (SvHelpWindow::*m1_t3)();
    typedef void (QObject::*om1_t3)();
    typedef void (SvHelpWindow::*m1_t4)();
    typedef void (QObject::*om1_t4)();
    typedef void (SvHelpWindow::*m1_t5)();
    typedef void (QObject::*om1_t5)();
    typedef void (SvHelpWindow::*m1_t6)();
    typedef void (QObject::*om1_t6)();
    typedef void (SvHelpWindow::*m1_t7)();
    typedef void (QObject::*om1_t7)();
    typedef void (SvHelpWindow::*m1_t8)();
    typedef void (QObject::*om1_t8)();
    typedef void (SvHelpWindow::*m1_t9)();
    typedef void (QObject::*om1_t9)();
    typedef void (SvHelpWindow::*m1_t10)(const QString&);
    typedef void (QObject::*om1_t10)(const QString&);
    typedef void (SvHelpWindow::*m1_t11)(int);
    typedef void (QObject::*om1_t11)(int);
    typedef void (SvHelpWindow::*m1_t12)(int);
    typedef void (QObject::*om1_t12)(int);
    typedef void (SvHelpWindow::*m1_t13)();
    typedef void (QObject::*om1_t13)();
    m1_t0 v1_0 = &SvHelpWindow::setBackwardAvailable;
    om1_t0 ov1_0 = (om1_t0)v1_0;
    m1_t1 v1_1 = &SvHelpWindow::setForwardAvailable;
    om1_t1 ov1_1 = (om1_t1)v1_1;
    m1_t2 v1_2 = &SvHelpWindow::textChanged;
    om1_t2 ov1_2 = (om1_t2)v1_2;
    m1_t3 v1_3 = &SvHelpWindow::glossary;
    om1_t3 ov1_3 = (om1_t3)v1_3;
    m1_t4 v1_4 = &SvHelpWindow::shortcutKeys;
    om1_t4 ov1_4 = (om1_t4)v1_4;
    m1_t5 v1_5 = &SvHelpWindow::commandLine;
    om1_t5 ov1_5 = (om1_t5)v1_5;
    m1_t6 v1_6 = &SvHelpWindow::aboutQt;
    om1_t6 ov1_6 = (om1_t6)v1_6;
    m1_t7 v1_7 = &SvHelpWindow::openFile;
    om1_t7 ov1_7 = (om1_t7)v1_7;
    m1_t8 v1_8 = &SvHelpWindow::newWindow;
    om1_t8 ov1_8 = (om1_t8)v1_8;
    m1_t9 v1_9 = &SvHelpWindow::print;
    om1_t9 ov1_9 = (om1_t9)v1_9;
    m1_t10 v1_10 = &SvHelpWindow::pathSelected;
    om1_t10 ov1_10 = (om1_t10)v1_10;
    m1_t11 v1_11 = &SvHelpWindow::histChosen;
    om1_t11 ov1_11 = (om1_t11)v1_11;
    m1_t12 v1_12 = &SvHelpWindow::bookmChosen;
    om1_t12 ov1_12 = (om1_t12)v1_12;
    m1_t13 v1_13 = &SvHelpWindow::addBookmark;
    om1_t13 ov1_13 = (om1_t13)v1_13;
    QMetaData *slot_tbl = QMetaObject::new_metadata(14);
    QMetaData::Access *slot_tbl_access = QMetaObject::new_metaaccess(14);
    slot_tbl[0].name = "setBackwardAvailable(bool)";
    slot_tbl[0].ptr = (QMember)ov1_0;
    slot_tbl_access[0] = QMetaData::Private;
    slot_tbl[1].name = "setForwardAvailable(bool)";
    slot_tbl[1].ptr = (QMember)ov1_1;
    slot_tbl_access[1] = QMetaData::Private;
    slot_tbl[2].name = "textChanged()";
    slot_tbl[2].ptr = (QMember)ov1_2;
    slot_tbl_access[2] = QMetaData::Private;
    slot_tbl[3].name = "glossary()";
    slot_tbl[3].ptr = (QMember)ov1_3;
    slot_tbl_access[3] = QMetaData::Private;
    slot_tbl[4].name = "shortcutKeys()";
    slot_tbl[4].ptr = (QMember)ov1_4;
    slot_tbl_access[4] = QMetaData::Private;
    slot_tbl[5].name = "commandLine()";
    slot_tbl[5].ptr = (QMember)ov1_5;
    slot_tbl_access[5] = QMetaData::Private;
    slot_tbl[6].name = "aboutQt()";
    slot_tbl[6].ptr = (QMember)ov1_6;
    slot_tbl_access[6] = QMetaData::Private;
    slot_tbl[7].name = "openFile()";
    slot_tbl[7].ptr = (QMember)ov1_7;
    slot_tbl_access[7] = QMetaData::Private;
    slot_tbl[8].name = "newWindow()";
    slot_tbl[8].ptr = (QMember)ov1_8;
    slot_tbl_access[8] = QMetaData::Private;
    slot_tbl[9].name = "print()";
    slot_tbl[9].ptr = (QMember)ov1_9;
    slot_tbl_access[9] = QMetaData::Private;
    slot_tbl[10].name = "pathSelected(const QString&)";
    slot_tbl[10].ptr = (QMember)ov1_10;
    slot_tbl_access[10] = QMetaData::Private;
    slot_tbl[11].name = "histChosen(int)";
    slot_tbl[11].ptr = (QMember)ov1_11;
    slot_tbl_access[11] = QMetaData::Private;
    slot_tbl[12].name = "bookmChosen(int)";
    slot_tbl[12].ptr = (QMember)ov1_12;
    slot_tbl_access[12] = QMetaData::Private;
    slot_tbl[13].name = "addBookmark()";
    slot_tbl[13].ptr = (QMember)ov1_13;
    slot_tbl_access[13] = QMetaData::Private;
    metaObj = QMetaObject::new_metaobject(
	"SvHelpWindow", "QMainWindow",
	slot_tbl, 14,
	0, 0,
#ifndef QT_NO_PROPERTIES
	0, 0,
	0, 0,
#endif // QT_NO_PROPERTIES
	0, 0 );
    metaObj->set_slot_access( slot_tbl_access );
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    return metaObj;
}


const char *SvUtilWindow::className() const
{
    return "SvUtilWindow";
}

QMetaObject *SvUtilWindow::metaObj = 0;

void SvUtilWindow::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(QMainWindow::className(), "QMainWindow") != 0 )
	badSuperclassWarning("SvUtilWindow","QMainWindow");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString SvUtilWindow::tr(const char* s)
{
    return qApp->translate( "SvUtilWindow", s, 0 );
}

QString SvUtilWindow::tr(const char* s, const char * c)
{
    return qApp->translate( "SvUtilWindow", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* SvUtilWindow::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) QMainWindow::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    typedef void (SvUtilWindow::*m1_t0)();
    typedef void (QObject::*om1_t0)();
    typedef void (SvUtilWindow::*m1_t1)();
    typedef void (QObject::*om1_t1)();
    m1_t0 v1_0 = &SvUtilWindow::about;
    om1_t0 ov1_0 = (om1_t0)v1_0;
    m1_t1 v1_1 = &SvUtilWindow::aboutStarView;
    om1_t1 ov1_1 = (om1_t1)v1_1;
    QMetaData *slot_tbl = QMetaObject::new_metadata(2);
    QMetaData::Access *slot_tbl_access = QMetaObject::new_metaaccess(2);
    slot_tbl[0].name = "about()";
    slot_tbl[0].ptr = (QMember)ov1_0;
    slot_tbl_access[0] = QMetaData::Private;
    slot_tbl[1].name = "aboutStarView()";
    slot_tbl[1].ptr = (QMember)ov1_1;
    slot_tbl_access[1] = QMetaData::Private;
    metaObj = QMetaObject::new_metaobject(
	"SvUtilWindow", "QMainWindow",
	slot_tbl, 2,
	0, 0,
#ifndef QT_NO_PROPERTIES
	0, 0,
	0, 0,
#endif // QT_NO_PROPERTIES
	0, 0 );
    metaObj->set_slot_access( slot_tbl_access );
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    return metaObj;
}


const char *MyTable::className() const
{
    return "MyTable";
}

QMetaObject *MyTable::metaObj = 0;

void MyTable::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(QTable::className(), "QTable") != 0 )
	badSuperclassWarning("MyTable","QTable");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString MyTable::tr(const char* s)
{
    return qApp->translate( "MyTable", s, 0 );
}

QString MyTable::tr(const char* s, const char * c)
{
    return qApp->translate( "MyTable", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* MyTable::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) QTable::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    typedef void (MyTable::*m1_t0)(QMouseEvent*);
    typedef void (QObject::*om1_t0)(QMouseEvent*);
    m1_t0 v1_0 = &MyTable::mousePressEvent;
    om1_t0 ov1_0 = (om1_t0)v1_0;
    QMetaData *slot_tbl = QMetaObject::new_metadata(1);
    QMetaData::Access *slot_tbl_access = QMetaObject::new_metaaccess(1);
    slot_tbl[0].name = "mousePressEvent(QMouseEvent*)";
    slot_tbl[0].ptr = (QMember)ov1_0;
    slot_tbl_access[0] = QMetaData::Public;
    metaObj = QMetaObject::new_metaobject(
	"MyTable", "QTable",
	slot_tbl, 1,
	0, 0,
#ifndef QT_NO_PROPERTIES
	0, 0,
	0, 0,
#endif // QT_NO_PROPERTIES
	0, 0 );
    metaObj->set_slot_access( slot_tbl_access );
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    return metaObj;
}


const char *SvTableWindow::className() const
{
    return "SvTableWindow";
}

QMetaObject *SvTableWindow::metaObj = 0;

void SvTableWindow::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(QMainWindow::className(), "QMainWindow") != 0 )
	badSuperclassWarning("SvTableWindow","QMainWindow");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString SvTableWindow::tr(const char* s)
{
    return qApp->translate( "SvTableWindow", s, 0 );
}

QString SvTableWindow::tr(const char* s, const char * c)
{
    return qApp->translate( "SvTableWindow", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* SvTableWindow::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) QMainWindow::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    typedef void (SvTableWindow::*m1_t0)();
    typedef void (QObject::*om1_t0)();
    typedef void (SvTableWindow::*m1_t1)();
    typedef void (QObject::*om1_t1)();
    typedef void (SvTableWindow::*m1_t2)();
    typedef void (QObject::*om1_t2)();
    typedef void (SvTableWindow::*m1_t3)(int);
    typedef void (QObject::*om1_t3)(int);
    typedef void (SvTableWindow::*m1_t4)(QCloseEvent*);
    typedef void (QObject::*om1_t4)(QCloseEvent*);
    m1_t0 v1_0 = &SvTableWindow::quitWindow;
    om1_t0 ov1_0 = (om1_t0)v1_0;
    m1_t1 v1_1 = &SvTableWindow::closeWindow;
    om1_t1 ov1_1 = (om1_t1)v1_1;
    m1_t2 v1_2 = &SvTableWindow::writeTableToFile;
    om1_t2 ov1_2 = (om1_t2)v1_2;
    m1_t3 v1_3 = &SvTableWindow::resizeWin;
    om1_t3 ov1_3 = (om1_t3)v1_3;
    m1_t4 v1_4 = &SvTableWindow::closeEvent;
    om1_t4 ov1_4 = (om1_t4)v1_4;
    QMetaData *slot_tbl = QMetaObject::new_metadata(5);
    QMetaData::Access *slot_tbl_access = QMetaObject::new_metaaccess(5);
    slot_tbl[0].name = "quitWindow()";
    slot_tbl[0].ptr = (QMember)ov1_0;
    slot_tbl_access[0] = QMetaData::Public;
    slot_tbl[1].name = "closeWindow()";
    slot_tbl[1].ptr = (QMember)ov1_1;
    slot_tbl_access[1] = QMetaData::Public;
    slot_tbl[2].name = "writeTableToFile()";
    slot_tbl[2].ptr = (QMember)ov1_2;
    slot_tbl_access[2] = QMetaData::Public;
    slot_tbl[3].name = "resizeWin(int)";
    slot_tbl[3].ptr = (QMember)ov1_3;
    slot_tbl_access[3] = QMetaData::Public;
    slot_tbl[4].name = "closeEvent(QCloseEvent*)";
    slot_tbl[4].ptr = (QMember)ov1_4;
    slot_tbl_access[4] = QMetaData::Public;
    metaObj = QMetaObject::new_metaobject(
	"SvTableWindow", "QMainWindow",
	slot_tbl, 5,
	0, 0,
#ifndef QT_NO_PROPERTIES
	0, 0,
	0, 0,
#endif // QT_NO_PROPERTIES
	0, 0 );
    metaObj->set_slot_access( slot_tbl_access );
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    return metaObj;
}


const char *SvMDIWindow::className() const
{
    return "SvMDIWindow";
}

QMetaObject *SvMDIWindow::metaObj = 0;

void SvMDIWindow::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(QMainWindow::className(), "QMainWindow") != 0 )
	badSuperclassWarning("SvMDIWindow","QMainWindow");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString SvMDIWindow::tr(const char* s)
{
    return qApp->translate( "SvMDIWindow", s, 0 );
}

QString SvMDIWindow::tr(const char* s, const char * c)
{
    return qApp->translate( "SvMDIWindow", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* SvMDIWindow::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) QMainWindow::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    typedef SvTableWindow *  (SvMDIWindow::*m1_t0)();
    typedef SvTableWindow *  (QObject::*om1_t0)();
    typedef void (SvMDIWindow::*m1_t1)();
    typedef void (QObject::*om1_t1)();
    typedef void (SvMDIWindow::*m1_t2)(int);
    typedef void (QObject::*om1_t2)(int);
    typedef int (SvMDIWindow::*m1_t3)(QString);
    typedef int (QObject::*om1_t3)(QString);
    typedef void (SvMDIWindow::*m1_t4)();
    typedef void (QObject::*om1_t4)();
    typedef void (SvMDIWindow::*m1_t5)(QWidget*);
    typedef void (QObject::*om1_t5)(QWidget*);
    typedef void (SvMDIWindow::*m1_t6)();
    typedef void (QObject::*om1_t6)();
    m1_t0 v1_0 = &SvMDIWindow::mdiDoc;
    om1_t0 ov1_0 = (om1_t0)v1_0;
    m1_t1 v1_1 = &SvMDIWindow::windowsMenuAboutToShow;
    om1_t1 ov1_1 = (om1_t1)v1_1;
    m1_t2 v1_2 = &SvMDIWindow::windowsMenuActivated;
    om1_t2 ov1_2 = (om1_t2)v1_2;
    m1_t3 v1_3 = &SvMDIWindow::isWindowOpen;
    om1_t3 ov1_3 = (om1_t3)v1_3;
    m1_t4 v1_4 = &SvMDIWindow::closeWindow;
    om1_t4 ov1_4 = (om1_t4)v1_4;
    m1_t5 v1_5 = &SvMDIWindow::showDoc;
    om1_t5 ov1_5 = (om1_t5)v1_5;
    m1_t6 v1_6 = &SvMDIWindow::newDoc;
    om1_t6 ov1_6 = (om1_t6)v1_6;
    QMetaData *slot_tbl = QMetaObject::new_metadata(7);
    QMetaData::Access *slot_tbl_access = QMetaObject::new_metaaccess(7);
    slot_tbl[0].name = "mdiDoc()";
    slot_tbl[0].ptr = (QMember)ov1_0;
    slot_tbl_access[0] = QMetaData::Public;
    slot_tbl[1].name = "windowsMenuAboutToShow()";
    slot_tbl[1].ptr = (QMember)ov1_1;
    slot_tbl_access[1] = QMetaData::Public;
    slot_tbl[2].name = "windowsMenuActivated(int)";
    slot_tbl[2].ptr = (QMember)ov1_2;
    slot_tbl_access[2] = QMetaData::Public;
    slot_tbl[3].name = "isWindowOpen(QString)";
    slot_tbl[3].ptr = (QMember)ov1_3;
    slot_tbl_access[3] = QMetaData::Public;
    slot_tbl[4].name = "closeWindow()";
    slot_tbl[4].ptr = (QMember)ov1_4;
    slot_tbl_access[4] = QMetaData::Public;
    slot_tbl[5].name = "showDoc(QWidget*)";
    slot_tbl[5].ptr = (QMember)ov1_5;
    slot_tbl_access[5] = QMetaData::Public;
    slot_tbl[6].name = "newDoc()";
    slot_tbl[6].ptr = (QMember)ov1_6;
    slot_tbl_access[6] = QMetaData::Public;
    metaObj = QMetaObject::new_metaobject(
	"SvMDIWindow", "QMainWindow",
	slot_tbl, 7,
	0, 0,
#ifndef QT_NO_PROPERTIES
	0, 0,
	0, 0,
#endif // QT_NO_PROPERTIES
	0, 0 );
    metaObj->set_slot_access( slot_tbl_access );
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    return metaObj;
}


const char *MakeConnWidget::className() const
{
    return "MakeConnWidget";
}

QMetaObject *MakeConnWidget::metaObj = 0;

void MakeConnWidget::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(QGroupBox::className(), "QGroupBox") != 0 )
	badSuperclassWarning("MakeConnWidget","QGroupBox");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString MakeConnWidget::tr(const char* s)
{
    return qApp->translate( "MakeConnWidget", s, 0 );
}

QString MakeConnWidget::tr(const char* s, const char * c)
{
    return qApp->translate( "MakeConnWidget", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* MakeConnWidget::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) QGroupBox::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    QMetaData::Access *slot_tbl_access = 0;
    metaObj = QMetaObject::new_metaobject(
	"MakeConnWidget", "QGroupBox",
	0, 0,
	0, 0,
#ifndef QT_NO_PROPERTIES
	0, 0,
	0, 0,
#endif // QT_NO_PROPERTIES
	0, 0 );
    metaObj->set_slot_access( slot_tbl_access );
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    return metaObj;
}


const char *SvMakeConnWindow::className() const
{
    return "SvMakeConnWindow";
}

QMetaObject *SvMakeConnWindow::metaObj = 0;

void SvMakeConnWindow::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(QMainWindow::className(), "QMainWindow") != 0 )
	badSuperclassWarning("SvMakeConnWindow","QMainWindow");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString SvMakeConnWindow::tr(const char* s)
{
    return qApp->translate( "SvMakeConnWindow", s, 0 );
}

QString SvMakeConnWindow::tr(const char* s, const char * c)
{
    return qApp->translate( "SvMakeConnWindow", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* SvMakeConnWindow::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) QMainWindow::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    typedef void (SvMakeConnWindow::*m1_t0)();
    typedef void (QObject::*om1_t0)();
    m1_t0 v1_0 = &SvMakeConnWindow::showDstFidCombo;
    om1_t0 ov1_0 = (om1_t0)v1_0;
    QMetaData *slot_tbl = QMetaObject::new_metadata(1);
    QMetaData::Access *slot_tbl_access = QMetaObject::new_metaaccess(1);
    slot_tbl[0].name = "showDstFidCombo()";
    slot_tbl[0].ptr = (QMember)ov1_0;
    slot_tbl_access[0] = QMetaData::Public;
    metaObj = QMetaObject::new_metaobject(
	"SvMakeConnWindow", "QMainWindow",
	slot_tbl, 1,
	0, 0,
#ifndef QT_NO_PROPERTIES
	0, 0,
	0, 0,
#endif // QT_NO_PROPERTIES
	0, 0 );
    metaObj->set_slot_access( slot_tbl_access );
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    return metaObj;
}
