// This is a part of the Objective Grid C++ Library.
// Copyright (C) 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Grid Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Grid product.
//
// Author: Ricky Pearson
//
// gxsttip.h : declaration of cell tip functionality
//			   in CGXStatic
//

#ifndef _GX_STT_IP_H__
#define _GX_STT_IP_H__

struct CGXCellTipStatic : public CGXCellTipBase
{
	CGXCellTipStatic(CGXStatic* pStatic);
	
	virtual ~CGXCellTipStatic();
	
	virtual BOOL NeedShowCellTip(ROWCOL nRow, ROWCOL nCol, CGXStyle* pStyle);

	virtual DWORD GetCellTipID(ROWCOL nRow, ROWCOL nCol, CGXStyle* pStyle);

	virtual void InitializeCellTip(ROWCOL nRow, ROWCOL nCol, CGXStyle* pStyle, CGXCellTipWnd* pCellTip);
	
	CGXStatic* m_pStatic;
};

#endif //_GX_STT_IP_H__
