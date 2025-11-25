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
//@doc SRGBubbleGraph
//@module SRGBubbleGraph.h|  definition of the Bubble Graph display class<nl>
//Copyright © 1999, 2002 Rogue Wave Software Inc.
//Written by Bob Powell (www.roguewave.com)

/////////////////////////////////////////////////////////////
//
// SRGBubbleGraph.h: definition of the Bubble Graph display class
//
/////////////////////////////////////////////////////////////


#ifdef _OBJCHART_DLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OC_DATA
#endif

#ifndef __SRGBubbleGraph__
#define __SRGBubbleGraph__


////////////////////////////////////////////////////////
// Autoduck comment block for SRGBubbleGraph
//
//@doc SRGBubbleGraph


// adinsert SRGBubbleGraph

////////////////////////////////////////////////////////

//@doc SRGBubbleGraph
//@class The graph display component specialized for Bubble charts<nl> 
//Bubble charts use the same axis drawing system as XY scatter charts.<nl> 
//Inherits basic graph component functions from SRGDisplayBase, and 
//component and font capabilities from SRGraphTitle
//@base public | SRGDisplayBase
//@devnote This class defines all of SRGDisplayBase's PrepareXXX, DrawXXXAxis, DrawXXXLabels, 
//and DrawXXXData functions, but only the Bubble chart functions do anything useful.
//@see <c SRGraphDisplay> and <c SRGDisplayBase> for description of functions unused by this class.
class SRGBubbleGraph : public SRGDisplayBase
{
	DECLARE_SERIAL(SRGBubbleGraph);

	
//@access Public member functions
public:

	//@cmember Constructor
	SRGBubbleGraph();

	//@cmember Virtual destructor for this class
	virtual ~SRGBubbleGraph();

//@access Protected member functions
protected:

	//@cmember Prepares the display component for drawing
	virtual void PrepareDisplay();//

	//@cmember Calculates X and Y scale information for Bubble graphs
	virtual void PrepareBubble();//

	//@cmember Draws Bubble data
	virtual void DrawBubbleData();//

	//@cmember Draws X,Y scatter labels
	virtual void DrawScatterLabels();//

	//@cmember Draws X,Y scatter axes 
	virtual void DrawScatterAxis();//
	
	//@cmember Called to draw standard X,Y axes - called by DrawScatter Axis
	virtual void DrawClassicAxis();//

	// XML Formatter for SRGBubbleGraph
	friend class SRGBubbleGraphFTR;

};

#endif //__SRGBubbleGraph__

// Reset DLL declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR
