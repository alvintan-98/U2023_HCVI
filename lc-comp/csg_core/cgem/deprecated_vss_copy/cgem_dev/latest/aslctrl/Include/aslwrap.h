#if !defined(AFX_ASLWRAP_H__44594A92_4BEE_46A7_986D_5D9CDFC82068__INCLUDED_)
#define AFX_ASLWRAP_H__44594A92_4BEE_46A7_986D_5D9CDFC82068__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//ASL receiver functions prototypes
void MessageFromAsl(short LParam);
void StringFromAsl(short nID, LPCTSTR sMes);
BOOL IsRemote();

#endif // !defined(AFX_ASLWRAP_H__44594A92_4BEE_46A7_986D_5D9CDFC82068__INCLUDED_)
