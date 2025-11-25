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
//  Description:	Docking.h - Advanced docking composite header.
//  Created:		December 1997
//
//

#ifndef __ADV_DOCKING_HEADERS__
#define __ADV_DOCKING_HEADERS__

// Docking Node Infrastructure
#include "DockIFace.h"
#include "DockHT.h"
#include "DockFactory.h"
#include "DockInfo.h"
#include "DockMgr.h"

// Drag/Drop framework
#include "..\..\DragDrop\StartDragCore.h"
#include "..\..\DragDrop\DragBase.h"
#include "..\..\DragDrop\LocalMsgDragTask.h"
#include "..\..\DragDrop\OleDragTask.h"
#include "DragDrop\DragDropDockFeat.h"
#include "DragDrop\DockListn.h"

// Docking Initiators
#include "DefDockBase.h"

// Docking Targets
#include "Targets\StatGridTarg.h"
#include "Targets\DynGridTarg.h"

// Floating Window Support
#include "Floating\FloatNode.h"
#include "Floating\MiniFloatWnd.h"

// Frame Window Support
#include "Frame\DockSizeNode.h"
#include "Frame\FrameDockBase.h"
#include "Frame\FrameDock.h"

#endif 		// __ADV_DOCKING_HEADERS__
