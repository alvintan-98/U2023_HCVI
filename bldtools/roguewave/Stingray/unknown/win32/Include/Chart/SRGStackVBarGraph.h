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
//@doc SRGStackVBarGraph
//@module SRGStackVBarGraph.h|  definition of the Stacked Vertical Bar graph display class<nl>
//Copyright © 1999, 2002 Rogue Wave Software Inc.
//Written by Bob Powell (www.roguewave.com)

/////////////////////////////////////////////////////////////
//
// SRGStackVBarGraph.h: definition of the Stacked Vertical Bar graph display class
//
/////////////////////////////////////////////////////////////

#ifdef _OBJCHART_DLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OC_DATA
#endif

#ifndef __SRGStackVBarGraph__
#define __SRGStackVBarGraph__


////////////////////////////////////////////////////////
// Autoduck comment block for SRGStackVBarGraph
//
//@doc SRGStackVBarGraph


// adinsert SRGStackVBarGraph

////////////////////////////////////////////////////////

//@doc SRGStackVBarGraph
//@class Performs data drawing for Stacked Vertical Bar graph type<nl>
//Inherits axis drawing abilities from SRGVBarAxisBase, 
//basic graph component functions from SRGDisplayBase, and 
//component and font capabilities from SRGraphTitle
//@base public | SRGVBarAxisBase
//@devnote All PrepareXXX, DrawXXXAxis, and DrawXXXLabels routines are defined in SRGClassicAxisBase. 
//This class defines all DrawXXXData functions -- only the DrawStackVBarData function does anything useful.
//@see <c SRGraphDisplay> and <c SRGDisplayBase> for description of functions unused by this class.
class SRGStackVBarGraph : public SRGVBarAxisBase
{
	DECLARE_SERIAL(SRGStackVBarGraph);

//@access Public member functions
public:

	//@cmember Constructor
	SRGStackVBarGraph();

	//@cmember Virtual destructor for this class
	virtual ~SRGStackVBarGraph();

//@access Protected member functions
protected:

	//@cmember Draws vertical stacked bars
	virtual void DrawStackVBarData();

	// XML Formatter for SRGStackVBarGraph
	friend class SRGStackVBarGraphFTR;

};

#endif //__SRGStackVBarGraph__

// Reset DLL declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR
