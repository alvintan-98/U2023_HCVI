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
//  Description:	LyoutAll.h - Layout Mgr composite header
//  Created:		December 1997
//
//
//	This file is included via "ProAll.h"
//

#ifndef __LAYOUT_MGR_HEADERS_
#define __LAYOUT_MGR_HEADERS_

// Base Types

#ifndef __SEC_NODE_IFACES_H__
#include "toolkit\layout\NodeIFace.h"
#endif

#ifndef __SECLAYOUTNODE_H__
#include "toolkit\layout\layoutnd.h"
#endif

#ifndef __SECLAYOUT_DOCKING_CONTAINER_H__
#include "toolkit\layout\Container.h"
#endif

// Worker Classes

#ifndef __SECLAYOUT_FACTORY_H__
#include "toolkit\layout\factory.h"
#endif

#ifndef __SEC_LN_HITTEST_H__
#include "toolkit\layout\NodeHT.h"
#endif 

#ifndef __SEC_LAYOUT_NODE_DIAGNOSTIC_ROUTINES__
#include "toolkit\layout\NodeDiag.h"
#endif

#ifndef __SEC_LAYOUT_MGR_UNDO_FUNCTION_H__
#include "toolkit\layout\UndoNode.h"
#endif

// Derived Types
#ifndef __SECLAYOUT_LISTENER_H__
#include "toolkit\layout\LayListn.h"
#endif

#ifndef __SECLAYOUTNODEWND_H__
#include "toolkit\layout\nodewnd.h"
#endif

#ifndef __SECLAYOUTNODEDC_H__
#include "toolkit\layout\NodeDC.h"
#endif

#ifndef __SECLAYOUTNODE_BORDER_GRAPHIC_H___
#include "toolkit\layout\BorderGraphic.h"
#endif

// Composite Node Algorithms
#ifndef __SECLAYOUT_ALIGN_H__
#include "toolkit\layout\align.h"
#endif

#ifndef __SECLAYOUT_GRID_H__
#include "toolkit\layout\grid.h"
#endif

#ifndef __SECLAYOUT_GRIDBAG_H__
#include "toolkit\layout\gridbag.h"
#endif

#ifndef __SECLAYOUT_RELATIVE_H__
#include "toolkit\layout\relative.h"
#endif

#ifndef __SECLAYOUT_SCALE_H__
#include "toolkit\layout\scale.h"
#endif

#include "toolkit\layout\border.h"
#include "toolkit\layout\BorderClient.h"
#include "toolkit\layout\DynGrid.h"
#include "toolkit\layout\DynGrid2d.h"

// Splitter Functionality
// (nodesplt.h in the ProPre prefix header for proper MI resolution)
#ifndef __SECSPLITTERBASE_H
#include "toolkit\layout\splitter.h"
#endif

#ifndef __SECSPLITTERWND_H
#include "toolkit\layout\splitwnd.h"
#endif

#include "toolkit\layout\nodesplt.h"
#include "toolkit\layout\SizeNode.h"

#endif 		// __LAYOUT_MGR_HEADERS_
