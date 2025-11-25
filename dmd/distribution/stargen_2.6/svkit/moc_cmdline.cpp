/****************************************************************************
** SvCommandLine meta object code from reading C++ file 'cmdline.h'
**
** Created: Wed Jul 19 07:50:04 2006
**      by: The Qt MOC ($Id: qt/src/moc/moc.y   2.3.0   edited 2001-02-20 $)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#if !defined(Q_MOC_OUTPUT_REVISION)
#define Q_MOC_OUTPUT_REVISION 9
#elif Q_MOC_OUTPUT_REVISION != 9
#error "Moc format conflict - please regenerate all moc files"
#endif

#include "cmdline.h"
#include <qmetaobject.h>
#include <qapplication.h>



const char *SvCommandLine::className() const
{
    return "SvCommandLine";
}

QMetaObject *SvCommandLine::metaObj = 0;

void SvCommandLine::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(QMultiLineEdit::className(), "QMultiLineEdit") != 0 )
	badSuperclassWarning("SvCommandLine","QMultiLineEdit");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString SvCommandLine::tr(const char* s)
{
    return qApp->translate( "SvCommandLine", s, 0 );
}

QString SvCommandLine::tr(const char* s, const char * c)
{
    return qApp->translate( "SvCommandLine", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* SvCommandLine::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) QMultiLineEdit::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    typedef const QString (SvCommandLine::*m1_t0)(int);
    typedef const QString (QObject::*om1_t0)(int);
    typedef const QString (SvCommandLine::*m1_t1)(int);
    typedef const QString (QObject::*om1_t1)(int);
    typedef const QString (SvCommandLine::*m1_t2)(const QString,int);
    typedef const QString (QObject::*om1_t2)(const QString,int);
    typedef bool (SvCommandLine::*m1_t3)(const QString);
    typedef bool (QObject::*om1_t3)(const QString);
    typedef void (SvCommandLine::*m1_t4)();
    typedef void (QObject::*om1_t4)();
    typedef void (SvCommandLine::*m1_t5)();
    typedef void (QObject::*om1_t5)();
    typedef void (SvCommandLine::*m1_t6)(QString);
    typedef void (QObject::*om1_t6)(QString);
    typedef int (SvCommandLine::*m1_t7)();
    typedef int (QObject::*om1_t7)();
    typedef int (SvCommandLine::*m1_t8)();
    typedef int (QObject::*om1_t8)();
    typedef void (SvCommandLine::*m1_t9)(QKeyEvent*);
    typedef void (QObject::*om1_t9)(QKeyEvent*);
    typedef void (SvCommandLine::*m1_t10)(QMouseEvent*);
    typedef void (QObject::*om1_t10)(QMouseEvent*);
    typedef void (SvCommandLine::*m1_t11)(QMouseEvent*);
    typedef void (QObject::*om1_t11)(QMouseEvent*);
    typedef void (SvCommandLine::*m1_t12)(QMouseEvent*);
    typedef void (QObject::*om1_t12)(QMouseEvent*);
    typedef void (SvCommandLine::*m1_t13)(QKeyEvent*);
    typedef void (QObject::*om1_t13)(QKeyEvent*);
    typedef void (SvCommandLine::*m1_t14)();
    typedef void (QObject::*om1_t14)();
    typedef void (SvCommandLine::*m1_t15)();
    typedef void (QObject::*om1_t15)();
    typedef void (SvCommandLine::*m1_t16)();
    typedef void (QObject::*om1_t16)();
    typedef void (SvCommandLine::*m1_t17)(const char*);
    typedef void (QObject::*om1_t17)(const char*);
    typedef void (SvCommandLine::*m1_t18)(const char*);
    typedef void (QObject::*om1_t18)(const char*);
    typedef void (SvCommandLine::*m1_t19)(QString,int);
    typedef void (QObject::*om1_t19)(QString,int);
    typedef void (SvCommandLine::*m1_t20)(QString);
    typedef void (QObject::*om1_t20)(QString);
    typedef QString *  (SvCommandLine::*m1_t21)(int);
    typedef QString *  (QObject::*om1_t21)(int);
    typedef bool (SvCommandLine::*m1_t22)();
    typedef bool (QObject::*om1_t22)();
    typedef bool (SvCommandLine::*m1_t23)(QString&);
    typedef bool (QObject::*om1_t23)(QString&);
    typedef void (SvCommandLine::*m1_t24)(int*,int*,int*);
    typedef void (QObject::*om1_t24)(int*,int*,int*);
    typedef void (SvCommandLine::*m1_t25)();
    typedef void (QObject::*om1_t25)();
    typedef void (SvCommandLine::*m1_t26)();
    typedef void (QObject::*om1_t26)();
    typedef void (SvCommandLine::*m1_t27)();
    typedef void (QObject::*om1_t27)();
    typedef void (SvCommandLine::*m1_t28)(int,int,int,int);
    typedef void (QObject::*om1_t28)(int,int,int,int);
    typedef void (SvCommandLine::*m1_t29)(int,int,int,int,U32*,int);
    typedef void (QObject::*om1_t29)(int,int,int,int,U32*,int);
    typedef void (SvCommandLine::*m1_t30)();
    typedef void (QObject::*om1_t30)();
    typedef void (SvCommandLine::*m1_t31)();
    typedef void (QObject::*om1_t31)();
    typedef void (SvCommandLine::*m1_t32)();
    typedef void (QObject::*om1_t32)();
    typedef void (SvCommandLine::*m1_t33)();
    typedef void (QObject::*om1_t33)();
    typedef bool (SvCommandLine::*m1_t34)(U32);
    typedef bool (QObject::*om1_t34)(U32);
    typedef void (SvCommandLine::*m1_t35)();
    typedef void (QObject::*om1_t35)();
    typedef void (SvCommandLine::*m1_t36)(U32,sg_spc_elp_t*,QString);
    typedef void (QObject::*om1_t36)(U32,sg_spc_elp_t*,QString);
    typedef void (SvCommandLine::*m1_t37)(int,sg_spc_elp_t*);
    typedef void (QObject::*om1_t37)(int,sg_spc_elp_t*);
    typedef void (SvCommandLine::*m1_t38)(sg_spc_elp_t*,QString);
    typedef void (QObject::*om1_t38)(sg_spc_elp_t*,QString);
    typedef void (SvCommandLine::*m1_t39)(QTextStream&,sg_spc_elp_t*,QString);
    typedef void (QObject::*om1_t39)(QTextStream&,sg_spc_elp_t*,QString);
    typedef void (SvCommandLine::*m1_t40)();
    typedef void (QObject::*om1_t40)();
    typedef void (SvCommandLine::*m1_t41)();
    typedef void (QObject::*om1_t41)();
    typedef void (SvCommandLine::*m1_t42)();
    typedef void (QObject::*om1_t42)();
    typedef void (SvCommandLine::*m1_t43)();
    typedef void (QObject::*om1_t43)();
    typedef int (SvCommandLine::*m1_t44)();
    typedef int (QObject::*om1_t44)();
    typedef void (SvCommandLine::*m1_t45)();
    typedef void (QObject::*om1_t45)();
    typedef void (SvCommandLine::*m1_t46)();
    typedef void (QObject::*om1_t46)();
    typedef void (SvCommandLine::*m1_t47)();
    typedef void (QObject::*om1_t47)();
    typedef void (SvCommandLine::*m1_t48)();
    typedef void (QObject::*om1_t48)();
    typedef void (SvCommandLine::*m1_t49)();
    typedef void (QObject::*om1_t49)();
    typedef int (SvCommandLine::*m1_t50)();
    typedef int (QObject::*om1_t50)();
    typedef int (SvCommandLine::*m1_t51)(U32);
    typedef int (QObject::*om1_t51)(U32);
    typedef int (SvCommandLine::*m1_t52)();
    typedef int (QObject::*om1_t52)();
    typedef int (SvCommandLine::*m1_t53)(U32,U8);
    typedef int (QObject::*om1_t53)(U32,U8);
    typedef U8 (SvCommandLine::*m1_t54)(U32);
    typedef U8 (QObject::*om1_t54)(U32);
    typedef void (SvCommandLine::*m1_t55)(U32,U8);
    typedef void (QObject::*om1_t55)(U32,U8);
    typedef void (SvCommandLine::*m1_t56)(U32&,U32&);
    typedef void (QObject::*om1_t56)(U32&,U32&);
    typedef void (SvCommandLine::*m1_t57)();
    typedef void (QObject::*om1_t57)();
    typedef void (SvCommandLine::*m1_t58)();
    typedef void (QObject::*om1_t58)();
    typedef void (SvCommandLine::*m1_t59)(rom_info_t*);
    typedef void (QObject::*om1_t59)(rom_info_t*);
    typedef void (SvCommandLine::*m1_t60)(rom_info_t*);
    typedef void (QObject::*om1_t60)(rom_info_t*);
    typedef void (SvCommandLine::*m1_t61)(rom_info_t*);
    typedef void (QObject::*om1_t61)(rom_info_t*);
    typedef void (SvCommandLine::*m1_t62)();
    typedef void (QObject::*om1_t62)();
    typedef U32 (SvCommandLine::*m1_t63)(U32);
    typedef U32 (QObject::*om1_t63)(U32);
    typedef void (SvCommandLine::*m1_t64)(U32,U32);
    typedef void (QObject::*om1_t64)(U32,U32);
    typedef void (SvCommandLine::*m1_t65)(U32,U32);
    typedef void (QObject::*om1_t65)(U32,U32);
    typedef void (SvCommandLine::*m1_t66)();
    typedef void (QObject::*om1_t66)();
    typedef void (SvCommandLine::*m1_t67)();
    typedef void (QObject::*om1_t67)();
    typedef void (SvCommandLine::*m1_t68)();
    typedef void (QObject::*om1_t68)();
    typedef void (SvCommandLine::*m1_t69)();
    typedef void (QObject::*om1_t69)();
    typedef void (SvCommandLine::*m1_t70)();
    typedef void (QObject::*om1_t70)();
    typedef void (SvCommandLine::*m1_t71)();
    typedef void (QObject::*om1_t71)();
    typedef void (SvCommandLine::*m1_t72)();
    typedef void (QObject::*om1_t72)();
    typedef void (SvCommandLine::*m1_t73)();
    typedef void (QObject::*om1_t73)();
    typedef void (SvCommandLine::*m1_t74)();
    typedef void (QObject::*om1_t74)();
    typedef void (SvCommandLine::*m1_t75)();
    typedef void (QObject::*om1_t75)();
    typedef void (SvCommandLine::*m1_t76)();
    typedef void (QObject::*om1_t76)();
    typedef void (SvCommandLine::*m1_t77)();
    typedef void (QObject::*om1_t77)();
    typedef void (SvCommandLine::*m1_t78)();
    typedef void (QObject::*om1_t78)();
    typedef S8 (SvCommandLine::*m1_t79)(QString,PU32);
    typedef S8 (QObject::*om1_t79)(QString,PU32);
    m1_t0 v1_0 = &SvCommandLine::getParameter;
    om1_t0 ov1_0 = (om1_t0)v1_0;
    m1_t1 v1_1 = &SvCommandLine::getCommand;
    om1_t1 ov1_1 = (om1_t1)v1_1;
    m1_t2 v1_2 = &SvCommandLine::getArgument;
    om1_t2 ov1_2 = (om1_t2)v1_2;
    m1_t3 v1_3 = &SvCommandLine::isSwitch;
    om1_t3 ov1_3 = (om1_t3)v1_3;
    m1_t4 v1_4 = &SvCommandLine::setParameters;
    om1_t4 ov1_4 = (om1_t4)v1_4;
    m1_t5 v1_5 = &SvCommandLine::initCommands;
    om1_t5 ov1_5 = (om1_t5)v1_5;
    m1_t6 v1_6 = &SvCommandLine::parseParameters;
    om1_t6 ov1_6 = (om1_t6)v1_6;
    m1_t7 v1_7 = &SvCommandLine::numParameters;
    om1_t7 ov1_7 = (om1_t7)v1_7;
    m1_t8 v1_8 = &SvCommandLine::numCommand;
    om1_t8 ov1_8 = (om1_t8)v1_8;
    m1_t9 v1_9 = &SvCommandLine::keyPressEvent;
    om1_t9 ov1_9 = (om1_t9)v1_9;
    m1_t10 v1_10 = &SvCommandLine::mousePressEvent;
    om1_t10 ov1_10 = (om1_t10)v1_10;
    m1_t11 v1_11 = &SvCommandLine::mouseMoveEvent;
    om1_t11 ov1_11 = (om1_t11)v1_11;
    m1_t12 v1_12 = &SvCommandLine::mouseReleaseEvent;
    om1_t12 ov1_12 = (om1_t12)v1_12;
    m1_t13 v1_13 = &SvCommandLine::keyReleaseEvent;
    om1_t13 ov1_13 = (om1_t13)v1_13;
    m1_t14 v1_14 = &SvCommandLine::windowUp;
    om1_t14 ov1_14 = (om1_t14)v1_14;
    m1_t15 v1_15 = &SvCommandLine::windowDown;
    om1_t15 ov1_15 = (om1_t15)v1_15;
    m1_t16 v1_16 = &SvCommandLine::cursor_back;
    om1_t16 ov1_16 = (om1_t16)v1_16;
    m1_t17 v1_17 = &SvCommandLine::readScript;
    om1_t17 ov1_17 = (om1_t17)v1_17;
    m1_t18 v1_18 = &SvCommandLine::load;
    om1_t18 ov1_18 = (om1_t18)v1_18;
    m1_t19 v1_19 = &SvCommandLine::readFile;
    om1_t19 ov1_19 = (om1_t19)v1_19;
    m1_t20 v1_20 = &SvCommandLine::saveText;
    om1_t20 ov1_20 = (om1_t20)v1_20;
    m1_t21 v1_21 = &SvCommandLine::getStringLine;
    om1_t21 ov1_21 = (om1_t21)v1_21;
    m1_t22 v1_22 = &SvCommandLine::kbhit;
    om1_t22 ov1_22 = (om1_t22)v1_22;
    m1_t23 v1_23 = &SvCommandLine::ifKnownDevice;
    om1_t23 ov1_23 = (om1_t23)v1_23;
    m1_t24 v1_24 = &SvCommandLine::setDeviceInfo;
    om1_t24 ov1_24 = (om1_t24)v1_24;
    m1_t25 v1_25 = &SvCommandLine::processComLine;
    om1_t25 ov1_25 = (om1_t25)v1_25;
    m1_t26 v1_26 = &SvCommandLine::printParameters;
    om1_t26 ov1_26 = (om1_t26)v1_26;
    m1_t27 v1_27 = &SvCommandLine::reg_command;
    om1_t27 ov1_27 = (om1_t27)v1_27;
    m1_t28 v1_28 = &SvCommandLine::read_write_reg;
    om1_t28 ov1_28 = (om1_t28)v1_28;
    m1_t29 v1_29 = &SvCommandLine::ioctl_read_write_reg;
    om1_t29 ov1_29 = (om1_t29)v1_29;
    m1_t30 v1_30 = &SvCommandLine::getOffsetAndValue;
    om1_t30 ov1_30 = (om1_t30)v1_30;
    m1_t31 v1_31 = &SvCommandLine::conn_command;
    om1_t31 ov1_31 = (om1_t31)v1_31;
    m1_t32 v1_32 = &SvCommandLine::mcast_command;
    om1_t32 ov1_32 = (om1_t32)v1_32;
    m1_t33 v1_33 = &SvCommandLine::graph_command;
    om1_t33 ov1_33 = (om1_t33)v1_33;
    m1_t34 v1_34 = &SvCommandLine::isFidInTheGraph;
    om1_t34 ov1_34 = (om1_t34)v1_34;
    m1_t35 v1_35 = &SvCommandLine::elp_command;
    om1_t35 ov1_35 = (om1_t35)v1_35;
    m1_t36 v1_36 = &SvCommandLine::showElpEntry;
    om1_t36 ov1_36 = (om1_t36)v1_36;
    m1_t37 v1_37 = &SvCommandLine::showSTElpTable;
    om1_t37 ov1_37 = (om1_t37)v1_37;
    m1_t38 v1_38 = &SvCommandLine::showElpTable;
    om1_t38 ov1_38 = (om1_t38)v1_38;
    m1_t39 v1_39 = &SvCommandLine::showElpTables;
    om1_t39 ov1_39 = (om1_t39)v1_39;
    m1_t40 v1_40 = &SvCommandLine::blink_command;
    om1_t40 ov1_40 = (om1_t40)v1_40;
    m1_t41 v1_41 = &SvCommandLine::stop_blink_command;
    om1_t41 ov1_41 = (om1_t41)v1_41;
    m1_t42 v1_42 = &SvCommandLine::quit_Blink_Command;
    om1_t42 ov1_42 = (om1_t42)v1_42;
    m1_t43 v1_43 = &SvCommandLine::blinkTheLid;
    om1_t43 ov1_43 = (om1_t43)v1_43;
    m1_t44 v1_44 = &SvCommandLine::execute_goback;
    om1_t44 ov1_44 = (om1_t44)v1_44;
    m1_t45 v1_45 = &SvCommandLine::loop_command;
    om1_t45 ov1_45 = (om1_t45)v1_45;
    m1_t46 v1_46 = &SvCommandLine::stopLoopCommand;
    om1_t46 ov1_46 = (om1_t46)v1_46;
    m1_t47 v1_47 = &SvCommandLine::quitLoopCommand;
    om1_t47 ov1_47 = (om1_t47)v1_47;
    m1_t48 v1_48 = &SvCommandLine::flash_command;
    om1_t48 ov1_48 = (om1_t48)v1_48;
    m1_t49 v1_49 = &SvCommandLine::flash_image;
    om1_t49 ov1_49 = (om1_t49)v1_49;
    m1_t50 v1_50 = &SvCommandLine::flash_erase;
    om1_t50 ov1_50 = (om1_t50)v1_50;
    m1_t51 v1_51 = &SvCommandLine::flash_erase_block;
    om1_t51 ov1_51 = (om1_t51)v1_51;
    m1_t52 v1_52 = &SvCommandLine::flash_read_vendor;
    om1_t52 ov1_52 = (om1_t52)v1_52;
    m1_t53 v1_53 = &SvCommandLine::flash_write_byte;
    om1_t53 ov1_53 = (om1_t53)v1_53;
    m1_t54 v1_54 = &SvCommandLine::aruba_flash_read;
    om1_t54 ov1_54 = (om1_t54)v1_54;
    m1_t55 v1_55 = &SvCommandLine::aruba_flash_write;
    om1_t55 ov1_55 = (om1_t55)v1_55;
    m1_t56 v1_56 = &SvCommandLine::setAddress;
    om1_t56 ov1_56 = (om1_t56)v1_56;
    m1_t57 v1_57 = &SvCommandLine::srom_command;
    om1_t57 ov1_57 = (om1_t57)v1_57;
    m1_t58 v1_58 = &SvCommandLine::usage;
    om1_t58 ov1_58 = (om1_t58)v1_58;
    m1_t59 v1_59 = &SvCommandLine::srom_verify;
    om1_t59 ov1_59 = (om1_t59)v1_59;
    m1_t60 v1_60 = &SvCommandLine::srom_write;
    om1_t60 ov1_60 = (om1_t60)v1_60;
    m1_t61 v1_61 = &SvCommandLine::srom_erase;
    om1_t61 ov1_61 = (om1_t61)v1_61;
    m1_t62 v1_62 = &SvCommandLine::srom_read;
    om1_t62 ov1_62 = (om1_t62)v1_62;
    m1_t63 v1_63 = &SvCommandLine::aruba_srom_read;
    om1_t63 ov1_63 = (om1_t63)v1_63;
    m1_t64 v1_64 = &SvCommandLine::aruba_srom_write;
    om1_t64 ov1_64 = (om1_t64)v1_64;
    m1_t65 v1_65 = &SvCommandLine::aruba_srom_erase;
    om1_t65 ov1_65 = (om1_t65)v1_65;
    m1_t66 v1_66 = &SvCommandLine::loop_bw_read;
    om1_t66 ov1_66 = (om1_t66)v1_66;
    m1_t67 v1_67 = &SvCommandLine::loop_sw_read;
    om1_t67 ov1_67 = (om1_t67)v1_67;
    m1_t68 v1_68 = &SvCommandLine::loop_dw_read;
    om1_t68 ov1_68 = (om1_t68)v1_68;
    m1_t69 v1_69 = &SvCommandLine::loop_bw_write;
    om1_t69 ov1_69 = (om1_t69)v1_69;
    m1_t70 v1_70 = &SvCommandLine::loop_sw_write;
    om1_t70 ov1_70 = (om1_t70)v1_70;
    m1_t71 v1_71 = &SvCommandLine::loop_dw_write;
    om1_t71 ov1_71 = (om1_t71)v1_71;
    m1_t72 v1_72 = &SvCommandLine::loop_bw_test;
    om1_t72 ov1_72 = (om1_t72)v1_72;
    m1_t73 v1_73 = &SvCommandLine::loop_sw_test;
    om1_t73 ov1_73 = (om1_t73)v1_73;
    m1_t74 v1_74 = &SvCommandLine::loop_dw_test;
    om1_t74 ov1_74 = (om1_t74)v1_74;
    m1_t75 v1_75 = &SvCommandLine::aruba_flash_read_timer;
    om1_t75 ov1_75 = (om1_t75)v1_75;
    m1_t76 v1_76 = &SvCommandLine::aruba_flash_write_timer;
    om1_t76 ov1_76 = (om1_t76)v1_76;
    m1_t77 v1_77 = &SvCommandLine::flash_write_byte_timer;
    om1_t77 ov1_77 = (om1_t77)v1_77;
    m1_t78 v1_78 = &SvCommandLine::flash_erase_block_timer;
    om1_t78 ov1_78 = (om1_t78)v1_78;
    m1_t79 v1_79 = &SvCommandLine::ParseFID;
    om1_t79 ov1_79 = (om1_t79)v1_79;
    QMetaData *slot_tbl = QMetaObject::new_metadata(80);
    QMetaData::Access *slot_tbl_access = QMetaObject::new_metaaccess(80);
    slot_tbl[0].name = "getParameter(int)";
    slot_tbl[0].ptr = (QMember)ov1_0;
    slot_tbl_access[0] = QMetaData::Public;
    slot_tbl[1].name = "getCommand(int)";
    slot_tbl[1].ptr = (QMember)ov1_1;
    slot_tbl_access[1] = QMetaData::Public;
    slot_tbl[2].name = "getArgument(const QString,int)";
    slot_tbl[2].ptr = (QMember)ov1_2;
    slot_tbl_access[2] = QMetaData::Public;
    slot_tbl[3].name = "isSwitch(const QString)";
    slot_tbl[3].ptr = (QMember)ov1_3;
    slot_tbl_access[3] = QMetaData::Public;
    slot_tbl[4].name = "setParameters()";
    slot_tbl[4].ptr = (QMember)ov1_4;
    slot_tbl_access[4] = QMetaData::Public;
    slot_tbl[5].name = "initCommands()";
    slot_tbl[5].ptr = (QMember)ov1_5;
    slot_tbl_access[5] = QMetaData::Public;
    slot_tbl[6].name = "parseParameters(QString)";
    slot_tbl[6].ptr = (QMember)ov1_6;
    slot_tbl_access[6] = QMetaData::Public;
    slot_tbl[7].name = "numParameters()";
    slot_tbl[7].ptr = (QMember)ov1_7;
    slot_tbl_access[7] = QMetaData::Public;
    slot_tbl[8].name = "numCommand()";
    slot_tbl[8].ptr = (QMember)ov1_8;
    slot_tbl_access[8] = QMetaData::Public;
    slot_tbl[9].name = "keyPressEvent(QKeyEvent*)";
    slot_tbl[9].ptr = (QMember)ov1_9;
    slot_tbl_access[9] = QMetaData::Public;
    slot_tbl[10].name = "mousePressEvent(QMouseEvent*)";
    slot_tbl[10].ptr = (QMember)ov1_10;
    slot_tbl_access[10] = QMetaData::Public;
    slot_tbl[11].name = "mouseMoveEvent(QMouseEvent*)";
    slot_tbl[11].ptr = (QMember)ov1_11;
    slot_tbl_access[11] = QMetaData::Public;
    slot_tbl[12].name = "mouseReleaseEvent(QMouseEvent*)";
    slot_tbl[12].ptr = (QMember)ov1_12;
    slot_tbl_access[12] = QMetaData::Public;
    slot_tbl[13].name = "keyReleaseEvent(QKeyEvent*)";
    slot_tbl[13].ptr = (QMember)ov1_13;
    slot_tbl_access[13] = QMetaData::Public;
    slot_tbl[14].name = "windowUp()";
    slot_tbl[14].ptr = (QMember)ov1_14;
    slot_tbl_access[14] = QMetaData::Public;
    slot_tbl[15].name = "windowDown()";
    slot_tbl[15].ptr = (QMember)ov1_15;
    slot_tbl_access[15] = QMetaData::Public;
    slot_tbl[16].name = "cursor_back()";
    slot_tbl[16].ptr = (QMember)ov1_16;
    slot_tbl_access[16] = QMetaData::Public;
    slot_tbl[17].name = "readScript(const char*)";
    slot_tbl[17].ptr = (QMember)ov1_17;
    slot_tbl_access[17] = QMetaData::Public;
    slot_tbl[18].name = "load(const char*)";
    slot_tbl[18].ptr = (QMember)ov1_18;
    slot_tbl_access[18] = QMetaData::Public;
    slot_tbl[19].name = "readFile(QString,int)";
    slot_tbl[19].ptr = (QMember)ov1_19;
    slot_tbl_access[19] = QMetaData::Public;
    slot_tbl[20].name = "saveText(QString)";
    slot_tbl[20].ptr = (QMember)ov1_20;
    slot_tbl_access[20] = QMetaData::Public;
    slot_tbl[21].name = "getStringLine(int)";
    slot_tbl[21].ptr = (QMember)ov1_21;
    slot_tbl_access[21] = QMetaData::Public;
    slot_tbl[22].name = "kbhit()";
    slot_tbl[22].ptr = (QMember)ov1_22;
    slot_tbl_access[22] = QMetaData::Public;
    slot_tbl[23].name = "ifKnownDevice(QString&)";
    slot_tbl[23].ptr = (QMember)ov1_23;
    slot_tbl_access[23] = QMetaData::Public;
    slot_tbl[24].name = "setDeviceInfo(int*,int*,int*)";
    slot_tbl[24].ptr = (QMember)ov1_24;
    slot_tbl_access[24] = QMetaData::Public;
    slot_tbl[25].name = "processComLine()";
    slot_tbl[25].ptr = (QMember)ov1_25;
    slot_tbl_access[25] = QMetaData::Public;
    slot_tbl[26].name = "printParameters()";
    slot_tbl[26].ptr = (QMember)ov1_26;
    slot_tbl_access[26] = QMetaData::Public;
    slot_tbl[27].name = "reg_command()";
    slot_tbl[27].ptr = (QMember)ov1_27;
    slot_tbl_access[27] = QMetaData::Public;
    slot_tbl[28].name = "read_write_reg(int,int,int,int)";
    slot_tbl[28].ptr = (QMember)ov1_28;
    slot_tbl_access[28] = QMetaData::Public;
    slot_tbl[29].name = "ioctl_read_write_reg(int,int,int,int,U32*,int)";
    slot_tbl[29].ptr = (QMember)ov1_29;
    slot_tbl_access[29] = QMetaData::Public;
    slot_tbl[30].name = "getOffsetAndValue()";
    slot_tbl[30].ptr = (QMember)ov1_30;
    slot_tbl_access[30] = QMetaData::Public;
    slot_tbl[31].name = "conn_command()";
    slot_tbl[31].ptr = (QMember)ov1_31;
    slot_tbl_access[31] = QMetaData::Public;
    slot_tbl[32].name = "mcast_command()";
    slot_tbl[32].ptr = (QMember)ov1_32;
    slot_tbl_access[32] = QMetaData::Public;
    slot_tbl[33].name = "graph_command()";
    slot_tbl[33].ptr = (QMember)ov1_33;
    slot_tbl_access[33] = QMetaData::Public;
    slot_tbl[34].name = "isFidInTheGraph(U32)";
    slot_tbl[34].ptr = (QMember)ov1_34;
    slot_tbl_access[34] = QMetaData::Public;
    slot_tbl[35].name = "elp_command()";
    slot_tbl[35].ptr = (QMember)ov1_35;
    slot_tbl_access[35] = QMetaData::Public;
    slot_tbl[36].name = "showElpEntry(U32,sg_spc_elp_t*,QString)";
    slot_tbl[36].ptr = (QMember)ov1_36;
    slot_tbl_access[36] = QMetaData::Public;
    slot_tbl[37].name = "showSTElpTable(int,sg_spc_elp_t*)";
    slot_tbl[37].ptr = (QMember)ov1_37;
    slot_tbl_access[37] = QMetaData::Public;
    slot_tbl[38].name = "showElpTable(sg_spc_elp_t*,QString)";
    slot_tbl[38].ptr = (QMember)ov1_38;
    slot_tbl_access[38] = QMetaData::Public;
    slot_tbl[39].name = "showElpTables(QTextStream&,sg_spc_elp_t*,QString)";
    slot_tbl[39].ptr = (QMember)ov1_39;
    slot_tbl_access[39] = QMetaData::Public;
    slot_tbl[40].name = "blink_command()";
    slot_tbl[40].ptr = (QMember)ov1_40;
    slot_tbl_access[40] = QMetaData::Public;
    slot_tbl[41].name = "stop_blink_command()";
    slot_tbl[41].ptr = (QMember)ov1_41;
    slot_tbl_access[41] = QMetaData::Public;
    slot_tbl[42].name = "quit_Blink_Command()";
    slot_tbl[42].ptr = (QMember)ov1_42;
    slot_tbl_access[42] = QMetaData::Public;
    slot_tbl[43].name = "blinkTheLid()";
    slot_tbl[43].ptr = (QMember)ov1_43;
    slot_tbl_access[43] = QMetaData::Public;
    slot_tbl[44].name = "execute_goback()";
    slot_tbl[44].ptr = (QMember)ov1_44;
    slot_tbl_access[44] = QMetaData::Public;
    slot_tbl[45].name = "loop_command()";
    slot_tbl[45].ptr = (QMember)ov1_45;
    slot_tbl_access[45] = QMetaData::Public;
    slot_tbl[46].name = "stopLoopCommand()";
    slot_tbl[46].ptr = (QMember)ov1_46;
    slot_tbl_access[46] = QMetaData::Public;
    slot_tbl[47].name = "quitLoopCommand()";
    slot_tbl[47].ptr = (QMember)ov1_47;
    slot_tbl_access[47] = QMetaData::Public;
    slot_tbl[48].name = "flash_command()";
    slot_tbl[48].ptr = (QMember)ov1_48;
    slot_tbl_access[48] = QMetaData::Public;
    slot_tbl[49].name = "flash_image()";
    slot_tbl[49].ptr = (QMember)ov1_49;
    slot_tbl_access[49] = QMetaData::Public;
    slot_tbl[50].name = "flash_erase()";
    slot_tbl[50].ptr = (QMember)ov1_50;
    slot_tbl_access[50] = QMetaData::Public;
    slot_tbl[51].name = "flash_erase_block(U32)";
    slot_tbl[51].ptr = (QMember)ov1_51;
    slot_tbl_access[51] = QMetaData::Public;
    slot_tbl[52].name = "flash_read_vendor()";
    slot_tbl[52].ptr = (QMember)ov1_52;
    slot_tbl_access[52] = QMetaData::Public;
    slot_tbl[53].name = "flash_write_byte(U32,U8)";
    slot_tbl[53].ptr = (QMember)ov1_53;
    slot_tbl_access[53] = QMetaData::Public;
    slot_tbl[54].name = "aruba_flash_read(U32)";
    slot_tbl[54].ptr = (QMember)ov1_54;
    slot_tbl_access[54] = QMetaData::Public;
    slot_tbl[55].name = "aruba_flash_write(U32,U8)";
    slot_tbl[55].ptr = (QMember)ov1_55;
    slot_tbl_access[55] = QMetaData::Public;
    slot_tbl[56].name = "setAddress(U32&,U32&)";
    slot_tbl[56].ptr = (QMember)ov1_56;
    slot_tbl_access[56] = QMetaData::Public;
    slot_tbl[57].name = "srom_command()";
    slot_tbl[57].ptr = (QMember)ov1_57;
    slot_tbl_access[57] = QMetaData::Public;
    slot_tbl[58].name = "usage()";
    slot_tbl[58].ptr = (QMember)ov1_58;
    slot_tbl_access[58] = QMetaData::Public;
    slot_tbl[59].name = "srom_verify(rom_info_t*)";
    slot_tbl[59].ptr = (QMember)ov1_59;
    slot_tbl_access[59] = QMetaData::Public;
    slot_tbl[60].name = "srom_write(rom_info_t*)";
    slot_tbl[60].ptr = (QMember)ov1_60;
    slot_tbl_access[60] = QMetaData::Public;
    slot_tbl[61].name = "srom_erase(rom_info_t*)";
    slot_tbl[61].ptr = (QMember)ov1_61;
    slot_tbl_access[61] = QMetaData::Public;
    slot_tbl[62].name = "srom_read()";
    slot_tbl[62].ptr = (QMember)ov1_62;
    slot_tbl_access[62] = QMetaData::Public;
    slot_tbl[63].name = "aruba_srom_read(U32)";
    slot_tbl[63].ptr = (QMember)ov1_63;
    slot_tbl_access[63] = QMetaData::Public;
    slot_tbl[64].name = "aruba_srom_write(U32,U32)";
    slot_tbl[64].ptr = (QMember)ov1_64;
    slot_tbl_access[64] = QMetaData::Public;
    slot_tbl[65].name = "aruba_srom_erase(U32,U32)";
    slot_tbl[65].ptr = (QMember)ov1_65;
    slot_tbl_access[65] = QMetaData::Public;
    slot_tbl[66].name = "loop_bw_read()";
    slot_tbl[66].ptr = (QMember)ov1_66;
    slot_tbl_access[66] = QMetaData::Public;
    slot_tbl[67].name = "loop_sw_read()";
    slot_tbl[67].ptr = (QMember)ov1_67;
    slot_tbl_access[67] = QMetaData::Public;
    slot_tbl[68].name = "loop_dw_read()";
    slot_tbl[68].ptr = (QMember)ov1_68;
    slot_tbl_access[68] = QMetaData::Public;
    slot_tbl[69].name = "loop_bw_write()";
    slot_tbl[69].ptr = (QMember)ov1_69;
    slot_tbl_access[69] = QMetaData::Public;
    slot_tbl[70].name = "loop_sw_write()";
    slot_tbl[70].ptr = (QMember)ov1_70;
    slot_tbl_access[70] = QMetaData::Public;
    slot_tbl[71].name = "loop_dw_write()";
    slot_tbl[71].ptr = (QMember)ov1_71;
    slot_tbl_access[71] = QMetaData::Public;
    slot_tbl[72].name = "loop_bw_test()";
    slot_tbl[72].ptr = (QMember)ov1_72;
    slot_tbl_access[72] = QMetaData::Public;
    slot_tbl[73].name = "loop_sw_test()";
    slot_tbl[73].ptr = (QMember)ov1_73;
    slot_tbl_access[73] = QMetaData::Public;
    slot_tbl[74].name = "loop_dw_test()";
    slot_tbl[74].ptr = (QMember)ov1_74;
    slot_tbl_access[74] = QMetaData::Public;
    slot_tbl[75].name = "aruba_flash_read_timer()";
    slot_tbl[75].ptr = (QMember)ov1_75;
    slot_tbl_access[75] = QMetaData::Public;
    slot_tbl[76].name = "aruba_flash_write_timer()";
    slot_tbl[76].ptr = (QMember)ov1_76;
    slot_tbl_access[76] = QMetaData::Public;
    slot_tbl[77].name = "flash_write_byte_timer()";
    slot_tbl[77].ptr = (QMember)ov1_77;
    slot_tbl_access[77] = QMetaData::Public;
    slot_tbl[78].name = "flash_erase_block_timer()";
    slot_tbl[78].ptr = (QMember)ov1_78;
    slot_tbl_access[78] = QMetaData::Public;
    slot_tbl[79].name = "ParseFID(QString,PU32)";
    slot_tbl[79].ptr = (QMember)ov1_79;
    slot_tbl_access[79] = QMetaData::Public;
    typedef void (SvCommandLine::*m2_t0)(int,int,int,int);
    typedef void (QObject::*om2_t0)(int,int,int,int);
    typedef void (SvCommandLine::*m2_t1)();
    typedef void (QObject::*om2_t1)();
    m2_t0 v2_0 = &SvCommandLine::loop_signal;
    om2_t0 ov2_0 = (om2_t0)v2_0;
    m2_t1 v2_1 = &SvCommandLine::height_Changed_signal;
    om2_t1 ov2_1 = (om2_t1)v2_1;
    QMetaData *signal_tbl = QMetaObject::new_metadata(2);
    signal_tbl[0].name = "loop_signal(int,int,int,int)";
    signal_tbl[0].ptr = (QMember)ov2_0;
    signal_tbl[1].name = "height_Changed_signal()";
    signal_tbl[1].ptr = (QMember)ov2_1;
    metaObj = QMetaObject::new_metaobject(
	"SvCommandLine", "QMultiLineEdit",
	slot_tbl, 80,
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

#include <qobjectdefs.h>
#include <qsignalslotimp.h>

// SIGNAL loop_signal
void SvCommandLine::loop_signal( int t0, int t1, int t2, int t3 )
{
    // No builtin function for signal parameter type int,int,int,int
    QConnectionList *clist = receivers("loop_signal(int,int,int,int)");
    if ( !clist || signalsBlocked() )
	return;
    typedef void (QObject::*RT0)();
    typedef void (QObject::*RT1)(int);
    typedef void (QObject::*RT2)(int,int);
    typedef void (QObject::*RT3)(int,int,int);
    typedef void (QObject::*RT4)(int,int,int,int);
    RT0 r0;
    RT1 r1;
    RT2 r2;
    RT3 r3;
    RT4 r4;
    QConnectionListIt it(*clist);
    QConnection   *c;
    QSenderObject *object;
    while ( (c=it.current()) ) {
	++it;
	object = (QSenderObject*)c->object();
	object->setSender( this );
	switch ( c->numArgs() ) {
	    case 0:
#ifdef Q_FP_CCAST_BROKEN
		r0 = reinterpret_cast<RT0>(*(c->member()));
#else
		r0 = (RT0)*(c->member());
#endif
		(object->*r0)();
		break;
	    case 1:
#ifdef Q_FP_CCAST_BROKEN
		r1 = reinterpret_cast<RT1>(*(c->member()));
#else
		r1 = (RT1)*(c->member());
#endif
		(object->*r1)(t0);
		break;
	    case 2:
#ifdef Q_FP_CCAST_BROKEN
		r2 = reinterpret_cast<RT2>(*(c->member()));
#else
		r2 = (RT2)*(c->member());
#endif
		(object->*r2)(t0, t1);
		break;
	    case 3:
#ifdef Q_FP_CCAST_BROKEN
		r3 = reinterpret_cast<RT3>(*(c->member()));
#else
		r3 = (RT3)*(c->member());
#endif
		(object->*r3)(t0, t1, t2);
		break;
	    case 4:
#ifdef Q_FP_CCAST_BROKEN
		r4 = reinterpret_cast<RT4>(*(c->member()));
#else
		r4 = (RT4)*(c->member());
#endif
		(object->*r4)(t0, t1, t2, t3);
		break;
	}
    }
}

// SIGNAL height_Changed_signal
void SvCommandLine::height_Changed_signal()
{
    activate_signal( "height_Changed_signal()" );
}
