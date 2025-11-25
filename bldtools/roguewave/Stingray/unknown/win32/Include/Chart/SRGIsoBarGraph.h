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
//@doc SRGIsoBarGraph
//@module SRGIsoBarGraph.h|  definition of the IsoBar graph display class<nl>
//Copyright © 1999, 2002 Rogue Wave Software Inc.
//Written by Bob Powell (www.roguewave.com)

/////////////////////////////////////////////////////////////
//
// SRGIsoBarGraph.h: definition of the IsoBar graph display class
//
/////////////////////////////////////////////////////////////

#ifdef _OBJCHART_DLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OC_DATA
#endif

#ifndef __SRGIsoBarGraph__
#define __SRGIsoBarGraph__


////////////////////////////////////////////////////////
// Autoduck comment block for SRGIsoBarGraph
//
//@doc SRGIsoBarGraph


// adinsert SRGIsoBarGraph

////////////////////////////////////////////////////////

//@doc SRGIsoBarGraph
//@class Performs data drawing for IsoBar graph type<nl>
//Inherits axis drawing abilities from SRGStageAxisBase, 
//basic graph component functions from SRGDisplayBase, and 
//component and font capabilities from SRGraphTitle
//@base public | SRGStageAxisBase
//@devnote All PrepareXXX, DrawXXXAxis, and DrawXXXLabels routines are defined in SRGClassicAxisBase. 
//This class defines all DrawXXXData functions -- only the DrawIsoBarData function does anything useful.
//@see <c SRGraphDisplay> and <c SRGDisplayBase> for description of functions unused by this class.
class SRGIsoBarGraph : public SRGStageAxisBase
{
	DECLARE_SERIAL(SRGIsoBarGraph);

	
//@access Public member functions
public:

	//@cmember Constructor
	SRGIsoBarGraph();

	//@cmember Virtual destructor for this class
	virtual ~SRGIsoBarGraph();

//@access Protected member functions
protected:

	//@cmember Draws "Manhattan" bars
	virtual void DrawIsoBarData();

	//@cmember Draws vertical bar chart data (used to plot data with neg values)
	virtual void DrawVBarData();

	// XML Formatter for SRGIsoBarGraph
	friend class SRGIsoBarGraphFTR;
};

#endif //__SRGIsoBarGraph__

// Reset DLL declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR
