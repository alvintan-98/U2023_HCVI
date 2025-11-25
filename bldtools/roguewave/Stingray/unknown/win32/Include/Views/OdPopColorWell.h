// ODPopColorWell.h: interface for the CODPopColorWell class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ODPOPCOLORWELL_H__65C437B5_D566_11D2_B377_006008AFB3D7__INCLUDED_)
#define AFX_ODPOPCOLORWELL_H__65C437B5_D566_11D2_B377_006008AFB3D7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


interface IODWindowNotifySink;

class CODPopColorWell : public sfl::SECColorWell  
{
public:
	void AdviseWindow(IODWindowNotifySink* pSink);
	CODPopColorWell();
	virtual ~CODPopColorWell();
protected:
	IODWindowNotifySink* m_pSink;
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnClickedOther();
	DECLARE_MESSAGE_MAP()

};

#endif // !defined(AFX_ODPOPCOLORWELL_H__65C437B5_D566_11D2_B377_006008AFB3D7__INCLUDED_)
