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
//@doc SRGStepGraph
//@module SRGStepGraph.h|  definition of the Step and StepLineOnly graph display class<nl>
//Copyright © 1999, 2002 Rogue Wave Software Inc.
//Written by Bob Powell (www.roguewave.com)

/////////////////////////////////////////////////////////////
//
// SRGStepGraph.h: definition of the Step and StepLineOnly graph display class
//
/////////////////////////////////////////////////////////////

#ifdef _OBJCHART_DLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OC_DATA
#endif

#ifndef __SRGStepGraph__
#define __SRGStepGraph__


////////////////////////////////////////////////////////
// Autoduck comment block for SRGStepGraph
//
//@doc SRGStepGraph


// adinsert SRGStepGraph

////////////////////////////////////////////////////////

//@doc SRGStepGraph
//@class Performs data drawing for Step and StepLineOnly graph type<nl>
//Inherits axis drawing abilities from SRGClassicAxisBase, 
//basic graph component functions from SRGDisplayBase, and 
//component and font capabilities from SRGraphTitle
//@base public | SRGClassicAxisBase
//@devnote All PrepareXXX, DrawXXXAxis, and DrawXXXLabels routines are defined in SRGClassicAxisBase. 
//This class defines all DrawXXXData functions -- only the DrawStepData function does anything useful.
//@see <c SRGraphDisplay> and <c SRGDisplayBase> for description of functions unused by this class
class SRGStepGraph : public SRGClassicAxisBase
{
	DECLARE_SERIAL(SRGStepGraph);

	
//@access Public member functions
public:

	//@cmember Constructor
	SRGStepGraph();

	//@cmember Virtual destructor for this class
	virtual ~SRGStepGraph();

//@access Protected member functions
protected:
	//@cmember Draws the data for the step charts
	virtual void DrawStepData();

	// XML Formatter for SRGStepGraph
	friend class SRGStepGraphFTR;
};

#endif //__SRGStepGraph__

// Reset DLL declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR
