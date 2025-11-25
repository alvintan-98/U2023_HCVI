#ifndef _GX_EX__MP_SET_H__
#define _GX_EX__MP_SET_H__

#include "grid\gxexhdr.h"

#include "grid\gxexman.h"

#include "grid\gxexhnd.h"

#include "grid\gxextbl.h"

#include "grid\gxexmap.h"

typedef CGXExcelMap<CGXExcelHandler> CGXHandlerMap;
typedef CGXExcelMap<CGXExcelTable>	CGXTableMap;

typedef CGXExcelMapImpl<CGXExcelHandler> CGXHandlerMapImpl;
typedef CGXExcelMapImpl<CGXExcelTable>	CGXTableMapImpl;


CGXHandlerMap* GXExGetHandlerMap();
CGXTableMap* GXExGetTableMap();

class CGXExMapHolder
{
public:
	// construction
	CGXExMapHolder();
	~CGXExMapHolder();

	// access
	void SetHandlerMap(CGXHandlerMap* pHandlerMap);
	void SetTableMap(CGXTableMap* pTableMap);

	CGXHandlerMap* GetHandlerMap() const;
	CGXTableMap*  GetTableMap() const;

protected:
	// data
	CGXHandlerMap* m_pHandlerMap;
	CGXTableMap* m_pTableMap;
};

#endif
