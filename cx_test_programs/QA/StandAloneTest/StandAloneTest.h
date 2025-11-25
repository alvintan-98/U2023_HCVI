
#if !defined(AFX_STANDALONETEST_H__A3E82FA9_0E46_11D5_9260_00C045000003__INCLUDED_)
#define AFX_STANDALONETEST_H__A3E82FA9_0E46_11D5_9260_00C045000003__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "resource.h"

#include "DeviceTestObject.h"
#include "InstrumentConfig.h"
#include "OemRegistry.h"

#include "IDrivers.h"

typedef void (*BOARDDRIVERLOAD)(int, TESTHEAD_SLOT_TYPE, void*);
typedef void (*BOXDRIVERLOAD)(int, BOX_TYPE, void*);
typedef void (*APPLOAD)   (StiDeviceTestObject*);
typedef void (*APPSTART)  (void);
typedef BOOL (*CALSTART)  (int, VERIFY_TYPE);
typedef void (*APPRUN)    (void);
typedef void (*APPUNLOAD) (void);
typedef BOOL (*APPEND)    (void);


#endif // !defined(AFX_STANDALONETEST_H__A3E82FA9_0E46_11D5_9260_00C045000003__INCLUDED_)
