#ifndef _GRIDCELLICONRENDERER_H_INCLUDED_
#include "GridCellIconRenderer.h"
#endif
//#include "pc.xpm"
//#include "Nomad.xpm"

wxSize wxGridCellIconRenderer::GetBestSize(wxGrid& grid,
                                             wxGridCellAttr& attr,
                                             wxDC& dc,
                                             int row, int col)
{
    return wxSize(16, 16);
}

void wxGridCellIconRenderer::Draw(wxGrid& grid, wxGridCellAttr& attr, wxDC& dc,
	const wxRect& rectCell, int row, int col, bool isSelected)
{
	wxGridCellRenderer::Draw(grid, attr, dc, rectCell, row, col, isSelected);
	char** psz = NULL;

// 	if (grid.GetCellValue(row, col) == "IDI_PC")
// 		psz = szIconPC;
// 	else psz = szIconNomad;

	wxIcon icon(psz);
	icon.SetHeight(16);
	icon.SetWidth(16);
	int nMargin = (rectCell.GetHeight() - icon.GetHeight()) /2;
	if (nMargin < 0) nMargin = 0;
	dc.DrawIcon(icon, rectCell.x, rectCell.y+nMargin);
	if (m_border == wxLAYOUT_TOP)
	{
		dc.SetPen(wxPen(*wxBLACK, 1, wxDOT));
		dc.DrawLine(rectCell.GetRight(), rectCell.GetTop(), 
			rectCell.GetLeft(), rectCell.GetTop());
	}
}

