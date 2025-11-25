//////////////////////////////////////////////////////////////////////
// Copyright © 1999, 2002 Rogue Wave Software Inc.                                          
// All Rights Reserved. This source code is only
// intended as a supplement to the Stingray Objective Chart product.
// See the help files for detailed information regarding the use of these classes
/////////////////////////////////////////////////////////////////////


/////////////////////////////////////////////////////////////
// The text comments in this file are formatted to generate
// a help file on build using Microsoft's free Autoduck tool.
// The help file is available with this source and it is
// recommended that you use this file in conjunction with the
// mfc help files.
/////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////
//@doc SRGWebGraph
//@module SRGWebGraph.h|  definition of the Web Graph display class<nl>
//Copyright © 1999, 2002 Rogue Wave Software Inc.
//Written by Bob Powell (www.roguewave.com)

/////////////////////////////////////////////////////////////
//
// SRGWebGraph.h: definition of the Web Graph display class
//
/////////////////////////////////////////////////////////////

#ifdef _OBJCHART_DLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OC_DATA
#endif

#ifndef __SRGWebGraph__
#define __SRGWebGraph__


////////////////////////////////////////////////////////
// Autoduck comment block for SRGWebGraph
//
//@doc SRGWebGraph


// adinsert SRGWebGraph

////////////////////////////////////////////////////////

//@doc SRGWebGraph
//@class The graph display component specialized for Web and AreaWeb charts
//Inherits basic graph component functions from SRGDisplayBase, and 
//component and font capabilities from SRGraphTitle
//@base public | SRGDisplayBase
//@devnote This class defines all of SRGDisplayBase's PrepareXXX, DrawXXXAxis, DrawXXXLabels, 
//and DrawXXXData functions, but only the Web chart functions do anything useful.
//@see <c SRGraphDisplay> and <c SRGDisplayBase> for description of functions unused by this class.
class SRGWebGraph : public SRGDisplayBase
{
	DECLARE_SERIAL(SRGWebGraph);

	
//@access Public member functions
public:

	//@cmember Constructor
	SRGWebGraph();

	//@cmember Virtual destructor for this class
	virtual ~SRGWebGraph();

//@access Protected member functions
protected:
	//@cmember Prepares the display component for drawing
	virtual void PrepareDisplay();//

	//@cmember Calculates scale ranges for most simple graph types
	virtual void PrepareYScale();//

	//@cmember Draws Web chart labels
	virtual void DrawWebLabels();//

	//@cmember Draws Web chart axes
	virtual void DrawWebAxis();//

	//@cmember Draws Web char data
	virtual void DrawWebData();//

	// XML Formatter for SRGWebGraph
	friend class SRGWebGraphFTR;
};

#endif //__SRGWebGraph__

// Reset DLL declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR
