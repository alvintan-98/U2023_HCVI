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
//@doc SRGVBarGraph
//@module SRGVBarGraph.h|  definition of the VBar and EX_VBar graph display class<nl>
//Copyright © 1999, 2002 Rogue Wave Software Inc.
//Written by Bob Powell (www.roguewave.com)

/////////////////////////////////////////////////////////////
//
// SRGVBarGraph.h: definition of the VBar and EX_VBar graph display class
//
/////////////////////////////////////////////////////////////

#ifdef _OBJCHART_DLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OC_DATA
#endif

#ifndef __SRGVBarGraph__
#define __SRGVBarGraph__


////////////////////////////////////////////////////////
// Autoduck comment block for SRGVBarGraph
//
//@doc SRGVBarGraph


// adinsert SRGVBarGraph

////////////////////////////////////////////////////////

//@doc SRGVBarGraph
//@class Performs data drawing for Vertical Bar and EX_VBar graph types<nl>
//Inherits axis drawing abilities from SRGVBarAxisBase, 
//basic graph component functions from SRGDisplayBase, and 
//component and font capabilities from SRGraphTitle
//@base public | SRGVBarAxisBase
//@devnote All PrepareXXX, DrawXXXAxis, and DrawXXXLabels routines are defined in SRGVBarAxisBase. 
//This class defines all DrawXXXData functions -- only the DrawVBarData function does anything useful.
//@see <c SRGraphDisplay> and <c SRGDisplayBase> for description of functions unused by this class
class SRGVBarGraph : public SRGVBarAxisBase
{
	DECLARE_SERIAL(SRGVBarGraph);

	
//@access Public member functions
public:

	//@cmember Constructor
	SRGVBarGraph();

	//@cmember Virtual destructor for this class
	virtual ~SRGVBarGraph();

//@access Protected member functions
protected:

	//@cmember Draws vertical bar chart data
	virtual void DrawVBarData();
	
	// XML Formatter for SRGVBarGraph
	friend class SRGVBarGraphFTR;
};

#endif //__SRGVBarGraph__

// Reset DLL declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR
