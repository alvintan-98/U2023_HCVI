/*************************************************************
** This is a part of the Objective Edit C++ class library.  **
** Copyright (C) 1999, 2002 Rogue Wave Software Inc.        **
** All rights reserved.                                     **
**                                                          **
** This source code is only intended as a supplement to the **
** Objective Edit Class Reference and related               **
** electronic documentation provided with the library.      **
** See these sources for detailed information regarding the **
** Objective Edit class library.                            **
*************************************************************/
#pragma once
#ifndef __SECEDITALL_H__
#define __SECEDITALL_H__

// SECEditAll.h
// This header file includes all pieces of Objective Edit
// and is for inclusion in your projects that use Objective
// Edit

// DLL


#include /* */ <Edit\SECEditDll.h>                // Extension DLL initialization

// Common Library and MVC Library includes
// If QE is a DLL, then MVC and CMN must be a DLL
#ifdef _SECEDITDLL
	#ifndef _SFLDLL
		#define _SFLDLL
	#endif
#endif // _SECEDITDLL


#include <Foundation\SflCommon.h>

#include <Foundation\RefCount.h>
#include <Foundation\SmartPtr.h>

//************************************
// Include MVC
//************************************
#include <Foundation\MVC\MFC\MvcIfcs.h>
#include <Foundation\MVC\MFC\MvcMsgHandler.h>
#include <Foundation\MVC\MvcBorderWrapper.h>
#include <Foundation\MVC\MFC\MvcBufferedWrapper.h>
#include <Foundation\MVC\MFC\MvcCommand.h>
#include <Foundation\MVC\MFC\MvcModel.h>
#include <Foundation\MVC\MFC\MvcTransactionModel.h>
#include <Foundation\MVC\MFC\MvcViewport.h>
#include <Foundation\MVC\MFC\MvcVisualComponent.h>
#include <Foundation\MVC\MFC\MvcVisualPart.h>
#include <Foundation\MVC\MFC\MvcPresentationModel.h>
#include <Foundation\MVC\MFC\MvcLogicalPart.h>
#include <Foundation\MVC\MvcWrapper.h>
#include <Foundation\MVC\MFC\MvcController.h>
#include <Foundation\MVC\MFC\MvcScrollWrapper.h>
#include <Foundation\MVC\MFC\MvcScrollView.h>
#include <Foundation\MVC\MFC\MvcCompositeViewport.h>
#include <Foundation\MVC\MFC\MvcDefSbjObs.h>

//************************************
// Include SFL button controls
//************************************

#include <Foundation\Controls\MFC\SecBtns.h>
#include <Foundation\Controls\MFC\SecWell.h>

//////////////////////////////////////
// Objective Edit

//_NO_INLINING

#include /* */ <Edit\SECEditBWDef.h>
#include /* */ <Edit\SECEditVer.h>
#include /* */ <Edit\SECEditRes.h>
#include /* */ <Edit\_SECEditInc.h>

#include /* */ <Edit\SECBitmapArray.h>
#include /* */ <Edit\ISECEditFindReplaceNotify.h>
#include /* */ <Edit\ISECEditBuffer.h>

#include /* */ <Edit\ISECEditRegExp.h>
#include /* */ <Edit\SECEditRegExp.h>

#include /* */ <Edit\SECEditLineCol.h>
#include /* */ <Edit\SECEditColorInfo.h>
#include /* */ <Edit\SECEditSelection.h>
#include /* */ <Edit\SECEditKeywordInfo.h>
#include /* */ <Edit\SECEditBlockBuffer.h>
#include /* */ <Edit\SECEditCommand.h>
#include /* */ <Edit\SECEditCompositeCommand.h>
#include /* */ <Edit\SECEditFindReplaceDlg.h>
#include /* */ <Edit\SECEditItemData.h>
#include /* */ <Edit\ISECEditPresentationState.h>

#include /* */ <Edit\ISECEditLangConfig.h>
#include /* */ <Edit\SECEditLangConfig.h>
#include /* */ <Edit\SECEditFontSizeDlg.h>

#include /* */ <Edit\SECEditController.h>
#include /* */ <Edit\SECEditScrollBarWrapper_T.h>
#include /* */ <Edit\SECEdit.h>
#include /* */ <Edit\SECEditViewport.h>
#include /* */ <Edit\SECEditView.h>
#include /* */ <Edit\SECEditCtrlOleDropTarget.h>
#include /* */ <Edit\SECEditCtrl.h>

#if _MFC_VER >= 0x0700
static const CString NEAR gxEmptyString;
#define afxEmptyString gxEmptyString
#endif


//////////////////////////////////////
#endif //__SECEDITALL_H__

