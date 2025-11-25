// GridHorizontalHeader.h: interface for the CSCGridHorizontalHeader class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_GRIDHORIZONTALHEADER_H__95F335B8_679D_4659_BFD3_2315CC2DDE13__INCLUDED_)
#define AFX_GRIDHORIZONTALHEADER_H__95F335B8_679D_4659_BFD3_2315CC2DDE13__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <vector>

#include <wx/dc.h>

class CSCGridLabelItem;
class CSCGrid;


class CSCGridHeaderBase
{
public:
	CSCGridHeaderBase();
	virtual ~CSCGridHeaderBase();



	void AppendItem(CSCGridLabelItem* pItem);
	
    virtual CSCGridLabelItem* AppendItem( wxString strLabel, 
										int iLabelHorizAlig=wxALIGN_CENTER, 
										int iLabelVertAlign=wxALIGN_CENTER, 
										wxOrientation eLabelOrient=wxHORIZONTAL)
		{assert(0); return NULL;};


	virtual CSCGridLabelItem* InsertBefore( CSCGridLabelItem* pItem, wxString strLabel, 
										int iLabelHorizAlig=wxALIGN_CENTER, 
										int iLabelVertAlign=wxALIGN_CENTER, 
										wxOrientation eLabelOrient=wxHORIZONTAL)
		{assert(0); return NULL;};


	void SetChildsHeightFactor(double dHeightFactor){wxASSERT(dHeightFactor < 1); m_dChildsHeightFactor=dHeightFactor;};
	void SetChildsWidthFactor(double dWidthFactor){wxASSERT(dWidthFactor < 1); m_dChildsWidthFactor=dWidthFactor;};//for rows

	double GetChildsHeightFactor(){return m_dChildsHeightFactor;};
	double GetChildsWidthFactor(){return m_dChildsWidthFactor;};//for rows

	virtual void dump();

    typedef std::vector<CSCGridLabelItem*> LabelList;

	virtual CSCGridLabelItem* GetParent() {return NULL;};

	void GetColumnCount(int& iCol);

    void GetLabelAlignment( int *horiz, int *vert );

protected:

	LabelList m_pChildItems;

	double m_dChildsHeightFactor;//for cols
	double m_dChildsWidthFactor;//for rows
};



class CSCGridHorizontalHeader : public CSCGridHeaderBase
{
public:
	CSCGridHorizontalHeader();
	virtual ~CSCGridHorizontalHeader();

    virtual  CSCGridLabelItem* AppendItem( wxString strLabel, 
										int iLabelHorizAlig=wxALIGN_CENTER, 
										int iLabelVertAlign=wxALIGN_CENTER, 
										wxOrientation eLabelOrient=wxHORIZONTAL);

	virtual CSCGridLabelItem* InsertBefore( CSCGridLabelItem* pItem, wxString strLabel, 
										int iLabelHorizAlig=wxALIGN_CENTER, 
										int iLabelVertAlign=wxALIGN_CENTER, 
										wxOrientation eLabelOrient=wxHORIZONTAL);
	virtual void dump();
	
	int GetGroupFirstCol(int iCol, CSCGridLabelItem*& pGroup);

	
	void DrawColLabelGroup(CSCGrid* pGrid, wxDC & dc, int iCol, CSCGridLabelItem* pGroup, int iHeight);

	bool RightEdgeHitTest(int iColLabelSize, int iHitCol, int iHitY);

	void XYToCols(CSCGrid* pGrid, int col, int x, int y, wxArrayInt& cols);

	void Init();

private:

	int* m_parrGroupColCount;
	//CSCGridLabelItem* m_parrGroupTopItem;


};

//AA. 06.07.11
class CSCGridVerticalHeader : public CSCGridHeaderBase
{
public:	

	CSCGridVerticalHeader();
	virtual ~CSCGridVerticalHeader();

    virtual  CSCGridLabelItem* AppendItem( wxString strLabel, 
										int iLabelHorizAlig=wxALIGN_CENTER, 
										int iLabelVertAlign=wxALIGN_CENTER, 
										wxOrientation eLabelOrient=wxHORIZONTAL);

	virtual CSCGridLabelItem* InsertBefore( CSCGridLabelItem* pItem, wxString strLabel, 
										int iLabelHorizAlig=wxALIGN_CENTER, 
										int iLabelVertAlign=wxALIGN_CENTER, 
										wxOrientation eLabelOrient=wxHORIZONTAL);
	virtual void dump();
	
	int GetGroupFirstRow(int iRow, CSCGridLabelItem*& pGroup);


	void DrawRowLabelGroup(CSCGrid* pGrid, wxDC & dc, int iCol, CSCGridLabelItem* pGroup, int iHeight);

	bool BottomEdgeHitTest(int iRowLabelSize, int iHitRow, int iHitX);	

	void XYToRows(CSCGrid* pGrid, int row, int x, int y, wxArrayInt& rows);
	

	void Init();

private:

	int* m_parrGroupRowCount;
};

class CSCGridLabelItem : public CSCGridHeaderBase
{
public:
	friend class CSCGridHorizontalHeader;
	friend class CSCGridVerticalHeader;
	friend class CSCGridHeaderBase;

	CSCGridLabelItem(CSCGridLabelItem *pParent, 
							wxString strLabel, 
							int iLabelHorizAlig=wxALIGN_CENTER, 
							int iLabelVertAlign=wxALIGN_CENTER, 
							wxOrientation eLabelOrient=wxHORIZONTAL);
	virtual ~CSCGridLabelItem();

    virtual  CSCGridLabelItem* AppendItem( wxString strLabel, 
										int iLabelHorizAlig=wxALIGN_CENTER, 
										int iLabelVertAlign=wxALIGN_CENTER, 
										wxOrientation eLabelOrient=wxHORIZONTAL);

	virtual CSCGridLabelItem* InsertBefore( CSCGridLabelItem* pItem, wxString strLabel, 
										int iLabelHorizAlig=wxALIGN_CENTER, 
										int iLabelVertAlign=wxALIGN_CENTER, 
										wxOrientation eLabelOrient=wxHORIZONTAL);
	
	wxString GetLabel(){return m_strLabel;};

	virtual CSCGridLabelItem* GetParent() {return m_pParent;};

private:
	void DrawColLabelGroup(CSCGrid* pGrid, wxDC & dc, int& iCol, int iHeight);
	void DrawRowLabelGroup(CSCGrid* pGrid, wxDC & dc, int& iRow, int iWidth);

	bool RightEdgeHitTest(int iColLabelSize, int iHitCol, int iHitY, int& iCol, int& iHeight);
	bool BottomEdgeHitTest(int iRowLabelSize, int iHitRow, int iHitX, int& iRow, int& iWidth);

	bool XYToCols(CSCGrid* pGrid, int x, int y, int& iCol, int iHeight, wxArrayInt& cols);
	bool XYToRows(CSCGrid* pGrid, int x, int y, int& iRow, int iWidth, wxArrayInt& rows);

	virtual void dump();

private:

	CSCGridLabelItem *m_pParent;

	wxString m_strLabel;

	int m_iLabelHorizAlign;
	int m_iLabelVertAlign;

	int m_eLabelOrient;
};

typedef CSCGridLabelItem CSCGridColumnLabelItem;
typedef CSCGridLabelItem CSCGridRowLabelItem;


#endif // !defined(AFX_GRIDHORIZONTALHEADER_H__95F335B8_679D_4659_BFD3_2315CC2DDE13__INCLUDED_)
