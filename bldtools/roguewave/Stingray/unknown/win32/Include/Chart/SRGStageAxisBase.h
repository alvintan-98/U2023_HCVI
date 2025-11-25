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
//@doc SRGStageAxisBase
//@module SRGStageAxisBase.h|  definition of the Stage and Iso Ribbon Axis Base display class<nl>
//Copyright © 1999, 2002 Rogue Wave Software Inc.
//Written by Bob Powell (www.roguewave.com)

/////////////////////////////////////////////////////////////
//
// SRGStageAxisBase.h: definition of the Stage and Iso Ribbon Axis Base display class
//
/////////////////////////////////////////////////////////////

#ifdef _OBJCHART_DLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OC_DATA
#endif

#ifndef __SRGStageAxisBase__
#define __SRGStageAxisBase__


////////////////////////////////////////////////////////
// Autoduck comment block for SRGStageAxisBase
//
//@doc SRGStageAxisBase


// adinsert SRGStageAxisBase

////////////////////////////////////////////////////////

//@doc SRGStageAxisBase
//@class An abstract base class for display classes that support Stage and Platform axis types<nl>
//Inherits basic graph component capabilites from SRGDisplayBase and font abilities from SRGraphTitle
//@base public | SRGDisplayBase
//@devnote A family of graph-type specific component classes are derived from this class.<nl>
//This class defines all of SRGDisplayBase's pure virtual PrepareXXX, DrawXXXAxis, and DrawXXXLabels routines. 
//The DrawXXXData functions must be defined in the derived classes.
//@see <c SRGraphDisplay> and <c SRGDisplayBase> for description of functions unused by this class
class SRGStageAxisBase : public SRGDisplayBase
{

DECLARE_DYNAMIC( SRGStageAxisBase);
	
//@access
/* Public member functions */
public:

	//@cmember
	/* Constructor */
	SRGStageAxisBase();

	//@cmember
	/* Virtual destructor for this class */
	virtual ~SRGStageAxisBase();

//@access
/* Protected member functions */
protected:
	//@cmember
	/* Prepares the display component for drawing */
	virtual void PrepareDisplay();

	//@cmember
	/* Calculates scale ranges for most simple graph types */
	virtual void PrepareYScale();

	//@cmember
	/* Calculates the size of a stage or platform axis */
	virtual int StageCalcSize(CRect *BackPlane);

	//@cmember
	/* Draws labels and annotations on the stage or platform graphs */
	virtual void DrawStageLabels();

	//@cmember
	/* Draws the "stage" type axis */
	virtual void DrawStageAxis();

	//@cmember
	/* Called to draw standard X,Y labels - used if converted to VBar */
	virtual void DrawClassicLabels();
	
	//@cmember
	/* Called to draw standard X,Y axes - used if converted to VBar */
	virtual void DrawClassicAxis();
};

#endif //__SRGStageAxisBase__

// Reset DLL declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR
