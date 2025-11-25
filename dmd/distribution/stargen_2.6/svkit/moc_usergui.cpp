/****************************************************************************
** SvFabricGUI meta object code from reading C++ file 'usergui.h'
**
** Created: Wed Jul 19 07:50:16 2006
**      by: The Qt MOC ($Id: qt/src/moc/moc.y   2.3.0   edited 2001-02-20 $)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#if !defined(Q_MOC_OUTPUT_REVISION)
#define Q_MOC_OUTPUT_REVISION 9
#elif Q_MOC_OUTPUT_REVISION != 9
#error "Moc format conflict - please regenerate all moc files"
#endif

#include "usergui.h"
#include <qmetaobject.h>
#include <qapplication.h>



const char *SvFabricGUI::className() const
{
    return "SvFabricGUI";
}

QMetaObject *SvFabricGUI::metaObj = 0;

void SvFabricGUI::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(QWidget::className(), "QWidget") != 0 )
	badSuperclassWarning("SvFabricGUI","QWidget");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString SvFabricGUI::tr(const char* s)
{
    return qApp->translate( "SvFabricGUI", s, 0 );
}

QString SvFabricGUI::tr(const char* s, const char * c)
{
    return qApp->translate( "SvFabricGUI", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* SvFabricGUI::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) QWidget::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    typedef void (SvFabricGUI::*m1_t0)();
    typedef void (QObject::*om1_t0)();
    typedef void (SvFabricGUI::*m1_t1)();
    typedef void (QObject::*om1_t1)();
    typedef void (SvFabricGUI::*m1_t2)();
    typedef void (QObject::*om1_t2)();
    typedef void (SvFabricGUI::*m1_t3)();
    typedef void (QObject::*om1_t3)();
    typedef void (SvFabricGUI::*m1_t4)(int);
    typedef void (QObject::*om1_t4)(int);
    typedef void (SvFabricGUI::*m1_t5)();
    typedef void (QObject::*om1_t5)();
    typedef void (SvFabricGUI::*m1_t6)();
    typedef void (QObject::*om1_t6)();
    typedef void (SvFabricGUI::*m1_t7)();
    typedef void (QObject::*om1_t7)();
    typedef bool (SvFabricGUI::*m1_t8)();
    typedef bool (QObject::*om1_t8)();
    typedef bool (SvFabricGUI::*m1_t9)();
    typedef bool (QObject::*om1_t9)();
    typedef bool (SvFabricGUI::*m1_t10)();
    typedef bool (QObject::*om1_t10)();
    typedef void (SvFabricGUI::*m1_t11)();
    typedef void (QObject::*om1_t11)();
    typedef void (SvFabricGUI::*m1_t12)();
    typedef void (QObject::*om1_t12)();
    typedef void (SvFabricGUI::*m1_t13)();
    typedef void (QObject::*om1_t13)();
    typedef void (SvFabricGUI::*m1_t14)();
    typedef void (QObject::*om1_t14)();
    typedef void (SvFabricGUI::*m1_t15)();
    typedef void (QObject::*om1_t15)();
    typedef void (SvFabricGUI::*m1_t16)();
    typedef void (QObject::*om1_t16)();
    typedef void (SvFabricGUI::*m1_t17)();
    typedef void (QObject::*om1_t17)();
    typedef void (SvFabricGUI::*m1_t18)();
    typedef void (QObject::*om1_t18)();
    typedef void (SvFabricGUI::*m1_t19)();
    typedef void (QObject::*om1_t19)();
    typedef void (SvFabricGUI::*m1_t20)();
    typedef void (QObject::*om1_t20)();
    typedef void (SvFabricGUI::*m1_t21)();
    typedef void (QObject::*om1_t21)();
    typedef void (SvFabricGUI::*m1_t22)();
    typedef void (QObject::*om1_t22)();
    typedef void (SvFabricGUI::*m1_t23)(double);
    typedef void (QObject::*om1_t23)(double);
    typedef void (SvFabricGUI::*m1_t24)();
    typedef void (QObject::*om1_t24)();
    typedef void (SvFabricGUI::*m1_t25)();
    typedef void (QObject::*om1_t25)();
    typedef void (SvFabricGUI::*m1_t26)(QString);
    typedef void (QObject::*om1_t26)(QString);
    typedef void (SvFabricGUI::*m1_t27)();
    typedef void (QObject::*om1_t27)();
    typedef void (SvFabricGUI::*m1_t28)();
    typedef void (QObject::*om1_t28)();
    typedef void (SvFabricGUI::*m1_t29)();
    typedef void (QObject::*om1_t29)();
    typedef void (SvFabricGUI::*m1_t30)();
    typedef void (QObject::*om1_t30)();
    typedef void (SvFabricGUI::*m1_t31)();
    typedef void (QObject::*om1_t31)();
    typedef void (SvFabricGUI::*m1_t32)();
    typedef void (QObject::*om1_t32)();
    typedef void (SvFabricGUI::*m1_t33)();
    typedef void (QObject::*om1_t33)();
    typedef void (SvFabricGUI::*m1_t34)();
    typedef void (QObject::*om1_t34)();
    typedef void (SvFabricGUI::*m1_t35)();
    typedef void (QObject::*om1_t35)();
    typedef void (SvFabricGUI::*m1_t36)();
    typedef void (QObject::*om1_t36)();
    typedef void (SvFabricGUI::*m1_t37)();
    typedef void (QObject::*om1_t37)();
    typedef void (SvFabricGUI::*m1_t38)();
    typedef void (QObject::*om1_t38)();
    typedef void (SvFabricGUI::*m1_t39)();
    typedef void (QObject::*om1_t39)();
    typedef void (SvFabricGUI::*m1_t40)();
    typedef void (QObject::*om1_t40)();
    typedef void (SvFabricGUI::*m1_t41)(QWidget*);
    typedef void (QObject::*om1_t41)(QWidget*);
    typedef void (SvFabricGUI::*m1_t42)();
    typedef void (QObject::*om1_t42)();
    typedef void (SvFabricGUI::*m1_t43)(QString,QString);
    typedef void (QObject::*om1_t43)(QString,QString);
    typedef void (SvFabricGUI::*m1_t44)();
    typedef void (QObject::*om1_t44)();
    typedef void (SvFabricGUI::*m1_t45)(QString,int);
    typedef void (QObject::*om1_t45)(QString,int);
    typedef void (SvFabricGUI::*m1_t46)();
    typedef void (QObject::*om1_t46)();
    typedef void (SvFabricGUI::*m1_t47)(const char*);
    typedef void (QObject::*om1_t47)(const char*);
    typedef void (SvFabricGUI::*m1_t48)();
    typedef void (QObject::*om1_t48)();
    typedef QString (SvFabricGUI::*m1_t49)(QString);
    typedef QString (QObject::*om1_t49)(QString);
    typedef bool (SvFabricGUI::*m1_t50)();
    typedef bool (QObject::*om1_t50)();
    typedef bool (SvFabricGUI::*m1_t51)();
    typedef bool (QObject::*om1_t51)();
    typedef void (SvFabricGUI::*m1_t52)(const QFont&);
    typedef void (QObject::*om1_t52)(const QFont&);
    typedef void (SvFabricGUI::*m1_t53)();
    typedef void (QObject::*om1_t53)();
    typedef void (SvFabricGUI::*m1_t54)();
    typedef void (QObject::*om1_t54)();
    typedef void (SvFabricGUI::*m1_t55)();
    typedef void (QObject::*om1_t55)();
    typedef void (SvFabricGUI::*m1_t56)();
    typedef void (QObject::*om1_t56)();
    typedef void (SvFabricGUI::*m1_t57)();
    typedef void (QObject::*om1_t57)();
    typedef void (SvFabricGUI::*m1_t58)();
    typedef void (QObject::*om1_t58)();
    typedef void (SvFabricGUI::*m1_t59)();
    typedef void (QObject::*om1_t59)();
    typedef void (SvFabricGUI::*m1_t60)();
    typedef void (QObject::*om1_t60)();
    typedef void (SvFabricGUI::*m1_t61)();
    typedef void (QObject::*om1_t61)();
    typedef void (SvFabricGUI::*m1_t62)(QResizeEvent*);
    typedef void (QObject::*om1_t62)(QResizeEvent*);
    m1_t0 v1_0 = &SvFabricGUI::socketConnected;
    om1_t0 ov1_0 = (om1_t0)v1_0;
    m1_t1 v1_1 = &SvFabricGUI::socketConnectionClosed;
    om1_t1 ov1_1 = (om1_t1)v1_1;
    m1_t2 v1_2 = &SvFabricGUI::socketHostFound;
    om1_t2 ov1_2 = (om1_t2)v1_2;
    m1_t3 v1_3 = &SvFabricGUI::connectToHost;
    om1_t3 ov1_3 = (om1_t3)v1_3;
    m1_t4 v1_4 = &SvFabricGUI::socketError;
    om1_t4 ov1_4 = (om1_t4)v1_4;
    m1_t5 v1_5 = &SvFabricGUI::showRemoteHostWindow;
    om1_t5 ov1_5 = (om1_t5)v1_5;
    m1_t6 v1_6 = &SvFabricGUI::isReadSuccessful;
    om1_t6 ov1_6 = (om1_t6)v1_6;
    m1_t7 v1_7 = &SvFabricGUI::createLocalSvFabric;
    om1_t7 ov1_7 = (om1_t7)v1_7;
    m1_t8 v1_8 = &SvFabricGUI::createSvFabric;
    om1_t8 ov1_8 = (om1_t8)v1_8;
    m1_t9 v1_9 = &SvFabricGUI::changeSvFabric;
    om1_t9 ov1_9 = (om1_t9)v1_9;
    m1_t10 v1_10 = &SvFabricGUI::restoreOldLayout;
    om1_t10 ov1_10 = (om1_t10)v1_10;
    m1_t11 v1_11 = &SvFabricGUI::showRemoteFabric;
    om1_t11 ov1_11 = (om1_t11)v1_11;
    m1_t12 v1_12 = &SvFabricGUI::showLocalFabric;
    om1_t12 ov1_12 = (om1_t12)v1_12;
    m1_t13 v1_13 = &SvFabricGUI::showFabric;
    om1_t13 ov1_13 = (om1_t13)v1_13;
    m1_t14 v1_14 = &SvFabricGUI::savePicture;
    om1_t14 ov1_14 = (om1_t14)v1_14;
    m1_t15 v1_15 = &SvFabricGUI::loadPicture;
    om1_t15 ov1_15 = (om1_t15)v1_15;
    m1_t16 v1_16 = &SvFabricGUI::saveLayout;
    om1_t16 ov1_16 = (om1_t16)v1_16;
    m1_t17 v1_17 = &SvFabricGUI::loadLayout;
    om1_t17 ov1_17 = (om1_t17)v1_17;
    m1_t18 v1_18 = &SvFabricGUI::saveFabricFile;
    om1_t18 ov1_18 = (om1_t18)v1_18;
    m1_t19 v1_19 = &SvFabricGUI::loadFabricFile;
    om1_t19 ov1_19 = (om1_t19)v1_19;
    m1_t20 v1_20 = &SvFabricGUI::saveAliasNames;
    om1_t20 ov1_20 = (om1_t20)v1_20;
    m1_t21 v1_21 = &SvFabricGUI::loadAliasNames;
    om1_t21 ov1_21 = (om1_t21)v1_21;
    m1_t22 v1_22 = &SvFabricGUI::closeRemoteConnection;
    om1_t22 ov1_22 = (om1_t22)v1_22;
    m1_t23 v1_23 = &SvFabricGUI::ensureVisiblePicture;
    om1_t23 ov1_23 = (om1_t23)v1_23;
    m1_t24 v1_24 = &SvFabricGUI::resizeFabric;
    om1_t24 ov1_24 = (om1_t24)v1_24;
    m1_t25 v1_25 = &SvFabricGUI::isHeightChanged;
    om1_t25 ov1_25 = (om1_t25)v1_25;
    m1_t26 v1_26 = &SvFabricGUI::setLabelName;
    om1_t26 ov1_26 = (om1_t26)v1_26;
    m1_t27 v1_27 = &SvFabricGUI::turnRightGen;
    om1_t27 ov1_27 = (om1_t27)v1_27;
    m1_t28 v1_28 = &SvFabricGUI::turnLeftGen;
    om1_t28 ov1_28 = (om1_t28)v1_28;
    m1_t29 v1_29 = &SvFabricGUI::show8B10B;
    om1_t29 ov1_29 = (om1_t29)v1_29;
    m1_t30 v1_30 = &SvFabricGUI::showCredits;
    om1_t30 ov1_30 = (om1_t30)v1_30;
    m1_t31 v1_31 = &SvFabricGUI::showFrames;
    om1_t31 ov1_31 = (om1_t31)v1_31;
    m1_t32 v1_32 = &SvFabricGUI::showLines;
    om1_t32 ov1_32 = (om1_t32)v1_32;
    m1_t33 v1_33 = &SvFabricGUI::updateLinkPortState;
    om1_t33 ov1_33 = (om1_t33)v1_33;
    m1_t34 v1_34 = &SvFabricGUI::svDeviceInfo;
    om1_t34 ov1_34 = (om1_t34)v1_34;
    m1_t35 v1_35 = &SvFabricGUI::tcConn;
    om1_t35 ov1_35 = (om1_t35)v1_35;
    m1_t36 v1_36 = &SvFabricGUI::colorSameTC;
    om1_t36 ov1_36 = (om1_t36)v1_36;
    m1_t37 v1_37 = &SvFabricGUI::ShowConnections;
    om1_t37 ov1_37 = (om1_t37)v1_37;
    m1_t38 v1_38 = &SvFabricGUI::ShowHideConnections;
    om1_t38 ov1_38 = (om1_t38)v1_38;
    m1_t39 v1_39 = &SvFabricGUI::command_Line;
    om1_t39 ov1_39 = (om1_t39)v1_39;
    m1_t40 v1_40 = &SvFabricGUI::showLegend;
    om1_t40 ov1_40 = (om1_t40)v1_40;
    m1_t41 v1_41 = &SvFabricGUI::reconnect;
    om1_t41 ov1_41 = (om1_t41)v1_41;
    m1_t42 v1_42 = &SvFabricGUI::noConnectionWithTheDriver;
    om1_t42 ov1_42 = (om1_t42)v1_42;
    m1_t43 v1_43 = &SvFabricGUI::infoMessageBox;
    om1_t43 ov1_43 = (om1_t43)v1_43;
    m1_t44 v1_44 = &SvFabricGUI::MessageBoxesCheck;
    om1_t44 ov1_44 = (om1_t44)v1_44;
    m1_t45 v1_45 = &SvFabricGUI::readFile;
    om1_t45 ov1_45 = (om1_t45)v1_45;
    m1_t46 v1_46 = &SvFabricGUI::readFromFile;
    om1_t46 ov1_46 = (om1_t46)v1_46;
    m1_t47 v1_47 = &SvFabricGUI::load;
    om1_t47 ov1_47 = (om1_t47)v1_47;
    m1_t48 v1_48 = &SvFabricGUI::new_file;
    om1_t48 ov1_48 = (om1_t48)v1_48;
    m1_t49 v1_49 = &SvFabricGUI::relativeFileName;
    om1_t49 ov1_49 = (om1_t49)v1_49;
    m1_t50 v1_50 = &SvFabricGUI::closingCommandLine;
    om1_t50 ov1_50 = (om1_t50)v1_50;
    m1_t51 v1_51 = &SvFabricGUI::stopingBlinkCommand;
    om1_t51 ov1_51 = (om1_t51)v1_51;
    m1_t52 v1_52 = &SvFabricGUI::setCommandLineFont;
    om1_t52 ov1_52 = (om1_t52)v1_52;
    m1_t53 v1_53 = &SvFabricGUI::zoom50;
    om1_t53 ov1_53 = (om1_t53)v1_53;
    m1_t54 v1_54 = &SvFabricGUI::zoom70;
    om1_t54 ov1_54 = (om1_t54)v1_54;
    m1_t55 v1_55 = &SvFabricGUI::zoom85;
    om1_t55 ov1_55 = (om1_t55)v1_55;
    m1_t56 v1_56 = &SvFabricGUI::zoom120;
    om1_t56 ov1_56 = (om1_t56)v1_56;
    m1_t57 v1_57 = &SvFabricGUI::zoom135;
    om1_t57 ov1_57 = (om1_t57)v1_57;
    m1_t58 v1_58 = &SvFabricGUI::zoom200;
    om1_t58 ov1_58 = (om1_t58)v1_58;
    m1_t59 v1_59 = &SvFabricGUI::zoomDefault;
    om1_t59 ov1_59 = (om1_t59)v1_59;
    m1_t60 v1_60 = &SvFabricGUI::printFabric;
    om1_t60 ov1_60 = (om1_t60)v1_60;
    m1_t61 v1_61 = &SvFabricGUI::closingSvFabricGUI;
    om1_t61 ov1_61 = (om1_t61)v1_61;
    m1_t62 v1_62 = &SvFabricGUI::resizeEvent;
    om1_t62 ov1_62 = (om1_t62)v1_62;
    QMetaData *slot_tbl = QMetaObject::new_metadata(63);
    QMetaData::Access *slot_tbl_access = QMetaObject::new_metaaccess(63);
    slot_tbl[0].name = "socketConnected()";
    slot_tbl[0].ptr = (QMember)ov1_0;
    slot_tbl_access[0] = QMetaData::Public;
    slot_tbl[1].name = "socketConnectionClosed()";
    slot_tbl[1].ptr = (QMember)ov1_1;
    slot_tbl_access[1] = QMetaData::Public;
    slot_tbl[2].name = "socketHostFound()";
    slot_tbl[2].ptr = (QMember)ov1_2;
    slot_tbl_access[2] = QMetaData::Public;
    slot_tbl[3].name = "connectToHost()";
    slot_tbl[3].ptr = (QMember)ov1_3;
    slot_tbl_access[3] = QMetaData::Public;
    slot_tbl[4].name = "socketError(int)";
    slot_tbl[4].ptr = (QMember)ov1_4;
    slot_tbl_access[4] = QMetaData::Public;
    slot_tbl[5].name = "showRemoteHostWindow()";
    slot_tbl[5].ptr = (QMember)ov1_5;
    slot_tbl_access[5] = QMetaData::Public;
    slot_tbl[6].name = "isReadSuccessful()";
    slot_tbl[6].ptr = (QMember)ov1_6;
    slot_tbl_access[6] = QMetaData::Public;
    slot_tbl[7].name = "createLocalSvFabric()";
    slot_tbl[7].ptr = (QMember)ov1_7;
    slot_tbl_access[7] = QMetaData::Public;
    slot_tbl[8].name = "createSvFabric()";
    slot_tbl[8].ptr = (QMember)ov1_8;
    slot_tbl_access[8] = QMetaData::Public;
    slot_tbl[9].name = "changeSvFabric()";
    slot_tbl[9].ptr = (QMember)ov1_9;
    slot_tbl_access[9] = QMetaData::Public;
    slot_tbl[10].name = "restoreOldLayout()";
    slot_tbl[10].ptr = (QMember)ov1_10;
    slot_tbl_access[10] = QMetaData::Public;
    slot_tbl[11].name = "showRemoteFabric()";
    slot_tbl[11].ptr = (QMember)ov1_11;
    slot_tbl_access[11] = QMetaData::Public;
    slot_tbl[12].name = "showLocalFabric()";
    slot_tbl[12].ptr = (QMember)ov1_12;
    slot_tbl_access[12] = QMetaData::Public;
    slot_tbl[13].name = "showFabric()";
    slot_tbl[13].ptr = (QMember)ov1_13;
    slot_tbl_access[13] = QMetaData::Public;
    slot_tbl[14].name = "savePicture()";
    slot_tbl[14].ptr = (QMember)ov1_14;
    slot_tbl_access[14] = QMetaData::Public;
    slot_tbl[15].name = "loadPicture()";
    slot_tbl[15].ptr = (QMember)ov1_15;
    slot_tbl_access[15] = QMetaData::Public;
    slot_tbl[16].name = "saveLayout()";
    slot_tbl[16].ptr = (QMember)ov1_16;
    slot_tbl_access[16] = QMetaData::Public;
    slot_tbl[17].name = "loadLayout()";
    slot_tbl[17].ptr = (QMember)ov1_17;
    slot_tbl_access[17] = QMetaData::Public;
    slot_tbl[18].name = "saveFabricFile()";
    slot_tbl[18].ptr = (QMember)ov1_18;
    slot_tbl_access[18] = QMetaData::Public;
    slot_tbl[19].name = "loadFabricFile()";
    slot_tbl[19].ptr = (QMember)ov1_19;
    slot_tbl_access[19] = QMetaData::Public;
    slot_tbl[20].name = "saveAliasNames()";
    slot_tbl[20].ptr = (QMember)ov1_20;
    slot_tbl_access[20] = QMetaData::Public;
    slot_tbl[21].name = "loadAliasNames()";
    slot_tbl[21].ptr = (QMember)ov1_21;
    slot_tbl_access[21] = QMetaData::Public;
    slot_tbl[22].name = "closeRemoteConnection()";
    slot_tbl[22].ptr = (QMember)ov1_22;
    slot_tbl_access[22] = QMetaData::Public;
    slot_tbl[23].name = "ensureVisiblePicture(double)";
    slot_tbl[23].ptr = (QMember)ov1_23;
    slot_tbl_access[23] = QMetaData::Public;
    slot_tbl[24].name = "resizeFabric()";
    slot_tbl[24].ptr = (QMember)ov1_24;
    slot_tbl_access[24] = QMetaData::Public;
    slot_tbl[25].name = "isHeightChanged()";
    slot_tbl[25].ptr = (QMember)ov1_25;
    slot_tbl_access[25] = QMetaData::Public;
    slot_tbl[26].name = "setLabelName(QString)";
    slot_tbl[26].ptr = (QMember)ov1_26;
    slot_tbl_access[26] = QMetaData::Public;
    slot_tbl[27].name = "turnRightGen()";
    slot_tbl[27].ptr = (QMember)ov1_27;
    slot_tbl_access[27] = QMetaData::Public;
    slot_tbl[28].name = "turnLeftGen()";
    slot_tbl[28].ptr = (QMember)ov1_28;
    slot_tbl_access[28] = QMetaData::Public;
    slot_tbl[29].name = "show8B10B()";
    slot_tbl[29].ptr = (QMember)ov1_29;
    slot_tbl_access[29] = QMetaData::Public;
    slot_tbl[30].name = "showCredits()";
    slot_tbl[30].ptr = (QMember)ov1_30;
    slot_tbl_access[30] = QMetaData::Public;
    slot_tbl[31].name = "showFrames()";
    slot_tbl[31].ptr = (QMember)ov1_31;
    slot_tbl_access[31] = QMetaData::Public;
    slot_tbl[32].name = "showLines()";
    slot_tbl[32].ptr = (QMember)ov1_32;
    slot_tbl_access[32] = QMetaData::Public;
    slot_tbl[33].name = "updateLinkPortState()";
    slot_tbl[33].ptr = (QMember)ov1_33;
    slot_tbl_access[33] = QMetaData::Public;
    slot_tbl[34].name = "svDeviceInfo()";
    slot_tbl[34].ptr = (QMember)ov1_34;
    slot_tbl_access[34] = QMetaData::Public;
    slot_tbl[35].name = "tcConn()";
    slot_tbl[35].ptr = (QMember)ov1_35;
    slot_tbl_access[35] = QMetaData::Public;
    slot_tbl[36].name = "colorSameTC()";
    slot_tbl[36].ptr = (QMember)ov1_36;
    slot_tbl_access[36] = QMetaData::Public;
    slot_tbl[37].name = "ShowConnections()";
    slot_tbl[37].ptr = (QMember)ov1_37;
    slot_tbl_access[37] = QMetaData::Public;
    slot_tbl[38].name = "ShowHideConnections()";
    slot_tbl[38].ptr = (QMember)ov1_38;
    slot_tbl_access[38] = QMetaData::Public;
    slot_tbl[39].name = "command_Line()";
    slot_tbl[39].ptr = (QMember)ov1_39;
    slot_tbl_access[39] = QMetaData::Public;
    slot_tbl[40].name = "showLegend()";
    slot_tbl[40].ptr = (QMember)ov1_40;
    slot_tbl_access[40] = QMetaData::Public;
    slot_tbl[41].name = "reconnect(QWidget*)";
    slot_tbl[41].ptr = (QMember)ov1_41;
    slot_tbl_access[41] = QMetaData::Public;
    slot_tbl[42].name = "noConnectionWithTheDriver()";
    slot_tbl[42].ptr = (QMember)ov1_42;
    slot_tbl_access[42] = QMetaData::Public;
    slot_tbl[43].name = "infoMessageBox(QString,QString)";
    slot_tbl[43].ptr = (QMember)ov1_43;
    slot_tbl_access[43] = QMetaData::Public;
    slot_tbl[44].name = "MessageBoxesCheck()";
    slot_tbl[44].ptr = (QMember)ov1_44;
    slot_tbl_access[44] = QMetaData::Public;
    slot_tbl[45].name = "readFile(QString,int)";
    slot_tbl[45].ptr = (QMember)ov1_45;
    slot_tbl_access[45] = QMetaData::Public;
    slot_tbl[46].name = "readFromFile()";
    slot_tbl[46].ptr = (QMember)ov1_46;
    slot_tbl_access[46] = QMetaData::Public;
    slot_tbl[47].name = "load(const char*)";
    slot_tbl[47].ptr = (QMember)ov1_47;
    slot_tbl_access[47] = QMetaData::Public;
    slot_tbl[48].name = "new_file()";
    slot_tbl[48].ptr = (QMember)ov1_48;
    slot_tbl_access[48] = QMetaData::Public;
    slot_tbl[49].name = "relativeFileName(QString)";
    slot_tbl[49].ptr = (QMember)ov1_49;
    slot_tbl_access[49] = QMetaData::Public;
    slot_tbl[50].name = "closingCommandLine()";
    slot_tbl[50].ptr = (QMember)ov1_50;
    slot_tbl_access[50] = QMetaData::Public;
    slot_tbl[51].name = "stopingBlinkCommand()";
    slot_tbl[51].ptr = (QMember)ov1_51;
    slot_tbl_access[51] = QMetaData::Public;
    slot_tbl[52].name = "setCommandLineFont(const QFont&)";
    slot_tbl[52].ptr = (QMember)ov1_52;
    slot_tbl_access[52] = QMetaData::Public;
    slot_tbl[53].name = "zoom50()";
    slot_tbl[53].ptr = (QMember)ov1_53;
    slot_tbl_access[53] = QMetaData::Public;
    slot_tbl[54].name = "zoom70()";
    slot_tbl[54].ptr = (QMember)ov1_54;
    slot_tbl_access[54] = QMetaData::Public;
    slot_tbl[55].name = "zoom85()";
    slot_tbl[55].ptr = (QMember)ov1_55;
    slot_tbl_access[55] = QMetaData::Public;
    slot_tbl[56].name = "zoom120()";
    slot_tbl[56].ptr = (QMember)ov1_56;
    slot_tbl_access[56] = QMetaData::Public;
    slot_tbl[57].name = "zoom135()";
    slot_tbl[57].ptr = (QMember)ov1_57;
    slot_tbl_access[57] = QMetaData::Public;
    slot_tbl[58].name = "zoom200()";
    slot_tbl[58].ptr = (QMember)ov1_58;
    slot_tbl_access[58] = QMetaData::Public;
    slot_tbl[59].name = "zoomDefault()";
    slot_tbl[59].ptr = (QMember)ov1_59;
    slot_tbl_access[59] = QMetaData::Public;
    slot_tbl[60].name = "printFabric()";
    slot_tbl[60].ptr = (QMember)ov1_60;
    slot_tbl_access[60] = QMetaData::Public;
    slot_tbl[61].name = "closingSvFabricGUI()";
    slot_tbl[61].ptr = (QMember)ov1_61;
    slot_tbl_access[61] = QMetaData::Public;
    slot_tbl[62].name = "resizeEvent(QResizeEvent*)";
    slot_tbl[62].ptr = (QMember)ov1_62;
    slot_tbl_access[62] = QMetaData::Public;
    typedef void (SvFabricGUI::*m2_t0)();
    typedef void (QObject::*om2_t0)();
    typedef void (SvFabricGUI::*m2_t1)();
    typedef void (QObject::*om2_t1)();
    m2_t0 v2_0 = &SvFabricGUI::fabric_changed_signal;
    om2_t0 ov2_0 = (om2_t0)v2_0;
    m2_t1 v2_1 = &SvFabricGUI::setReadFormat_signal;
    om2_t1 ov2_1 = (om2_t1)v2_1;
    QMetaData *signal_tbl = QMetaObject::new_metadata(2);
    signal_tbl[0].name = "fabric_changed_signal()";
    signal_tbl[0].ptr = (QMember)ov2_0;
    signal_tbl[1].name = "setReadFormat_signal()";
    signal_tbl[1].ptr = (QMember)ov2_1;
    metaObj = QMetaObject::new_metaobject(
	"SvFabricGUI", "QWidget",
	slot_tbl, 63,
	signal_tbl, 2,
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

// SIGNAL fabric_changed_signal
void SvFabricGUI::fabric_changed_signal()
{
    activate_signal( "fabric_changed_signal()" );
}

// SIGNAL setReadFormat_signal
void SvFabricGUI::setReadFormat_signal()
{
    activate_signal( "setReadFormat_signal()" );
}
