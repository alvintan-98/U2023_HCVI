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
//@doc SRGAreaGraph
//@module SRGAreaGraph.h|  definition of the Area graph display class<nl>
//Copyright © 1999, 2002 Rogue Wave Software Inc.
//Written by Bob Powell (www.roguewave.com)

/////////////////////////////////////////////////////////////
//
// SRGAreaGraph.h: definition of the Area graph display class
//
/////////////////////////////////////////////////////////////


#ifdef _OBJCHART_DLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OC_DATA
#endif

#ifndef __SRGAreaGraph__
#define __SRGAreaGraph__


////////////////////////////////////////////////////////
// Autoduck comment block for SRGAreaGraph
//
//@doc SRGAreaGraph


// adinsert SRGAreaGraph

////////////////////////////////////////////////////////

//@doc SRGAreaGraph
//@class Performs data drawing for Area graph type<nl>
//Inherits axis drawing abilities from SRGClassicAxisBase, 
//basic graph component functions from SRGDisplayBase, and 
//component and font capabilities from SRGraphTitle
//@base public | SRGClassicAxisBase
//@devnote All PrepareXXX, DrawXXXAxis, and DrawXXXLabels routines are defined in SRGClassicAxisBase. 
//This class defines all DrawXXXData functions -- only the DrawAreaData function does anything useful.
//@see <c SRGraphDisplay> and <c SRGDisplayBase> for description of functions unused by this class
class SRGAreaGraph : public SRGClassicAxisBase
{
	DECLARE_SERIAL(SRGAreaGraph);

	
//@access Public member functions
public:
	//@cmember Constructor
	SRGAreaGraph();

	//@cmember Virtual destructor for this class
	virtual ~SRGAreaGraph();

//@access Protected member functions
protected:
	//@cmember Draws area charts
	virtual void DrawAreaData();

	// XML Formatter for SRGAreaGraph
	friend class SRGAreaGraphFTR;

};

#endif //__SRGAreaGraph__

// Reset DLL declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR
