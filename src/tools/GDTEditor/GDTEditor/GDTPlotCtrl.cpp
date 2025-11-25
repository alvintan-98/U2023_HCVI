#include "GDTPlotCtrl.h"
#include "tools/GDTEditor/GDTEditor/GDTEditorDefinitions.h"

#include "wx/renderer.h"
#include "wx/dcclient.h"

namespace GDTEditor
{

#define X_MARGIN_SIZE			10
#define Y_MARGIN_SIZE			5
#define X_MIN_STEP				20
#define Y_MIN_STEP				20
#define X_MAX_STEP				100
#define Y_MAX_STEP				100
#define TEXT_MARGIN				3
#define RULER_MARGIN			2

GDTPlotCtrl::GDTPlotCtrl( wxWindow *a_pParent, wxWindowID a_ID )
: wxControl( a_pParent, a_ID )
, m_strName( GDT_EMPTY_WX_STRING )
{
	Connect( wxEVT_PAINT, wxPaintEventHandler( GDTPlotCtrl::OnPaint ) );
	SetWindowStyle( wxBORDER_NONE );
}

GDTPlotCtrl::~GDTPlotCtrl()
{
	Disconnect( wxEVT_PAINT, wxPaintEventHandler( GDTPlotCtrl::OnPaint ) );
	m_YValCont.clear();
}

// Sets current name text.
void
GDTPlotCtrl::SetName( const std::string &a_strName )
{
	m_strName = g_stdStr2wxStr( a_strName );
	Refresh();
}

// Sets simulation enums and separate them in container.
void
GDTPlotCtrl::SetSimulationEnums( const std::string &a_strSimulationEnums )
{
	// Reset Y values container.
	m_YValCont.clear();

	// Separate simulation enums into strings and add them to container.
	SubStringsCont_t simulationStringsCont;
	g_separateStringToSubStrings( a_strSimulationEnums, simulationStringsCont, ',' );
	SubStringsContIter_t stdIt = simulationStringsCont.begin();
	SubStringsContIter_t stdEndIt = simulationStringsCont.end();
	for( ; stdIt != stdEndIt; ++stdIt )
	{
		// Convert current simulation data to number.
		wxString strVal = g_stdStr2wxStr( *stdIt );
		double dVal;
		if( !(strVal.ToDouble( &dVal )) )
			dVal = 0;

		m_YValCont.push_back( dVal );
	}

	Refresh();
}

// Paint event.
void
GDTPlotCtrl::OnPaint( wxPaintEvent &/*a_Event*/ )
{
	wxPaintDC paintDC( this );
	wxRect clientRect = GetClientRect();
	int iWidth = clientRect.GetWidth();
	int iHeight = clientRect.GetHeight();

	// Save old pen and brush.
	wxPen oldPen = paintDC.GetPen();
	wxBrush oldBrush = paintDC.GetBrush();

	// Draw white rectangle.
	paintDC.SetPen( wxPen( wxColor( 0, 0, 0 ) ) );
	paintDC.SetBrush( wxBrush( wxColor( 255, 255, 255 ) ) );
	paintDC.DrawRectangle( clientRect );

	wxFont font = paintDC.GetFont();

	int iTextWidth = 0;
	int iTextHeight = 0;

	if( !(m_strName.IsEmpty()) )
	{
		// Set font.
		font.SetPointSize( 9 );
		paintDC.SetFont( font );

		// Get drawn text size.
		paintDC.GetTextExtent( m_strName, &iTextWidth, &iTextHeight );

		// Draw name.
		paintDC.DrawText( m_strName, X_MARGIN_SIZE, iHeight - iTextHeight - Y_MARGIN_SIZE );
	}

	// Calculate starting coordinate and size of diagram area.
	int iXDiag = X_MARGIN_SIZE;
	int iYDiag = Y_MARGIN_SIZE;
	int iDiagWidth = iWidth - (X_MARGIN_SIZE * 2);
	int iDiagHeight = iHeight - (Y_MARGIN_SIZE * 3) - (iTextHeight * 2);

	if( (iDiagWidth > X_MIN_STEP) &&
		(iDiagHeight > Y_MIN_STEP) &&
		(m_YValCont.size() > 1) )
	{
		// Set font.
		font.SetPointSize( 6 );
		paintDC.SetFont( font );

		// Index.
		int i;

		// Calculate diagram step in pixels. These values will be used for diagram drawing.
		double dYStep = 1.0;
		double dYMin;
		double dYMax;
		GetMinAndMaxFromCont( dYMin, dYMax );
		if( (dYMax - dYMin) != 0.0 )
		{
			if( (dYMax - dYMin) > 0.0 )
				dYStep = (double)iDiagHeight / fabs( dYMax - dYMin );
		}
		else
		{
			dYMax += 1;
			dYMin -= 1;
			dYStep = (double)iDiagHeight / fabs( dYMax - dYMin );
		}

		int iMaxYCoordWidth = 0;
		// Draw the coordinates of Y because the maximal width of Y coordinate is needed.
		double dYCoordsStep = 0.0;

		if( dYStep >= Y_MAX_STEP )
		{
			dYCoordsStep = 0.2;
		}
		else if( dYStep >= (Y_MAX_STEP / 2) )
		{
			dYCoordsStep = 0.5;
		}
		else if( dYStep >= Y_MIN_STEP )
		{
			dYCoordsStep = 1.0;
		}
		else if( dYStep < Y_MIN_STEP )
		{
			dYCoordsStep = (double)Y_MIN_STEP / dYStep;
			RoundToHalf( dYCoordsStep );

			// Recalculate maximal value of Y values.
			double dYMarg = dYMax / dYCoordsStep;
			double dAprox = fabs( dYMarg - (int)dYMarg );
			dYMax = (double)((int)(dYMax / dYCoordsStep));
			if( dAprox > 0.0 )
				dYMax += 1.0;
			dYMax *= dYCoordsStep;

			// Recalculate minimal value of Y values.
			if( dYMin != 0.0 )
			{
				dYMarg = dYMin / dYCoordsStep;
				dAprox = fabs( dYMarg - (int)dYMarg );
				dYMin = (double)((int)(dYMin / dYCoordsStep));
				if( dAprox > 0.0 )
					dYMin -= 1.0;
				dYMin *= dYCoordsStep;
			}

			dYStep = (double)iDiagHeight / fabs( dYMax - dYMin );
		}

		int iYNetDrawingStep = g_roundToInt( dYStep * dYCoordsStep );

		int iDiagHeightSave = iDiagHeight;
		iDiagHeight = (int)(fabs( dYMax - dYMin ) / dYCoordsStep) * iYNetDrawingStep;
		iYDiag += (iDiagHeightSave - iDiagHeight);

		double dYCoordMarg = dYMin;
		int iYCoord = iYDiag + iDiagHeight;
		for( i = 0; i <= (int)(fabs( dYMax - dYMin ) / dYCoordsStep); ++i )
		{
			// Get drawn text size.
			wxString strFormat = GetNumberFormat( dYCoordMarg );
			wxString strCoord = wxString::Format( strFormat, dYCoordMarg );
			int iCoordWidth;
			int iCoordHeight;
			paintDC.GetTextExtent( strCoord, &iCoordWidth, &iCoordHeight );

			iMaxYCoordWidth = gdt_edit_max( iMaxYCoordWidth, iCoordWidth );

			// Draw coordinates.
			paintDC.DrawText( strCoord, iXDiag, iYCoord - (iCoordHeight / 2) );

			dYCoordMarg += dYCoordsStep;

			iYCoord -= iYNetDrawingStep;
		}

		// Calculate new diagram coordinate and size.
		iXDiag += (iMaxYCoordWidth + TEXT_MARGIN);
		iDiagWidth -= (iMaxYCoordWidth + TEXT_MARGIN);

		// Draw the coordinates of X.
		double dXCoordsCount = (double)(m_YValCont.size() - 1);
		double dXStep = (double)iDiagWidth / dXCoordsCount;
		if( dXStep == 0.0 )
			dXStep = 1.0;

		double dXCoordsStep = 0.0;
		if( dXStep >= X_MAX_STEP )
		{
			dXCoordsStep = 0.2;
		}
		else if( dXStep >= (X_MAX_STEP / 2) )
		{
			dXCoordsStep = 0.5;
		}
		else if( dXStep >= X_MIN_STEP )
		{
			dXCoordsStep = 1.0;
		}
		else if( dXStep < X_MIN_STEP )
		{
			dXCoordsStep = ((double)X_MIN_STEP) / dXStep;
			RoundToHalf( dXCoordsStep );
			double dXMarg = dXCoordsCount / dXCoordsStep;
			double dAprox = dXMarg - (int)dXMarg;
			dXCoordsCount = (double)((int)(dXCoordsCount / dXCoordsStep));
			if( dAprox > 0.0 )
				dXCoordsCount += 1.0;
			dXCoordsCount *= dXCoordsStep;
			dXStep = (double)iDiagWidth / dXCoordsCount;
		}

		int iXNetDrawingStep = g_roundToInt( dXStep * dXCoordsStep );

		paintDC.DrawLine( iXDiag, iYDiag, iXDiag, iYDiag + iDiagHeight );

		// Draw X coordinates with vertical net.
		double dXCoordMarg = 0.0;
		int iXCoord = iXDiag;
		int iLoopCount = (int)(dXCoordsCount / dXCoordsStep);
		double dAprox = (dXCoordsCount / dXCoordsStep) - (int)(dXCoordsCount / dXCoordsStep);
		if( dAprox >= 0.9 )
			++iLoopCount;
		for( i = 0; i <= iLoopCount; ++i )
		{
#ifdef __WINDOWS__
			paintDC.SetPen( wxPen( wxColor( 0, 0, 0 ), 1, wxDOT ) );
#else
			paintDC.SetPen( wxPen( wxColor( 0, 0, 0 ), 1, wxSHORT_DASH ) );
#endif

			// Draw vertical net.
			paintDC.DrawLine( iXCoord, iYDiag, iXCoord, iYDiag + iDiagHeight );

			// Get drawn text size.
			wxString strFormat = GetNumberFormat( dXCoordMarg );
			wxString strCoord = wxString::Format( strFormat, dXCoordMarg );
			int iCoordWidth;
			int iCoordHeight;
			paintDC.GetTextExtent( strCoord, &iCoordWidth, &iCoordHeight );

			// Draw coordinates.
			paintDC.DrawText( strCoord, iXCoord - (iCoordWidth / 2), iYDiag + iDiagHeight + TEXT_MARGIN );

			// Draw ruler.
			paintDC.SetPen( wxPen( wxColor( 0, 0, 0 ) ) );
			paintDC.DrawLine( iXCoord, iYDiag + iDiagHeight - TEXT_MARGIN, iXCoord, iYDiag + iDiagHeight + TEXT_MARGIN );
			if( i < iLoopCount )
			{
				int iRulerStep = (iXNetDrawingStep / 5);
				int iXRulerCoord = iXCoord + iRulerStep;
				for( ; iXRulerCoord <= (iXCoord + iXNetDrawingStep - iRulerStep); iXRulerCoord += iRulerStep )
					paintDC.DrawLine( iXRulerCoord, iYDiag + iDiagHeight - RULER_MARGIN, iXRulerCoord, iYDiag + iDiagHeight );
			}

			dXCoordMarg += dXCoordsStep;

			iXCoord += iXNetDrawingStep;
		}

		paintDC.SetPen( wxPen( wxColor( 0, 0, 0 ) ) );
		iXCoord -= iXNetDrawingStep;
		paintDC.DrawLine( iXDiag - TEXT_MARGIN, iYDiag + iDiagHeight, iXCoord, iYDiag + iDiagHeight );

		// Calculate new width of diagram.
		iDiagWidth = iXCoord - iXDiag;

		dXStep = (fabs)( (double)(iDiagWidth) / dXCoordsCount );

		// Draw horizontal net.
		iYCoord = iYDiag + iDiagHeight - iYNetDrawingStep;
		for( i = 0; i < (int)(fabs( dYMax - dYMin ) / dYCoordsStep); ++i )
		{
#ifdef __WINDOWS__
			paintDC.SetPen( wxPen( wxColor( 0, 0, 0 ), 1, wxDOT ) );
#else
			paintDC.SetPen( wxPen( wxColor( 0, 0, 0 ), 1, wxSHORT_DASH ) );
#endif

			// Draw horizontal net.
			paintDC.DrawLine( iXDiag, iYCoord, iXDiag + iDiagWidth, iYCoord );

			// Draw ruler.
			paintDC.SetPen( wxPen( wxColor( 0, 0, 0 ) ) );
			paintDC.DrawLine( iXDiag - TEXT_MARGIN, iYCoord, iXDiag + TEXT_MARGIN, iYCoord );
			if( i < (int)(fabs( dYMax - dYMin ) / dYCoordsStep) )
			{
				int iRulerStep = (iYNetDrawingStep / 5);
				int iYRulerCoord = iYCoord + iRulerStep;
				for( ; iYRulerCoord <= (iYCoord + iYNetDrawingStep - iRulerStep); iYRulerCoord += iRulerStep )
					paintDC.DrawLine( iXDiag, iYRulerCoord, iXDiag + RULER_MARGIN, iYRulerCoord );
			}

			iYCoord -= iYNetDrawingStep;
		}

		dYStep = fabs( (double)iDiagHeight / (dYMax - dYMin) );

		// Calculate starting coordinates.
		double dXZero = (double)iXDiag;
		double dHeightShift = (dYMax * iDiagHeight) / (dYMax - dYMin);
		double dYZero = (double)iYDiag + dHeightShift;

		// Draw diagram.
		YValContIter_t it = m_YValCont.begin();
		YValContIter_t endIt = m_YValCont.end();

		double dXDiagramCoordStart = dXZero;
		double dYDiagramCoordStart = dYZero;
		double dXDiagramCoordEnd = dXZero;
		double dYDiagramCoordEnd = dYZero;

		if( it != endIt )
		{
			// Calculate diagram start coordinates.
			dYDiagramCoordStart = dYZero - ((*it) * dYStep);
			++it;
		}

		for( ; it != endIt; ++it )
		{
			// Calculate diagram end coordinates.
			dXDiagramCoordEnd += dXStep;
			dYDiagramCoordEnd = dYZero - ((*it) * dYStep);

			// Draw diagram.
			paintDC.DrawLine( g_roundToInt( dXDiagramCoordStart ), g_roundToInt( dYDiagramCoordStart ),
							  g_roundToInt( dXDiagramCoordEnd ), g_roundToInt( dYDiagramCoordEnd ) );

			// Set new start coordinates.
			dXDiagramCoordStart = dXDiagramCoordEnd;
			dYDiagramCoordStart = dYDiagramCoordEnd;
		}
	}

	// Restore old pen and brush.
	paintDC.SetPen( oldPen );
	paintDC.SetBrush( oldBrush );
}

// Returns number format.
wxString
GDTPlotCtrl::GetNumberFormat( double &a_dNumber ) const
{
	int iDig = 2;
	double dAprox = fabs( a_dNumber ) - (int)fabs( a_dNumber );
	if( dAprox == 0.0 )
	{
		a_dNumber = (int)a_dNumber;
		iDig = 0;
	}
	else if( dAprox > 0.9 )
	{
		a_dNumber = (int)a_dNumber + 1;
		iDig = 0;
	}
	else if( (dAprox > 0.1) && (dAprox < 1) )
	{
		iDig = 1;
	}
	else if( dAprox < 0.009 )
	{
		a_dNumber = (int)a_dNumber;
		iDig = 0;
	}

	wxString strFormat = _("%");
	strFormat += wxString::Format( _(".%df "), iDig );

	return strFormat;
}

// Function to round double value to 0.5.
void
GDTPlotCtrl::RoundToHalf( double &a_dNumber ) const
{
	double dAprox = fabs( a_dNumber ) - (int)fabs( a_dNumber );
	if( dAprox == 0.0 )
		a_dNumber = (int)a_dNumber;
	else if( (dAprox > 0.0) && (dAprox <= 0.5) )
		a_dNumber = (int)a_dNumber + 0.5;
	else
		a_dNumber = (int)a_dNumber + 1;
}

// Function to calculate minimum and maximum from Y values container.
void
GDTPlotCtrl::GetMinAndMaxFromCont( double &a_dMin, double &a_dMax ) const
{
	a_dMin = MAXIMAL_DOUBLE_VALUE;
	a_dMax = -MAXIMAL_DOUBLE_VALUE;
	YValContConstIter_t it = m_YValCont.begin();
	YValContConstIter_t endIt = m_YValCont.end();
	for( ; it != endIt; ++it )
	{
		a_dMin = gdt_edit_min( a_dMin, *it );
		a_dMax = gdt_edit_max( a_dMax, *it );
	}
}

} // namespace GDTEditor
