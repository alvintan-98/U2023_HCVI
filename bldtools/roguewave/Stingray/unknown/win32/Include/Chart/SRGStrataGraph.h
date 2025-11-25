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
//@doc SRGStrataGraph
//@module SRGStrataGraph.h|  definition of the Strata graph display class<nl>
//Copyright © 1999, 2002 Rogue Wave Software Inc.
//Written by Bob Powell (www.roguewave.com)

/////////////////////////////////////////////////////////////
//
// SRGStrataGraph.h: definition of the Strata graph display class
//
/////////////////////////////////////////////////////////////

#ifdef _OBJCHART_DLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OC_DATA
#endif

#ifndef __SRGStrataGraph__
#define __SRGStrataGraph__


////////////////////////////////////////////////////////
// Autoduck comment block for SRGStrataGraph
//
//@doc SRGStrataGraph


// adinsert SRGStrataGraph

////////////////////////////////////////////////////////

//@doc SRGStrataGraph
//@class Performs data drawing for Strata graph type<nl>
//Inherits axis drawing abilities from SRGClassicAxisBase, 
//basic graph component functions from SRGDisplayBase, and 
//component and font capabilities from SRGraphTitle
//@base public | SRGClassicAxisBase
//@devnote All PrepareXXX, DrawXXXAxis, and DrawXXXLabels routines are defined in SRGClassicAxisBase. 
//This class defines all DrawXXXData functions -- only the DrawStrataData function does anything useful.
//It also overrides PrepareDisplay and PrepareStrata functions.
//@see <c SRGraphDisplay> and <c SRGDisplayBase> for description of functions unused by this class
class SRGStrataGraph : public SRGClassicAxisBase
{
	DECLARE_SERIAL(SRGStrataGraph);

	
//@access Public member functions
public:

	//@cmember Constructor
	SRGStrataGraph();

	//@cmember Virtual destructor for this class
	virtual ~SRGStrataGraph();

//@access Protected member functions
protected:

	//@cmember Prepares the display component for drawing
	virtual void PrepareDisplay();

	//@cmember Pre-display preparation for strata graphs
	virtual void PrepareStrata();

	//@cmember Draws strata graphs
	virtual void DrawStrataData();

	// XML Formatter for SRGStrataGraph
	friend class SRGStrataGraphFTR;
};

#endif //__SRGStrataGraph__

// Reset DLL declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR
