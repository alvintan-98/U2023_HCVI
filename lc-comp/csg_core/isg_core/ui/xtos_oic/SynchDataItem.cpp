#include "synchdataitem.h"


CSynchDataItem::CSynchDataItem(void)
	:	string_value("N/A"),
		refresh (false),
		m_index(0),
		intValue (0),
		isInt(false),
		longValue(0),
		isLong(false),
		isString(false)
{

}

CSynchDataItem::~CSynchDataItem(void)
{
}
