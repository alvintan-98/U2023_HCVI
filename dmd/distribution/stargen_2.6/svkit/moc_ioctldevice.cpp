/****************************************************************************
** Blink meta object code from reading C++ file 'ioctldevice.h'
**
** Created: Wed Jul 19 07:50:15 2006
**      by: The Qt MOC ($Id: qt/src/moc/moc.y   2.3.0   edited 2001-02-20 $)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#if !defined(Q_MOC_OUTPUT_REVISION)
#define Q_MOC_OUTPUT_REVISION 9
#elif Q_MOC_OUTPUT_REVISION != 9
#error "Moc format conflict - please regenerate all moc files"
#endif

#include "ioctldevice.h"
#include <qmetaobject.h>
#include <qapplication.h>



const char *Blink::className() const
{
    return "Blink";
}

QMetaObject *Blink::metaObj = 0;

void Blink::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(QTimer::className(), "QTimer") != 0 )
	badSuperclassWarning("Blink","QTimer");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString Blink::tr(const char* s)
{
    return qApp->translate( "Blink", s, 0 );
}

QString Blink::tr(const char* s, const char * c)
{
    return qApp->translate( "Blink", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* Blink::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) QTimer::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    QMetaData::Access *slot_tbl_access = 0;
    metaObj = QMetaObject::new_metaobject(
	"Blink", "QTimer",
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


const char *ModalDialog::className() const
{
    return "ModalDialog";
}

QMetaObject *ModalDialog::metaObj = 0;

void ModalDialog::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(QDialog::className(), "QDialog") != 0 )
	badSuperclassWarning("ModalDialog","QDialog");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString ModalDialog::tr(const char* s)
{
    return qApp->translate( "ModalDialog", s, 0 );
}

QString ModalDialog::tr(const char* s, const char * c)
{
    return qApp->translate( "ModalDialog", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* ModalDialog::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) QDialog::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    typedef void (ModalDialog::*m1_t0)();
    typedef void (QObject::*om1_t0)();
    typedef void (ModalDialog::*m1_t1)(int);
    typedef void (QObject::*om1_t1)(int);
    typedef void (ModalDialog::*m1_t2)(WFlags);
    typedef void (QObject::*om1_t2)(WFlags);
    m1_t0 v1_0 = &ModalDialog::modalaccept;
    om1_t0 ov1_0 = (om1_t0)v1_0;
    m1_t1 v1_1 = &ModalDialog::modaldone;
    om1_t1 ov1_1 = (om1_t1)v1_1;
    m1_t2 v1_2 = &ModalDialog::set_WFlags;
    om1_t2 ov1_2 = (om1_t2)v1_2;
    QMetaData *slot_tbl = QMetaObject::new_metadata(3);
    QMetaData::Access *slot_tbl_access = QMetaObject::new_metaaccess(3);
    slot_tbl[0].name = "modalaccept()";
    slot_tbl[0].ptr = (QMember)ov1_0;
    slot_tbl_access[0] = QMetaData::Public;
    slot_tbl[1].name = "modaldone(int)";
    slot_tbl[1].ptr = (QMember)ov1_1;
    slot_tbl_access[1] = QMetaData::Public;
    slot_tbl[2].name = "set_WFlags(WFlags)";
    slot_tbl[2].ptr = (QMember)ov1_2;
    slot_tbl_access[2] = QMetaData::Public;
    metaObj = QMetaObject::new_metaobject(
	"ModalDialog", "QDialog",
	slot_tbl, 3,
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


const char *SvClient::className() const
{
    return "SvClient";
}

QMetaObject *SvClient::metaObj = 0;

void SvClient::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(QWidget::className(), "QWidget") != 0 )
	badSuperclassWarning("SvClient","QWidget");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString SvClient::tr(const char* s)
{
    return qApp->translate( "SvClient", s, 0 );
}

QString SvClient::tr(const char* s, const char * c)
{
    return qApp->translate( "SvClient", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* SvClient::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) QWidget::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    typedef void (SvClient::*m1_t0)();
    typedef void (QObject::*om1_t0)();
    typedef void (SvClient::*m1_t1)();
    typedef void (QObject::*om1_t1)();
    typedef void (SvClient::*m1_t2)();
    typedef void (QObject::*om1_t2)();
    typedef void (SvClient::*m1_t3)();
    typedef void (QObject::*om1_t3)();
    typedef void (SvClient::*m1_t4)(const QObject*);
    typedef void (QObject::*om1_t4)(const QObject*);
    typedef void (SvClient::*m1_t5)(QString);
    typedef void (QObject::*om1_t5)(QString);
    typedef void (SvClient::*m1_t6)();
    typedef void (QObject::*om1_t6)();
    typedef void (SvClient::*m1_t7)();
    typedef void (QObject::*om1_t7)();
    typedef void (SvClient::*m1_t8)();
    typedef void (QObject::*om1_t8)();
    typedef void (SvClient::*m1_t9)(int);
    typedef void (QObject::*om1_t9)(int);
    typedef void (SvClient::*m1_t10)(U32);
    typedef void (QObject::*om1_t10)(U32);
    typedef void (SvClient::*m1_t11)(U32);
    typedef void (QObject::*om1_t11)(U32);
    typedef void (SvClient::*m1_t12)(U32*);
    typedef void (QObject::*om1_t12)(U32*);
    typedef void (SvClient::*m1_t13)(int*);
    typedef void (QObject::*om1_t13)(int*);
    typedef int (SvClient::*m1_t14)();
    typedef int (QObject::*om1_t14)();
    typedef int (SvClient::*m1_t15)();
    typedef int (QObject::*om1_t15)();
    typedef int (SvClient::*m1_t16)();
    typedef int (QObject::*om1_t16)();
    typedef int (SvClient::*m1_t17)();
    typedef int (QObject::*om1_t17)();
    typedef int (SvClient::*m1_t18)();
    typedef int (QObject::*om1_t18)();
    typedef void (SvClient::*m1_t19)(sg_spc_elp_t*);
    typedef void (QObject::*om1_t19)(sg_spc_elp_t*);
    typedef void (SvClient::*m1_t20)(sg_reg_val_ioctl_t*);
    typedef void (QObject::*om1_t20)(sg_reg_val_ioctl_t*);
    typedef void (SvClient::*m1_t21)(sg_reg_val_ioctl_t*);
    typedef void (QObject::*om1_t21)(sg_reg_val_ioctl_t*);
    typedef void (SvClient::*m1_t22)(sg_reg_val_ioctl_t*);
    typedef void (QObject::*om1_t22)(sg_reg_val_ioctl_t*);
    typedef void (SvClient::*m1_t23)(sg_get_nxt_node_ioctl_t*);
    typedef void (QObject::*om1_t23)(sg_get_nxt_node_ioctl_t*);
    typedef void (SvClient::*m1_t24)(sf_get_drvr_version_ioctl_t*);
    typedef void (QObject::*om1_t24)(sf_get_drvr_version_ioctl_t*);
    typedef void (SvClient::*m1_t25)(sg_get_lfid_ioctl_t*);
    typedef void (QObject::*om1_t25)(sg_get_lfid_ioctl_t*);
    typedef void (SvClient::*m1_t26)(sg_get_nxt_conn_ioctl_t*);
    typedef void (QObject::*om1_t26)(sg_get_nxt_conn_ioctl_t*);
    typedef void (SvClient::*m1_t27)(sg_make_conn_ioctl_t*);
    typedef void (QObject::*om1_t27)(sg_make_conn_ioctl_t*);
    typedef void (SvClient::*m1_t28)(sg_make_conn_ioctl_t*);
    typedef void (QObject::*om1_t28)(sg_make_conn_ioctl_t*);
    typedef void (SvClient::*m1_t29)(sg_remove_conn_ioctl_t*);
    typedef void (QObject::*om1_t29)(sg_remove_conn_ioctl_t*);
    typedef void (SvClient::*m1_t30)(sg_remove_conn_ioctl_t*);
    typedef void (QObject::*om1_t30)(sg_remove_conn_ioctl_t*);
    typedef void (SvClient::*m1_t31)(sg_get_path_ioctl_t*);
    typedef void (QObject::*om1_t31)(sg_get_path_ioctl_t*);
    typedef void (SvClient::*m1_t32)(sg_remove_conn_ioctl_t*);
    typedef void (QObject::*om1_t32)(sg_remove_conn_ioctl_t*);
    typedef void (SvClient::*m1_t33)(sf_get_path_list_ioctl_t*);
    typedef void (QObject::*om1_t33)(sf_get_path_list_ioctl_t*);
    typedef void (SvClient::*m1_t34)(sf_get_path_list_ioctl_t*);
    typedef void (QObject::*om1_t34)(sf_get_path_list_ioctl_t*);
    typedef void (SvClient::*m1_t35)(sg_path_spec_t*);
    typedef void (QObject::*om1_t35)(sg_path_spec_t*);
    typedef void (SvClient::*m1_t36)(sf_get_port_path_ioctl_t*);
    typedef void (QObject::*om1_t36)(sf_get_port_path_ioctl_t*);
    typedef void (SvClient::*m1_t37)(sf_get_nxt_mcast_group_ioctl_t*);
    typedef void (QObject::*om1_t37)(sf_get_nxt_mcast_group_ioctl_t*);
    typedef void (SvClient::*m1_t38)(sf_get_nxt_mcast_group_ioctl_t*);
    typedef void (QObject::*om1_t38)(sf_get_nxt_mcast_group_ioctl_t*);
    typedef void (SvClient::*m1_t39)(sf_get_nxt_mcast_group_ioctl_t*);
    typedef void (QObject::*om1_t39)(sf_get_nxt_mcast_group_ioctl_t*);
    typedef void (SvClient::*m1_t40)(sf_get_nxt_mcast_group_ioctl_t*);
    typedef void (QObject::*om1_t40)(sf_get_nxt_mcast_group_ioctl_t*);
    typedef void (SvClient::*m1_t41)(sg_make_mcast_ioctl_t*);
    typedef void (QObject::*om1_t41)(sg_make_mcast_ioctl_t*);
    typedef void (SvClient::*m1_t42)(sg_remove_mcast_ioctl_t*);
    typedef void (QObject::*om1_t42)(sg_remove_mcast_ioctl_t*);
    typedef void (SvClient::*m1_t43)(sg_make_mcast_ioctl_t*);
    typedef void (QObject::*om1_t43)(sg_make_mcast_ioctl_t*);
    typedef void (SvClient::*m1_t44)(sg_remove_mcast_ioctl_t*);
    typedef void (QObject::*om1_t44)(sg_remove_mcast_ioctl_t*);
    typedef int (SvClient::*m1_t45)(sg_reg_val_ioctl_t*);
    typedef int (QObject::*om1_t45)(sg_reg_val_ioctl_t*);
    typedef int (SvClient::*m1_t46)(sg_reg_val_ioctl_t*);
    typedef int (QObject::*om1_t46)(sg_reg_val_ioctl_t*);
    typedef int (SvClient::*m1_t47)(sg_get_nxt_node_ioctl_t*);
    typedef int (QObject::*om1_t47)(sg_get_nxt_node_ioctl_t*);
    typedef int (SvClient::*m1_t48)(sf_get_drvr_version_ioctl_t*);
    typedef int (QObject::*om1_t48)(sf_get_drvr_version_ioctl_t*);
    typedef int (SvClient::*m1_t49)(sg_get_lfid_ioctl_t*);
    typedef int (QObject::*om1_t49)(sg_get_lfid_ioctl_t*);
    typedef int (SvClient::*m1_t50)(Connections*,U32&,U32&,U32,U32,sg_conn_handle_t);
    typedef int (QObject::*om1_t50)(Connections*,U32&,U32&,U32,U32,sg_conn_handle_t);
    typedef int (SvClient::*m1_t51)(sg_make_conn_ioctl_t*);
    typedef int (QObject::*om1_t51)(sg_make_conn_ioctl_t*);
    typedef int (SvClient::*m1_t52)(sg_remove_conn_ioctl_t*);
    typedef int (QObject::*om1_t52)(sg_remove_conn_ioctl_t*);
    typedef int (SvClient::*m1_t53)(sg_get_path_ioctl_t*);
    typedef int (QObject::*om1_t53)(sg_get_path_ioctl_t*);
    typedef int (SvClient::*m1_t54)(sf_get_path_list_ioctl_t*);
    typedef int (QObject::*om1_t54)(sf_get_path_list_ioctl_t*);
    typedef int (SvClient::*m1_t55)(sf_get_port_path_ioctl_t*);
    typedef int (QObject::*om1_t55)(sf_get_port_path_ioctl_t*);
    typedef int (SvClient::*m1_t56)(sf_get_max_mcast_num_ioctl_t*);
    typedef int (QObject::*om1_t56)(sf_get_max_mcast_num_ioctl_t*);
    typedef int (SvClient::*m1_t57)(sf_get_nxt_mcast_group_ioctl_t*);
    typedef int (QObject::*om1_t57)(sf_get_nxt_mcast_group_ioctl_t*);
    typedef int (SvClient::*m1_t58)(sf_get_nxt_mcast_group_ioctl_t*);
    typedef int (QObject::*om1_t58)(sf_get_nxt_mcast_group_ioctl_t*);
    typedef int (SvClient::*m1_t59)(sg_make_mcast_ioctl_t*);
    typedef int (QObject::*om1_t59)(sg_make_mcast_ioctl_t*);
    typedef int (SvClient::*m1_t60)(sg_remove_mcast_ioctl_t*);
    typedef int (QObject::*om1_t60)(sg_remove_mcast_ioctl_t*);
    typedef U32 (SvClient::*m1_t61)();
    typedef U32 (QObject::*om1_t61)();
    typedef int (SvClient::*m1_t62)();
    typedef int (QObject::*om1_t62)();
    typedef int (SvClient::*m1_t63)();
    typedef int (QObject::*om1_t63)();
    typedef bool (SvClient::*m1_t64)();
    typedef bool (QObject::*om1_t64)();
    typedef U64 (SvClient::*m1_t65)(U64);
    typedef U64 (QObject::*om1_t65)(U64);
    typedef U64 (SvClient::*m1_t66)(U64);
    typedef U64 (QObject::*om1_t66)(U64);
    typedef QString (SvClient::*m1_t67)(int);
    typedef QString (QObject::*om1_t67)(int);
    typedef QString (SvClient::*m1_t68)();
    typedef QString (QObject::*om1_t68)();
    typedef QString (SvClient::*m1_t69)();
    typedef QString (QObject::*om1_t69)();
    m1_t0 v1_0 = &SvClient::socketConnected;
    om1_t0 ov1_0 = (om1_t0)v1_0;
    m1_t1 v1_1 = &SvClient::socketHostFound;
    om1_t1 ov1_1 = (om1_t1)v1_1;
    m1_t2 v1_2 = &SvClient::closeConnection;
    om1_t2 ov1_2 = (om1_t2)v1_2;
    m1_t3 v1_3 = &SvClient::socketReadyRead;
    om1_t3 ov1_3 = (om1_t3)v1_3;
    m1_t4 v1_4 = &SvClient::disconnectSocket;
    om1_t4 ov1_4 = (om1_t4)v1_4;
    m1_t5 v1_5 = &SvClient::sendToServer;
    om1_t5 ov1_5 = (om1_t5)v1_5;
    m1_t6 v1_6 = &SvClient::sendToServer;
    om1_t6 ov1_6 = (om1_t6)v1_6;
    m1_t7 v1_7 = &SvClient::socketClosed;
    om1_t7 ov1_7 = (om1_t7)v1_7;
    m1_t8 v1_8 = &SvClient::setByteOrder;
    om1_t8 ov1_8 = (om1_t8)v1_8;
    m1_t9 v1_9 = &SvClient::socketError;
    om1_t9 ov1_9 = (om1_t9)v1_9;
    m1_t10 v1_10 = &SvClient::clSleep;
    om1_t10 ov1_10 = (om1_t10)v1_10;
    m1_t11 v1_11 = &SvClient::write4bytes;
    om1_t11 ov1_11 = (om1_t11)v1_11;
    m1_t12 v1_12 = &SvClient::read4bytes;
    om1_t12 ov1_12 = (om1_t12)v1_12;
    m1_t13 v1_13 = &SvClient::read4bytes;
    om1_t13 ov1_13 = (om1_t13)v1_13;
    m1_t14 v1_14 = &SvClient::m_open;
    om1_t14 ov1_14 = (om1_t14)v1_14;
    m1_t15 v1_15 = &SvClient::m_close;
    om1_t15 ov1_15 = (om1_t15)v1_15;
    m1_t16 v1_16 = &SvClient::m_close_server_socket;
    om1_t16 ov1_16 = (om1_t16)v1_16;
    m1_t17 v1_17 = &SvClient::m_close_server_svagent;
    om1_t17 ov1_17 = (om1_t17)v1_17;
    m1_t18 v1_18 = &SvClient::m_flush;
    om1_t18 ov1_18 = (om1_t18)v1_18;
    m1_t19 v1_19 = &SvClient::read_elp;
    om1_t19 ov1_19 = (om1_t19)v1_19;
    m1_t20 v1_20 = &SvClient::write_reg;
    om1_t20 ov1_20 = (om1_t20)v1_20;
    m1_t21 v1_21 = &SvClient::write_reg_buffer;
    om1_t21 ov1_21 = (om1_t21)v1_21;
    m1_t22 v1_22 = &SvClient::read_reg_buffer;
    om1_t22 ov1_22 = (om1_t22)v1_22;
    m1_t23 v1_23 = &SvClient::read_node;
    om1_t23 ov1_23 = (om1_t23)v1_23;
    m1_t24 v1_24 = &SvClient::read_driver_version;
    om1_t24 ov1_24 = (om1_t24)v1_24;
    m1_t25 v1_25 = &SvClient::read_local_node;
    om1_t25 ov1_25 = (om1_t25)v1_25;
    m1_t26 v1_26 = &SvClient::read_conn;
    om1_t26 ov1_26 = (om1_t26)v1_26;
    m1_t27 v1_27 = &SvClient::write_make_conn;
    om1_t27 ov1_27 = (om1_t27)v1_27;
    m1_t28 v1_28 = &SvClient::read_make_conn;
    om1_t28 ov1_28 = (om1_t28)v1_28;
    m1_t29 v1_29 = &SvClient::write_drop_conn;
    om1_t29 ov1_29 = (om1_t29)v1_29;
    m1_t30 v1_30 = &SvClient::read_drop_conn;
    om1_t30 ov1_30 = (om1_t30)v1_30;
    m1_t31 v1_31 = &SvClient::write_path;
    om1_t31 ov1_31 = (om1_t31)v1_31;
    m1_t32 v1_32 = &SvClient::read_path;
    om1_t32 ov1_32 = (om1_t32)v1_32;
    m1_t33 v1_33 = &SvClient::write_paths;
    om1_t33 ov1_33 = (om1_t33)v1_33;
    m1_t34 v1_34 = &SvClient::read_path_list;
    om1_t34 ov1_34 = (om1_t34)v1_34;
    m1_t35 v1_35 = &SvClient::write_path_spec_src_dst_fid;
    om1_t35 ov1_35 = (om1_t35)v1_35;
    m1_t36 v1_36 = &SvClient::read_port_path;
    om1_t36 ov1_36 = (om1_t36)v1_36;
    m1_t37 v1_37 = &SvClient::write_mcast_group;
    om1_t37 ov1_37 = (om1_t37)v1_37;
    m1_t38 v1_38 = &SvClient::read_mcast_group;
    om1_t38 ov1_38 = (om1_t38)v1_38;
    m1_t39 v1_39 = &SvClient::write_mcast_group_member;
    om1_t39 ov1_39 = (om1_t39)v1_39;
    m1_t40 v1_40 = &SvClient::read_mcast_group_member;
    om1_t40 ov1_40 = (om1_t40)v1_40;
    m1_t41 v1_41 = &SvClient::write_make_mcast;
    om1_t41 ov1_41 = (om1_t41)v1_41;
    m1_t42 v1_42 = &SvClient::read_remove_mcast;
    om1_t42 ov1_42 = (om1_t42)v1_42;
    m1_t43 v1_43 = &SvClient::read_make_mcast;
    om1_t43 ov1_43 = (om1_t43)v1_43;
    m1_t44 v1_44 = &SvClient::write_remove_mcast;
    om1_t44 ov1_44 = (om1_t44)v1_44;
    m1_t45 v1_45 = &SvClient::m_ioctl_reg_write;
    om1_t45 ov1_45 = (om1_t45)v1_45;
    m1_t46 v1_46 = &SvClient::m_ioctl_reg_read;
    om1_t46 ov1_46 = (om1_t46)v1_46;
    m1_t47 v1_47 = &SvClient::m_get_ioctl_node;
    om1_t47 ov1_47 = (om1_t47)v1_47;
    m1_t48 v1_48 = &SvClient::m_get_ioctl_driver_version;
    om1_t48 ov1_48 = (om1_t48)v1_48;
    m1_t49 v1_49 = &SvClient::m_get_ioctl_lnode;
    om1_t49 ov1_49 = (om1_t49)v1_49;
    m1_t50 v1_50 = &SvClient::m_get_ioctl_conn;
    om1_t50 ov1_50 = (om1_t50)v1_50;
    m1_t51 v1_51 = &SvClient::m_make_ioctl_conn;
    om1_t51 ov1_51 = (om1_t51)v1_51;
    m1_t52 v1_52 = &SvClient::m_drop_ioctl_conn;
    om1_t52 ov1_52 = (om1_t52)v1_52;
    m1_t53 v1_53 = &SvClient::m_get_ioctl_path;
    om1_t53 ov1_53 = (om1_t53)v1_53;
    m1_t54 v1_54 = &SvClient::m_get_ioctl_paths;
    om1_t54 ov1_54 = (om1_t54)v1_54;
    m1_t55 v1_55 = &SvClient::m_get_ioctl_port_path;
    om1_t55 ov1_55 = (om1_t55)v1_55;
    m1_t56 v1_56 = &SvClient::m_ioctl_mcast_group_num;
    om1_t56 ov1_56 = (om1_t56)v1_56;
    m1_t57 v1_57 = &SvClient::m_get_ioctl_mcast_group;
    om1_t57 ov1_57 = (om1_t57)v1_57;
    m1_t58 v1_58 = &SvClient::m_get_ioctl_mcast_group_member;
    om1_t58 ov1_58 = (om1_t58)v1_58;
    m1_t59 v1_59 = &SvClient::m_make_ioctl_mcast;
    om1_t59 ov1_59 = (om1_t59)v1_59;
    m1_t60 v1_60 = &SvClient::m_remove_ioctl_mcast;
    om1_t60 ov1_60 = (om1_t60)v1_60;
    m1_t61 v1_61 = &SvClient::getSocketSize;
    om1_t61 ov1_61 = (om1_t61)v1_61;
    m1_t62 v1_62 = &SvClient::getSocketState;
    om1_t62 ov1_62 = (om1_t62)v1_62;
    m1_t63 v1_63 = &SvClient::is_svagent_version_supported;
    om1_t63 ov1_63 = (om1_t63)v1_63;
    m1_t64 v1_64 = &SvClient::isConnectionState;
    om1_t64 ov1_64 = (om1_t64)v1_64;
    m1_t65 v1_65 = &SvClient::sg_ntohll;
    om1_t65 ov1_65 = (om1_t65)v1_65;
    m1_t66 v1_66 = &SvClient::sg_htonll;
    om1_t66 ov1_66 = (om1_t66)v1_66;
    m1_t67 v1_67 = &SvClient::getErrorInfo;
    om1_t67 ov1_67 = (om1_t67)v1_67;
    m1_t68 v1_68 = &SvClient::getSocketPeerAddress;
    om1_t68 ov1_68 = (om1_t68)v1_68;
    m1_t69 v1_69 = &SvClient::getSocketPeerName;
    om1_t69 ov1_69 = (om1_t69)v1_69;
    QMetaData *slot_tbl = QMetaObject::new_metadata(70);
    QMetaData::Access *slot_tbl_access = QMetaObject::new_metaaccess(70);
    slot_tbl[0].name = "socketConnected()";
    slot_tbl[0].ptr = (QMember)ov1_0;
    slot_tbl_access[0] = QMetaData::Public;
    slot_tbl[1].name = "socketHostFound()";
    slot_tbl[1].ptr = (QMember)ov1_1;
    slot_tbl_access[1] = QMetaData::Public;
    slot_tbl[2].name = "closeConnection()";
    slot_tbl[2].ptr = (QMember)ov1_2;
    slot_tbl_access[2] = QMetaData::Public;
    slot_tbl[3].name = "socketReadyRead()";
    slot_tbl[3].ptr = (QMember)ov1_3;
    slot_tbl_access[3] = QMetaData::Public;
    slot_tbl[4].name = "disconnectSocket(const QObject*)";
    slot_tbl[4].ptr = (QMember)ov1_4;
    slot_tbl_access[4] = QMetaData::Public;
    slot_tbl[5].name = "sendToServer(QString)";
    slot_tbl[5].ptr = (QMember)ov1_5;
    slot_tbl_access[5] = QMetaData::Public;
    slot_tbl[6].name = "sendToServer()";
    slot_tbl[6].ptr = (QMember)ov1_6;
    slot_tbl_access[6] = QMetaData::Public;
    slot_tbl[7].name = "socketClosed()";
    slot_tbl[7].ptr = (QMember)ov1_7;
    slot_tbl_access[7] = QMetaData::Public;
    slot_tbl[8].name = "setByteOrder()";
    slot_tbl[8].ptr = (QMember)ov1_8;
    slot_tbl_access[8] = QMetaData::Public;
    slot_tbl[9].name = "socketError(int)";
    slot_tbl[9].ptr = (QMember)ov1_9;
    slot_tbl_access[9] = QMetaData::Public;
    slot_tbl[10].name = "clSleep(U32)";
    slot_tbl[10].ptr = (QMember)ov1_10;
    slot_tbl_access[10] = QMetaData::Public;
    slot_tbl[11].name = "write4bytes(U32)";
    slot_tbl[11].ptr = (QMember)ov1_11;
    slot_tbl_access[11] = QMetaData::Public;
    slot_tbl[12].name = "read4bytes(U32*)";
    slot_tbl[12].ptr = (QMember)ov1_12;
    slot_tbl_access[12] = QMetaData::Public;
    slot_tbl[13].name = "read4bytes(int*)";
    slot_tbl[13].ptr = (QMember)ov1_13;
    slot_tbl_access[13] = QMetaData::Public;
    slot_tbl[14].name = "m_open()";
    slot_tbl[14].ptr = (QMember)ov1_14;
    slot_tbl_access[14] = QMetaData::Public;
    slot_tbl[15].name = "m_close()";
    slot_tbl[15].ptr = (QMember)ov1_15;
    slot_tbl_access[15] = QMetaData::Public;
    slot_tbl[16].name = "m_close_server_socket()";
    slot_tbl[16].ptr = (QMember)ov1_16;
    slot_tbl_access[16] = QMetaData::Public;
    slot_tbl[17].name = "m_close_server_svagent()";
    slot_tbl[17].ptr = (QMember)ov1_17;
    slot_tbl_access[17] = QMetaData::Public;
    slot_tbl[18].name = "m_flush()";
    slot_tbl[18].ptr = (QMember)ov1_18;
    slot_tbl_access[18] = QMetaData::Public;
    slot_tbl[19].name = "read_elp(sg_spc_elp_t*)";
    slot_tbl[19].ptr = (QMember)ov1_19;
    slot_tbl_access[19] = QMetaData::Public;
    slot_tbl[20].name = "write_reg(sg_reg_val_ioctl_t*)";
    slot_tbl[20].ptr = (QMember)ov1_20;
    slot_tbl_access[20] = QMetaData::Public;
    slot_tbl[21].name = "write_reg_buffer(sg_reg_val_ioctl_t*)";
    slot_tbl[21].ptr = (QMember)ov1_21;
    slot_tbl_access[21] = QMetaData::Public;
    slot_tbl[22].name = "read_reg_buffer(sg_reg_val_ioctl_t*)";
    slot_tbl[22].ptr = (QMember)ov1_22;
    slot_tbl_access[22] = QMetaData::Public;
    slot_tbl[23].name = "read_node(sg_get_nxt_node_ioctl_t*)";
    slot_tbl[23].ptr = (QMember)ov1_23;
    slot_tbl_access[23] = QMetaData::Public;
    slot_tbl[24].name = "read_driver_version(sf_get_drvr_version_ioctl_t*)";
    slot_tbl[24].ptr = (QMember)ov1_24;
    slot_tbl_access[24] = QMetaData::Public;
    slot_tbl[25].name = "read_local_node(sg_get_lfid_ioctl_t*)";
    slot_tbl[25].ptr = (QMember)ov1_25;
    slot_tbl_access[25] = QMetaData::Public;
    slot_tbl[26].name = "read_conn(sg_get_nxt_conn_ioctl_t*)";
    slot_tbl[26].ptr = (QMember)ov1_26;
    slot_tbl_access[26] = QMetaData::Public;
    slot_tbl[27].name = "write_make_conn(sg_make_conn_ioctl_t*)";
    slot_tbl[27].ptr = (QMember)ov1_27;
    slot_tbl_access[27] = QMetaData::Public;
    slot_tbl[28].name = "read_make_conn(sg_make_conn_ioctl_t*)";
    slot_tbl[28].ptr = (QMember)ov1_28;
    slot_tbl_access[28] = QMetaData::Public;
    slot_tbl[29].name = "write_drop_conn(sg_remove_conn_ioctl_t*)";
    slot_tbl[29].ptr = (QMember)ov1_29;
    slot_tbl_access[29] = QMetaData::Public;
    slot_tbl[30].name = "read_drop_conn(sg_remove_conn_ioctl_t*)";
    slot_tbl[30].ptr = (QMember)ov1_30;
    slot_tbl_access[30] = QMetaData::Public;
    slot_tbl[31].name = "write_path(sg_get_path_ioctl_t*)";
    slot_tbl[31].ptr = (QMember)ov1_31;
    slot_tbl_access[31] = QMetaData::Public;
    slot_tbl[32].name = "read_path(sg_remove_conn_ioctl_t*)";
    slot_tbl[32].ptr = (QMember)ov1_32;
    slot_tbl_access[32] = QMetaData::Public;
    slot_tbl[33].name = "write_paths(sf_get_path_list_ioctl_t*)";
    slot_tbl[33].ptr = (QMember)ov1_33;
    slot_tbl_access[33] = QMetaData::Public;
    slot_tbl[34].name = "read_path_list(sf_get_path_list_ioctl_t*)";
    slot_tbl[34].ptr = (QMember)ov1_34;
    slot_tbl_access[34] = QMetaData::Public;
    slot_tbl[35].name = "write_path_spec_src_dst_fid(sg_path_spec_t*)";
    slot_tbl[35].ptr = (QMember)ov1_35;
    slot_tbl_access[35] = QMetaData::Public;
    slot_tbl[36].name = "read_port_path(sf_get_port_path_ioctl_t*)";
    slot_tbl[36].ptr = (QMember)ov1_36;
    slot_tbl_access[36] = QMetaData::Public;
    slot_tbl[37].name = "write_mcast_group(sf_get_nxt_mcast_group_ioctl_t*)";
    slot_tbl[37].ptr = (QMember)ov1_37;
    slot_tbl_access[37] = QMetaData::Public;
    slot_tbl[38].name = "read_mcast_group(sf_get_nxt_mcast_group_ioctl_t*)";
    slot_tbl[38].ptr = (QMember)ov1_38;
    slot_tbl_access[38] = QMetaData::Public;
    slot_tbl[39].name = "write_mcast_group_member(sf_get_nxt_mcast_group_ioctl_t*)";
    slot_tbl[39].ptr = (QMember)ov1_39;
    slot_tbl_access[39] = QMetaData::Public;
    slot_tbl[40].name = "read_mcast_group_member(sf_get_nxt_mcast_group_ioctl_t*)";
    slot_tbl[40].ptr = (QMember)ov1_40;
    slot_tbl_access[40] = QMetaData::Public;
    slot_tbl[41].name = "write_make_mcast(sg_make_mcast_ioctl_t*)";
    slot_tbl[41].ptr = (QMember)ov1_41;
    slot_tbl_access[41] = QMetaData::Public;
    slot_tbl[42].name = "read_remove_mcast(sg_remove_mcast_ioctl_t*)";
    slot_tbl[42].ptr = (QMember)ov1_42;
    slot_tbl_access[42] = QMetaData::Public;
    slot_tbl[43].name = "read_make_mcast(sg_make_mcast_ioctl_t*)";
    slot_tbl[43].ptr = (QMember)ov1_43;
    slot_tbl_access[43] = QMetaData::Public;
    slot_tbl[44].name = "write_remove_mcast(sg_remove_mcast_ioctl_t*)";
    slot_tbl[44].ptr = (QMember)ov1_44;
    slot_tbl_access[44] = QMetaData::Public;
    slot_tbl[45].name = "m_ioctl_reg_write(sg_reg_val_ioctl_t*)";
    slot_tbl[45].ptr = (QMember)ov1_45;
    slot_tbl_access[45] = QMetaData::Public;
    slot_tbl[46].name = "m_ioctl_reg_read(sg_reg_val_ioctl_t*)";
    slot_tbl[46].ptr = (QMember)ov1_46;
    slot_tbl_access[46] = QMetaData::Public;
    slot_tbl[47].name = "m_get_ioctl_node(sg_get_nxt_node_ioctl_t*)";
    slot_tbl[47].ptr = (QMember)ov1_47;
    slot_tbl_access[47] = QMetaData::Public;
    slot_tbl[48].name = "m_get_ioctl_driver_version(sf_get_drvr_version_ioctl_t*)";
    slot_tbl[48].ptr = (QMember)ov1_48;
    slot_tbl_access[48] = QMetaData::Public;
    slot_tbl[49].name = "m_get_ioctl_lnode(sg_get_lfid_ioctl_t*)";
    slot_tbl[49].ptr = (QMember)ov1_49;
    slot_tbl_access[49] = QMetaData::Public;
    slot_tbl[50].name = "m_get_ioctl_conn(Connections*,U32&,U32&,U32,U32,sg_conn_handle_t)";
    slot_tbl[50].ptr = (QMember)ov1_50;
    slot_tbl_access[50] = QMetaData::Public;
    slot_tbl[51].name = "m_make_ioctl_conn(sg_make_conn_ioctl_t*)";
    slot_tbl[51].ptr = (QMember)ov1_51;
    slot_tbl_access[51] = QMetaData::Public;
    slot_tbl[52].name = "m_drop_ioctl_conn(sg_remove_conn_ioctl_t*)";
    slot_tbl[52].ptr = (QMember)ov1_52;
    slot_tbl_access[52] = QMetaData::Public;
    slot_tbl[53].name = "m_get_ioctl_path(sg_get_path_ioctl_t*)";
    slot_tbl[53].ptr = (QMember)ov1_53;
    slot_tbl_access[53] = QMetaData::Public;
    slot_tbl[54].name = "m_get_ioctl_paths(sf_get_path_list_ioctl_t*)";
    slot_tbl[54].ptr = (QMember)ov1_54;
    slot_tbl_access[54] = QMetaData::Public;
    slot_tbl[55].name = "m_get_ioctl_port_path(sf_get_port_path_ioctl_t*)";
    slot_tbl[55].ptr = (QMember)ov1_55;
    slot_tbl_access[55] = QMetaData::Public;
    slot_tbl[56].name = "m_ioctl_mcast_group_num(sf_get_max_mcast_num_ioctl_t*)";
    slot_tbl[56].ptr = (QMember)ov1_56;
    slot_tbl_access[56] = QMetaData::Public;
    slot_tbl[57].name = "m_get_ioctl_mcast_group(sf_get_nxt_mcast_group_ioctl_t*)";
    slot_tbl[57].ptr = (QMember)ov1_57;
    slot_tbl_access[57] = QMetaData::Public;
    slot_tbl[58].name = "m_get_ioctl_mcast_group_member(sf_get_nxt_mcast_group_ioctl_t*)";
    slot_tbl[58].ptr = (QMember)ov1_58;
    slot_tbl_access[58] = QMetaData::Public;
    slot_tbl[59].name = "m_make_ioctl_mcast(sg_make_mcast_ioctl_t*)";
    slot_tbl[59].ptr = (QMember)ov1_59;
    slot_tbl_access[59] = QMetaData::Public;
    slot_tbl[60].name = "m_remove_ioctl_mcast(sg_remove_mcast_ioctl_t*)";
    slot_tbl[60].ptr = (QMember)ov1_60;
    slot_tbl_access[60] = QMetaData::Public;
    slot_tbl[61].name = "getSocketSize()";
    slot_tbl[61].ptr = (QMember)ov1_61;
    slot_tbl_access[61] = QMetaData::Public;
    slot_tbl[62].name = "getSocketState()";
    slot_tbl[62].ptr = (QMember)ov1_62;
    slot_tbl_access[62] = QMetaData::Public;
    slot_tbl[63].name = "is_svagent_version_supported()";
    slot_tbl[63].ptr = (QMember)ov1_63;
    slot_tbl_access[63] = QMetaData::Public;
    slot_tbl[64].name = "isConnectionState()";
    slot_tbl[64].ptr = (QMember)ov1_64;
    slot_tbl_access[64] = QMetaData::Public;
    slot_tbl[65].name = "sg_ntohll(U64)";
    slot_tbl[65].ptr = (QMember)ov1_65;
    slot_tbl_access[65] = QMetaData::Public;
    slot_tbl[66].name = "sg_htonll(U64)";
    slot_tbl[66].ptr = (QMember)ov1_66;
    slot_tbl_access[66] = QMetaData::Public;
    slot_tbl[67].name = "getErrorInfo(int)";
    slot_tbl[67].ptr = (QMember)ov1_67;
    slot_tbl_access[67] = QMetaData::Public;
    slot_tbl[68].name = "getSocketPeerAddress()";
    slot_tbl[68].ptr = (QMember)ov1_68;
    slot_tbl_access[68] = QMetaData::Public;
    slot_tbl[69].name = "getSocketPeerName()";
    slot_tbl[69].ptr = (QMember)ov1_69;
    slot_tbl_access[69] = QMetaData::Public;
    typedef void (SvClient::*m2_t0)();
    typedef void (QObject::*om2_t0)();
    typedef void (SvClient::*m2_t1)();
    typedef void (QObject::*om2_t1)();
    typedef void (SvClient::*m2_t2)();
    typedef void (QObject::*om2_t2)();
    typedef void (SvClient::*m2_t3)();
    typedef void (QObject::*om2_t3)();
    typedef void (SvClient::*m2_t4)(int);
    typedef void (QObject::*om2_t4)(int);
    m2_t0 v2_0 = &SvClient::clientSocketHostFound;
    om2_t0 ov2_0 = (om2_t0)v2_0;
    m2_t1 v2_1 = &SvClient::clientSocketConnected;
    om2_t1 ov2_1 = (om2_t1)v2_1;
    m2_t2 v2_2 = &SvClient::clientCloseConnection;
    om2_t2 ov2_2 = (om2_t2)v2_2;
    m2_t3 v2_3 = &SvClient::clientReadyRead;
    om2_t3 ov2_3 = (om2_t3)v2_3;
    m2_t4 v2_4 = &SvClient::clientSocketError;
    om2_t4 ov2_4 = (om2_t4)v2_4;
    QMetaData *signal_tbl = QMetaObject::new_metadata(5);
    signal_tbl[0].name = "clientSocketHostFound()";
    signal_tbl[0].ptr = (QMember)ov2_0;
    signal_tbl[1].name = "clientSocketConnected()";
    signal_tbl[1].ptr = (QMember)ov2_1;
    signal_tbl[2].name = "clientCloseConnection()";
    signal_tbl[2].ptr = (QMember)ov2_2;
    signal_tbl[3].name = "clientReadyRead()";
    signal_tbl[3].ptr = (QMember)ov2_3;
    signal_tbl[4].name = "clientSocketError(int)";
    signal_tbl[4].ptr = (QMember)ov2_4;
    metaObj = QMetaObject::new_metaobject(
	"SvClient", "QWidget",
	slot_tbl, 70,
	signal_tbl, 5,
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

// SIGNAL clientSocketHostFound
void SvClient::clientSocketHostFound()
{
    activate_signal( "clientSocketHostFound()" );
}

// SIGNAL clientSocketConnected
void SvClient::clientSocketConnected()
{
    activate_signal( "clientSocketConnected()" );
}

// SIGNAL clientCloseConnection
void SvClient::clientCloseConnection()
{
    activate_signal( "clientCloseConnection()" );
}

// SIGNAL clientReadyRead
void SvClient::clientReadyRead()
{
    activate_signal( "clientReadyRead()" );
}

// SIGNAL clientSocketError
void SvClient::clientSocketError( int t0 )
{
    activate_signal( "clientSocketError(int)", t0 );
}
