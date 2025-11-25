#pragma once

#include "wx/control.h"

namespace GDTEditor
{

#define CHECK_BOX_SIZE			23

class GDTTable : public wxControl
{
public:
	GDTTable( wxWindow *a_pParent, wxWindowID a_ID );
	~GDTTable();

protected:
	// Paint event.
	void OnPaint( wxPaintEvent &a_Event );
};

} // namespace GDTEditor
