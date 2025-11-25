#pragma once
// GridHorizontalHeader.h: interface for the CSCGridHorizontalHeader class.
//
//////////////////////////////////////////////////////////////////////

//#if _MSC_VER > 1000
//#pragma once
//#endif // _MSC_VER > 1000

#include <list>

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


#ifdef UNUSED_WX_CODE
	void RemoveItem(CSCGridLabelItem* pItem);
#endif // UNUSED_WX_CODE

	CSCGridLabelItem* GetItem(unsigned int iItem);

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

    //typedef std::vector<CSCGridLabelItem*> LabelList;//std::list AA.27.07.11
	typedef std::list<CSCGridLabelItem*> LabelList;//std::list AA.27.07.11

	virtual CSCGridLabelItem* GetParent() {return NULL;};

	void GetColumnCount(int& iCol);

#ifdef UNUSED_WX_CODE
    void GetLabelAlignment( int *horiz, int *vert );
#endif // UNUSED_WX_CODE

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

#ifdef UNUSED_WX_CODE
	int GetGroupColCount(int iCol);
#endif // UNUSED_WX_CODE
	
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

	void RemoveItem(CSCGridLabelItem* pItem);
	void RemoveItems(int ind, int numRows);

	virtual void dump();
	
	int GetGroupFirstRow(int iRow, CSCGridLabelItem*& pGroup);
	int GetGroupFirstRow(int iRow, CSCGridLabelItem*& pGroup, int& numGroup);

#ifdef UNUSED_WX_CODE
	int GetGroupRowCount(int iRow);
#endif // UNUSED_WX_CODE
	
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

	void UpdateLabel(wxString newLabel){m_strLabel = newLabel;}

	virtual CSCGridLabelItem* GetParent() {return m_pParent;};

	void GetLabelAlignment( int *horiz, int *vert );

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


