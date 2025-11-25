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
// Author: Daniel Jebaraj
//
//
// gxtabser.h : header file
//


#ifndef _GX_TAB_SER_H__
#define _GX_TAB_SER_H__

#ifndef _GX_TMPL_H__
#include "grid\gxtmpl.h"
#endif

#ifndef _GX_TB_MGR_H__
#include "grid\gxtbmgr.h"
#endif

#ifndef _GXTWND_H_
#include "grid\gxtwnd.h"
#endif

#ifndef _GX_TAB_ADAPT_H__
#include "grid\gxtbadpt.h"
#endif

#ifndef _GX_TB_GRD_ADAPT_H__
#include "grid\gxtbgadp.h"
#endif

#ifndef _GXPRIV_H_
#include "grid\gxpriv.h"
#endif

#ifndef _GXMSG_H
#include "grid\gxmsg.h"
#endif

#ifndef _GX_AP_ATR_H__
#include "grid\gxapatr.h"
#endif

#ifndef _GX_DOC_H__
#include "grid\gxdoc.h"
#endif

#ifndef _GX_FRAME_ADPT_H__
#include "grid\gxfradpt.h"
#endif

#ifndef _GX_CH_FRM_H__
#include "grid\gxchfrm.h"
#endif

#ifndef _GX_DTMPL_H__
#include "grid\gxdtmpl.h"
#endif


#define GXIMPLEMENT_DYNCREATE(cl, clb)\
	IMPLEMENT_SERIAL(cl, clb, 0)

#define GXDECLARE_DYNCREATE(cl)\
	DECLARE_SERIAL(cl)


#endif //_GX_TAB_SER_H__
