// GridHorizontalHeader.cpp: implementation of the CSCGridHorizontalHeader class.
//
//////////////////////////////////////////////////////////////////////
#include <algorithm>

#include <wx/log.h>
#include <wx/settings.h>
#include "GridHeader.h"
#include <vector>
#include <wx/string.h>
#include "Grid.h"
#include "wx/defs.h"


//////////////////////////////////////////////////////////////////////
// CSCGridHeaderBase 
//////////////////////////////////////////////////////////////////////

CSCGridHeaderBase::CSCGridHeaderBase():
m_dChildsHeightFactor(1), m_dChildsWidthFactor(1)
{

}

CSCGridHeaderBase::~CSCGridHeaderBase()
{
	LabelList::iterator i;
    for (i = m_pChildItems.begin(); i != m_pChildItems.end(); ++i) 
	{
		delete (*i);
    }
}

void CSCGridHeaderBase::dump()
{
	LabelList::iterator i;
    for (i = m_pChildItems.begin(); i != m_pChildItems.end(); ++i) 
	{
		(*i)->dump();
    }
}

void CSCGridHeaderBase::GetColumnCount(int& iCol)
{
	if (m_pChildItems.empty()) 
	{
		iCol++;
		return;
	}

	LabelList::iterator i;
    for (i = m_pChildItems.begin(); i != m_pChildItems.end(); ++i) 
		(*i)->GetColumnCount(iCol);
}

#ifdef UNUSED_WX_CODE
void CSCGridHeaderBase::RemoveItem(CSCGridLabelItem* pItem)
{
	LabelList::iterator i;
    for (i = m_pChildItems.begin(); i != m_pChildItems.end(); ++i) 
	{
		if ((*i)==pItem)
		{
			delete (*i);
			m_pChildItems.erase(i);
			break;
		}
	}
	wxASSERT(0);
}
#endif // UNUSED_WX_CODE

CSCGridLabelItem* CSCGridHeaderBase::GetItem(unsigned int i)
{
	LabelList::iterator it;
	unsigned int ind = 0;
    for (it = m_pChildItems.begin(); it != m_pChildItems.end(); ++it, ++ind) 
	{
		if ( ind==i)
		{
			return (*it);			
		}
	}

	return NULL;
}

/*
void CSCGridLabelItem::GetColumnLabelItem(int& iCol, CSCGridLabelItem* pItem)
{
	if (m_pChildItems.empty()) 
	{
		iCol++;
		return;
	}

	LabelList::iterator i;
    for (i = m_pChildItems.begin(); i != m_pChildItems.end(); ++i) 
		(*i)->GetColumnCount(iCol);
}
*/
//////////////////////////////////////////////////////////////////////
// CSCGridHorizontalHeader 
//////////////////////////////////////////////////////////////////////

CSCGridHorizontalHeader::CSCGridHorizontalHeader():
m_parrGroupColCount(NULL)
{

}

CSCGridHorizontalHeader::~CSCGridHorizontalHeader()
{
	delete [] m_parrGroupColCount;
}

CSCGridLabelItem* CSCGridHorizontalHeader::AppendItem( wxString strLabel, 
															int iLabelHorizAlig, 
															int iLabelVertAlign, 
															wxOrientation eLabelOrient)
{
	CSCGridLabelItem *pItem = new CSCGridLabelItem(NULL, strLabel, iLabelHorizAlig, iLabelVertAlign, eLabelOrient);

	m_pChildItems.push_back(pItem);

	return pItem;

}

CSCGridLabelItem* CSCGridHorizontalHeader::InsertBefore( CSCGridLabelItem* pItem, wxString strLabel, 
															int iLabelHorizAlig, 
															int iLabelVertAlign, 
															wxOrientation eLabelOrient)
{
	CSCGridLabelItem *pInsertItem = new CSCGridLabelItem(NULL, strLabel, iLabelHorizAlig, iLabelVertAlign, eLabelOrient);

	LabelList::iterator i;
    for (i = m_pChildItems.begin(); i != m_pChildItems.end(); ++i) 
	{
		if ((*i)==pItem)
		{
			m_pChildItems.insert(i, pInsertItem);
			break;
		}
	}
	wxASSERT(0);

	return pInsertItem;

}


void CSCGridHorizontalHeader::dump()
{
	CSCGridHeaderBase::dump();

	for(unsigned int k=0; k < m_pChildItems.size(); k++)
	{
		wxLogDebug("Group %d = %d", k,  m_parrGroupColCount[k]);
	}
}


void CSCGridHorizontalHeader::Init()
{
	int k=0;

	m_parrGroupColCount = new int[m_pChildItems.size()];


	LabelList::iterator i;
    for (i = m_pChildItems.begin(); i != m_pChildItems.end(); ++i) 
	{
		int iCol=0;

		(*i)->GetColumnCount(iCol);
		m_parrGroupColCount[k++] = iCol;
	}
}
/*
int CSCGridHorizontalHeader::GetGroupFirstCol(CSCGridLabelItem* pTopBranch)
{
	int iCol=0;

	LabelList::iterator i;
    for (i = m_pChildItems.begin(); i != m_pChildItems.end(); ++i) 
	{
		if((*i) == pTopBranch)
			return iCol;
		
		(*i)->GetColumnCount(iCol);	
    }

	assert(0);

	return iCol;

}

int CSCGridHorizontalHeader::GetTopBranch(int iCol)
{
	
}
*/
int CSCGridHorizontalHeader::GetGroupFirstCol(int iCol, CSCGridLabelItem*& pGroup)
{
	int iFirstCol=0;
	unsigned int i;
	LabelList::iterator it;
    for (it = m_pChildItems.begin(); it != m_pChildItems.end(); ++it, ++i) 
	{
		if(iCol < iFirstCol + m_parrGroupColCount[i])
		{
			pGroup = *it;//m_pChildItems[i];
			return iFirstCol;
		}
		else
			iFirstCol += m_parrGroupColCount[i];
	}	

	assert(0);
	return -1;
}


#ifdef UNUSED_WX_CODE
int CSCGridHorizontalHeader::GetGroupColCount(int iCol)
{
	int iFirstCol=0;

	unsigned int i;
	for(i=0; i < m_pChildItems.size(); i++)
	{
		if(iCol < iFirstCol + m_parrGroupColCount[i])
			return m_parrGroupColCount[i];
		else
			iFirstCol += m_parrGroupColCount[i];
	}

	assert(0);
	return -1;
}
#endif // UNUSED_WX_CODE

void CSCGridHorizontalHeader::DrawColLabelGroup(CSCGrid* pGrid, wxDC & dc, int iCol, CSCGridLabelItem* pGroup, int iHeight)
{
    int colLeft = pGrid->GetColLeft(iCol) - 1;
	int colRight;

	dc.SetBackgroundMode(wxTRANSPARENT);
	dc.SetTextForeground(pGrid->GetLabelTextColour());
	dc.SetFont(pGrid->GetLabelFont());

	pGroup->DrawColLabelGroup(pGrid, dc, iCol, iHeight);

	colRight = pGrid->GetColRight(iCol-1)-1;//???//AA.

	dc.SetPen( wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DSHADOW), 1, wxSOLID) );
	dc.DrawLine(colRight, 0, colLeft, 0); 
	dc.DrawLine(colRight, 0, colRight, pGrid->GetColLabelSize() - 1); 

	dc.SetPen( *wxWHITE_PEN );
	dc.DrawLine(colRight+1, 0, colRight+1, pGrid->GetColLabelSize() - 1); 
}


bool CSCGridHorizontalHeader::RightEdgeHitTest(int iColLabelSize, int iHitCol, int iHitY)
{
	CSCGridLabelItem* pGroup;
	int iFirstCol = GetGroupFirstCol(iHitCol, pGroup);

	return pGroup->RightEdgeHitTest(iColLabelSize, iHitCol, iHitY, iFirstCol, iColLabelSize);
}

void CSCGridHorizontalHeader::XYToCols(CSCGrid* pGrid, int iHitCol, int x, int y, wxArrayInt& cols)
{
	CSCGridLabelItem* pGroup;
	int iFirstCol = GetGroupFirstCol(iHitCol, pGroup);

	pGroup->XYToCols(pGrid, x, y, iFirstCol, pGrid->GetColLabelSize(), cols);
}


//////////////////////////////////////////////////////////////////////
// CSCGridLabelItem 
//////////////////////////////////////////////////////////////////////

CSCGridLabelItem::CSCGridLabelItem(CSCGridLabelItem *pParent,
												wxString strLabel, 
												int iLabelHorizAlig, 
												int iLabelVertAlign, 
												wxOrientation eLabelOrient):

m_pParent(pParent),
m_strLabel(strLabel),
m_iLabelHorizAlign(iLabelHorizAlig),
m_iLabelVertAlign(iLabelVertAlign),
m_eLabelOrient(eLabelOrient)
{

}

CSCGridLabelItem::~CSCGridLabelItem()
{
}

CSCGridLabelItem* CSCGridLabelItem::AppendItem( wxString strLabel, 
															int iLabelHorizAlig, 
															int iLabelVertAlign, 
															wxOrientation eLabelOrient)
{
	CSCGridLabelItem *pItem = new CSCGridLabelItem(this, strLabel, iLabelHorizAlig, iLabelVertAlign, eLabelOrient);

	m_pChildItems.push_back(pItem);

	return pItem;

}

CSCGridLabelItem* CSCGridLabelItem::InsertBefore( CSCGridLabelItem* pItem, wxString strLabel, 
															int iLabelHorizAlig, 
															int iLabelVertAlign, 
															wxOrientation eLabelOrient)
{
	CSCGridLabelItem *pInsertItem = new CSCGridLabelItem(this, strLabel, iLabelHorizAlig, iLabelVertAlign, eLabelOrient);

	LabelList::iterator i;
    for (i = m_pChildItems.begin(); i != m_pChildItems.end(); ++i) 
	{
		if ((*i)==pItem)
		{
			m_pChildItems.insert(i, pInsertItem);
			break;
		}
	}
	wxASSERT(0);

	return pInsertItem;

}


void CSCGridLabelItem::dump()
{
	wxLogDebug("    %s", GetLabel().c_str());

	LabelList::iterator i;
    for (i = m_pChildItems.begin(); i != m_pChildItems.end(); ++i) 
	{
		(*i)->dump();
    }
}
#ifdef UNUSED_WX_CODE
void CSCGridLabelItem::GetLabelAlignment( int *horiz, int *vert )
{
    if ( horiz )
        *horiz = m_iLabelHorizAlign;
    if ( vert )
        *vert  = m_iLabelVertAlign;
}
#endif // UNUSED_WX_CODE


void CSCGridLabelItem::DrawColLabelGroup(CSCGrid* pGrid, wxDC & dc, int& iCol, int iHeight)
{
	int colLeft;
	int colRight;
	int iColLabelSize = pGrid->GetColLabelSize();
	wxRect rect;

	if (m_pChildItems.empty()) 
	{
	    colLeft = pGrid->GetColLeft(iCol);
		
		colRight = pGrid->GetColRight(iCol) - 1;

		dc.SetPen( wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DSHADOW), 1, wxSOLID) );
		dc.DrawLine(colRight, iColLabelSize - iHeight, colRight, iColLabelSize); 
		dc.DrawLine(colRight, iColLabelSize - 1, colLeft-1, iColLabelSize - 1); 
	
		dc.SetPen( *wxWHITE_PEN );
		dc.DrawLine(colRight+1, iColLabelSize - iHeight, colRight+1, iColLabelSize); 
		dc.DrawLine(colLeft+1, iColLabelSize - iHeight + 1, colRight, iColLabelSize - iHeight + 1); 
		dc.DrawLine(colLeft, iColLabelSize - iHeight + 1, colLeft, iColLabelSize - 1 ); 

		rect.SetX(colLeft + 2);
		rect.SetY(iColLabelSize - iHeight + 2);
		rect.SetWidth(pGrid->GetColWidth(iCol) - 4);
		rect.SetHeight(iHeight - 4);

		if (m_eLabelOrient == wxHORIZONTAL)
			pGrid->DrawTextRectangle(dc, m_strLabel, rect, m_iLabelHorizAlign, m_iLabelVertAlign);
		else if(m_eLabelOrient == wxVERTICAL)
			pGrid->DrawTextRectangleVert(dc, m_strLabel, rect, m_iLabelHorizAlign, m_iLabelVertAlign);
		else
			wxASSERT(0);
		
		iCol++;
		return;
	}
	
	int iFirstCol = iCol;
	int iChildHeight = (int)(iHeight * m_dChildsHeightFactor);

	LabelList::iterator i;
    for (i = m_pChildItems.begin(); i != m_pChildItems.end(); ++i) 
	{
		(*i)->DrawColLabelGroup(pGrid, dc, iCol, iChildHeight);
    }

    colLeft = pGrid->GetColLeft(iFirstCol) - 1;
	
	colRight = pGrid->GetColRight(iCol-1)-1;

	dc.SetPen( wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DSHADOW), 1, wxSOLID) );
	dc.DrawLine(colRight, iColLabelSize - iChildHeight, colLeft, iColLabelSize - iChildHeight); 
	dc.DrawLine(colRight, iColLabelSize - iHeight, colRight, iColLabelSize - iChildHeight); 

	dc.SetPen( *wxWHITE_PEN );
	dc.DrawLine(colLeft+1, iColLabelSize - iHeight + 1, colRight, iColLabelSize - iHeight + 1); 
	dc.DrawLine(colRight+1, iColLabelSize - iHeight, colRight+1, iColLabelSize - iChildHeight); 
	dc.DrawLine(colLeft+1, iColLabelSize - iHeight + 1, colLeft+1, iColLabelSize - iChildHeight); 

	rect.SetX(colLeft + 2);
	rect.SetY(iColLabelSize - iHeight + 2);
	rect.SetWidth(colRight - colLeft - 4);
	rect.SetHeight(iHeight - iChildHeight - 4);

	if (m_eLabelOrient == wxHORIZONTAL)
		pGrid->DrawTextRectangle(dc, m_strLabel, rect, m_iLabelHorizAlign, m_iLabelVertAlign);
	else if(m_eLabelOrient == wxVERTICAL)
		pGrid->DrawTextRectangleVert(dc, m_strLabel, rect, m_iLabelHorizAlign, m_iLabelVertAlign);
	else
		wxASSERT(0);

}


void CSCGridLabelItem::DrawRowLabelGroup(CSCGrid* pGrid, wxDC & dc, int& iRow, int iWidth)
{
	int rowTop;
	int rowBottom;
	int iRowLabelWidth = pGrid->GetRowLabelSize();//AA.//int iColLabelSize = pGrid->GetColLabelSize();
	wxRect rect;

	if (m_pChildItems.empty()) 
	{
	    rowTop = pGrid->GetRowTop(iRow);//colLeft = pGrid->GetColLeft(iCol);
		
		rowBottom = pGrid->GetRowBottom(iRow) - 1;

		dc.SetPen( wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DSHADOW), 1, wxSOLID) );
		dc.DrawLine(iRowLabelWidth - iWidth, rowBottom, iRowLabelWidth, rowBottom); 
		dc.DrawLine(iRowLabelWidth - 1, rowBottom, iRowLabelWidth - 1, rowTop-1); 
	
		dc.SetPen( *wxWHITE_PEN );
		dc.DrawLine( iRowLabelWidth - iWidth, rowBottom+1, iRowLabelWidth, rowBottom+1); 
		dc.DrawLine( iRowLabelWidth - iWidth + 1, rowTop+1, iRowLabelWidth - iWidth + 1, rowBottom); 
		dc.DrawLine( iRowLabelWidth - iWidth + 1, rowTop, iRowLabelWidth - 1, rowTop ); 

		rect.SetY(rowTop + 2);
		rect.SetX(iRowLabelWidth - iWidth + 2);
		rect.SetHeight(pGrid->GetRowHeight(iRow) - 4);
		rect.SetWidth(iWidth - 4);

		if (m_eLabelOrient == wxHORIZONTAL)
			pGrid->DrawTextRectangle(dc, m_strLabel, rect, m_iLabelHorizAlign, m_iLabelVertAlign);
		else if(m_eLabelOrient == wxVERTICAL)
			pGrid->DrawTextRectangleVert(dc, m_strLabel, rect, m_iLabelHorizAlign, m_iLabelVertAlign);
		else
			wxASSERT(0);
		
		iRow++;
		return;
	}
	
	int iFirstRow = iRow;
	int iChildWidth = (int)(iWidth * m_dChildsWidthFactor);

	LabelList::iterator i;
    for (i = m_pChildItems.begin(); i != m_pChildItems.end(); ++i) 
	{
		(*i)->DrawRowLabelGroup(pGrid, dc, iRow, iChildWidth);
    }

    rowTop = pGrid->GetRowTop(iFirstRow) - 1;
	
	rowBottom = pGrid->GetRowBottom(iRow-1)-1;

	dc.SetPen( wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DSHADOW), 1, wxSOLID) );
	dc.DrawLine( iRowLabelWidth - iChildWidth, rowBottom, iRowLabelWidth - iChildWidth, rowTop); 
	dc.DrawLine( iRowLabelWidth - iWidth, rowBottom, iRowLabelWidth - iChildWidth, rowBottom); 

	dc.SetPen( *wxWHITE_PEN );
	dc.DrawLine(iRowLabelWidth - iWidth + 1, rowTop+1, iRowLabelWidth - iWidth + 1, rowBottom); 
	dc.DrawLine(iRowLabelWidth - iWidth, rowBottom+1, iRowLabelWidth - iChildWidth, rowBottom+1); 
	dc.DrawLine(iRowLabelWidth - iWidth + 1, rowTop+1, iRowLabelWidth - iChildWidth, rowTop+1); 

	rect.SetY(rowTop + 2);
	rect.SetX(iRowLabelWidth - iWidth + 2);
	rect.SetHeight(rowBottom - rowTop - 4);
	rect.SetWidth(iWidth - iChildWidth - 4);

	if (m_eLabelOrient == wxHORIZONTAL)
		pGrid->DrawTextRectangle(dc, m_strLabel, rect, m_iLabelHorizAlign, m_iLabelVertAlign);
	else if(m_eLabelOrient == wxVERTICAL)
		pGrid->DrawTextRectangleVert(dc, m_strLabel, rect, m_iLabelHorizAlign, m_iLabelVertAlign);
	else
		wxASSERT(0);

}

bool CSCGridLabelItem::RightEdgeHitTest(int iColLabelSize, int iHitCol, int iHitY, int& iCol, int& iHeight)
{
	if (m_pChildItems.empty()) 
	{
		iCol++;

		if(iCol-1 == iHitCol)
			return iHitY >= iColLabelSize - iHeight && iHitY < iColLabelSize;

		return false;
	}
	
	int iChildHeight = (int)(iHeight * m_dChildsHeightFactor);
	bool ret = false;
	LabelList::iterator i;

    for (i = m_pChildItems.begin(); i != m_pChildItems.end(); ++i) 
	{
		ret = (*i)->RightEdgeHitTest(iColLabelSize, iHitCol, iHitY, iCol, iChildHeight);

		if(ret)
			return true;
		
		if(iCol-1 == iHitCol)
		{
			if(iChildHeight < (int)(iHeight * m_dChildsHeightFactor))
				return false;

			if(i == --m_pChildItems.end())//if(i == m_pChildItems.end() - 1)
				return iHitY >= iColLabelSize - iHeight && iHitY < iColLabelSize - iChildHeight;

			iHeight = iChildHeight;
			return false;
		}
    }
	
	return false;
}

bool CSCGridLabelItem::BottomEdgeHitTest(int iRowLabelWidth, int iHitRow, 
											   int iHitX, int& iRow, int& iWidth)
{
	if (m_pChildItems.empty()) 
	{
		iRow++;

		if(iRow-1 == iHitRow)
			return iHitX >= iRowLabelWidth - iWidth && iHitX < iRowLabelWidth;

		return false;
	}
	
	int iChildWidth = (int)(iWidth * m_dChildsWidthFactor);
	bool ret = false;
	LabelList::iterator i;

    for (i = m_pChildItems.begin(); i != m_pChildItems.end(); ++i) 
	{
		ret = (*i)->BottomEdgeHitTest(iRowLabelWidth, iHitRow, iHitX, iRow, iChildWidth);

		if(ret)
			return true;
		
		if(iRow-1 == iHitRow)
		{
			if(iChildWidth < (int)(iWidth * m_dChildsWidthFactor))
				return false;

			if(i == --m_pChildItems.end())//if(i == m_pChildItems.end() - 1)
				return iHitX >= iRowLabelWidth - iWidth && iHitX < iRowLabelWidth - iChildWidth;

			iWidth = iChildWidth;
			return false;
		}
    }
	
	return false;
}

bool CSCGridLabelItem::XYToCols(CSCGrid* pGrid, int x, int y, int& iCol, int iHeight, wxArrayInt& cols)
{
	int iColLabelSize = pGrid->GetColLabelSize();

	if (m_pChildItems.empty()) 
	{

		if(	y >= iColLabelSize - iHeight && y < iColLabelSize && 
			x >= pGrid->GetColLeft(iCol) && x < pGrid->GetColRight(iCol))
		{
			cols.Add(iCol);
			return true;
		}

		iCol++;
		return false;
	}

	int iFirstCol = iCol;
	int iChildHeight = (int)(iHeight * m_dChildsHeightFactor);
	LabelList::iterator i;

    for (i = m_pChildItems.begin(); i != m_pChildItems.end(); ++i) 
	{
		if((*i)->XYToCols(pGrid, x, y, iCol, iChildHeight, cols))
			return true;
    }

	
	if(	y >= iColLabelSize - iHeight && y < iColLabelSize - iChildHeight && 
		x >= pGrid->GetColLeft(iFirstCol) && x < pGrid->GetColRight(iCol-1))
	{

		while(iFirstCol < iCol)
			cols.Add(iFirstCol++);
		
		return true;
	}
	return false;
}


bool CSCGridLabelItem::XYToRows(CSCGrid* pGrid, int x, int y, int& iRow, int iWidth, 
									  wxArrayInt& rows)
{
	int iRowLabelWidth = pGrid->GetRowLabelSize();

	if (m_pChildItems.empty()) 
	{

		if(	x >= iRowLabelWidth - iWidth && x < iRowLabelWidth && 
			y >= pGrid->GetRowTop(iRow) && y < pGrid->GetRowBottom(iRow))
		{
			rows.Add(iRow);
			return true;
		}

		iRow++;
		return false;
	}

	int iFirstRow = iRow;
	int iChildWidth = (int)(iWidth * m_dChildsWidthFactor);
	LabelList::iterator i;

    for (i = m_pChildItems.begin(); i != m_pChildItems.end(); ++i) 
	{
		if((*i)->XYToRows(pGrid, x, y, iRow, iChildWidth, rows))
			return true;
    }

	
	if(	x >= iRowLabelWidth - iWidth && x < iRowLabelWidth - iChildWidth && 
		y >= pGrid->GetRowTop(iFirstRow) && y < pGrid->GetRowBottom(iRow-1))
	{

		while(iFirstRow < iRow)
			rows.Add(iFirstRow++);
		
		return true;
	}
	return false;
}

//////////////////////////////////////////////////////////////////////
// CSCGridVerticallHeader 
//////////////////////////////////////////////////////////////////////

CSCGridVerticalHeader::CSCGridVerticalHeader():
m_parrGroupRowCount(NULL)
{

}

CSCGridVerticalHeader::~CSCGridVerticalHeader()
{
	delete [] m_parrGroupRowCount;
	m_parrGroupRowCount = NULL;
}

CSCGridLabelItem* CSCGridVerticalHeader::AppendItem( wxString strLabel, 
															int iLabelHorizAlig, 
															int iLabelVertAlign, 
															wxOrientation eLabelOrient)
{
	CSCGridLabelItem *pItem = new CSCGridLabelItem(NULL, strLabel, iLabelHorizAlig, iLabelVertAlign, eLabelOrient);

	m_pChildItems.push_back(pItem);

	return pItem;

}

CSCGridLabelItem* CSCGridVerticalHeader::InsertBefore( CSCGridLabelItem* pItem, wxString strLabel, 
															int iLabelHorizAlig, 
															int iLabelVertAlign, 
															wxOrientation eLabelOrient)
{
	CSCGridLabelItem *pInsertItem = new CSCGridLabelItem(NULL, strLabel, iLabelHorizAlig, iLabelVertAlign, eLabelOrient);

	LabelList::iterator i;
    for (i = m_pChildItems.begin(); i != m_pChildItems.end(); ++i) 
	{
		if ((*i)==pItem)
		{
			m_pChildItems.insert(i, pInsertItem);
			break;
		}
	}
	wxASSERT(0);

	return pInsertItem;

}


void CSCGridVerticalHeader::RemoveItem(CSCGridLabelItem* pItem)
{
	LabelList::iterator it = find(m_pChildItems.begin(), m_pChildItems.end(), pItem);
	delete (*it);
	m_pChildItems.erase(it);
}

void CSCGridVerticalHeader::RemoveItems(int rowInd, int numRows)
{	//rowInd - index of row in the grid from which must be deleted 
	//numRows - count of rows to be deleted
	CSCGridLabelItem* pGroup;
	int numGroup;
	int iFirstRow = GetGroupFirstRow(rowInd, pGroup, numGroup);

	//group must be deleted from the beginning
	assert(iFirstRow == rowInd);

	LabelList pItemsToRemove;
	pItemsToRemove.push_back(pGroup);
	
	int rowCount = m_parrGroupRowCount[numGroup];//int rowCount = GetGroupRowCount(rowInd);
	int numRows_1 = numRows-rowCount;
	numRows = numRows_1;
	while(numRows > 0) {

		iFirstRow = GetGroupFirstRow(iFirstRow + rowCount, pGroup, numGroup);
		pItemsToRemove.push_back(pGroup);
		rowCount = m_parrGroupRowCount[numGroup];//rowCount = GetGroupRowCount(iNextGroupFirstRow);
		numRows = numRows - rowCount;
	}

	//whole group must be deleted
	assert(numRows == 0 );

	LabelList::iterator it;
    for (it = pItemsToRemove.begin(); it != pItemsToRemove.end(); ++it) 
		RemoveItem(*it);

}

void CSCGridVerticalHeader::dump()
{
	CSCGridHeaderBase::dump();

	for(unsigned int k=0; k < m_pChildItems.size(); k++)
	{
		wxLogDebug("Group %d = %d", k,  m_parrGroupRowCount[k]);
	}
}


void CSCGridVerticalHeader::Init()
{	
	int iChildCount = m_pChildItems.size();

	if(iChildCount == 0) 
		return;

	if( m_parrGroupRowCount != NULL)
	{
		delete [] m_parrGroupRowCount;
	}
	

	int k=0;

	m_parrGroupRowCount = new int[m_pChildItems.size()];


	LabelList::iterator i;
    for (i = m_pChildItems.begin(); i != m_pChildItems.end(); ++i) 
	{
		int iCol=0;

		(*i)->GetColumnCount(iCol);
		m_parrGroupRowCount[k++] = iCol;
	}
}
/*
int CSCGridVerticalHeader::GetGroupFirstRow(int iRow, CSCGridLabelItem*& pGroup)
{
	int iFirstRow=0;

	unsigned int iChildItems = m_pChildItems.size();
	unsigned int i;
	for(i=0; i < iChildItems; i++)
	{
		if(iRow < iFirstRow + m_parrGroupRowCount[i])
		{
			pGroup = m_pChildItems[i];
			return iFirstRow;
		}
		else
			iFirstRow += m_parrGroupRowCount[i];
	}

	assert(0);
	return -1;
}
*/

int CSCGridVerticalHeader::GetGroupFirstRow(int iRow, CSCGridLabelItem*& pGroup)
{
	int iFirstRow=0;
	unsigned int i=0;
	LabelList::iterator it;
    for (it = m_pChildItems.begin(); it != m_pChildItems.end(); ++it, ++i) 
	{
		if(iRow < iFirstRow + m_parrGroupRowCount[i])
		{
			pGroup = *it;
			return iFirstRow;
		}
		else
			iFirstRow += m_parrGroupRowCount[i];
	}	

	assert(m_pChildItems.empty());

	return -1;
}

int CSCGridVerticalHeader::GetGroupFirstRow(int iRow, CSCGridLabelItem*& pGroup, int& numGroup)
{
	int iFirstRow=0;
	unsigned int i=0;
	LabelList::iterator it;
    for (it = m_pChildItems.begin(); it != m_pChildItems.end(); ++it, ++i) 
	{
		if(iRow < iFirstRow + m_parrGroupRowCount[i])
		{
			pGroup = *it;
			numGroup = i;
			return iFirstRow;
		}
		else
			iFirstRow += m_parrGroupRowCount[i];
	}	

	assert(m_pChildItems.empty());

	return -1;
}

#ifdef UNUSED_WX_CODE
int CSCGridVerticalHeader::GetGroupRowCount(int iRow)
{
	int iFirstRow=0;

	unsigned int i;
	for(i=0; i < m_pChildItems.size(); i++)
	{
		if(iRow < iFirstRow + m_parrGroupRowCount[i])
			return m_parrGroupRowCount[i];
		else
			iFirstRow += m_parrGroupRowCount[i];
	}

	assert(0);
	return -1;
}
#endif // UNUSED_WX_CODE

void CSCGridVerticalHeader::DrawRowLabelGroup(CSCGrid* pGrid, wxDC & dc, int iRow, CSCGridLabelItem* pGroup, int iWidth)
{
    int rowTop = pGrid->GetRowTop(iRow) - 1;
	int rowBottom;

	dc.SetBackgroundMode(wxTRANSPARENT);
	dc.SetTextForeground(pGrid->GetLabelTextColour());
	dc.SetFont(pGrid->GetLabelFont());

	pGroup->DrawRowLabelGroup(pGrid, dc, iRow, iWidth);

	rowBottom = pGrid->GetRowBottom(iRow-1)-1;

	dc.SetPen( wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DSHADOW), 1, wxSOLID) );
	dc.DrawLine( 0, rowBottom, 0, rowTop); 
	dc.DrawLine( 0, rowBottom, pGrid->GetRowLabelSize() - 1, rowBottom); 

	dc.SetPen( *wxWHITE_PEN );
	dc.DrawLine( 0, rowBottom+1, pGrid->GetColLabelSize() - 1, rowBottom+1); 
}


bool CSCGridVerticalHeader::BottomEdgeHitTest(int iRowLabelSize, int iHitRow, int iHitX)
{
	CSCGridLabelItem* pGroup;
	int iFirstRow = GetGroupFirstRow(iHitRow, pGroup);

	if(iFirstRow < 0)  // This is to handle the case when the grid is empty (aararaty - 141600)
		return false;

	return pGroup->BottomEdgeHitTest(iRowLabelSize, iHitRow, iHitX, iFirstRow, iRowLabelSize);
}

void CSCGridVerticalHeader::XYToRows(CSCGrid* pGrid, int iHitRow, int x, int y, wxArrayInt& rows)
{
	CSCGridLabelItem* pGroup;
	int iFirstRow = GetGroupFirstRow(iHitRow, pGroup);
    if(iFirstRow >= 0)  // Added this check to handle the case when the grid is empty (aararaty - 141600)
    {
        pGroup->XYToRows(pGrid, x, y, iFirstRow, pGrid->GetRowLabelSize(), rows);
    }
}


