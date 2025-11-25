/****************************************************************************
** ComboBox meta object code from reading C++ file 'Widgets.h'
**
** Created: Mon Jun 6 13:38:52 2005
**      by: The Qt MOC ($Id: qt/moc_yacc.cpp   3.2.3   edited Nov 10 11:18 $)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#undef QT_NO_COMPAT
#include "Widgets.h"
#include <qmetaobject.h>
#include <qapplication.h>

#include <private/qucomextra_p.h>
#if !defined(Q_MOC_OUTPUT_REVISION) || (Q_MOC_OUTPUT_REVISION != 26)
#error "This file was generated using the moc from 3.2.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

const char *ComboBox::className() const
{
    return "ComboBox";
}

QMetaObject *ComboBox::metaObj = 0;
static QMetaObjectCleanUp cleanUp_ComboBox( "ComboBox", &ComboBox::staticMetaObject );

#ifndef QT_NO_TRANSLATION
QString ComboBox::tr( const char *s, const char *c )
{
    if ( qApp )
	return qApp->translate( "ComboBox", s, c, QApplication::DefaultCodec );
    else
	return QString::fromLatin1( s );
}
#ifndef QT_NO_TRANSLATION_UTF8
QString ComboBox::trUtf8( const char *s, const char *c )
{
    if ( qApp )
	return qApp->translate( "ComboBox", s, c, QApplication::UnicodeUTF8 );
    else
	return QString::fromUtf8( s );
}
#endif // QT_NO_TRANSLATION_UTF8

#endif // QT_NO_TRANSLATION

QMetaObject* ComboBox::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    QMetaObject* parentObject = QObject::staticMetaObject();
    static const QUMethod slot_0 = {"updateStatus", 0, 0 };
    static const QUParameter param_slot_1[] = {
	{ "x", &static_QUType_int, 0, QUParameter::In }
    };
    static const QUMethod slot_1 = {"getComboClick", 1, param_slot_1 };
    static const QUParameter param_slot_2[] = {
	{ 0, &static_QUType_QString, 0, QUParameter::In }
    };
    static const QUMethod slot_2 = {"editChanged", 1, param_slot_2 };
    static const QUMethod slot_3 = {"validateEdit", 0, 0 };
    static const QMetaData slot_tbl[] = {
	{ "updateStatus()", &slot_0, QMetaData::Public },
	{ "getComboClick(int)", &slot_1, QMetaData::Public },
	{ "editChanged(const QString&)", &slot_2, QMetaData::Public },
	{ "validateEdit()", &slot_3, QMetaData::Public }
    };
    metaObj = QMetaObject::new_metaobject(
	"ComboBox", parentObject,
	slot_tbl, 4,
	0, 0,
#ifndef QT_NO_PROPERTIES
	0, 0,
	0, 0,
#endif // QT_NO_PROPERTIES
	0, 0 );
    cleanUp_ComboBox.setMetaObject( metaObj );
    return metaObj;
}

void* ComboBox::qt_cast( const char* clname )
{
    if ( !qstrcmp( clname, "ComboBox" ) )
	return this;
    return QObject::qt_cast( clname );
}

bool ComboBox::qt_invoke( int _id, QUObject* _o )
{
    switch ( _id - staticMetaObject()->slotOffset() ) {
    case 0: updateStatus(); break;
    case 1: getComboClick((int)static_QUType_int.get(_o+1)); break;
    case 2: editChanged((const QString&)static_QUType_QString.get(_o+1)); break;
    case 3: validateEdit(); break;
    default:
	return QObject::qt_invoke( _id, _o );
    }
    return TRUE;
}

bool ComboBox::qt_emit( int _id, QUObject* _o )
{
    return QObject::qt_emit(_id,_o);
}
#ifndef QT_NO_PROPERTIES

bool ComboBox::qt_property( int id, int f, QVariant* v)
{
    return QObject::qt_property( id, f, v);
}

bool ComboBox::qt_static_property( QObject* , int , int , QVariant* ){ return FALSE; }
#endif // QT_NO_PROPERTIES
