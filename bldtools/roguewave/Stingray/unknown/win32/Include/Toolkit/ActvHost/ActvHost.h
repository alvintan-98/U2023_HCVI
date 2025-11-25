// 
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved
// 
// This source code is only intended as a supplement to the
// Stingray Extension Class product.
// See the SEC help files for detailed information
// regarding using SEC classes.
// 
//  Author:			Mark Isham
//  Description:	ActvHost.h - ActiveHost composite header
//  Created:		August 1997
//
//
//	This file is included via "ProAll.h"
//

#ifndef __ACTIVEHOST_H_
#define __ACTIVEHOST_H_

// For internal use only
// This macro is provided to toggle ActiveScript docking window
// compatibility.
#ifdef OT_BLD_DOCKWIN
	#define SEC_TOOLBAR	SECToolBar
	#define SEC_SDIFRAMEWND SECFrameWnd
	#include "toolkit\sbartool.h"
	#include "toolkit\swinfrm.h"
#else
	#define SEC_TOOLBAR CToolBar
	#define SEC_SDIFRAMEWND CFrameWnd
#endif

#include <afxole.h>

#pragma warning(disable:4201)
#include <vfw.h>		// to speed up compilation
#pragma warning(default:4201)

#include "toolkit\ActvHost\AppInfo.h"
#include "toolkit\ActvHost\AppObj.h"
#include "toolkit\ActvHost\FormObj.h"
#include "toolkit\ActvHost\ScriptHost.h"
#include "toolkit\ActvHost\ScriptHostView.h"
#include "toolkit\ActvHost\ScriptHostDoc.h"
#include "toolkit\ActvHost\CodeView.h"
#include "toolkit\ActvHost\CodeViewRTF.h"
#include "toolkit\ActvHost\ContainerProps.h"
#include "toolkit\ActvHost\CtrlItem.h"
#include "toolkit\ActvHost\CustToolBoxDlg.h"
#include "toolkit\ActvHost\Debug.h"
#include "toolkit\ActvHost\Dib.h"
#include "toolkit\ActvHost\DlgFrame.h"
#include "toolkit\ActvHost\ErrorDlg.h"
#include "toolkit\ActvHost\EventBar.h"
#include "toolkit\ActvHost\EventList.h"
#include "toolkit\ActvHost\FactoryPpg.h"
#include "toolkit\ActvHost\FormPpg.h"
#include "toolkit\ActvHost\Helpers.h"
#include "toolkit\ActvHost\HelpersBitmap.h"
#include "toolkit\ActvHost\inctldlg.h"
#include "toolkit\ActvHost\MULTINFO.H"
#include "toolkit\ActvHost\OleFont.h"
#include "toolkit\ActvHost\SECApicture.h"
#include "toolkit\ActvHost\PropBrowser.h"
#include "toolkit\ActvHost\PropList.h"
#include "toolkit\ActvHost\PropListBox.h"
#include "toolkit\ActvHost\ahostres.h"
#include "toolkit\ActvHost\Selection.h"
#include "toolkit\ActvHost\SelTracker.h"
#include "toolkit\ActvHost\ToolBox.h"
#include "toolkit\ActvHost\TopLevelItem.h"
#include "toolkit\ActvHost\Utils.h"
#include "toolkit\ActvHost\LangObj.h"
#include "toolkit\ActvHost\JScriptlang.h"
#include "toolkit\ActvHost\VBSlang.h"
// Not including this file as part of the PCH while building the library since it pulls in
// src/occimpl.h which sometimes causes linker problems when included in PCHs.
#ifndef SEC_LIB_BUILD	
#include "toolkit\ActvHost\ScriptSite.h"
#endif
#include "toolkit\ActvHost\FloatingDocTemplate.h"
#include "toolkit\ActvHost\Tokenizer.h"
#include "toolkit\ActvHost\browseh.h"
#include "toolkit\ActvHost\ColorEditor.h"
#include "toolkit\ActvHost\mydisp.h"
#include "toolkit\ActvHost\tlb.h"

#endif __ACTIVEHOST_H_
