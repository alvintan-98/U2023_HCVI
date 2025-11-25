#include "GDTEditableControlComboCtrl.h"
#include "WorkingAreaWindow.h"
#include "GDTComboCntrl.h"
#include "CustomComboCtrl.h"

#include "wx/dcclient.h"

namespace GDTEditor
{

#define MAZIMUM_CHARS_COUNT				100

// Default constructor.
GDTEditableControlComboCtrl::GDTEditableControlComboCtrl()
: GDTEditableControl()
, m_pEditableComboCtrl( GDT_NULL )
, m_strCurrentSimulate( GDT_EMPTY_WX_STRING )
{
	m_bCheckPointOverControl = true;
}

// Copy constructor.
GDTEditableControlComboCtrl::GDTEditableControlComboCtrl( const GDTEditableControlComboCtrl &a_Obj )
: GDTEditableControl( a_Obj )
{
	if( m_pEditableComboCtrl )
		delete m_pEditableComboCtrl;
}

// Destructor.
GDTEditableControlComboCtrl::~GDTEditableControlComboCtrl()
{
}

// Assignment operator.
GDTEditableControlComboCtrl&
GDTEditableControlComboCtrl::operator=( const GDTEditableControlComboCtrl &a_Obj )
{
	GDTEditableControl::operator=( a_Obj );

	return *this;
}

// Function to create object which should represent control.
wxControl*
GDTEditableControlComboCtrl::createObject()
{
	m_pObject = GDT_NULL;

	try
	{
		if( m_pWorkingAreaWindow )
		{
			// Create combo box control.
			m_pObject = new GDTComboCntrl( m_pWorkingAreaWindow, wxID_ANY );
			static_cast<GDTComboCntrl*>( m_pObject )->SetText( m_strCurrentSimulate );

			// Set checking area coordinates.
			resetCheckingAreaCoords();

			// Set new sizes.
			updateObject();

			// Set correct cursors.
			const GDTEditingEngine *pEditingEngine = m_pWorkingAreaWindow->GetGDTEditingEngine();
			if( pEditingEngine )
				pEditingEngine->getCursor( GDTEditingEngine::default_cursor, m_DefaultCursor );
			m_pObject->SetCursor( m_DefaultCursor );

			//m_pObject->SetFocus();
		}
	}
	catch( std::bad_alloc const& )
	{
		throw ErrorProcessor( Err_Control_Of_Editable_Object_Doesnt_Create );
	}

	return m_pObject;
}

// Function to set or reset from control in control edit mode.
void
GDTEditableControlComboCtrl::setControlEditMode( bool a_bSet, const GDT_Edit_Point &/*a_Point*/ )
{
	if( !m_pObject )
		return;

	m_bControlInEditMode = a_bSet;

	if( m_bControlInEditMode )
	{
		// Create real control and hide original.
		m_pObject->Hide();
		if( m_pEditableComboCtrl )
			delete m_pEditableComboCtrl;
		try
		{
			m_pEditableComboCtrl = new CustomComboCtrl( m_pWorkingAreaWindow, wxID_ANY );
			m_pEditableComboCtrl->SetSize( m_pObject->GetRect() );

			if( !(m_strSimulateEnumsForControls.empty()) )
			{
				// Separate simulate enums string by ',' and add simulation strings to combo control.
				SubStringsCont_t simulationStringsCont;
				// Separate simulation enums for controls and add them in container.
				g_separateStringToSubStrings( m_strSimulateEnumsForControls, simulationStringsCont, ',' );
				SubStringsContIter_t it = simulationStringsCont.begin();
				SubStringsContIter_t endIt = simulationStringsCont.end();
				for( ; it != endIt; ++it )
					m_pEditableComboCtrl->AppendItem( g_stdStr2wxStr( *it ) );
			}

			// Set current simulate enum as value to a combo control.
			m_pEditableComboCtrl->SetValue( m_strCurrentSimulate );

			// Show popup immediately.
			m_pEditableComboCtrl->ShowPopup();

			// Set correct cursors.
			m_pEditableComboCtrl->SetCursor( m_DefaultCursor );
		}
		catch( std::bad_alloc const& )
		{
		}
	}
	else
	{
		if( m_pEditableComboCtrl )
		{
			// Get value from combo control and set it as current simulation string.
			m_strCurrentSimulate = m_pEditableComboCtrl->GetValue();

			// Remove real control and show original.
			delete m_pEditableComboCtrl;
		}
		m_pEditableComboCtrl = GDT_NULL;
		static_cast<GDTComboCntrl*>( m_pObject )->SetText( m_strCurrentSimulate );
		m_pObject->Show();
	}
}

// Based on value controls should change width.
void
GDTEditableControlComboCtrl::setCharsCount( GDT_EDIT_INT a_CharsCount )
{
	GDTEditableControl::setCharsCount( a_CharsCount );

	// Calculate and update control.
	calculateMaximumOfCharsCountAndSimulateEnumsAndUpdate();
}

// Based on value control should change width and updated.
void
GDTEditableControlComboCtrl::setSimulateEnumes( const std::string &a_strSimulateEnums )
{
	GDTEditableControl::setSimulateEnumes( a_strSimulateEnums );

	// Check if current simulation string doesn't contain in simulation enums remove it.

	// Calculate and update control.
	calculateMaximumOfCharsCountAndSimulateEnumsAndUpdate();
}

// Function to reset checking area coordinates.
void
GDTEditableControlComboCtrl::resetCheckingAreaCoords()
{
	if( !m_pObject )
		return;

	// Initialize checking area.
	wxRect functionalArea = static_cast<GDTComboCntrl*>( m_pObject )->GetFunctionalArea();
	m_CheckAreaStartCoords = functionalArea.GetLeftTop();
	m_CheckAreaStartCoords += m_StartCoords;
	m_CheckAreaEndCoords = functionalArea.GetBottomRight();
	m_CheckAreaEndCoords += m_StartCoords;
}

// Function to calculate and update control.
void
GDTEditableControlComboCtrl::calculateMaximumOfCharsCountAndSimulateEnumsAndUpdate()
{
	if( !m_pObject )
		return;

	if( (m_CharsCount != 0) || !(m_strSimulateEnumsForControls.empty()) )
	{
		// Get maximum length of simulation enums.
		int iStringMaxLength = 0;
		std::string strLongestString = "";
		// Simulations enums container.
		SubStringsCont_t simulationStringsCont;
		// Separate simulation enums for controls and add them in container.
		g_separateStringToSubStrings( m_strSimulateEnumsForControls, simulationStringsCont, ',' );
		SubStringsContIter_t it = simulationStringsCont.begin();
		SubStringsContIter_t endIt = simulationStringsCont.end();
		for( ; it != endIt; ++it )
		{
			if( iStringMaxLength < (int)((*it).size()) )
			{
				iStringMaxLength = (int)((*it).size());
				strLongestString = *it;
			}
		}

		// Get maximum of chars count and longest simulation enums.
		int iCharsCount = 0;
		if( iStringMaxLength >= m_CharsCount )
		{
			iCharsCount = iStringMaxLength;
		}
		else
		{
			iCharsCount = m_CharsCount;
			strLongestString = "";
		}

		if( iCharsCount > MAZIMUM_CHARS_COUNT )
			iCharsCount = MAZIMUM_CHARS_COUNT;

		int iMeasure = COMBO_BOX_DROP_BUTTON_BUTTON_WIDTH;

		// Calculate edit width.
		wxClientDC clientDC( m_pObject );
		wxString strMeasuringString = GDT_EMPTY_WX_STRING;
// 		if( strLongestString.empty() )
// 		{
			for( int i = 0; i < iCharsCount; ++i )
				strMeasuringString += _("w");
// 		}
// 		else
// 		{
// 			strMeasuringString = g_stdStr2wxStr( strLongestString );
// #ifndef __WINDOWS__
// 			iMeasure += 10;
// #endif
// 		}

#ifndef __WINDOWS__
		iMeasure += 10;
#endif

		wxFont font = clientDC.GetFont();
		// Get drawn text size.
		font.SetPointSize( 10 );
		clientDC.SetFont( font );
		int iTextWidth = 0;
		int iTextHeight = 0;
		clientDC.GetTextExtent( strMeasuringString, &iTextWidth, &iTextHeight );

		wxRect updateRect = g_getRectangleByPoints( m_StartCoords, m_EndCoords, UPDATE_OFFSET );

		// Set new sizes.
		m_EndCoords.x() = m_StartCoords.x() + iTextWidth + iMeasure;

		updateRect.Union( g_getRectangleByPoints( m_StartCoords, m_EndCoords, UPDATE_OFFSET ) );

		if( m_pWorkingAreaWindow )
			m_pWorkingAreaWindow->RefreshRect( updateRect );
	}

	updateObject();

	// Set scrolling area.
	if( m_pWorkingAreaWindow )
		m_pWorkingAreaWindow->SetScrollingArea();
}

} // namespace GDTEditor
