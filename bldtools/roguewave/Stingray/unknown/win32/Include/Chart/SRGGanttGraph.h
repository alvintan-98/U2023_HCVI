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
//@doc SRGGanttGraph
//@module SRGGanttGraph.h|  definition of the Gantt graph display class<nl>
//Copyright © 1999, 2002 Rogue Wave Software Inc.
//Written by Bob Powell (www.roguewave.com)

/////////////////////////////////////////////////////////////
//
// SRGGanttGraph.h: definition of the Gantt graph display class
//
/////////////////////////////////////////////////////////////


#ifdef _OBJCHART_DLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OC_DATA
#endif

#ifndef __SRGGanttGraph__
#define __SRGGanttGraph__


////////////////////////////////////////////////////////
// Autoduck comment block for SRGGanttGraph
//
//@doc SRGGanttGraph


// adinsert SRGGanttGraph

////////////////////////////////////////////////////////

//@doc SRGGanttGraph
//@class The graph display component specialized for Gantt charts
//Inherits basic graph component functions from SRGDisplayBase, and 
//component and font capabilities from SRGraphTitle
//@base public | SRGDisplayBase
//@devnote This class defines all of SRGDisplayBase's PrepareXXX, DrawXXXAxis, DrawXXXLabels, 
//and DrawXXXData functions, but only the Gantt chart functions do anything useful.
//@see <c SRGraphDisplay> and <c SRGDisplayBase> for description of functions unused by this class.
class SRGGanttGraph : public SRGDisplayBase
{
	DECLARE_SERIAL(SRGGanttGraph);

	
//@access Public member functions
public:

	//@cmember Constructor
	SRGGanttGraph();

	//@cmember Virtual destructor for this class
	virtual ~SRGGanttGraph();

//@access Protected member functions
protected:
	//@cmember Prepares the display component for drawing
	virtual void PrepareDisplay();//

	//@cmember Calculates scale ranges for most simple graph types
	virtual void PrepareYScale();//

	//@cmember Called to draw standard X,Y axes
	virtual void DrawClassicAxis();//

	//@cmember Draws the YX axis for use with horizontal bar charts
	virtual void DrawYXAxis();//

	//@cmember Draws Gantt labels
	virtual void DrawGanttLabels();//

	//@cmember Draws Gantt data
	virtual void DrawGanttData();//

	// XML Formatter for SRGGanttGraph
	friend class SRGGanttGraphFTR;

};

#endif //__SRGGanttGraph__

// Reset DLL declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR
