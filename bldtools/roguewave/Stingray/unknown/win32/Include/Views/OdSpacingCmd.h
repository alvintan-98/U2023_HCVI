/////////////////////////////////////////////////////////////////////////////
//@doc CODSpacingCommand
//@module OdSpacingCmd.h | Declaration of the <c CODSpacingCommand> class.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: Jeff Boenig
// <nl>Created: 10/98
// 
/////////////////////////////////////////////////////////////////////////////
#pragma once
#ifndef __ODSPACINGCMD_H__
#define __ODSPACINGCMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODSpacingCommand
//
//@class Evenly space a set of components. The spacing command can be used
// to adjust the position of the set of components so that they are evenly
// spaced horizontally, vertically, or both. The spacing value can either
// be a fixed value specified by the caller or it can be calculated
// automatically so that the components are spread evenly across their
// current range. The <mf CODSpacingCommand::SetHorizontalSpacing> and
// <mf CODSpacingCommand::SetVerticalSpacing> functions are used to set
// the spacing mode and optional spacing value.
//
// The command saves the position of each component in a map prior to
// execution, so that <mf CODComponent::SetPosition> can be used by
// <mf CODSizeCommand::Unexecute> to restore the position and size of
// the components.
//
//@base public | CODCommand
//
//@xref <mf CODModel::SpaceComponentsAcross>,<mf CODModel::SpaceComponentsDown>
//
class CODSpacingCommand : public CODCommand
{
	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODSpacingCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODSpacingCommand();

	//@enum CODSpacingCommand::Mode | Used to specify the type of spacing
	// applied by a CODSpacingCommand. The mode can be specified for both
	// horizontal and vertical spacing using the functions
	// <mf CODSpacingCommand::SetHorizontalSpacing> and
	// <mf CODSpacingCommand::SetVerticalSpacing>.
	enum Mode
	{
		OD_SPACING_NONE,
		OD_SPACING_FIXED,
		OD_SPACING_AUTO
	};

// Attributes
protected:
	//@cmember
	/* Indicates type of horizontal spacing applied. */
	Mode m_modeHorz;

	//@cmember
	/* Indicates type of vertical spacing applied. */
	Mode m_modeVert;

	//@cmember
	/* Horizontal and vertical spacing values. */
	CSize m_szSpacing;

	//@cmember
	/* Maps components to their old position and size. */
	CMap<CODComponent*,CODComponent*,CODComponentPosition*,CODComponentPosition*> m_mapOldPositions;

public:
	//@cmember
	/* Sets horizontal spacing mode and optional value. */
	void SetHorizontalSpacing(const Mode modeSpacing = OD_SPACING_AUTO, const int nSpacing = 0);

	//@cmember
	/* Sets vertical spacing mode and optional value. */
	void SetVerticalSpacing(const Mode modeSpacing = OD_SPACING_AUTO, const int nSpacing = 0);

// Operations
public:
	//@cmember
	/* Spaces the components. */
	virtual BOOL Execute();

	//@cmember
	/* Restores the old sizes of the changed components. */
	virtual BOOL Unexecute();

	//@cmember
	/* Make a copy of this spacing command. */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Print information on this command for logging purposes. */
	virtual void Sprint(CString& strCmd);

// Implementation
public:
	//@cmember
	/* Adds a component to the list of affected components. */
	virtual void AddComponent(CODComponent* pComp);
	//@cmember
	/* Removes a component to the list of affected components. */
	virtual void RemoveComponent(CODComponent* pComp);

protected:
	//@cmember
	/*  Save the position of a component. */
	void SavePosition(CODComponent* pComp);
	//@cmember
	/*  Get the saved position of a component. */
	CODComponentPosition* GetPosition(CODComponent* pComp) const;
	//@cmember
	/* Clears all saved component positions. */
	void ClearPositions();
};

///////////////////////////////////////////////////////////////////////////
// CODSpacingCommand inline methods

//@mfunc Sets horizontal spacing mode and optional value.
//@rdesc void
//@parm Spacing mode.
//@parm Spacing value.
//@comm The spacing mode is one of the following: OD_SPACING_NONE,
// OD_SPACING_FIXED, OD_SPACING_AUTO. OD_SPACING_NONE indicates that
// no horizontal spacing is performed. OD_SPACING_FIXED indicates that
// components will be spaced according to the given spacing value.
// OD_SPACING_AUTO indicates that components will be evenly spaced between
// the left-most component and the right-most component.
inline void CODSpacingCommand::SetHorizontalSpacing(const Mode modeSpacing, const int nSpacing)
{
	m_modeHorz = modeSpacing;
	m_szSpacing.cx = nSpacing;
}

//@mfunc Sets vertical spacing mode and optional value.
//@rdesc void
//@parm Spacing mode.
//@parm Spacing value.
//@comm The spacing mode is one of the following: OD_SPACING_NONE,
// OD_SPACING_FIXED, OD_SPACING_AUTO. OD_SPACING_NONE indicates that
// no vertical spacing is performed. OD_SPACING_FIXED indicates that
// components will be spaced according to the given spacing value.
// OD_SPACING_AUTO indicates that components will be evenly spaced between
// the top-most component and the bottom-most component.
inline void CODSpacingCommand::SetVerticalSpacing(const Mode modeSpacing, const int nSpacing)
{
	m_modeVert = modeSpacing;
	m_szSpacing.cy = nSpacing;
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODSPACINGCMD_H__

/////////////////////////////////////////////////////////////////////////////
