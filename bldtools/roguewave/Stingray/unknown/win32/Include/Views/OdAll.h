/////////////////////////////////////////////////////////////////////////////
//@doc OdAll
//@module OdAll.h | Objective Views mega-header.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: William Loeb
// <nl>Created: 11/97
// 
/////////////////////////////////////////////////////////////////////////////
#pragma once

#ifndef __ODALL_H__
#define __ODALL_H__

#ifndef _OV_ALL_WARNINGS
	#pragma warning(disable:4786)		// Debug info truncated to 255 characters
	#pragma warning(disable:4056)		// Floating point optimization warning
#endif

#include /* */ <Views\BwDef.h>			// BuildWiz Library Symbols
#include /* */ <Views\OdVersion.h>		// Version Info

// ActiveX
#ifdef _OVPRO
	#include /* */ <Views\OdAx.h>	    // ATL support             
#endif

// MFC
#include /* */ <math.h>                 // math functions
#include /* */ <afxole.h>               // MFC OLE classes
#include /* */ <afxdisp.h>              // MFC OLE automation classes
#include /* */ <afxadv.h>               // CSharedFile support
#include /* */ <afxtempl.h>             // MFC collection classes
#include /* */ <windowsx.h>             // Macro APIs, window message crackers, and control APIs


// DLL
#include /* */ <Views\OdDll.h>          // Extension DLL initialization

// Stingray Foundation Library includes
// If OD is a DLL, then SFL must be a DLL
#ifdef _OVDLL
	#ifndef _SFLDLL
		#define _SFLDLL
	#endif

	#ifdef _OVPRO
		#ifndef _SECEDITDLL
			#define _SECEDITDLL
		#endif
	#endif
#endif // _OVDLL

// SFL
#include <Foundation\SflCommon.h>

#include <Foundation\RefCount.h>
#include <Foundation\SmartPtr.h>
#include <Foundation\Controls\MFC\secbtns.h>
#include <Foundation\Controls\MFC\secwell.h>
#include <Foundation\Graphics\MFC\secdc.h>
#include <Foundation\Image\MFC\secdib.h>

// MVC 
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

// General
#include /* */ <Views\OdRes.h>                // Resources
#include /* */ <Views\OdGlobal.h>             // Global methods and constants
#include /* */ <Views\OdPoints.h>			  // Interface for points
#include /* */ <Views\OdTransform.h>          // 2D transformation matrix
#include /* */ <Views\OdTransformStack.h>     // 2D transformation matrix stack
#include /* */ <Views\OdPolygonRgn.h>		  // Single polygon region
#include /* */ <Views\OdRgn.h>				  // Collection of polygon regions
#include /* */ <Views\OdMeasure.h>			  // Real-world measurements
#include /* */ <Views\OdPageSettings.h>		  // Diagram page settings
#include /* */ <Views\OdRuler.h>			  // Ruler to measure logical units
#include /* */ <Views\OdPropDefs.h>			  // property browse interfaces

// Component properties
#include /* */ <Views\Properties\OdPropAccessor.h> //Property accessor 
#include /* */ <Views\OdPropertyIds.h>        // Property IDs
#include /* */ <Views\OdProperty.h>           // Base property object
#include /* */ <Views\OdBoolProp.h>           // Boolean property
#include /* */ <Views\OdStringProp.h>         // String property
#include /* */ <Views\OdIntProp.h>            // Integer property
#include /* */ <Views\OdDWordProp.h>          // DWORD property
#include /* */ <Views\OdLineProp.h>           // Line properties
#include /* */ <Views\OdFillProp.h>           // Fill properties
#include /* */ <Views\OdFontProp.h>           // Font properties
#include /* */ <Views\OdEditProp.h>           // Edit properties
#include /* */ <Views\OdOrientationProp.h>    // Orientation properties
#include /* */ <Views\OdPropertyCache.h>      // Stores the properties

// Endpoints
#include /* */ <Views\OdEndpoint.h>           // Endpoint abstract base class
#include /* */ <Views\OdArrowEndpt.h>         // Arrow endpoint
#include /* */ <Views\OdDiamondEndpt.h>       // Diamond endpoint
#include /* */ <Views\OdCircleEndpoint.h>     // Circle Endpoint

// Components
#include /* */ <Views\OdComponentId.h>        // Component identification
#include /* */ <Views\OdComponentPos.h>       // Component position
#include /* */ <Views\OdGraph.h>              // Graph navigation interfaces
#include /* */ <Views\OdComponent.h>          // Base graphical component
#include /* */ <Views\OdPointComp.h>          // Component with vertices
#include /* */ <Views\OdPortComp.h>           // Component Ports
#include /* */ <Views\OdCirclePort.h>         // Circle Ports
#include /* */ <Views\OdConnection.h>         // Port Connections
#include /* */ <Views\OdLineComp.h>           // Line component
#include /* */ <Views\OdRectComp.h>           // Rectangle component
#include /* */ <Views\OdPolygonComp.h>        // Polygon component
#include /* */ <Views\OdCurveComp.h>          // Curve component
#include /* */ <Views\OdClosedCurveComp.h>    // Closed curve component
#include /* */ <Views\OdEllipseComp.h>        // Ellipse component
#include /* */ <Views\OdTextComp.h>           // Text component
#include /* */ <Views\OdLabelComp.h>          // Label component
#include /* */ <Views\OdDib.h>                // DIB class for image component
#include /* */ <Views\OdIcon.h>               // Load icons into DIBs
#include /* */ <Views\OdImageCache.h>         // Caching for images
#include /* */ <Views\OdImageComp.h>          // Bitmapped image component
#include /* */ <Views\OdMetafileComp.h>       // Metafile component
#include /* */ <Views\OdSymbolComp.h>         // Symbol component
#include /* */ <Views\OdLinkShape.h>          // Link shapes
#include /* */ <Views\OdLinkComp.h>           // Link component
#include /* */ <Views\OdCompTracker.h>        // Component tracking
#include /* */ <Views\OdWndComp.h>            // Windowed components

// Commands

#include /* */ <Views\OdCommandIds.h>			// Command IDs
#include /* */ <Views\OdCommand.h>            // Base command

#include /* */ <Views\OdUpdateCmd.h>          // Update command
#include /* */ <Views\OdIndexedCmd.h>         // Command which stores indices
#include /* */ <Views\OdInsertCmd.h>          // Insert components
#include /* */ <Views\OdDeleteCmd.h>          // Delete components

#include /* */ <Views\OdMoveCmd.h>            // Move components
#include /* */ <Views\OdRotateCmd.h>          // Rotate components
#include /* */ <Views\OdScaleCmd.h>           // Scale components
#include /* */ <Views\OdGroupCmd.h>           // Group components
#include /* */ <Views\OdUngroupCmd.h>         // Ungroup components
#include /* */ <Views\OdOrderCmd.h>           // Order components
#include /* */ <Views\OdLinkCmd.h>            // Create a link

#include /* */ <Views\OdNameCmd.h>            // Change the name
#include /* */ <Views\OdTextCmd.h>            // Change the text
#include /* */ <Views\OdPropertyCmd.h>        // Change a property
#include /* */ <Views\OdFontCmd.h>            // Font command
#include /* */ <Views\OdInsertVertexCmd.h>    // Insert a vertex
#include /* */ <Views\OdMoveVertexCmd.h>      // Move a vertex
#include /* */ <Views\OdDeleteVertexCmd.h>    // Delete a vertex

#include /* */ <Views\OdMacroCmd.h>           // Macro command
#include /* */ <Views\OdAlignCmd.h>           // Align components
#include /* */ <Views\OdTransparencyCmd.h>    // Set image transparency
#include /* */ <Views\OdMovePortCmd.h>        // Move a port
#include /* */ <Views\OdSizeCmd.h>            // Size components
#include /* */ <Views\OdSpacingCmd.h>         // Space components evenly


// Binary Space Partitioning Trees
#include /* */ <Views\OdBspRect.h>			  // Rectangle that is associated with a component
#include /* */ <Views\OdBspNode.h>			  // BSP tree node
#include /* */ <Views\OdBspTree.h>			  // The entire BSP tree

// OLE Drag and Drop
#include /* */ <Views\OdDropTarget.h>         // OLE drop target
#include /* */ <Views\OdDropSource.h>         // OLE drop source

// Model View Controller
#include /* */ <Views\OdModel.h>              // Model class
#include /* */ <Views\OdViewport.h>           // Viewport class
#include /* */ <Views\OdController.h>         // Controller class

// Dialogs
#include /* */ <Views\OdComponentLB.h>        // Component listbox
#include /* */ <Views\OdGridDlg.h>            // Grid properties
#include /* */ <Views\OdComponentDlg.h>       // List of components
#include /* */ <Views\OdZoomDlg.h>            // Magnification
#include /* */ <Views\OdMeasurePropSheet.h>   // Diagram size and units of measure

#include /* */ <Views\OdHatchLB.h>            // Hatch listbox
#include /* */ <Views\OdLineStyleLB.h>        // Line style listbox
#include /* */ <Views\OdLineSizeLB.h>         // Line size listbox

#include /* */ <Views\OdGeneralCompPP.h>      // General property page
#include /* */ <Views\OdEditCompPP.h>         // Edit property page
#include /* */ <Views\OdLabelCompPP.h>        // Line property page
#include /* */ <Views\OdLineCompPP.h>         // Line property page
#include /* */ <Views\OdFillCompPP.h>         // Fill property page
#include /* */ <Views\OdFontCompPP.h>         // Font property page
#include /* */ <Views\OdPosSizeCompPP.h>      // Position and Size property page
#include /* */ <Views\OdTextCompPP.h>         // Text property page

#include /* */ <Views\OdCompPropSheet.h>      // Component prop sheet
#include /* */ <Views\OdDefPropSheet.h>       // Default properties prop sheet


#include /* */ <Views\OdSymbolConverter.h>  // Objective Views 1.0x symbol converter

#ifdef _OVPRO
	#include /* */ <Foundation\properties\AxProperty.h> // ActiveX properties
	#include /* */ <Views\OdCodeEdit.h>         // script editor interfaces
	#include /* */ <Views\OdVBLang.h>           // VBScript language specific code
	#include /* */ <Views\OdJavaLang.h>         // JavaScript language specific code
	#include /* */ <Views\OdAxComp.h>           // ActiveX component
	#include /* */ <Views\OdScriptModel.h>      // scripting model
	#include /* */ <Views\OdScriptLangCmd.h>      // Change scripting language
	#include /* */ <Views\OdAxController.h>     // ActiveX Controller class
	#include /* */ <Views\OdAxInsertDlg.h>      // Insert ActiveX control
	#include /* */ <Views\OdAxPP.h>             // ActiveX property page
	#include /* */ <Views\OdEventBar.h>         // Script code view event bar

	// Dialogs
	#include /* */ <Views\OdColorPopDlg.h>		// popup color property editor window
	#include /* */ <Views\OdPopColorTabs.h>		// tab control used in popup color window
	#include /* */ <Views\OdPopColorWell.h>		// color well used in popup color window
	#include /* */ <Views\OdSysColorList.h>		// owner draw list box for system colors
	#include /* */ <Views\OdFrameButton.h>		// owner draw button for prop browse list
	#include /* */ <Views\OdPropListBox.h>		// list box for browsing enumerated types
	#include /* */ <Views\OdPropEditCtrl.h>		// edit control used in prop list box
#endif

#if _OV_VER != 0x0800
#pragma message( "You have tried to compile with Objective Views header files which are not from version 7.11" )
#pragma message( "Please make sure that you have correctly set up your include directory!" )
#error Wrong OV header files.
#endif // _OV_VER

/////////////////////////////////////////////////////////////////////////////

#endif // __ODALL_H__
