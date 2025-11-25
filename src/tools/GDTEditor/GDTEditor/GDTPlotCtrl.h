#pragma once


#include "wx/control.h"

#include "string"
#include "vector"

namespace GDTEditor
{

class GDTPlotCtrl : public wxControl
{
	typedef std::vector<double> YValCont_t;
	typedef YValCont_t::iterator YValContIter_t;
	typedef YValCont_t::const_iterator YValContConstIter_t;

public:
	GDTPlotCtrl( wxWindow *a_pParent, wxWindowID a_ID );
	~GDTPlotCtrl();

	// Sets current name text.
	void SetName( const std::string &a_strText );

	// Sets simulation enums and separate them in container.
	void SetSimulationEnums( const std::string &a_strSimulationEnums );

protected:
	// Paint event.
	void OnPaint( wxPaintEvent &a_Event );

	// Returns number format.
	wxString GetNumberFormat( double &a_dNumber ) const;

	// Function to round double value to 0.5.
	void RoundToHalf( double &a_dNumber ) const;

	// Function to calculate minimum and maximum from Y values container.
	void GetMinAndMaxFromCont( double &a_dMin, double &a_dMax ) const;

protected:
	// Control name.
	wxString m_strName;

	// Container of Y values based on which should be drawn a diagram.
	YValCont_t m_YValCont;
};

} // namespace GDTEditor
