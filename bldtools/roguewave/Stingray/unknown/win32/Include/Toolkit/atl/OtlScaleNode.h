// OtlScaleNode.h
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved

#ifndef __OTLSCALENODE_H__
#define __OTLSCALENODE_H__

#ifndef __OTLBASE_H__
	#error otlscalenode.h requires otlbase.h to be included first
#endif

#include <Toolkit\atl\otllayoutnode.h>

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

namespace StingrayOTL
{

/////////////////////////////////////////////////////////////////////////////
// COtlScaleNode

class COtlScaleNode : public COtlLayoutNode
{

	void OnRecalcLayout(LPRECT lpRect,
						const RECT& rectDesired,
						BOOL bChildNegotiate,
						BOOL bStrictRecalc)
	{
		// Apply layout to all child nodes
		COtlLayoutNode* pNode = 0;
		RECT rectChildDesired;
		RECT rectChildInitial;
		RECT rectNodeInitial;
		GetInitialRect(&rectNodeInitial);
		RECT rectUsed;

		OTLNODELIST::iterator ppNode;
		for(ppNode = m_children.begin(); ppNode != m_children.end(); ppNode++) 
		{
			OTLASSERT(*ppNode);
			pNode = *ppNode;
			pNode->GetInitialRect(&rectChildInitial);
			CalcNewChildNodeRect(&rectChildDesired, rectNodeInitial, rectDesired, rectChildInitial);

			// We have the desired rect of the child node - attempt
			// to apply this rect. If child negotiation is enabled, child
			// node may suggest an alternate sizing.
			pNode->RecalcLayout(&rectUsed, rectChildDesired,bChildNegotiate,bStrictRecalc);

			// if child suggested an alternate sizing, and we allow child negotiation,
			// process the requested size as desired. Do nothing if size is ok.
			if( bChildNegotiate && !::EqualRect(&rectUsed, &rectChildDesired) ) 
			{

				// TODO: rect massaging here...

				// If rectUsed has been changed, apply again, with no child negotiation
				RECT r;
				pNode->RecalcLayout(&r, rectUsed,FALSE,bStrictRecalc);
			}

		}

		SetCurrentRect(rectDesired);
		if( lpRect )
			::CopyRect(lpRect, &rectDesired);

	}

	/////////////////////////////////////////////////////////////////////////////
	// Protected Implementation
	//

	// Based on raw data passed in, calculate and return the new child
	// node rectangle.
	void CalcNewChildNodeRect(	LPRECT lpRect,
								const RECT& rectNodeInitial,
								const RECT& rectNodeNew,
								const RECT& rectChildInitial)
	{
		OTLASSERT(lpRect);
		RECT rectChildNew;

		// Use initial rect's as baseline for size calculation to avoid
		// cumulative rounding error.

		// Width aspect: new relative to old
		float fAspectWidth=1.0;
		if(OtlRectWidth(rectNodeInitial)>0)
			 fAspectWidth=(float)OtlRectWidth(rectNodeNew)/(float)OtlRectWidth(rectNodeInitial);

		// Height aspect: new relative to old
		float fAspectHeight=1.0;
		if(OtlRectHeight(rectNodeInitial)>0)
			 fAspectHeight=(float)OtlRectHeight(rectNodeNew)/(float)OtlRectHeight(rectNodeInitial);

		// now, recalc rectangle based on aspect change: (round to nearest int)
		rectChildNew.left=(int)((float)rectChildInitial.left*fAspectWidth+0.5);
		rectChildNew.right=(int)((float)rectChildInitial.right*fAspectWidth+0.5);
		rectChildNew.top=(int)((float)rectChildInitial.top*fAspectHeight+0.5);
		rectChildNew.bottom=(int)((float)rectChildInitial.bottom*fAspectHeight+0.5);

		// Done!
		::CopyRect(lpRect, &rectChildNew);
	}
};


};	// namespace StingrayOTL

#endif // __OTLXXX_H__
