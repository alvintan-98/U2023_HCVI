/****************************************************************************
** SvMainWindow meta object code from reading C++ file 'frame.h'
**
** Created: Wed Jul 19 07:50:06 2006
**      by: The Qt MOC ($Id: qt/src/moc/moc.y   2.3.0   edited 2001-02-20 $)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#if !defined(Q_MOC_OUTPUT_REVISION)
#define Q_MOC_OUTPUT_REVISION 9
#elif Q_MOC_OUTPUT_REVISION != 9
#error "Moc format conflict - please regenerate all moc files"
#endif

#include "frame.h"
#include <qmetaobject.h>
#include <qapplication.h>



const char *SvMainWindow::className() const
{
    return "SvMainWindow";
}

QMetaObject *SvMainWindow::metaObj = 0;

void SvMainWindow::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(SvUtilWindow::className(), "SvUtilWindow") != 0 )
	badSuperclassWarning("SvMainWindow","SvUtilWindow");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString SvMainWindow::tr(const char* s)
{
    return qApp->translate( "SvMainWindow", s, 0 );
}

QString SvMainWindow::tr(const char* s, const char * c)
{
    return qApp->translate( "SvMainWindow", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* SvMainWindow::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) SvUtilWindow::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    typedef void (SvMainWindow::*m1_t0)();
    typedef void (QObject::*om1_t0)();
    typedef void (SvMainWindow::*m1_t1)();
    typedef void (QObject::*om1_t1)();
    typedef void (SvMainWindow::*m1_t2)();
    typedef void (QObject::*om1_t2)();
    typedef void (SvMainWindow::*m1_t3)();
    typedef void (QObject::*om1_t3)();
    typedef void (SvMainWindow::*m1_t4)();
    typedef void (QObject::*om1_t4)();
    typedef void (SvMainWindow::*m1_t5)();
    typedef void (QObject::*om1_t5)();
    typedef void (SvMainWindow::*m1_t6)();
    typedef void (QObject::*om1_t6)();
    typedef void (SvMainWindow::*m1_t7)();
    typedef void (QObject::*om1_t7)();
    typedef void (SvMainWindow::*m1_t8)();
    typedef void (QObject::*om1_t8)();
    typedef void (SvMainWindow::*m1_t9)();
    typedef void (QObject::*om1_t9)();
    typedef void (SvMainWindow::*m1_t10)();
    typedef void (QObject::*om1_t10)();
    typedef void (SvMainWindow::*m1_t11)();
    typedef void (QObject::*om1_t11)();
    typedef void (SvMainWindow::*m1_t12)();
    typedef void (QObject::*om1_t12)();
    typedef void (SvMainWindow::*m1_t13)();
    typedef void (QObject::*om1_t13)();
    typedef void (SvMainWindow::*m1_t14)();
    typedef void (QObject::*om1_t14)();
    typedef void (SvMainWindow::*m1_t15)();
    typedef void (QObject::*om1_t15)();
    typedef void (SvMainWindow::*m1_t16)();
    typedef void (QObject::*om1_t16)();
    typedef void (SvMainWindow::*m1_t17)();
    typedef void (QObject::*om1_t17)();
    typedef void (SvMainWindow::*m1_t18)();
    typedef void (QObject::*om1_t18)();
    typedef void (SvMainWindow::*m1_t19)();
    typedef void (QObject::*om1_t19)();
    typedef void (SvMainWindow::*m1_t20)();
    typedef void (QObject::*om1_t20)();
    typedef void (SvMainWindow::*m1_t21)();
    typedef void (QObject::*om1_t21)();
    typedef void (SvMainWindow::*m1_t22)();
    typedef void (QObject::*om1_t22)();
    typedef void (SvMainWindow::*m1_t23)();
    typedef void (QObject::*om1_t23)();
    typedef void (SvMainWindow::*m1_t24)();
    typedef void (QObject::*om1_t24)();
    typedef void (SvMainWindow::*m1_t25)(QResizeEvent*);
    typedef void (QObject::*om1_t25)(QResizeEvent*);
    typedef void (SvMainWindow::*m1_t26)(QCloseEvent*);
    typedef void (QObject::*om1_t26)(QCloseEvent*);
    typedef void (SvMainWindow::*m1_t27)(QMouseEvent*);
    typedef void (QObject::*om1_t27)(QMouseEvent*);
    typedef void (SvMainWindow::*m1_t28)(QMouseEvent*);
    typedef void (QObject::*om1_t28)(QMouseEvent*);
    m1_t0 v1_0 = &SvMainWindow::setOct;
    om1_t0 ov1_0 = (om1_t0)v1_0;
    m1_t1 v1_1 = &SvMainWindow::setDec;
    om1_t1 ov1_1 = (om1_t1)v1_1;
    m1_t2 v1_2 = &SvMainWindow::setHex;
    om1_t2 ov1_2 = (om1_t2)v1_2;
    m1_t3 v1_3 = &SvMainWindow::newSvFont9;
    om1_t3 ov1_3 = (om1_t3)v1_3;
    m1_t4 v1_4 = &SvMainWindow::newSvFont10;
    om1_t4 ov1_4 = (om1_t4)v1_4;
    m1_t5 v1_5 = &SvMainWindow::newSvFont11;
    om1_t5 ov1_5 = (om1_t5)v1_5;
    m1_t6 v1_6 = &SvMainWindow::newSvFont12;
    om1_t6 ov1_6 = (om1_t6)v1_6;
    m1_t7 v1_7 = &SvMainWindow::setReadFormat;
    om1_t7 ov1_7 = (om1_t7)v1_7;
    m1_t8 v1_8 = &SvMainWindow::restoreLayout;
    om1_t8 ov1_8 = (om1_t8)v1_8;
    m1_t9 v1_9 = &SvMainWindow::showFragileLinks;
    om1_t9 ov1_9 = (om1_t9)v1_9;
    m1_t10 v1_10 = &SvMainWindow::rotateSvDevices;
    om1_t10 ov1_10 = (om1_t10)v1_10;
    m1_t11 v1_11 = &SvMainWindow::changeOrder;
    om1_t11 ov1_11 = (om1_t11)v1_11;
    m1_t12 v1_12 = &SvMainWindow::changeTreeHead;
    om1_t12 ov1_12 = (om1_t12)v1_12;
    m1_t13 v1_13 = &SvMainWindow::change_KB_MB_range;
    om1_t13 ov1_13 = (om1_t13)v1_13;
    m1_t14 v1_14 = &SvMainWindow::drawMaxPorts;
    om1_t14 ov1_14 = (om1_t14)v1_14;
    m1_t15 v1_15 = &SvMainWindow::showAliasNames;
    om1_t15 ov1_15 = (om1_t15)v1_15;
    m1_t16 v1_16 = &SvMainWindow::showFabricPorts;
    om1_t16 ov1_16 = (om1_t16)v1_16;
    m1_t17 v1_17 = &SvMainWindow::updatePortFidsState;
    om1_t17 ov1_17 = (om1_t17)v1_17;
    m1_t18 v1_18 = &SvMainWindow::setLayout_15;
    om1_t18 ov1_18 = (om1_t18)v1_18;
    m1_t19 v1_19 = &SvMainWindow::setLayout15;
    om1_t19 ov1_19 = (om1_t19)v1_19;
    m1_t20 v1_20 = &SvMainWindow::setLayout_03;
    om1_t20 ov1_20 = (om1_t20)v1_20;
    m1_t21 v1_21 = &SvMainWindow::setLayout03;
    om1_t21 ov1_21 = (om1_t21)v1_21;
    m1_t22 v1_22 = &SvMainWindow::setLayout0;
    om1_t22 ov1_22 = (om1_t22)v1_22;
    m1_t23 v1_23 = &SvMainWindow::closingSvMainWindow;
    om1_t23 ov1_23 = (om1_t23)v1_23;
    m1_t24 v1_24 = &SvMainWindow::fabric_changed;
    om1_t24 ov1_24 = (om1_t24)v1_24;
    m1_t25 v1_25 = &SvMainWindow::resizeEvent;
    om1_t25 ov1_25 = (om1_t25)v1_25;
    m1_t26 v1_26 = &SvMainWindow::closeEvent;
    om1_t26 ov1_26 = (om1_t26)v1_26;
    m1_t27 v1_27 = &SvMainWindow::mousePressEvent;
    om1_t27 ov1_27 = (om1_t27)v1_27;
    m1_t28 v1_28 = &SvMainWindow::mouseReleaseEvent;
    om1_t28 ov1_28 = (om1_t28)v1_28;
    QMetaData *slot_tbl = QMetaObject::new_metadata(29);
    QMetaData::Access *slot_tbl_access = QMetaObject::new_metaaccess(29);
    slot_tbl[0].name = "setOct()";
    slot_tbl[0].ptr = (QMember)ov1_0;
    slot_tbl_access[0] = QMetaData::Public;
    slot_tbl[1].name = "setDec()";
    slot_tbl[1].ptr = (QMember)ov1_1;
    slot_tbl_access[1] = QMetaData::Public;
    slot_tbl[2].name = "setHex()";
    slot_tbl[2].ptr = (QMember)ov1_2;
    slot_tbl_access[2] = QMetaData::Public;
    slot_tbl[3].name = "newSvFont9()";
    slot_tbl[3].ptr = (QMember)ov1_3;
    slot_tbl_access[3] = QMetaData::Public;
    slot_tbl[4].name = "newSvFont10()";
    slot_tbl[4].ptr = (QMember)ov1_4;
    slot_tbl_access[4] = QMetaData::Public;
    slot_tbl[5].name = "newSvFont11()";
    slot_tbl[5].ptr = (QMember)ov1_5;
    slot_tbl_access[5] = QMetaData::Public;
    slot_tbl[6].name = "newSvFont12()";
    slot_tbl[6].ptr = (QMember)ov1_6;
    slot_tbl_access[6] = QMetaData::Public;
    slot_tbl[7].name = "setReadFormat()";
    slot_tbl[7].ptr = (QMember)ov1_7;
    slot_tbl_access[7] = QMetaData::Public;
    slot_tbl[8].name = "restoreLayout()";
    slot_tbl[8].ptr = (QMember)ov1_8;
    slot_tbl_access[8] = QMetaData::Public;
    slot_tbl[9].name = "showFragileLinks()";
    slot_tbl[9].ptr = (QMember)ov1_9;
    slot_tbl_access[9] = QMetaData::Public;
    slot_tbl[10].name = "rotateSvDevices()";
    slot_tbl[10].ptr = (QMember)ov1_10;
    slot_tbl_access[10] = QMetaData::Public;
    slot_tbl[11].name = "changeOrder()";
    slot_tbl[11].ptr = (QMember)ov1_11;
    slot_tbl_access[11] = QMetaData::Public;
    slot_tbl[12].name = "changeTreeHead()";
    slot_tbl[12].ptr = (QMember)ov1_12;
    slot_tbl_access[12] = QMetaData::Public;
    slot_tbl[13].name = "change_KB_MB_range()";
    slot_tbl[13].ptr = (QMember)ov1_13;
    slot_tbl_access[13] = QMetaData::Public;
    slot_tbl[14].name = "drawMaxPorts()";
    slot_tbl[14].ptr = (QMember)ov1_14;
    slot_tbl_access[14] = QMetaData::Public;
    slot_tbl[15].name = "showAliasNames()";
    slot_tbl[15].ptr = (QMember)ov1_15;
    slot_tbl_access[15] = QMetaData::Public;
    slot_tbl[16].name = "showFabricPorts()";
    slot_tbl[16].ptr = (QMember)ov1_16;
    slot_tbl_access[16] = QMetaData::Public;
    slot_tbl[17].name = "updatePortFidsState()";
    slot_tbl[17].ptr = (QMember)ov1_17;
    slot_tbl_access[17] = QMetaData::Public;
    slot_tbl[18].name = "setLayout_15()";
    slot_tbl[18].ptr = (QMember)ov1_18;
    slot_tbl_access[18] = QMetaData::Public;
    slot_tbl[19].name = "setLayout15()";
    slot_tbl[19].ptr = (QMember)ov1_19;
    slot_tbl_access[19] = QMetaData::Public;
    slot_tbl[20].name = "setLayout_03()";
    slot_tbl[20].ptr = (QMember)ov1_20;
    slot_tbl_access[20] = QMetaData::Public;
    slot_tbl[21].name = "setLayout03()";
    slot_tbl[21].ptr = (QMember)ov1_21;
    slot_tbl_access[21] = QMetaData::Public;
    slot_tbl[22].name = "setLayout0()";
    slot_tbl[22].ptr = (QMember)ov1_22;
    slot_tbl_access[22] = QMetaData::Public;
    slot_tbl[23].name = "closingSvMainWindow()";
    slot_tbl[23].ptr = (QMember)ov1_23;
    slot_tbl_access[23] = QMetaData::Public;
    slot_tbl[24].name = "fabric_changed()";
    slot_tbl[24].ptr = (QMember)ov1_24;
    slot_tbl_access[24] = QMetaData::Public;
    slot_tbl[25].name = "resizeEvent(QResizeEvent*)";
    slot_tbl[25].ptr = (QMember)ov1_25;
    slot_tbl_access[25] = QMetaData::Public;
    slot_tbl[26].name = "closeEvent(QCloseEvent*)";
    slot_tbl[26].ptr = (QMember)ov1_26;
    slot_tbl_access[26] = QMetaData::Public;
    slot_tbl[27].name = "mousePressEvent(QMouseEvent*)";
    slot_tbl[27].ptr = (QMember)ov1_27;
    slot_tbl_access[27] = QMetaData::Public;
    slot_tbl[28].name = "mouseReleaseEvent(QMouseEvent*)";
    slot_tbl[28].ptr = (QMember)ov1_28;
    slot_tbl_access[28] = QMetaData::Public;
    metaObj = QMetaObject::new_metaobject(
	"SvMainWindow", "SvUtilWindow",
	slot_tbl, 29,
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
