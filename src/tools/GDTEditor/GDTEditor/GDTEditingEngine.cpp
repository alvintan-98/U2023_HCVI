#include "WorkingAreaWindow.h"
#include "CommandEngine.h"
#include "tools/GDTEditor/GDTEditor/GDTControlRepresentationManager.h"
#include "AddControlEngine.h"
#include "MoveEngine.h"
#include "SelectEngine.h"
#include "EditVertexEngine.h"
#include "EditEdgeEngine.h"
#include "GDTEditableControlPushButton.h"
#include "GDTEditableControlCheckButton.h"
#include "GDTEditableControlChoice.h"
#include "GDTEditableControlComboBox.h"
#include "GDTEditableControlList.h"
#include "GDTEditableControlSpinText.h"
#include "GDTEditableControlText.h"
#include "GDTEditableControlLabel.h"
#include "GDTEditableControlLed.h"
#include "GDTEditableControlPlot.h"
#include "GDTEditableControlTable.h"
#include "GDTEditableElemText.h"
#include "GDTEditableElemLine.h"
#include "GDTEditableElemDot.h"
#include "GDTEditableElemCircle.h"
#include "GDTEditableElemBox.h"
#include "AddControlCommand.h"
#include "DeleteControlCommand.h"
#include "MoveControlCommand.h"
#include "RenameControlCommand.h"
#include "ChangeControlX1Command.h"
#include "ChangeControlY1Command.h"
#include "ChangeControlX2Command.h"
#include "ChangeControlY2Command.h"
#include "ChangeControlCoordsCommand.h"
#include "ChangeControlWidthCommand.h"
#include "ChangeControlHeightCommand.h"
#include "ChangeControlToolTipCommand.h"
#include "ChangeControlCharsCountCommand.h"
#include "ChangeControlSimulateEnumsCommand.h"
#include "ChangeControlCustomStateCommand.h"
#include "ChangeControlVisibilityCommand.h"
#include "ChangeControlColorCommand.h"
#include "ChangeControlLineStyleCommand.h"
#include "ChangeControlLineWidthCommand.h"
#include "ChangeControlFillingCheckerCommand.h"
#include "ChangeControlTextStringCommand.h"
#include "ChangeControlTextFontCommand.h"
#include "ChangeControlTextPointsCommand.h"
#include "ChangeControlTagCommand.h"
#include "CopyControlCommand.h"
#include "CutControlCommand.h"
#include "PasteControlCommand.h"
#include "LoadControlCommand.h"
#include "SaveControlCommand.h"
#include "SelectControlCommand.h"
#include "DeselectControlCommand.h"

#include "Cursors/no_cursor.xpm"
#include "Cursors/default_cursor.xpm"
#include "Cursors/move_cursor.xpm"
#include "Cursors/copy_cursor.xpm"
#include "Cursors/horizontal_cursor.xpm"
#include "Cursors/vertical_cursor.xpm"
#include "Cursors/left_to_right_cursor.xpm"
#include "Cursors/right_to_left_cursor.xpm"
#include "Cursors/line_vertex_cursor.xpm"
#include "Cursors/set_snap_point_cursor.xpm"

#include "wx/cursor.h"
#include "wx/image.h"
#include "wx/bitmap.h"

#include <algorithm>
#include <sstream>
#include <stdio.h>

namespace GDTEditor
{

#define PASTE_SHIFT_MULTIPLE_COUNT			3

#define CURSOR_SIZE							19

#define SNAP_POINT_DRAWING_RADIUS			2
#define SNAP_POINT_SEARCHING_RADIUS			5.0

// Static function to destroy cursors.
void
GDTEditingEngine::destroyCursor( std::pair<CursorsTypes, wxCursor*> a_pData )
{
	delete a_pData.second;
	a_pData.second = GDT_NULL;
}

// Function to create editable object.
GDTEditableObject*
GDTEditingEngine::createEditableObject( GDTEditingEngine *a_pGDTEditingEngine,
									    const GDTEditableControlRepresentation *a_pCntrlRep,
									    WorkingAreaWindow *a_pWorkingArea,
										bool a_bIncrementID )
{
	if( !a_pCntrlRep || !a_pGDTEditingEngine )
		return GDT_NULL;

	try
	{
		// Create control push button editable control.
		if( a_pCntrlRep->getType() == Cntrl_Type_PushButton )
		{
			GDTEditableControlPushButton *pControlPushButton = new GDTEditableControlPushButton;
			pControlPushButton->setControlRepresentationObj( a_pCntrlRep );
			if( a_bIncrementID )
			{
				++g_iControlsCurrID;
				std::stringstream sstrName;
				sstrName << a_pCntrlRep->getName() << g_iControlsCurrID;
				pControlPushButton->setName( sstrName.str() );
				pControlPushButton->setID( g_iControlsCurrID );
			}
			else
			{
				pControlPushButton->setName( a_pCntrlRep->getName() );
			}
			pControlPushButton->setWorkingAreWindow( a_pWorkingArea );
			return pControlPushButton;
		}
		// Create control check button editable control.
		else if( a_pCntrlRep->getType() == Cntrl_Type_CheckButton )
		{
			GDTEditableControlCheckButton *pControlCheckButton = new GDTEditableControlCheckButton;
			pControlCheckButton->setControlRepresentationObj( a_pCntrlRep );
			if( a_bIncrementID )
			{
				++g_iControlsCurrID;
				std::stringstream sstrName;
				sstrName << a_pCntrlRep->getName() << g_iControlsCurrID;
				pControlCheckButton->setName( sstrName.str() );
				pControlCheckButton->setID( g_iControlsCurrID );
			}
			else
			{
				pControlCheckButton->setName( a_pCntrlRep->getName() );
			}
			pControlCheckButton->setWorkingAreWindow( a_pWorkingArea );
			return pControlCheckButton;
		}
		// Create control choice editable control.
		else if( a_pCntrlRep->getType() == Cntrl_Type_Choice )
		{
			GDTEditableControlChoice *pControlChoice = new GDTEditableControlChoice;
			pControlChoice->setControlRepresentationObj( a_pCntrlRep );
			if( a_bIncrementID )
			{
				++g_iControlsCurrID;
				std::stringstream sstrName;
				sstrName << a_pCntrlRep->getName() << g_iControlsCurrID;
				pControlChoice->setName( sstrName.str() );
				pControlChoice->setID( g_iControlsCurrID );
			}
			else
			{
				pControlChoice->setName( a_pCntrlRep->getName() );
			}
			pControlChoice->setWorkingAreWindow( a_pWorkingArea );
			return pControlChoice;
		}
		// Create control combo box editable control.
		else if( a_pCntrlRep->getType() == Cntrl_Type_ComboBox )
		{
			GDTEditableControlComboBox *pControlComboBox = new GDTEditableControlComboBox;
			pControlComboBox->setControlRepresentationObj( a_pCntrlRep );
			if( a_bIncrementID )
			{
				++g_iControlsCurrID;
				std::stringstream sstrName;
				sstrName << a_pCntrlRep->getName() << g_iControlsCurrID;
				pControlComboBox->setName( sstrName.str() );
				pControlComboBox->setID( g_iControlsCurrID );
			}
			else
			{
				pControlComboBox->setName( a_pCntrlRep->getName() );
			}
			pControlComboBox->setWorkingAreWindow( a_pWorkingArea );
			return pControlComboBox;
		}
		// Create control list editable control.
		else if( a_pCntrlRep->getType() == Cntrl_Type_List )
		{
			GDTEditableControlList *pControlList = new GDTEditableControlList;
			pControlList->setControlRepresentationObj( a_pCntrlRep );
			if( a_bIncrementID )
			{
				++g_iControlsCurrID;
				std::stringstream sstrName;
				sstrName << a_pCntrlRep->getName() << g_iControlsCurrID;
				pControlList->setName( sstrName.str() );
				pControlList->setID( g_iControlsCurrID );
			}
			else
			{
				pControlList->setName( a_pCntrlRep->getName() );
			}
			pControlList->setWorkingAreWindow( a_pWorkingArea );
			return pControlList;
		}
		// Create control spin text editable control.
		else if( a_pCntrlRep->getType() == Cntrl_Type_SpinText )
		{
			GDTEditableControlSpinText *pControlSpinText = new GDTEditableControlSpinText;
			pControlSpinText->setControlRepresentationObj( a_pCntrlRep );
			if( a_bIncrementID )
			{
				++g_iControlsCurrID;
				std::stringstream sstrName;
				sstrName << a_pCntrlRep->getName() << g_iControlsCurrID;
				pControlSpinText->setName( sstrName.str() );
				pControlSpinText->setID( g_iControlsCurrID );
			}
			else
			{
				pControlSpinText->setName( a_pCntrlRep->getName() );
			}
			pControlSpinText->setWorkingAreWindow( a_pWorkingArea );
			return pControlSpinText;
		}
		// Create control text editable control.
		else if( a_pCntrlRep->getType() == Cntrl_Type_Text )
		{
			GDTEditableControlText *pControlText = new GDTEditableControlText;
			pControlText->setControlRepresentationObj( a_pCntrlRep );
			if( a_bIncrementID )
			{
				++g_iControlsCurrID;
				std::stringstream sstrName;
				sstrName << a_pCntrlRep->getName() << g_iControlsCurrID;
				pControlText->setName( sstrName.str() );
				pControlText->setID( g_iControlsCurrID );
			}
			else
			{
				pControlText->setName( a_pCntrlRep->getName() );
			}
			pControlText->setWorkingAreWindow( a_pWorkingArea );
			return pControlText;
		}
		// Create control label editable control.
		else if( a_pCntrlRep->getType() == Cntrl_Type_Label )
		{
			GDTEditableControlLabel *pControlLabel = new GDTEditableControlLabel;
			pControlLabel->setControlRepresentationObj( a_pCntrlRep );
			if( a_bIncrementID )
			{
				++g_iControlsCurrID;
				std::stringstream sstrName;
				sstrName << a_pCntrlRep->getName() << g_iControlsCurrID;
				pControlLabel->setName( sstrName.str() );
				pControlLabel->setID( g_iControlsCurrID );
			}
			else
			{
				pControlLabel->setName( a_pCntrlRep->getName() );
			}
			pControlLabel->setWorkingAreWindow( a_pWorkingArea );
			return pControlLabel;
		}
		// Create control led editable control.
		else if( a_pCntrlRep->getType() == Cntrl_Type_Led )
		{
			GDTEditableControlLed *pControlLed = new GDTEditableControlLed;
			pControlLed->setControlRepresentationObj( a_pCntrlRep );
			if( a_bIncrementID )
			{
				++g_iControlsCurrID;
				std::stringstream sstrName;
				sstrName << a_pCntrlRep->getName() << g_iControlsCurrID;
				pControlLed->setName( sstrName.str() );
				pControlLed->setID( g_iControlsCurrID );
			}
			else
			{
				pControlLed->setName( a_pCntrlRep->getName() );
			}
			pControlLed->setWorkingAreWindow( a_pWorkingArea );
			pControlLed->setCustomState( 1 );
			return pControlLed;
		}
		// Create control plot editable control.
		else if( a_pCntrlRep->getType() == Cntrl_Type_Plot )
		{
			GDTEditableControlPlot *pControlPlot = new GDTEditableControlPlot;
			pControlPlot->setControlRepresentationObj( a_pCntrlRep );
			if( a_bIncrementID )
			{
				++g_iControlsCurrID;
				std::stringstream sstrName;
				sstrName << a_pCntrlRep->getName() << g_iControlsCurrID;
				pControlPlot->setName( sstrName.str() );
				pControlPlot->setID( g_iControlsCurrID );
			}
			else
			{
				pControlPlot->setName( a_pCntrlRep->getName() );
			}
			pControlPlot->setWorkingAreWindow( a_pWorkingArea );
			return pControlPlot;
		}
		// Create control table editable control.
		else if( a_pCntrlRep->getType() == Cntrl_Type_Table )
		{
			GDTEditableControlTable *pControlTable = new GDTEditableControlTable;
			pControlTable->setControlRepresentationObj( a_pCntrlRep );
			if( a_bIncrementID )
			{
				++g_iControlsCurrID;
				std::stringstream sstrName;
				sstrName << a_pCntrlRep->getName() << g_iControlsCurrID;
				pControlTable->setName( sstrName.str() );
				pControlTable->setID( g_iControlsCurrID );
			}
			else
			{
				pControlTable->setName( a_pCntrlRep->getName() );
			}
			pControlTable->setWorkingAreWindow( a_pWorkingArea );
			return pControlTable;
		}
		// Create custom control relay horizontal editable control.
		else if( a_pCntrlRep->getType() == Cntrl_Type_Custom )
		{
			GDTEditableCustomControl *pCustControl = new GDTEditableCustomControl;
			pCustControl->setGDTEditingEngine( a_pGDTEditingEngine );
			pCustControl->setWorkingAreWindow( a_pWorkingArea );
			pCustControl->setControlRepresentationObj( a_pCntrlRep );
			// Remove library prefix from name.
			std::string strName = a_pCntrlRep->getName();
			Library_Location_Checker tmpLocation;
			g_removePrefixFromString( strName, tmpLocation );
			if( a_bIncrementID )
			{
				++g_iControlsCurrID;
				std::stringstream sstrName;
				sstrName << strName << g_iControlsCurrID;
				pCustControl->setName( sstrName.str() );
				pCustControl->setID( g_iControlsCurrID );
			}
			else
			{
				pCustControl->setName( strName );
			}
			pCustControl->setCustomState( 0 );
			return pCustControl;
		}
		// Create element text editable control.
		else if( a_pCntrlRep->getType() == Elem_Type_Text )
		{
			GDTEditableElemText *pElemText = new GDTEditableElemText;
			pElemText->setControlRepresentationObj( a_pCntrlRep );
			pElemText->setWorkingAreWindow( a_pWorkingArea );
			if( a_bIncrementID )
			{
				++g_iElementsCurrID;
				pElemText->setID( g_iElementsCurrID );
			}
			// Set data for texts.
			pElemText->setColorIndex( a_pGDTEditingEngine->getColorIndex() );
			pElemText->setTextFontFamily( a_pGDTEditingEngine->getTextFontFamily() );
			pElemText->setTextFontPoints( a_pGDTEditingEngine->getTextFontPoints() );
			return pElemText;
		}
		// Create element line editable control.
		else if( a_pCntrlRep->getType() == Elem_Type_Line )
		{
			GDTEditableElemLine *pElemLine = new GDTEditableElemLine;
			pElemLine->setControlRepresentationObj( a_pCntrlRep );
			pElemLine->setWorkingAreWindow( a_pWorkingArea );
			if( a_bIncrementID )
			{
				++g_iElementsCurrID;
				pElemLine->setID( g_iElementsCurrID );
			}
			// Set data for line.
			pElemLine->setColorIndex( a_pGDTEditingEngine->getColorIndex() );
			pElemLine->setLineStyle( a_pGDTEditingEngine->getLineStyle() );
			pElemLine->setLineWidth( a_pGDTEditingEngine->getLineWidth() );
			return pElemLine;
		}
		// Create element dot editable control.
		else if( a_pCntrlRep->getType() == Elem_Type_Dot )
		{
			GDTEditableElemDot *pElemDot = new GDTEditableElemDot;
			pElemDot->setControlRepresentationObj( a_pCntrlRep );
			pElemDot->setWorkingAreWindow( a_pWorkingArea );
			if( a_bIncrementID )
			{
				++g_iElementsCurrID;
				pElemDot->setID( g_iElementsCurrID );
			}
			// Set data for dot.
			pElemDot->setColorIndex( a_pGDTEditingEngine->getColorIndex() );
			return pElemDot;
		}
		// Create element circle editable control.
		else if( a_pCntrlRep->getType() == Elem_Type_Circle )
		{
			GDTEditableElemCircle *pElemCircle = new GDTEditableElemCircle;
			pElemCircle->setControlRepresentationObj( a_pCntrlRep );
			pElemCircle->setWorkingAreWindow( a_pWorkingArea );
			if( a_bIncrementID )
			{
				++g_iElementsCurrID;
				pElemCircle->setID( g_iElementsCurrID );
			}
			// Set data for circle.
			pElemCircle->setColorIndex( a_pGDTEditingEngine->getColorIndex() );
			pElemCircle->setLineStyle( a_pGDTEditingEngine->getLineStyle() );
			pElemCircle->setLineWidth( a_pGDTEditingEngine->getLineWidth() );
			pElemCircle->setFillingChecker( a_pGDTEditingEngine->getFillingChecker() );
			return pElemCircle;
		}
		// Create element box editable control.
		else if( a_pCntrlRep->getType() == Elem_Type_Box )
		{
			GDTEditableElemBox *pElemBox = new GDTEditableElemBox;
			pElemBox->setControlRepresentationObj( a_pCntrlRep );
			pElemBox->setWorkingAreWindow( a_pWorkingArea );
			if( a_bIncrementID )
			{
				++g_iElementsCurrID;
				pElemBox->setID( g_iElementsCurrID );
			}
			// Set data for box.
			pElemBox->setColorIndex( a_pGDTEditingEngine->getColorIndex() );
			pElemBox->setLineStyle( a_pGDTEditingEngine->getLineStyle() );
			pElemBox->setLineWidth( a_pGDTEditingEngine->getLineWidth() );
			pElemBox->setFillingChecker( a_pGDTEditingEngine->getFillingChecker() );
			return pElemBox;
		}
		// Create DC picture editable control.
		else if( a_pCntrlRep->getType() == Pic_Name_As_Type )
		{
			GDTEditableDCPicture *pDCPic = new GDTEditableDCPicture;
			pDCPic->setGDTEditingEngine( a_pGDTEditingEngine );
			pDCPic->setWorkingAreWindow( a_pWorkingArea );
			pDCPic->setControlRepresentationObj( a_pCntrlRep );
			// Remove library prefix from name.
			std::string strName = a_pCntrlRep->getName();
			Library_Location_Checker tmpLocation;
			g_removePrefixFromString( strName, tmpLocation );
			pDCPic->setName( strName );
			if( a_bIncrementID )
			{
				++g_iPicturesCurrID;
				pDCPic->setID( g_iPicturesCurrID );
			}
			return pDCPic;
		}
	}
	catch( std::bad_alloc const& )
	{
		return GDT_NULL;
	}

	return GDT_NULL;
}

// Function to create editable DC element.
GDTEditableDCElem*
GDTEditingEngine::createEditableDCElement( GDTEditingEngine *a_pGDTEditingEngine,
										   const GDTEditableControlRepresentation *a_pCntrlRep,
										   const GDTEditableDCElem *a_pCopyableDCElem,
										   WorkingAreaWindow *a_pWorkingArea,
										   bool a_bIncrementID )
{
	if( !a_pCntrlRep || !a_pGDTEditingEngine || !a_pCopyableDCElem )
		return GDT_NULL;

	try
	{
		// Create element text editable control.
		if( a_pCntrlRep->getType() == Elem_Type_Text )
		{
			GDTEditableElemText *pElemText = new GDTEditableElemText( static_cast<const GDTEditableElemText&>( *a_pCopyableDCElem ) );
			// GDTEditableElemText *pElemText = new GDTEditableElemText;
			pElemText->setControlRepresentationObj( a_pCntrlRep );
			pElemText->setWorkingAreWindow( a_pWorkingArea );
			if( a_bIncrementID )
			{
				++g_iElementsCurrID;
				pElemText->setID( g_iElementsCurrID );
			}
			// Set data for texts.
			pElemText->setColorIndex( a_pCopyableDCElem->getColorIndex() );
			pElemText->setTextFontFamily( a_pCopyableDCElem->getTextFontFamily() );
			pElemText->setTextFontPoints( a_pCopyableDCElem->getTextFontPoints() );
			// pElemText->setTextString( pElemText->getTextString() );
			return pElemText;
		}
		// Create element line editable control.
		else if( a_pCntrlRep->getType() == Elem_Type_Line )
		{
			GDTEditableElemLine *pElemLine = new GDTEditableElemLine( static_cast<const GDTEditableElemLine&>( *a_pCopyableDCElem ) );
			// GDTEditableElemLine *pElemLine = new GDTEditableElemLine;
			pElemLine->setControlRepresentationObj( a_pCntrlRep );
			pElemLine->setWorkingAreWindow( a_pWorkingArea );
			if( a_bIncrementID )
			{
				++g_iElementsCurrID;
				pElemLine->setID( g_iElementsCurrID );
			}
			// Set data for line.
			pElemLine->setColorIndex( a_pCopyableDCElem->getColorIndex() );
			pElemLine->setLineStyle( a_pCopyableDCElem->getLineStyle() );
			pElemLine->setLineWidth( a_pCopyableDCElem->getLineWidth() );
			return pElemLine;
		}
		// Create element dot editable control.
		else if( a_pCntrlRep->getType() == Elem_Type_Dot )
		{
			GDTEditableElemDot *pElemDot = new GDTEditableElemDot( static_cast<const GDTEditableElemDot&>( *a_pCopyableDCElem ) );
			// GDTEditableElemDot *pElemDot = new GDTEditableElemDot;
			pElemDot->setControlRepresentationObj( a_pCntrlRep );
			pElemDot->setWorkingAreWindow( a_pWorkingArea );
			if( a_bIncrementID )
			{
				++g_iElementsCurrID;
				pElemDot->setID( g_iElementsCurrID );
			}
			// Set data for dot.
			pElemDot->setColorIndex( a_pCopyableDCElem->getColorIndex() );
			return pElemDot;
		}
		// Create element circle editable control.
		else if( a_pCntrlRep->getType() == Elem_Type_Circle )
		{
			GDTEditableElemCircle *pElemCircle = new GDTEditableElemCircle( static_cast<const GDTEditableElemCircle&>( *a_pCopyableDCElem ) );
			// GDTEditableElemCircle *pElemCircle = new GDTEditableElemCircle;
			pElemCircle->setControlRepresentationObj( a_pCntrlRep );
			pElemCircle->setWorkingAreWindow( a_pWorkingArea );
			if( a_bIncrementID )
			{
				++g_iElementsCurrID;
				pElemCircle->setID( g_iElementsCurrID );
			}
			// Set data for circle.
			pElemCircle->setColorIndex( a_pCopyableDCElem->getColorIndex() );
			pElemCircle->setLineStyle( a_pCopyableDCElem->getLineStyle() );
			pElemCircle->setLineWidth( a_pCopyableDCElem->getLineWidth() );
			pElemCircle->setFillingChecker( a_pCopyableDCElem->getFillingChecker() );
			return pElemCircle;
		}
		// Create element box editable control.
		else if( a_pCntrlRep->getType() == Elem_Type_Box )
		{
			GDTEditableElemBox *pElemBox = new GDTEditableElemBox( static_cast<const GDTEditableElemBox&>( *a_pCopyableDCElem ) );
			// GDTEditableElemBox *pElemBox = new GDTEditableElemBox;
			pElemBox->setControlRepresentationObj( a_pCntrlRep );
			pElemBox->setWorkingAreWindow( a_pWorkingArea );
			if( a_bIncrementID )
			{
				++g_iElementsCurrID;
				pElemBox->setID( g_iElementsCurrID );
			}
			// Set data for box.
			pElemBox->setColorIndex( a_pCopyableDCElem->getColorIndex() );
			pElemBox->setLineStyle( a_pCopyableDCElem->getLineStyle() );
			pElemBox->setLineWidth( a_pCopyableDCElem->getLineWidth() );
			pElemBox->setFillingChecker( a_pCopyableDCElem->getFillingChecker() );
			return pElemBox;
		}
	}
	catch( std::bad_alloc const& )
	{
		return GDT_NULL;
	}

	return GDT_NULL;
}

// Default constructor.
GDTEditingEngine::GDTEditingEngine()
: m_pWorkingArea( GDT_NULL )
, m_pControlRepresentationManager( GDT_NULL )
, m_pDataStructure( GDT_NULL )
, m_pUndoRedoEngine( GDT_NULL )
, m_pCommandEngine( GDT_NULL )
, m_pCurrEditingEngine( GDT_NULL )
, m_pAddControlEngine( GDT_NULL )
, m_pMoveEngine( GDT_NULL )
, m_pSelectEngine( GDT_NULL )
, m_pEditVertexEngine( GDT_NULL )
, m_pEditEdgeEngine( GDT_NULL )
, m_pGridEngine( GDT_NULL )
, m_pCurrCntrlRep( GDT_NULL )
, m_bMouseCapturedChecker( false )
, m_CurCntrlEditState( no_editing_state )
, m_bSelectIntersected( false )
, m_strClipboard( "" )
, m_CopyCutShiftPoint( 0.0, 0.0 )
, m_PasteShiftPoint( 0.0, 0.0 )
, m_StartEditablePoint( 0.0, 0.0 )
, m_CurrentEditablePoint( 0.0, 0.0 )
, m_CurVertexType( no_vertex )
, m_CurEdgeType( no_edge )
, m_CurEditableVertex( 0.0, 0.0 )
, m_CurEditableLineStart( 0.0, 0.0 )
, m_CurEditableLineEnd( 0.0, 0.0 )
, m_ColorInrex( default_color_index )
, m_LineStyle( solid_style )
, m_uiLineWidth( 1 )
, m_bFill( false )
, m_TextFontFam( default_font )
, m_uiTextFontPoints( TEXT_FONT_POINTS_DEFAULT_VALUE )
, m_CurCursorType( no_cursor )
, m_bCustomStateControlsHighlighted( false )
, m_bCreateCustomMode( false )
, m_iSavedUndoRedoCurrentIndex( -1 )
, m_SavedUndoRedoStackState( UndoRedoEngine::empty_undo_redo_stack )
, m_iCurrCustomState( 0 )
, m_bSetCustomObjSnapPointChecker( false )
, m_CustomObjSnapPoint( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD )
, m_CustomObjStationarySnapPoint( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD )
, m_CustObjStartCoords( -1.0, -1.0 )
, m_CustObjEndCoords ( -1.0, -1.0 )
, m_bShowSnapPoint( false )
, m_bSnapPointSets( false )
, m_bShowBoundaryBox( false )
, m_pEditedControl( GDT_NULL )
{
	// Create cursors.
	createCursors();

	try
	{
		// Create one custom state data.
		CustomDataRepresentation *pCustomDataRep = new CustomDataRepresentation;

		// Initialize data of current custom state object.
		pCustomDataRep->m_iCustomState = 0;
		pCustomDataRep->m_iSavedUndoRedoCurrentIndex = -1;
		pCustomDataRep->m_SavedUndoRedoStackState = UndoRedoEngine::empty_undo_redo_stack;

		// Add current custom state data to container.
		m_CustObjDataCont.push_back( pCustomDataRep );
	}
	catch( std::bad_alloc const& )
	{
	}
}

// Destructor.
GDTEditingEngine::~GDTEditingEngine()
{
	// Delete all engines and data structure.
	delete m_pDataStructure;
	delete m_pUndoRedoEngine;
	delete m_pCommandEngine;
	delete m_pAddControlEngine;
	delete m_pMoveEngine;
	delete m_pSelectEngine;
	delete m_pEditVertexEngine;
	delete m_pEditEdgeEngine;
	delete m_pGridEngine;
	m_CurEditableObjectsCont.clear();

	// Destroy cursors.
	destroyCursors();

	m_AllSavedObjects.clear();
	m_AllSavedRemovedObjects.clear();
	m_SavedUndoableCommandsCont.clear();

	// Destroy custom object data.
	destroyCustomObjectData();
}

// Set working area to pass it to editing engines.
void
GDTEditingEngine::setWorkingArea( WorkingAreaWindow *a_pWorkingArea )
{
	m_pWorkingArea = a_pWorkingArea;

	// Set default cursor.
	setCursor( default_cursor );
}

// Functions to manipulate with representation manager.
void
GDTEditingEngine::setControlRepresentationManager( GDTControlRepresentationManager *a_pControlRepresentationManager )
{
	m_pControlRepresentationManager = a_pControlRepresentationManager;
}

GDTControlRepresentationManager*
GDTEditingEngine::getControlRepresentationManager()
{
	return m_pControlRepresentationManager;
}

// Returns command engine.
CommandEngine*
GDTEditingEngine::getCommandEngine()
{
	return m_pCommandEngine;
}

// Mouse function.
void
GDTEditingEngine::mouseLeftButtonPress( wxMouseEvent &a_Event )
{
	if( m_pEditedControl )
	{
		unsetEditModeFromControl();
	}
	else
	{
		if( m_CurCntrlEditState == no_editing_state )
		{
			// Check if mouse clicked over some selected control.
			GDTEditableControl *pSearchedControl = GDT_NULL;
			if( getSelectedControlByMousePos( pSearchedControl, a_Event.GetPosition() ) )
			{
				// Check if control should process mouse and keyboard events.
				if( pSearchedControl && pSearchedControl->isPointOverCeckingArea( a_Event.GetPosition() ) )
				{
					// Unlock mouse and keyboard events.
					pSearchedControl->setControlEditMode( true, a_Event.GetPosition() );
					if( m_pWorkingArea )
						m_pWorkingArea->LockEvents( false );

					m_pEditedControl = pSearchedControl;

					return;
				}
			}
		}
	}

	// Check if application in create custom mode and snap point should be sets.
	if( m_bCreateCustomMode && m_bSetCustomObjSnapPointChecker )
	{
		// Get mouse point and set new snapping point.
		resetCustomObjSnapPoint( a_Event.GetPosition(), a_Event.ControlDown() );

		// Update old stationary snap point.
		if( m_pWorkingArea )
		{
			wxRect updateRect = getCustomObjSnapPointBoundingRect( m_CustomObjStationarySnapPoint, SNAP_POINT_DRAWING_RADIUS + 1 );

			m_pWorkingArea->RefreshRect( updateRect );
		}

		// Set stationary snap point.
		m_CustomObjStationarySnapPoint = m_CustomObjSnapPoint;
		m_bSnapPointSets = true;

		return;
	}

	// There is no needs to set some cursor in this code because in mouse move cursors will be set properly.

	// Mouse should be captured because in other case m_pCurrEditingEngine can be cause of crush.
	if( m_pWorkingArea )
	{
		// m_pWorkingArea->CaptureMouse();
		m_bMouseCapturedChecker = true;
	}

	// Check if current editable object is not NULL exit from function.
	if( m_pCurrEditingEngine )
		return;

	// CHeck data structure.
	if( !m_pDataStructure )
		return;

	// Set start and current points.
	m_StartEditablePoint = m_CurrentEditablePoint = a_Event.GetPosition();

	// Check if only one selected object is available.
	if( m_pDataStructure->getSelected().size() == 1 )
	{
		// Get selected object.
		GDTEditableObject *pObj = *(m_pDataStructure->getSelected().begin());

		bool bIsOnObject = false;

		// Check if some vertex can be edited.
		if( pObj && pObj->isPointOnVertex( m_StartEditablePoint, m_CurEditableVertex,
										   m_CurVertexType, bIsOnObject ) )
		{
			// Add control to container.
			m_CurEditableObjectsCont.push_back( pObj );

			m_CurCntrlEditState = edit_vertex_state;
			return;
		}
		// In other case check if edge can be changed.
		else if( pObj && pObj->isPointOnEdge( m_StartEditablePoint, m_CurEditableLineStart,
											  m_CurEditableLineEnd, m_CurEdgeType, bIsOnObject ) )
		{
			if( m_CurEdgeType != line_edge )
			{
				// Add control to container.
				m_CurEditableObjectsCont.push_back( pObj );

				m_CurCntrlEditState = edit_edge_state;
				return;
			}
		}
	}

	// There is no else statement because function should process single selected objects too.

	// Check if mouse over some object or not.
	if( m_pDataStructure->getEditableObjectsByCoords( m_CurEditableObjectsCont, m_StartEditablePoint ) )
	{
		// Check if Alt key is pressed.
		if( m_bCustomStateControlsHighlighted )
		{
			// Change object's custom state.
			changeCustomState( m_CurEditableObjectsCont );
			return;
		}

#ifdef DO_NOT_CREATE_IN_BOX
		// Check if object is not selected.
		GDTEditableObject *pObj = GDT_NULL;
		GDTEditableObjectsContIter_t curObjIt = m_CurEditableObjectsCont.begin();
		GDTEditableObjectsContIter_t endCurObjIt = m_CurEditableObjectsCont.end();
		for( ; curObjIt != endCurObjIt; ++curObjIt )
		{
			if( (*curObjIt) && (*curObjIt)->isSelected() )
			{
				pObj = *curObjIt;
				break;
			}
		}

		// If there is no selected objects get first found object.
		if( !pObj )
			pObj = *(m_CurEditableObjectsCont.begin());
#else
		// Check if object is not selected.
		GDTEditableObject *pObj = GDT_NULL;
		GDTEditableObject *pBoxObj = GDT_NULL;
		GDTEditableObject *pSimpleObj = GDT_NULL;
		GDTEditableObjectsContIter_t curObjIt = m_CurEditableObjectsCont.begin();
		GDTEditableObjectsContIter_t endCurObjIt = m_CurEditableObjectsCont.end();
		for( ; curObjIt != endCurObjIt; ++curObjIt )
		{
			if( (*curObjIt) && (*curObjIt)->isSelected() )
			{
				pObj = *curObjIt;
				break;
			}
			else if( !((*curObjIt)->isSelected()) )
			{
				if( (*curObjIt)->getType() == Elem_Type_Box )
					pBoxObj = *curObjIt;
				else
					pSimpleObj = *curObjIt;
			}
		}

		if( !pObj )
		{
			if( pSimpleObj )
				pObj = pSimpleObj;
			else
				pObj = pBoxObj;
		}
#endif

		if( pObj && !(pObj->isSelected()) )
		{
#ifndef DO_NOT_CREATE_IN_BOX
			// Check if mouse pressed in box area and control key is pressed create object.
			if( a_Event.ControlDown() &&
				(pObj->getType() == Elem_Type_Box) &&
				!(pObj->isPointOnObject( m_StartEditablePoint, false, true )) )
			{
				startCreatingObject( getAccelerator( a_Event ) );

				return;
			}
			else
#endif
			{
				// Start selection.
				m_pCurrEditingEngine = m_pSelectEngine;
				m_pCurrEditingEngine->start( m_StartEditablePoint, getAccelerator( a_Event ) );

				m_CurCntrlEditState = edit_select_state;
				return;
			}
		}
		else if( pObj && pObj->isSelected() )
		{
			// Start moving.
			m_pCurrEditingEngine = m_pMoveEngine;
			m_pCurrEditingEngine->setEditingObjects( m_pDataStructure->getSelected() );
			m_pCurrEditingEngine->start( m_StartEditablePoint, getAccelerator( a_Event ) );

			m_CurCntrlEditState = edit_move_state;
			return;
		}
	}
	// Mouse pressed on free area.
	else
	{
		// Check if control key is pressed.
		if( a_Event.ControlDown() )
		{
			// Deselect all objects.
			clearSelection();

			// Check if current control representation is exists.
			if( m_pCurrCntrlRep )
			{
				startCreatingObject( getAccelerator( a_Event ) );

				return;
			}
		}
		// In other case add new editable object.
		else
		{
			// Start selection.
			m_pCurrEditingEngine = m_pSelectEngine;
			m_pCurrEditingEngine->start( m_StartEditablePoint, getAccelerator( a_Event ) );

			m_CurCntrlEditState = edit_select_state;
			return;
		}
	}
}

void
GDTEditingEngine::mouseLeftButtonRelease( wxMouseEvent &a_Event )
{
	if( !m_pWorkingArea )
		return;

	// Mouse should be released.
	if( m_bMouseCapturedChecker )
	{
		// m_pWorkingArea->ReleaseMouse();
		m_bMouseCapturedChecker = false;
	}

	// Set current point.
	m_CurrentEditablePoint = a_Event.GetPosition();

	// Check current editing engine.
	if( m_pCurrEditingEngine )
	{
		// Call end method of current editable engine to finalize editing.
		if( m_pCurrEditingEngine )
			m_pCurrEditingEngine->end( m_CurrentEditablePoint, getAccelerator( a_Event ) );

		// Set cursor.
		setCursor( m_CurrentEditablePoint, getAccelerator( a_Event ) );

		// Finish editing.
		finishEditing();
	}
	else
	{
		// Check if edge or vertex editing in process start one of them.
		if( m_CurCntrlEditState == edit_vertex_state )
		{
			// Start vertex editing.
			m_pCurrEditingEngine = m_pEditVertexEngine;
			m_pCurrEditingEngine->setEditingObjects( m_CurEditableObjectsCont );
			m_pCurrEditingEngine->setVertexType( m_CurVertexType );
			m_pCurrEditingEngine->start( m_CurrentEditablePoint, getAccelerator( a_Event ) );

			// Move cursor to vertex.
			m_pWorkingArea->WarpPointer( g_roundToInt( m_CurEditableVertex.x() ),
										 g_roundToInt( m_CurEditableVertex.y() ) );
		}
		else if( (m_CurCntrlEditState == edit_edge_state) &&
				 (m_CurEdgeType != line_edge) )
		{
			// Start edge editing.
			m_pCurrEditingEngine = m_pEditEdgeEngine;
			m_pCurrEditingEngine->setEditingObjects( m_CurEditableObjectsCont );
			m_pCurrEditingEngine->setEdgeType( m_CurEdgeType );
			m_pCurrEditingEngine->start( m_CurrentEditablePoint, getAccelerator( a_Event ) );

			// Move cursor to edge.
			GDT_Edit_Point snappingPoint = m_CurrentEditablePoint;
			if( (m_CurEdgeType == top_edge) || (m_CurEdgeType == bottom_edge) )
				snappingPoint.y() = m_CurEditableLineStart.y();
			else if( (m_CurEdgeType == left_edge) || (m_CurEdgeType == right_edge) )
				snappingPoint.x() = m_CurEditableLineStart.x();
			m_pWorkingArea->WarpPointer( g_roundToInt( snappingPoint.x() ),
										 g_roundToInt( snappingPoint.y() ) );
		}
	}
}

void
GDTEditingEngine::mouseRightButtonPress( wxMouseEvent &a_Event )
{
	// Interrupt editing.
	if( m_pCurrEditingEngine )
		interruptEditing();
}

void
GDTEditingEngine::mouseMove( wxMouseEvent &a_Event )
{
	// Check mouse position relative on client area.
	if( !m_pWorkingArea )
		return;

	// Check if application in create custom mode and snap point should be sets.
	if( m_bCreateCustomMode && m_bSetCustomObjSnapPointChecker )
	{
		// Get mouse point and set new snapping point.
		resetCustomObjSnapPoint( a_Event.GetPosition(), a_Event.ControlDown() );

		return;
	}

/*
	// Correct by client area.
	if( m_CurCntrlEditState != no_editing_state )
	{
		wxPoint mousePos = a_Event.GetPosition();
		wxRect clientRect = m_pWorkingArea->GetClientRect();
		bool bWarpPointer = false;

		if( mousePos.x < clientRect.GetLeft() )
		{
			mousePos.x = clientRect.GetLeft();
			bWarpPointer = true;
		}
		if( mousePos.x > clientRect.GetRight() )
		{
			mousePos.x = clientRect.GetRight();
			bWarpPointer = true;
		}
		if( mousePos.y < clientRect.GetTop() )
		{
			mousePos.y = clientRect.GetTop();
			bWarpPointer = true;
		}
		if( mousePos.y > clientRect.GetBottom() )
		{
			mousePos.y = clientRect.GetBottom();
			bWarpPointer = true;
		}

		if( bWarpPointer )
			m_pWorkingArea->WarpPointer( mousePos.x, mousePos.y );
	}
*/

	// Set current point.
	m_CurrentEditablePoint = a_Event.GetPosition();

	// Check if current editing engine is exists.
	if( m_pCurrEditingEngine )
	{
		// Set cursor.
/*
		if( m_CurCntrlEditState == edit_move_state )
		{
			if( m_pWorkingArea )
			{
				// m_pWorkingArea->ReleaseMouse();
				if( a_Event.ControlDown() )
					setCursor( copy_cursor );
				else
					setCursor( move_cursor );
				// m_pWorkingArea->CaptureMouse();
			}
		}
/*/
		if( (m_CurCntrlEditState == edit_move_state) ||
			(m_CurCntrlEditState == edit_vertex_state) ||
			(m_CurCntrlEditState == edit_edge_state) )
		{
			setCursor( no_cursor );
		}
//*/

		// Process editing.
		m_pCurrEditingEngine->process( m_CurrentEditablePoint, getAccelerator( a_Event ) );
	}
	// In other case check vertex or edge editing state
	else if( (m_CurCntrlEditState == edit_vertex_state) ||
			 (m_CurCntrlEditState == edit_edge_state) )
	{
		// Based on editable vertex or edge type set corresponding cursor.
		if( m_CurCntrlEditState == edit_vertex_state )
		{
			// Check found vertex type and set corresponding cursor.
			if( (m_CurVertexType == top_left_vertex) || (m_CurVertexType == bottom_right_vertex) )
				setCursor( edit_right_to_left_vertex_cursor );
			else if( (m_CurVertexType == top_right_vertex) || (m_CurVertexType == bottom_left_vertex) )
				setCursor( edit_left_to_right_vertex_cursor );
			else if( (m_CurVertexType == line_start_vertex) || (m_CurVertexType == line_end_vertex) )
				setCursor( edit_line_vertex_cursor );
		}
		else if( m_CurCntrlEditState == edit_edge_state )
		{
			// Check found edge type and set corresponding cursor.
			if( (m_CurEdgeType == top_edge) || (m_CurEdgeType == bottom_edge) )
				setCursor( edit_horizontal_edge_cursor );
			else if( (m_CurEdgeType == left_edge) || (m_CurEdgeType == right_edge) )
				setCursor( edit_vertical_edge_cursor );
			else if( m_CurEdgeType == line_edge )
				setCursor( move_cursor );
		}

		// Based on current vertex or edge editing state start editing.
		if( m_CurCntrlEditState == edit_vertex_state )
		{
			// Check distance between start and current points.
			//If distance is small and current editing engine is exists interrupt editing.
			if( (fabs( m_StartEditablePoint.x() - m_CurrentEditablePoint.x() ) > MOUSE_UNUSABLE_DISTANCE) ||
				(fabs( m_StartEditablePoint.y() - m_CurrentEditablePoint.y() ) > MOUSE_UNUSABLE_DISTANCE) )
			{
				// Start vertex editing.
				m_pCurrEditingEngine = m_pEditVertexEngine;
				m_pCurrEditingEngine->setEditingObjects( m_CurEditableObjectsCont );
				m_pCurrEditingEngine->setVertexType( m_CurVertexType );
				m_pCurrEditingEngine->start( m_CurrentEditablePoint, getAccelerator( a_Event ) );
			}
		}
		else if( (m_CurCntrlEditState == edit_edge_state) &&
				 (m_CurEdgeType != line_edge) )
		{
			// Check distance between start and current points.
			//If distance is small and current editing engine is exists interrupt editing.
			if( ((fabs( m_StartEditablePoint.x() - m_CurrentEditablePoint.x() ) > MOUSE_UNUSABLE_DISTANCE) &&
				 ((m_CurEdgeType == left_edge) || (m_CurEdgeType == right_edge))) ||
				((fabs( m_StartEditablePoint.y() - m_CurrentEditablePoint.y() ) > MOUSE_UNUSABLE_DISTANCE) &&
				((m_CurEdgeType == top_edge) || (m_CurEdgeType == bottom_edge))) )
			{
				// Start edge editing.
				m_pCurrEditingEngine = m_pEditEdgeEngine;
				m_pCurrEditingEngine->setEditingObjects( m_CurEditableObjectsCont );
				m_pCurrEditingEngine->setEdgeType( m_CurEdgeType );
				m_pCurrEditingEngine->start( m_CurrentEditablePoint, getAccelerator( a_Event ) );
			}
		}
	}
	// In other case check if some selected object is exists set correct cursor
	else
	{
		setCursor( m_CurrentEditablePoint, getAccelerator( a_Event ) );
	}
}

void
GDTEditingEngine::OnMouseCaptureLost( wxMouseCaptureLostEvent &a_Event )
{
	if( m_pWorkingArea && m_bMouseCapturedChecker )
	{
		if( m_pWorkingArea->GetId() == a_Event.GetId() )
		{
			m_bMouseCapturedChecker = false;
		}
	}
}

// Key functions.
void
GDTEditingEngine::keyPress( wxKeyEvent &a_Event )
{
	// Check if application in create custom mode and snap point should be sets.
	if( m_bCreateCustomMode && m_bSetCustomObjSnapPointChecker && (a_Event.GetKeyCode() == WXK_CONTROL) )
	{
		// Get mouse point and set new snapping point.
		resetCustomObjSnapPoint( m_CustomObjSnapPoint, true );

		return;
	}

	if( a_Event.GetKeyCode() == WXK_ESCAPE )
	{
		// Interrupt editing.
		if( m_pCurrEditingEngine )
			interruptEditing();
		// Clear selection from all objects.
		else
			clearSelection();

		return;
	}

	if( !m_pDataStructure )
		return;

	bool bContinueEditing = false;
	bool bMoving = false;
	GDT_EDIT_DOUBLE editingStep = 1.0;
	GDT_Edit_Point startPoint( 0.0, 0.0 );
	GDT_Edit_Point currentPoint( 0.0, 0.0 );

	if( m_pWorkingArea && !(checkControlsActivity( m_pWorkingArea->FindFocus() )) )
	{
		// Check if current editing engine is exists.
		if( m_pCurrEditingEngine )
		{
			// Set startup point as member start point and current point as member current point.
			startPoint = m_StartEditablePoint;
			currentPoint = m_CurrentEditablePoint;

			bContinueEditing = true;
		}
		// In other case check if some selected object is exists.
		else if( !(m_pDataStructure->getSelected().empty()) )
		{
			if( (a_Event.GetKeyCode() == WXK_UP) ||
				(a_Event.GetKeyCode() == WXK_DOWN) ||
				(a_Event.GetKeyCode() == WXK_LEFT) ||
				(a_Event.GetKeyCode() == WXK_RIGHT) )
			{
				bMoving = true;

				// Start moving.
				m_pCurrEditingEngine = m_pMoveEngine;
				m_pCurrEditingEngine->setEditingObjects( m_pDataStructure->getSelected() );
				m_pCurrEditingEngine->start( m_StartEditablePoint, getAccelerator( a_Event ) );

				m_CurCntrlEditState = edit_move_state;
			}
		}
	}

	// Check if editing or moving should be processed get grid size.
	if( bContinueEditing || bMoving )
	{
		// Get grid size (Alt key state should be processed).
		if( m_pGridEngine && m_pGridEngine->getSnapToGridChecker() && !(a_Event.ShiftDown()) )
			editingStep = m_pGridEngine->getGridSize();
	}

	switch( a_Event.GetKeyCode() )
	{
		// TODO: Change this code.
	case 65:
		if( a_Event.ControlDown() )
			selectAll();

		break;

	case WXK_UP:
		// Check if editing or moving should be processed continue.
		if( bContinueEditing || bMoving )
		{
			// Decrease current point by editing step.
			currentPoint.y() -= editingStep;

			if( (m_CurEdgeType == right_edge) || (m_CurEdgeType == left_edge) )
				bContinueEditing = false;
		}

		break;

	case WXK_DOWN:
		// Check if editing or moving should be processed continue.
		if( bContinueEditing || bMoving )
		{
			// Increase current point by editing step.
			currentPoint.y() += editingStep;

			if( (m_CurEdgeType == right_edge) || (m_CurEdgeType == left_edge) )
				bContinueEditing = false;
		}

		break;

	case WXK_LEFT:
		// Check if editing or moving should be processed continue.
		if( bContinueEditing || bMoving )
		{
			// Decrease current point by editing step.
			currentPoint.x() -= editingStep;

			if( (m_CurEdgeType == top_edge) || (m_CurEdgeType == bottom_edge) )
				bContinueEditing = false;
		}

		break;

	case WXK_RIGHT:
		// Check if editing or moving should be processed continue.
		if( bContinueEditing || bMoving )
		{
			// Increase current point by editing step.
			currentPoint.x() += editingStep;

			if( (m_CurEdgeType == top_edge) || (m_CurEdgeType == bottom_edge) )
				bContinueEditing = false;
		}

		break;

	case WXK_RETURN:
		// Check if editing should be processed continue.
		if( bContinueEditing )
		{
			m_CurrentEditablePoint = currentPoint;

			// Check if current editing engine is exists.
			if( m_pCurrEditingEngine )
			{
				// Finalize editing.
				m_pCurrEditingEngine->end( m_CurrentEditablePoint, getAccelerator( a_Event ) );
			}

			// Set cursor.
			setCursor( m_CurrentEditablePoint, getAccelerator( a_Event ) );

			// Finish editing.
			finishEditing();
		}

		break;

		// Process Ctrl pressing and moving editing state to set corresponding cursor.
	case WXK_CONTROL:
/*
		if( m_CurCntrlEditState == edit_move_state )
		{
			setCursor( copy_cursor );
		}
		else
*/
		if( m_CurCntrlEditState == no_editing_state )
		{
			// Get key accelerator and add control to it.
			GDT_EDIT_SHORT keyAccel = getAccelerator( a_Event );
			keyAccel |= Accel_Control;
			setCursor( m_CurrentEditablePoint, keyAccel );
		}

		// Send message to current editing engine about control key state changing.
		if( m_pCurrEditingEngine )
			m_pCurrEditingEngine->acceleratorIsChanged( Accel_Control );

		break;

		// Highlight objects which have custom state.
	case WXK_SPACE:
		if( !m_bCustomStateControlsHighlighted )
		{
			clearSelection();
			highlightCustomStateControls( true );
		}
		break;

	default:
		a_Event.Skip();
		return;
	}

	// Check if editing should be processed.
	if( bContinueEditing )
	{
		m_CurrentEditablePoint = currentPoint;

		// Process editing if current editing engine is exists.
		if( m_pCurrEditingEngine )
			m_pCurrEditingEngine->process( m_CurrentEditablePoint, getAccelerator( a_Event ) );

		if( m_CurCntrlEditState != edit_move_state )
		{
			// Set mouse position.
			m_pWorkingArea->WarpPointer( g_roundToInt( m_CurrentEditablePoint.x() ),
										 g_roundToInt( m_CurrentEditablePoint.y() ) );
		}

		a_Event.Skip( false );
		return;
	}
	// Check if moving should be processed.
	else if( bMoving && m_pCommandEngine )
	{
		// Process editing.
		m_CurrentEditablePoint = currentPoint;
		m_pCurrEditingEngine->process( m_CurrentEditablePoint, getAccelerator( a_Event ) );

		a_Event.Skip( false );
		return;
	}

	a_Event.Skip();
}

void
GDTEditingEngine::keyRelease( wxKeyEvent &a_Event )
{
	// Check if application in create custom mode and snap point should be sets.
	if( m_bCreateCustomMode && m_bSetCustomObjSnapPointChecker )
		return;

	if( (a_Event.GetKeyCode() == WXK_UP) ||
		(a_Event.GetKeyCode() == WXK_DOWN) ||
		(a_Event.GetKeyCode() == WXK_LEFT) ||
		(a_Event.GetKeyCode() == WXK_RIGHT) )
	{
		// Check if current editing engine is exists and application in moving mode finish editing.
		if( m_pCurrEditingEngine && (m_CurCntrlEditState == edit_move_state) )
		{
			m_pCurrEditingEngine->end( m_CurrentEditablePoint, getAccelerator( a_Event ) );

			// Set cursor.
			setCursor( m_CurrentEditablePoint, getAccelerator( a_Event ) );

			// Finish editing.
			finishEditing();
		}
	}

	switch( a_Event.GetKeyCode() )
	{
		// Process Ctrl release and moving editing state to set corresponding cursor.
	case WXK_CONTROL:
/*
		if( (m_CurCntrlEditState == edit_move_state) )
		{
			setCursor( move_cursor );
		}
		else
*/
		if( m_CurCntrlEditState == no_editing_state )
		{
			// Get key accelerator and remove control from it.
			GDT_EDIT_SHORT keyAccel = getAccelerator( a_Event );
			keyAccel &= !Accel_Control;
			setCursor( m_CurrentEditablePoint, keyAccel );
		}

		// Send message to current editing engine about control key state changing.
		if( m_pCurrEditingEngine )
			m_pCurrEditingEngine->acceleratorIsChanged( Accel_Control, false );

		break;

		// Remove highlighting from objects which have custom state.
	case WXK_SPACE:
		if( m_bCustomStateControlsHighlighted )
		{
			highlightCustomStateControls( false );

			// Update property.
			if( m_pWorkingArea )
				m_pWorkingArea->SetEditableObjectProp();
		}
		break;

	default:
		a_Event.Skip();
		return;
	}

	a_Event.Skip();
}

// Draw function.
void
GDTEditingEngine::draw( wxDC &a_DrawingDC ) const
{
	// Draw all controls.
	if( m_pDataStructure )
	{
		// Combine filled elements to draw them in the last of all.
		GDTEditableDCElemsCont_t filledElemsCont;

		// Get editable DC elems container.
		GDTEditableDCElemsCont_t editableDCElemsCont = m_pDataStructure->getEditableDCElemsStructure();

		// Draw elements.
		GDTEditableDCElemsContConstIter_t itDCElems = editableDCElemsCont.begin();
		GDTEditableDCElemsContConstIter_t endItDCElems = editableDCElemsCont.end();
		for( ; itDCElems != endItDCElems; ++itDCElems )
		{
			if( (*itDCElems)->getFillingChecker() )
				filledElemsCont.push_back( *itDCElems );
			else
				(*itDCElems)->draw( a_DrawingDC );
		}

		// Get editable DC pictures container.
		GDTEditableDCPicturesCont_t editableDCPicturesCont = m_pDataStructure->getEditableDCPicturesStructure();

		// Draw pictures.
		GDTEditableDCPicturesContConstIter_t itDCPicturtes = editableDCPicturesCont.begin();
		GDTEditableDCPicturesContConstIter_t endItDCPicturtes = editableDCPicturesCont.end();
		for( ; itDCPicturtes != endItDCPicturtes; ++itDCPicturtes )
			(*itDCPicturtes)->draw( a_DrawingDC );

		// Draw filled elements.
		itDCElems = filledElemsCont.begin();
		endItDCElems = filledElemsCont.end();
		for( ; itDCElems != endItDCElems; ++itDCElems )
			(*itDCElems)->draw( a_DrawingDC );
		filledElemsCont.clear();

		// Get editable custom controls container.
		GDTEditableCustControlsCont_t editableCustControlsCont = m_pDataStructure->getEditableCustControlsStructure();

		// Draw custom controls.
		GDTEditableCustControlsContConstIter_t itCustControls = editableCustControlsCont.begin();
		GDTEditableCustControlsContConstIter_t endItCustControls = editableCustControlsCont.end();
		for( ; itCustControls != endItCustControls; ++itCustControls )
			(*itCustControls)->draw( a_DrawingDC );

		// Get editable controls container.
		GDTEditableControlsCont_t editableControlsCont = m_pDataStructure->getEditableControlsStructure();

		// Draw controls.
		GDTEditableControlsContConstIter_t itControls = editableControlsCont.begin();
		GDTEditableControlsContConstIter_t endItControls = editableControlsCont.end();
		for( ; itControls != endItControls; ++itControls )
			(*itControls)->draw( a_DrawingDC );

		// Draw selected.
		GDTEditableObjectsCont_t selectedObjectsCont = m_pDataStructure->getSelected();

		// Draw selected.
		GDTEditableObjectsContConstIter_t itSel = selectedObjectsCont.begin();
		GDTEditableObjectsContConstIter_t endItSel = selectedObjectsCont.end();
		for( ; itSel != endItSel; ++itSel )
			(*itSel)->draw( a_DrawingDC, true );
	}

	// Draw editing engine process.
	if( m_pCurrEditingEngine )
		m_pCurrEditingEngine->draw( a_DrawingDC );

	// Draw snap point for created custom object.
	if( m_bCreateCustomMode )
	{
		// Save old pen and brush.
		wxPen oldPen = a_DrawingDC.GetPen();
		wxBrush oldBrush = a_DrawingDC.GetBrush();

		// Draw snap point.
		if( m_bShowSnapPoint )
		{
			// Set drawing pen and brush and draw stationary snapping point.
			a_DrawingDC.SetPen( wxPen( wxColor( 0, 255, 255 ) ) );
			a_DrawingDC.SetBrush( wxBrush( wxColor( 0, 255, 255 ) ) );
			a_DrawingDC.DrawCircle( m_CustomObjStationarySnapPoint, SNAP_POINT_DRAWING_RADIUS );

			// Set drawing pen and brush and draw snapping point.
			a_DrawingDC.SetPen( wxPen( wxColor( 255, 0, 255 ) ) );
			a_DrawingDC.SetBrush( wxBrush( wxColor( 255, 0, 255 ) ) );
			a_DrawingDC.DrawCircle( m_CustomObjSnapPoint, SNAP_POINT_DRAWING_RADIUS );
		}

		// Draw bounding box.
		if( m_bShowBoundaryBox )
		{
			a_DrawingDC.SetPen( wxPen( wxColor( 255, 0, 255 ), 1, wxDOT ) );
			a_DrawingDC.SetBrush( *wxTRANSPARENT_BRUSH );
			a_DrawingDC.DrawRectangle( g_roundToInt( m_CustObjStartCoords.x() ), g_roundToInt( m_CustObjStartCoords.y() ),
									   g_roundToInt( fabs( m_CustObjEndCoords.x() - m_CustObjStartCoords.x() ) + 1 ),
									   g_roundToInt( fabs( m_CustObjEndCoords.y() - m_CustObjStartCoords.y() ) + 1 ) );
		}

		// Restore old pen and brush.
		a_DrawingDC.SetPen( oldPen );
		a_DrawingDC.SetBrush( oldBrush );
	}
}

// Reset all data.
void
GDTEditingEngine::reset()
{
	try
	{
		// Create new engines and structure.
		if( !m_pDataStructure )
			m_pDataStructure = new DataStructure();
		else
			m_pDataStructure->reset();

		if( !m_pUndoRedoEngine )
		{
			m_pUndoRedoEngine = new UndoRedoEngine();
			m_pUndoRedoEngine->setWorkingArea( m_pWorkingArea );
		}
		else
			m_pUndoRedoEngine->reset();

		if( !m_pGridEngine )
			m_pGridEngine = new GridEngine();
		setPasteShiftPoint( GDT_Edit_Point( m_pGridEngine->getGridSize() * PASTE_SHIFT_MULTIPLE_COUNT, 
											m_pGridEngine->getGridSize() * PASTE_SHIFT_MULTIPLE_COUNT ) );

		if( !m_pCommandEngine )
		{
			m_pCommandEngine = new CommandEngine();

			AddControlCommand *pAddControlCmd = new AddControlCommand();
			pAddControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( Add_Control_Command, pAddControlCmd );

			DeleteControlCommand *pDeleteControlCmd = new DeleteControlCommand();
			pDeleteControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( Delete_Control_Command, pDeleteControlCmd );

			MoveControlCommand *pMoveControlCmd = new MoveControlCommand();
			pMoveControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( Move_Control_Command, pMoveControlCmd );

			RenameControlCommand *pRenameControlCmd = new RenameControlCommand();
			pRenameControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( Rename_Control_Command, pRenameControlCmd );

			ChangeControlX1Command *pChangeX1ControlCmd = new ChangeControlX1Command();
			pChangeX1ControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeX1_Control_Command, pChangeX1ControlCmd );

			ChangeControlY1Command *pChangeY1ControlCmd = new ChangeControlY1Command();
			pChangeY1ControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeY1_Control_Command, pChangeY1ControlCmd );

			ChangeControlX2Command *pChangeX2ControlCmd = new ChangeControlX2Command();
			pChangeX2ControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeX2_Control_Command, pChangeX2ControlCmd );

			ChangeControlY2Command *pChangeY2ControlCmd = new ChangeControlY2Command();
			pChangeY2ControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeY2_Control_Command, pChangeY2ControlCmd );

			ChangeControlCoordsCommand *pChangeCoordsControlCmd = new ChangeControlCoordsCommand();
			pChangeCoordsControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeCoords_Control_Command, pChangeCoordsControlCmd );

			ChangeControlWidthCommand *pChangeWidthControlCmd = new ChangeControlWidthCommand();
			pChangeWidthControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeWidth_Control_Command, pChangeWidthControlCmd );

			ChangeControlHeightCommand *pChangeHeightControlCmd = new ChangeControlHeightCommand();
			pChangeHeightControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeHeight_Control_Command, pChangeHeightControlCmd );

			ChangeControlToolTipCommand *pChangeToolTipControlCmd = new ChangeControlToolTipCommand();
			pChangeToolTipControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeToolTip_Control_Command, pChangeToolTipControlCmd );

			ChangeControlCharsCountCommand *pChangeCharsCountControlCmd = new ChangeControlCharsCountCommand();
			pChangeCharsCountControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeCharsCount_Control_Command, pChangeCharsCountControlCmd );

			ChangeControlSimulateEnumsCommand *pChangeSimulateEnumsControlCmd = new ChangeControlSimulateEnumsCommand();
			pChangeSimulateEnumsControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeSimulateEnums_Control_Command, pChangeSimulateEnumsControlCmd );

			ChangeControlCustomStateCommand *pChangeCustomStateControlCmd = new ChangeControlCustomStateCommand();
			pChangeCustomStateControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeCustomState_Control_Command, pChangeCustomStateControlCmd );

			ChangeControlVisibilityCommand *pChangeVisibilityControlCmd = new ChangeControlVisibilityCommand();
			pChangeVisibilityControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeVisibility_Control_Command, pChangeVisibilityControlCmd );

			ChangeControlColorCommand *pChangeColorControlCmd = new ChangeControlColorCommand();
			pChangeColorControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeColor_Control_Command, pChangeColorControlCmd );

			ChangeControlLineStyleCommand *pChangeLineStyleControlCmd = new ChangeControlLineStyleCommand();
			pChangeLineStyleControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeLineStyle_Control_Command, pChangeLineStyleControlCmd );

			ChangeControlLineWidthCommand *pChangeLineWidthControlCmd = new ChangeControlLineWidthCommand();
			pChangeLineWidthControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeLineWidth_Control_Command, pChangeLineWidthControlCmd );

			ChangeControlFillingCheckerCommand *pChangeFillingCheckerControlCmd = new ChangeControlFillingCheckerCommand();
			pChangeFillingCheckerControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeFillingChecker_Control_Command, pChangeFillingCheckerControlCmd );

			ChangeControlTextStringCommand *pChangeTextStringControlCmd = new ChangeControlTextStringCommand();
			pChangeTextStringControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeTextString_Control_Command, pChangeTextStringControlCmd );

			ChangeControlTextFontCommand *pChangeTextFontControlCmd = new ChangeControlTextFontCommand();
			pChangeTextFontControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeTextFont_Control_Command, pChangeTextFontControlCmd );

			ChangeControlTextPointsCommand *pChangeTextPointsControlCmd = new ChangeControlTextPointsCommand();
			pChangeTextPointsControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeTextPoints_Control_Command, pChangeTextPointsControlCmd );

			ChangeControlTagCommand *pChangeTagControlCmd = new ChangeControlTagCommand();
			pChangeTagControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( ChangeTag_Control_Command, pChangeTagControlCmd );

			CopyControlCommand *pCopyControlCmd = new CopyControlCommand();
			pCopyControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( Copy_Control_Command, pCopyControlCmd );

			CutControlCommand *pCutControlCmd = new CutControlCommand();
			pCutControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( Cut_Control_Command, pCutControlCmd );

			PasteControlCommand *pPasteControlCmd = new PasteControlCommand();
			pPasteControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( Paste_Control_Command, pPasteControlCmd );

			LoadControlCommand *pLoadControlCmd = new LoadControlCommand();
			pLoadControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( Load_Control_Command, pLoadControlCmd );

			SaveControlCommand *pSaveControlCmd = new SaveControlCommand();
			pSaveControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( Save_Control_Command, pSaveControlCmd );

			SelectControlCommand *pSelectControlCmd = new SelectControlCommand();
			pSelectControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( Select_Control_Command, pSelectControlCmd );

			DeselectControlCommand *pDeselectControlCmd = new DeselectControlCommand();
			pDeselectControlCmd->setDataStructure( m_pDataStructure );
			m_pCommandEngine->registerCommand( Deselect_Control_Command, pDeselectControlCmd );
		}
		m_pCommandEngine->setUndoRedoEngine( m_pUndoRedoEngine );

		if( !m_pAddControlEngine )
		{
			m_pAddControlEngine = new AddControlEngine();
			m_pAddControlEngine->setWorkingArea( m_pWorkingArea );
			m_pAddControlEngine->setCommandEngine( m_pCommandEngine );
			m_pAddControlEngine->setDataStructure( m_pDataStructure );
			m_pAddControlEngine->setGDTEditingEngine( this );
			m_pAddControlEngine->setGridEngine( m_pGridEngine );
		}

		if( !m_pMoveEngine )
		{
			m_pMoveEngine = new MoveEngine();
			m_pMoveEngine->setWorkingArea( m_pWorkingArea );
			m_pMoveEngine->setCommandEngine( m_pCommandEngine );
			m_pMoveEngine->setDataStructure( m_pDataStructure );
			m_pMoveEngine->setGDTEditingEngine( this );
			m_pMoveEngine->setGridEngine( m_pGridEngine );
		}

		if( !m_pSelectEngine )
		{
			m_pSelectEngine = new SelectEngine();
			m_pSelectEngine->setWorkingArea( m_pWorkingArea );
			m_pSelectEngine->setCommandEngine( m_pCommandEngine );
			m_pSelectEngine->setGDTEditingEngine( this );
			m_pSelectEngine->setGridEngine( m_pGridEngine );
		}

		if( !m_pEditVertexEngine )
		{
			m_pEditVertexEngine = new EditVertexEngine();
			m_pEditVertexEngine->setWorkingArea( m_pWorkingArea );
			m_pEditVertexEngine->setCommandEngine( m_pCommandEngine );
			m_pEditVertexEngine->setDataStructure( m_pDataStructure );
			m_pEditVertexEngine->setGDTEditingEngine( this );
			m_pEditVertexEngine->setGridEngine( m_pGridEngine );
		}

		if( !m_pEditEdgeEngine )
		{
			m_pEditEdgeEngine = new EditEdgeEngine();
			m_pEditEdgeEngine->setWorkingArea( m_pWorkingArea );
			m_pEditEdgeEngine->setCommandEngine( m_pCommandEngine );
			m_pEditEdgeEngine->setDataStructure( m_pDataStructure );
			m_pEditEdgeEngine->setGDTEditingEngine( this );
			m_pEditEdgeEngine->setGridEngine( m_pGridEngine );
		}
	}
	catch( std::bad_alloc const& )
	{
	}
}

// Menu, Tool bar, Properties actions.
void
GDTEditingEngine::newArea()
{
	// Reset all data in engine.
	reset();

	// Update view.
	if( m_pWorkingArea )
		m_pWorkingArea->Refresh();
}

void
GDTEditingEngine::load( const std::string &a_strFilePath )
{
	// Call new in first.
	newArea();

	// Create action data.
	ActionDataLoadSave actionData;
	actionData.setWorkingArea( m_pWorkingArea );
	actionData.setFilePath( a_strFilePath );
	actionData.setEditingEngine( this );

	try
	{
		// Run command.
		if( m_pCommandEngine )
			m_pCommandEngine->runCommand( Load_Control_Command, &actionData );
	}
	catch( ErrorProcessor er )
	{
	}
}

void
GDTEditingEngine::save( const std::string &a_strFilePath )
{
	// Create action data.
	ActionDataLoadSave actionData;
	actionData.setFilePath( a_strFilePath );

	try
	{
		// Run command.
		if( m_pCommandEngine )
			m_pCommandEngine->runCommand( Save_Control_Command, &actionData );
	}
	catch( ErrorProcessor er )
	{
	}
}

void
GDTEditingEngine::copy()
{
	// Create action data.
	ActionDataCopyCutPaste actionData;
	actionData.setClipboard( getClipboard() );
	actionData.setCopyCutShiftPoint( getCopyCutShiftPoint() );

	try
	{
		// Run command.
		if( m_pCommandEngine )
		{
			m_pCommandEngine->runCommand( Copy_Control_Command, &actionData );

			// Set data in clipboard.
			setClipboard( actionData.getClipboard() );
		}
	}
	catch( ErrorProcessor er )
	{
	}
}

void
GDTEditingEngine::cut()
{
	if( !m_pDataStructure )
		return;

	// Check if no any selected object return from function.
	if( m_pDataStructure->getSelected().empty() )
		return;

	// Create action data.
	ActionDataCopyCutPaste actionData;
	actionData.setClipboard( getClipboard() );
	actionData.setDataStructure( m_pDataStructure );
	actionData.setWorkingArea( m_pWorkingArea );
	actionData.setCopyCutShiftPoint( getCopyCutShiftPoint() );

	try
	{
		// Run command.
		if( m_pCommandEngine )
		{
			m_pCommandEngine->runCommand( Cut_Control_Command, &actionData );

			// Set data in clipboard.
			setClipboard( actionData.getClipboard() );
		}
	}
	catch( ErrorProcessor er )
	{
	}
}

void
GDTEditingEngine::paste()
{
	// Check if no any selected object return from function.
	if( getClipboard().empty() )
		return;

	// Create action data.
	ActionDataCopyCutPaste actionData;
	actionData.setClipboard( getClipboard() );
	actionData.setDataStructure( m_pDataStructure );
	actionData.setWorkingArea( m_pWorkingArea );
	actionData.setCopyCutShiftPoint( getCopyCutShiftPoint() );
	if( m_bCreateCustomMode )
		actionData.setPasteShiftPoint( getCopyCutShiftPoint() );
	else
		actionData.setPasteShiftPoint( getPasteShiftPoint() );
	actionData.setCommandEngine( m_pCommandEngine );
	actionData.setEditingEngine( this );

	try
	{
		// Run command.
		if( m_pCommandEngine )
			m_pCommandEngine->runCommand( Paste_Control_Command, &actionData );
	}
	catch( ErrorProcessor er )
	{
	}
}

void
GDTEditingEngine::remove()
{
	if( !m_pDataStructure || !m_pCommandEngine )
		return;

	// Check if no any selected object return from function.
	if( m_pDataStructure->getSelected().empty() )
		return;

	// Create action data and set data in it.
	ActionData actionData;
	actionData.setEditableObjectsContainer( m_pDataStructure->getSelected() );
	actionData.setDataStructure( m_pDataStructure );
	actionData.setWorkingArea( m_pWorkingArea );

	try
	{
		// Call delete command.
		if( m_pCommandEngine )
			m_pCommandEngine->runCommand( Delete_Control_Command, &actionData );
	}
	catch( ErrorProcessor er )
	{
	}
}

void
GDTEditingEngine::undo()
{
	if( m_pUndoRedoEngine )
		m_pUndoRedoEngine->undo();
}

void
GDTEditingEngine::redo()
{
	if( m_pUndoRedoEngine )
		m_pUndoRedoEngine->redo();
}

void
GDTEditingEngine::selectAll()
{
	if( !m_pDataStructure || !m_pCommandEngine )
		return;

	// Combine all editable objects.
	GDTEditableObjectsCont_t allObjectsCont = m_pDataStructure->getAllObjects();

	ActionDataSelect actionDataSel;
	actionDataSel.setByCoordsSelectionChecker( false );
	actionDataSel.setWorkingArea( m_pWorkingArea );
	actionDataSel.setEditableObjectsContainer( allObjectsCont );
	try
	{
		m_pCommandEngine->runCommand( Select_Control_Command, &actionDataSel );
	}
	catch( ErrorProcessor er )
	{
	}
	allObjectsCont.clear();
}

void
GDTEditingEngine::clearSelection()
{
	if( !m_pCommandEngine )
		return;

	// Deselect all objects.
	ActionData actionData;
	actionData.setWorkingArea( m_pWorkingArea );
	try
	{
		m_pCommandEngine->runCommand( Deselect_Control_Command, &actionData );
	}
	catch( ErrorProcessor er )
	{
	}
}

// For grid size.
void
GDTEditingEngine::setGridSize( GDT_EDIT_DOUBLE a_GridSize )
{
	if( m_pGridEngine )
	{
		m_pGridEngine->setGridSize( a_GridSize );
		setPasteShiftPoint( GDT_Edit_Point( m_pGridEngine->getGridSize() * PASTE_SHIFT_MULTIPLE_COUNT, 
											m_pGridEngine->getGridSize() * PASTE_SHIFT_MULTIPLE_COUNT ) );
	}
}

GDT_EDIT_DOUBLE
GDTEditingEngine::getGridSize() const
{
	if( m_pGridEngine )
		return m_pGridEngine->getGridSize();

	return 0.0;
}

// For snap to grid checker.
void
GDTEditingEngine::setSnapToGridChecker( bool a_bSnapToGridChecker )
{
	if( m_pGridEngine )
		m_pGridEngine->setSnapToGridChecker( a_bSnapToGridChecker );
}

bool
GDTEditingEngine::getSnapToGridChecker() const
{
	if( m_pGridEngine )
		return m_pGridEngine->getSnapToGridChecker();

	return false;
}

// Set current editing control representation data.
void
GDTEditingEngine::setRepresentationData( GDTEditableControlRepresentation *a_pCntrlRep )
{
	m_pCurrCntrlRep = a_pCntrlRep;
}

// Check if some control object has focus.
bool
GDTEditingEngine::checkControlsActivity( const wxWindow *a_pCheckWindow )
{
	// Get editable controls container.
	GDTEditableControlsCont_t editableControlsCont = m_pDataStructure->getEditableControlsStructure();

	// Check controls objects.
	GDTEditableControlsContConstIter_t itControls = editableControlsCont.begin();
	GDTEditableControlsContConstIter_t endItControls = editableControlsCont.end();
	for( ; itControls != endItControls; ++itControls )
	{
		if( a_pCheckWindow == (*itControls)->getObject() )
			return true;
	}

	return false;
}

// Get selected objects count.
unsigned int
GDTEditingEngine::getSelectedCount()
{
	if( m_pDataStructure )
		return (unsigned int)(m_pDataStructure->getSelected().size());

	return 0;
}

// Set intersected selection checker.
void
GDTEditingEngine::setSelectIntersectedChecker( bool a_bSelectIntersected )
{
	m_bSelectIntersected = a_bSelectIntersected;
	if( m_pSelectEngine )
		m_pSelectEngine->setSelectIntersectedChecker( m_bSelectIntersected );
}

// Get intersected selection checker.
bool
GDTEditingEngine::getSelectIntersectedChecker() const
{
	return m_bSelectIntersected;
}

// Sets clipboard.
void
GDTEditingEngine::setClipboard( const std::string &a_strClipboard )
{
	m_strClipboard = a_strClipboard;

	// Enable paste if clipboard data is not empty.
	if( m_pWorkingArea )
		m_pWorkingArea->EnablePaste( !(m_strClipboard.empty()) );
}

// Returns clipboard.
const std::string&
GDTEditingEngine::getClipboard() const
{
	return m_strClipboard;
}

const GDT_Edit_Point&
GDTEditingEngine::getCopyCutShiftPoint() const
{
	return m_CopyCutShiftPoint;
}

void
GDTEditingEngine::setPasteShiftPoint( const GDT_Edit_Point &a_ShiftPoint )
{
	m_PasteShiftPoint = a_ShiftPoint;
}

const GDT_Edit_Point&
GDTEditingEngine::getPasteShiftPoint() const
{
	return m_PasteShiftPoint;
}

// For color.
void
GDTEditingEngine::setColorIndex( Color_Index a_ColorInrex )
{
	m_ColorInrex = a_ColorInrex;
}

Color_Index
GDTEditingEngine::getColorIndex() const
{
	return m_ColorInrex;
}

// For line style.
void
GDTEditingEngine::setLineStyle( Line_Style a_LineStyle )
{
	m_LineStyle = a_LineStyle;
}

Line_Style
GDTEditingEngine::getLineStyle() const
{
	return m_LineStyle;
}

// For line width.
void
GDTEditingEngine::setLineWidth( unsigned int a_uiLineWidth )
{
	m_uiLineWidth = a_uiLineWidth;
}

unsigned int
GDTEditingEngine::getLineWidth() const
{
	return m_uiLineWidth;
}

// For filling checker.
void
GDTEditingEngine::setFillingChecker( bool a_bFill )
{
	m_bFill = a_bFill;
}

bool
GDTEditingEngine::getFillingChecker() const
{
	return m_bFill;
}

// For text font.
void
GDTEditingEngine::setTextFontFamily( Font_Family a_TextFontFam )
{
	m_TextFontFam = a_TextFontFam;
}

Font_Family
GDTEditingEngine::getTextFontFamily() const
{
	return m_TextFontFam;
}

// For font points.
void
GDTEditingEngine::setTextFontPoints( unsigned int a_uiTextFontPoints )
{
	m_uiTextFontPoints = a_uiTextFontPoints;
}

unsigned int
GDTEditingEngine::getTextFontPoints() const
{
	return m_uiTextFontPoints;
}

// Get undo redo state.
UndoRedoEngine::Undo_Redo_Stack_State
GDTEditingEngine::getUndoRedoStackState() const
{
	if( m_pUndoRedoEngine )
		return m_pUndoRedoEngine->getStackState();

	return UndoRedoEngine::empty_undo_redo_stack;
}

// Get editable objects container which contain controls.
void
GDTEditingEngine::getEditableControls( GDTEditableControlsCont_t &a_EditableControls )
{
	if( m_pDataStructure )
		a_EditableControls = m_pDataStructure->getEditableControlsStructure();
}

// Get all objects clipping rectangle.
wxRect
GDTEditingEngine::getAllObjectsClippingRect() const
{
	wxRect retRect( 0, 0, 0, 0 );
	if( m_pDataStructure )
		retRect = getObjectsClippingRect( m_pDataStructure->getAllObjects() );

	return retRect;
}

// Update all objects which has custom controls.
void
GDTEditingEngine::updateAllControlObjects()
{
	if( m_pDataStructure )
	{
		// Get all objects which have controls.
		GDTEditableControlsCont_t editableControlsCont = m_pDataStructure->getEditableControlsStructure();
		GDTEditableControlsContIter_t it = editableControlsCont.begin();
		GDTEditableControlsContIter_t endIt = editableControlsCont.end();
		for( ; it != endIt; ++it )
		{
			if( !(*it) )
				continue;

			// update object.
			if( (*it)->getObjectChecker() )
				(*it)->updateObject();
		}
	}
}

// Set in or out create custom controls or components mode.
void
GDTEditingEngine::setInCreateCustomMode( bool a_bCreateCustomMode )
{
	if( !m_pDataStructure || !m_pUndoRedoEngine || !m_pWorkingArea )
		return;

	if( m_bCreateCustomMode == a_bCreateCustomMode )
		return;

	m_bCreateCustomMode = a_bCreateCustomMode;

	// Clear selection.
	clearSelection();

	if( m_bCreateCustomMode )
	{
		// Save current GDT data.
		saveDataOfDataStructureAndUndoRedoStack();

		// Set in new mode.
		m_pDataStructure->clearStructures( false );

		// Reset undo redo engine.
		m_pUndoRedoEngine->reset( false );

		// Delete all data from global property.
		m_pWorkingArea->DeleteAllDataFromGlobalProp();

		// Restore custom object data if it is exists.
		restoreCustomObjectData();

		m_bShowSnapPoint = false;

		m_bShowBoundaryBox = false;

		// Set cursor.
		setCursor( default_cursor );
	}
	else
	{
		// Save custom object data.
		saveCustomObjectData();

		// Set in new mode.
		m_pDataStructure->clearStructures( false );

		// Reset undo redo engine.
		m_pUndoRedoEngine->reset( false );

		// Delete all data from global property.
		m_pWorkingArea->DeleteAllDataFromGlobalProp();

		// Restore saved GDT data.
		restoreDataOfDataStructureAndUndoRedoStack();
	}

	// Add data to global properties.
	m_pWorkingArea->SetEditableObjectsGlobalProp( m_pDataStructure->getAllObjects() );

	// Clear selection.
	clearSelection();

	// Change undo redo menu items and tool bar tools enabling.
	m_pUndoRedoEngine->updateGUI();

	// Unset control editing.
	unsetEditModeFromControl();
}

// Get create custom controls or components mode state.
bool
GDTEditingEngine::getInCreateCustomMode() const
{
	return m_bCreateCustomMode;
}

// For current custom state of created object.
void
GDTEditingEngine::newAreaForCreateCustomMode()
{
	// Set cursor.
	setCursor( default_cursor );

	// Set in new mode.
	m_pDataStructure->clearStructures( false );

	// Reset undo redo engine.
	m_pUndoRedoEngine->reset( false );

	// Delete all data from global property.
	m_pWorkingArea->DeleteAllDataFromGlobalProp();

	m_iCurrCustomState = -1;

	// Clear selection from all objects.
	clearSelection();

	// Destroy all custom object data.
	destroyCustomObjectData();

	// Destroy data from data structure and undo redo engine.
	reset();

	try
	{
		// Create one custom state data.
		CustomDataRepresentation *pCustomDataRep = new CustomDataRepresentation;

		// Initialize data of current custom state object.
		pCustomDataRep->m_iCustomState = 0;
		pCustomDataRep->m_iSavedUndoRedoCurrentIndex = -1;
		pCustomDataRep->m_SavedUndoRedoStackState = UndoRedoEngine::empty_undo_redo_stack;

		// Add current custom state data to container.
		m_CustObjDataCont.push_back( pCustomDataRep );

		m_CustObjStartCoords = GDT_Edit_Point( -1.0, -1.0 );
		m_CustObjEndCoords = GDT_Edit_Point( -1.0, -1.0 );

		m_iCurrCustomState = 0;

// 		m_bSnapPointChecker = false;
//		m_bShowBoundaryBox = false;
	}
	catch( std::bad_alloc const& )
	{
	}

	// Update view.
	if( m_pWorkingArea )
	{
		// Reset custom states control.
		m_pWorkingArea->SetCustomStatesCount( (int)(m_CustObjDataCont.size()) );
		m_pWorkingArea->SetCurrentCustomState( m_iCurrCustomState );

		// Delete all data from global property.
		m_pWorkingArea->DeleteAllDataFromGlobalProp();

		m_pWorkingArea->Refresh();

		// Uncheck bounding box show items.
//		m_pWorkingArea->UncheckBoundingBoxShowItems();
	}

	// Reset snap point and corresponding checker.
	m_bSnapPointSets = false;
	m_bShowSnapPoint = false;
	m_bSetCustomObjSnapPointChecker = false;
	m_CustomObjSnapPoint = GDT_Edit_Point( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD );
	m_CustomObjStationarySnapPoint = GDT_Edit_Point( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD );

	// Reset show boundary box.
	m_bShowBoundaryBox = false;
}

bool
GDTEditingEngine::isCustomObjectReadyToSave()
{
	return !(isUndoRedoStackEmptyForCustom());
}

void
GDTEditingEngine::saveForCreateCustomMode( std::string a_strCustObjName, bool a_bLocation )
{
	// Check permission and throw error message if application hasn't ability to change global library.
	if( a_bLocation && m_pControlRepresentationManager )
	{
		if( !g_isFileWritable( g_wxStr2stdStr( m_pControlRepresentationManager->getLibraryPath( true ) ) ) )
			throw ErrorProcessor( Err_Permission_For_Global_Library );
	}

	// Set from data string to created object custom state.
	if( !m_pDataStructure || !m_pUndoRedoEngine || !m_pWorkingArea )
		return;

	// Save objects from data structure and undo redo stack in current custom state data.
	saveCustomObjectDataForGivenCustomDataRep( getCustomDataByState( m_iCurrCustomState ) );

	// Based on custom state counts create corresponding custom object.
	std::string strCustObjData;

	calculateCustomObjectCoords();

	Control_Family_Type famType = no_fam_type;

	if( m_CustObjDataCont.size() == 1 )
	{
		strCustObjData = createDCPictureStringData( a_strCustObjName );
		famType = dc_picture_fam_type;
	}
	else if( m_CustObjDataCont.size() > 1 )
	{
		strCustObjData = createCustomControlStringData( a_strCustObjName );
		famType = cust_control_fam_type;
	}
	else
		return;

	// Save new data in library.
	if( m_pControlRepresentationManager )
		m_pControlRepresentationManager->saveDataInCustomControlsLibrary( strCustObjData,
																		  a_strCustObjName,
																		  a_bLocation,
																		  famType );
}

void
GDTEditingEngine::setCurrentCustomState( int a_iCurrCustomState )
{
	if( (m_iCurrCustomState == a_iCurrCustomState) ||
		(a_iCurrCustomState < 0) ||
		(a_iCurrCustomState >= (int)(m_CustObjDataCont.size())) )
	{
		return;
	}

	if( !m_pDataStructure || !m_pUndoRedoEngine || !m_pWorkingArea )
		return;

	// Save objects from data structure and undo redo stack in current custom state data.
	saveCustomObjectDataForGivenCustomDataRep( getCustomDataByState( m_iCurrCustomState ) );

	m_iCurrCustomState = a_iCurrCustomState;

	// Set in new mode.
	m_pDataStructure->clearStructures( false );

	// Reset undo redo engine.
	m_pUndoRedoEngine->reset( false );

	// Delete all data from global property.
	m_pWorkingArea->DeleteAllDataFromGlobalProp();

	// Set current custom state data in data structure and undo redo engine.
	restoreCustomObjectDataForGivenCustomDataRep( getCustomDataByState( m_iCurrCustomState ) );

	// Add data to global properties.
	m_pWorkingArea->SetEditableObjectsGlobalProp( m_pDataStructure->getAllObjects() );

	// Update working area.
	m_pWorkingArea->Refresh();

	// Change undo redo menu items and tool bar tools enabling.
	m_pUndoRedoEngine->updateGUI();

	// Clear selection.
	clearSelection();
}

int
GDTEditingEngine::getCurrentCustomState() const
{
	return m_iCurrCustomState;
}

int
GDTEditingEngine::getCustomStatesCount() const
{
	// Return count of custom states from container.
	return (int)(m_CustObjDataCont.size());
}

void
GDTEditingEngine::customStateInserted()
{
	// Change custom states from current.
	changeCustomStatesAfterGiven( m_iCurrCustomState );

	// Add new custom state data in container.
	try
	{
		// Create one custom state data.
		CustomDataRepresentation *pCustomDataRep = new CustomDataRepresentation;

		// Initialize data of current custom state object.
		pCustomDataRep->m_iCustomState = m_iCurrCustomState;
		pCustomDataRep->m_iSavedUndoRedoCurrentIndex = -1;
		pCustomDataRep->m_SavedUndoRedoStackState = UndoRedoEngine::empty_undo_redo_stack;

		// Add current custom state data to container.
		m_CustObjDataCont.push_back( pCustomDataRep );
	}
	catch( std::bad_alloc const& )
	{
	}

	// Increment current custom state.
	++m_iCurrCustomState;

	// Change GUI.
	if( m_pWorkingArea )
	{
		m_pWorkingArea->SetCustomStatesCount( (int)(m_CustObjDataCont.size()) );
		m_pWorkingArea->SetCurrentCustomState( m_iCurrCustomState );
	}
}

void
GDTEditingEngine::customStateAdded()
{
	// Add new custom state data in container.
	try
	{
		// Create one custom state data.
		CustomDataRepresentation *pCustomDataRep = new CustomDataRepresentation;

		// Initialize data of current custom state object.
		pCustomDataRep->m_iCustomState = (int)(m_CustObjDataCont.size());
		pCustomDataRep->m_iSavedUndoRedoCurrentIndex = -1;
		pCustomDataRep->m_SavedUndoRedoStackState = UndoRedoEngine::empty_undo_redo_stack;

		// Add current custom state data to container.
		m_CustObjDataCont.push_back( pCustomDataRep );
	}
	catch( std::bad_alloc const& )
	{
	}

	// Change GUI.
	if( m_pWorkingArea )
	{
		m_pWorkingArea->SetCustomStatesCount( (int)(m_CustObjDataCont.size()) );
		m_pWorkingArea->SetCurrentCustomState( m_iCurrCustomState );
	}
}

void
GDTEditingEngine::customStateDeleted()
{
	if( !m_pDataStructure || !m_pUndoRedoEngine || !m_pWorkingArea )
		return;

	// Delete current custom state data and remove it from container.
	CustomDataRepresentation *pCurrCustDataRep = getCustomDataByState( m_iCurrCustomState );
	if( !pCurrCustDataRep )
		return;

	destroyDataForGivenCustomDataRep( pCurrCustDataRep );

	CustomDataRepresContIter_t it = std::find( m_CustObjDataCont.begin(),
											   m_CustObjDataCont.end(),
											   pCurrCustDataRep );
	if( it == m_CustObjDataCont.end() )
		return;

	m_CustObjDataCont.erase( it );
	delete pCurrCustDataRep;

	// Set in new mode.
	m_pDataStructure->clearStructures( false );

	// Reset undo redo engine.
	m_pUndoRedoEngine->reset( false );

	// Delete all data from global property.
	m_pWorkingArea->DeleteAllDataFromGlobalProp();

	// Change custom states from current.
	changeCustomStatesAfterGiven( m_iCurrCustomState, false );

	// Check current custom state.
	if( m_iCurrCustomState == m_CustObjDataCont.size() )
		m_iCurrCustomState = 0;

	// Set current custom state data in data structure and undo redo engine.
	restoreCustomObjectDataForGivenCustomDataRep( getCustomDataByState( m_iCurrCustomState ) );

	// Recalculate boundary box of created custom control.
	calculateCustomObjectCoords();

	// Add data to global properties.
	m_pWorkingArea->SetEditableObjectsGlobalProp( m_pDataStructure->getAllObjects() );

	// Clear selection from all objects.
	clearSelection();

	// Change GUI.
	m_pWorkingArea->SetCustomStatesCount( (int)(m_CustObjDataCont.size()) );
	m_pWorkingArea->SetCurrentCustomState( m_iCurrCustomState );

	m_pWorkingArea->Refresh();

	// Change undo redo menu items and tool bar tools enabling.
	m_pUndoRedoEngine->updateGUI();
}

void
GDTEditingEngine::setSnapPoint( bool a_bSetSnapPoint )
{
	// Set snap point.
	m_bShowSnapPoint = a_bSetSnapPoint;
	m_bSetCustomObjSnapPointChecker = a_bSetSnapPoint;

	// Set cursor.
	a_bSetSnapPoint ? setCursor( no_cursor ) : setCursor( default_cursor );

	if( a_bSetSnapPoint/* && (m_CustomObjStationarySnapPoint == GDT_Edit_Point( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD ))*/ )
		calculateCustomObjectCoords();

	wxRect updateRect = getCustomObjSnapPointBoundingRect( m_CustomObjSnapPoint, SNAP_POINT_DRAWING_RADIUS + 1 );

	// Reset custom object snap point.
	m_CustomObjSnapPoint = GDT_Edit_Point( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD );

	// Update view.
	if( m_pWorkingArea )
	{
		updateRect.Union( getCustomObjSnapPointBoundingRect( m_CustomObjStationarySnapPoint, SNAP_POINT_DRAWING_RADIUS + 1 ) );

		m_pWorkingArea->RefreshRect( updateRect );
	}
}

void
GDTEditingEngine::destroyCustomObjectData()
{
	CustomDataRepresContIter_t it = m_CustObjDataCont.begin();
	CustomDataRepresContIter_t endIt = m_CustObjDataCont.end();
	for( ; it != endIt; ++it )
	{
		// Destroy controls container.
		std::for_each( (*it)->m_AllSavedObjects.begin(),
					   (*it)->m_AllSavedObjects.end(),
					   DataStructure::destroyContMember );

		// Destroy removed controls container.
		std::for_each( (*it)->m_AllSavedRemovedObjects.begin(),
					   (*it)->m_AllSavedRemovedObjects.end(),
					   DataStructure::destroyContMember );

		// Destroy undoable controls container.
		std::for_each( (*it)->m_SavedUndoableCommandsCont.begin(),
					   (*it)->m_SavedUndoableCommandsCont.end(),
					   UndoRedoEngine::destroyUndoable );

		(*it)->m_AllSavedObjects.clear();
		(*it)->m_AllSavedRemovedObjects.clear();
		(*it)->m_SavedUndoableCommandsCont.clear();

		// Destroy current data.
		delete *it;
	}

	m_CustObjDataCont.clear();

	m_iCurrCustomState = -1;
}

void
GDTEditingEngine::incrementCustomStates( int a_iCount )
{
	for( int i = 0; i < a_iCount; i++ )
		customStateAdded();
}

GDTEditingEngine::CustomDataRepresentation*
GDTEditingEngine::getCustomStateRepByState( int a_iCustomState )
{
	if( (a_iCustomState >= 0) && (a_iCustomState < (int)(m_CustObjDataCont.size())) )
	{
		CustomDataRepresContIter_t it = m_CustObjDataCont.begin();
		std::advance( it, a_iCustomState );
		return *it;
	}

	return GDT_NULL;
}

void
GDTEditingEngine::reloadCustomObjectsRepresentations()
{
	if( !m_pControlRepresentationManager )
		return;

	m_pControlRepresentationManager->reloadDataFromLibraryFile();
}

void
GDTEditingEngine::showBoundaryBoxCustomState( bool a_bShow )
{
	m_bShowBoundaryBox = a_bShow;

	if( m_bShowBoundaryBox )
		resetBoundaryBoxForCreatedCustomObject();
	else if( m_pWorkingArea )
		m_pWorkingArea->Refresh();
}

// Function to check if created custom object name is exists.
bool
GDTEditingEngine::isCustomObjectNameCorrect( const std::string &a_strCustObjName, std::string &a_strErrorMessage ) const
{
	if( !m_pControlRepresentationManager )
		return false;

	// Check name.
	if( a_strCustObjName.empty() )
	{
		a_strErrorMessage = "Incorrect custom object name: Name is mepty.";

		return false;
	}

	if( a_strCustObjName.find( ' ' ) != std::string::npos )
	{
		a_strErrorMessage = "Incorrect custom object name: It cannot contains separators.";

		return false;
	}

	return true;
}


// Function to check if created custom object name is exists.
bool
GDTEditingEngine::isCustomObjectNameExists( const std::string &a_strCustObjName ) const
{
	// Check if given name already exists in representations.
	GDTControlRepresentationManager::RepresentationsCont_t objectsRepCont;

	// Check if name already exists.
	if( getCustomStatesCount() == 1 )
	{
		// Check name in DC pictures.
		objectsRepCont = m_pControlRepresentationManager->getDCPicturesRepDataCont();
	}
	else if( getCustomStatesCount() > 1 )
	{
		// Check name in custom controls.
		objectsRepCont = m_pControlRepresentationManager->getCustControlsRepDataCont();
	}

	// Check name.
	GDTControlRepresentationManager::RepresentationsContConstIter_t it = objectsRepCont.begin();
	GDTControlRepresentationManager::RepresentationsContConstIter_t endIt = objectsRepCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		if( (*it)->getName() == a_strCustObjName )
			return true;
	}

	return false;
}

// Function to check if undo redo stack is empty in undo redo engine or in some data of custom object.
// For save.
bool
GDTEditingEngine::isUndoRedoStackEmptyForCustom() const
{
	// Check undo redo state for data structure.
	if( getUndoRedoStackState() != UndoRedoEngine::empty_undo_redo_stack )
		return false;

	// Check undo redo stack in created custom object data.
	CustomDataRepresContConstIter_t it = m_CustObjDataCont.begin();
	CustomDataRepresContConstIter_t endIt = m_CustObjDataCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		if( (*it)->m_SavedUndoRedoStackState != UndoRedoEngine::empty_undo_redo_stack )
			return false;
	}

	return true;
}

// Remove data from custom controls library.
void
GDTEditingEngine::removeDataFromCustomControlsLibrary( const std::string &a_strName,
													   Control_Family_Type a_FamType,
													   Library_Location_Checker a_LibraryLocation,
													   bool &a_bGlobalRestored )
{
	if( m_pControlRepresentationManager )
		m_pControlRepresentationManager->removeDataFromCustomControlsLibrary( a_strName, a_FamType, a_LibraryLocation, a_bGlobalRestored );
}

// Reset and redraw boundary box for created custom object.
void
GDTEditingEngine::resetBoundaryBoxForCreatedCustomObject()
{
	if( m_pWorkingArea && (m_bShowBoundaryBox || m_bShowSnapPoint) )
	{
		// Recalculate boundary box of created custom control.
		calculateCustomObjectCoords();

		// Update working area.
		m_pWorkingArea->Refresh();
	}
}

// Get global library file path.
std::string
GDTEditingEngine::getGlobalLibraryFilePath()
{
	std::string strFilePath = "";
	if( m_pControlRepresentationManager )
		strFilePath = g_wxStr2stdStr( m_pControlRepresentationManager->getLibraryPath( true ) );

	return strFilePath;
}

// Unset edit mode from control.
void
GDTEditingEngine::unsetEditModeFromControl()
{
	if( !m_pEditedControl || !m_pWorkingArea )
		return;

	// Lock mouse and keyboard events and restore activate control.
	if( m_pEditedControl->isControlInEditMode() )
	{
		m_pEditedControl->setControlEditMode( false );
		m_pWorkingArea->LockEvents();
	}

	m_pEditedControl = GDT_NULL;
}

// Returns current editable control.
GDTEditableControl*
GDTEditingEngine::getCurrentEditableControl()
{
	return m_pEditedControl;
}

// Create cursors.
void
GDTEditingEngine::createCursors()
{
	try
	{
		wxCursor *pCursor = GDT_NULL;
		wxImage *pImg = GDT_NULL;

		int iCursorHotSpot = 10;

		// Create empty cursor.
		pImg = new wxImage( no_cursor_xpm );

		pImg->SetMaskColour( 0, 0, 255 );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_X, 0 );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_Y, 0 );

		pCursor = new wxCursor( *pImg );
		m_CursorsCont.insert( std::make_pair( no_cursor, pCursor ) );

		delete pImg;

		// Create default cursor.
		pImg = new wxImage( default_cursor_xpm );

		pImg->SetMaskColour( 0, 0, 255 );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_X, 0 );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_Y, 0 );

		pCursor = new wxCursor( *pImg );
		m_CursorsCont.insert( std::make_pair( default_cursor, pCursor ) );

		delete pImg;

		// Create move cursor.
		pImg = new wxImage( move_cursor_xpm );

		pImg->SetMaskColour( 0, 0, 255 );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_X, iCursorHotSpot );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_Y, iCursorHotSpot );

		pCursor = new wxCursor( *pImg );
		m_CursorsCont.insert( std::make_pair( move_cursor, pCursor ) );

		delete pImg;

		// Create copy cursor.
		pImg = new wxImage( copy_cursor_xpm );

		pImg->SetMaskColour( 0, 0, 255 );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_X, iCursorHotSpot );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_Y, iCursorHotSpot );

		pCursor = new wxCursor( *pImg );
		m_CursorsCont.insert( std::make_pair( copy_cursor, pCursor ) );

		delete pImg;

		// Create horizontal edge cursor.
		pImg = new wxImage( horizontal_cursor_xpm );

		pImg->SetMaskColour( 0, 0, 255 );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_X, iCursorHotSpot );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_Y, iCursorHotSpot );

		pCursor = new wxCursor( *pImg );
		m_CursorsCont.insert( std::make_pair( edit_horizontal_edge_cursor, pCursor ) );

		delete pImg;

		// Create vertical edge cursor.
		pImg = new wxImage( vertical_cursor_xpm );

		pImg->SetMaskColour( 0, 0, 255 );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_X, iCursorHotSpot );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_Y, iCursorHotSpot );

		pCursor = new wxCursor( *pImg );
		m_CursorsCont.insert( std::make_pair( edit_vertical_edge_cursor, pCursor ) );

		delete pImg;

		// Create left to right vertex cursor.
		pImg = new wxImage( left_to_right_cursor_xpm );

		pImg->SetMaskColour( 0, 0, 255 );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_X, iCursorHotSpot );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_Y, iCursorHotSpot );

		pCursor = new wxCursor( *pImg );
		m_CursorsCont.insert( std::make_pair( edit_left_to_right_vertex_cursor, pCursor ) );

		delete pImg;

		// Create right to left vertex cursor.
		pImg = new wxImage( right_to_left_cursor_xpm );

		pImg->SetMaskColour( 0, 0, 255 );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_X, iCursorHotSpot );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_Y, iCursorHotSpot );

		pCursor = new wxCursor( *pImg );
		m_CursorsCont.insert( std::make_pair( edit_right_to_left_vertex_cursor, pCursor ) );

		delete pImg;

		// Create line vertex cursor.
		pImg = new wxImage( line_vertex_cursor_xpm );

		pImg->SetMaskColour( 0, 0, 255 );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_X, iCursorHotSpot );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_Y, iCursorHotSpot );

		pCursor = new wxCursor( *pImg );
		m_CursorsCont.insert( std::make_pair( edit_line_vertex_cursor, pCursor ) );

		delete pImg;

		// Create set stap point cursor.
		pImg = new wxImage( set_snap_point_cursor_xpm );

		pImg->SetMaskColour( 0, 0, 255 );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_X, iCursorHotSpot );
		pImg->SetOption( wxIMAGE_OPTION_CUR_HOTSPOT_Y, iCursorHotSpot );

		pCursor = new wxCursor( *pImg );
		m_CursorsCont.insert( std::make_pair( create_custom_set_snap_point_custor, pCursor ) );

		delete pImg;
	}
	catch( std::bad_alloc const& )
	{
	}
}

// Destroy cursors.
void
GDTEditingEngine::destroyCursors()
{
	std::for_each( m_CursorsCont.begin(), m_CursorsCont.end(), destroyCursor );
	m_CursorsCont.clear();
}

// Get accelerator data based on mouse event state.
GDT_EDIT_SHORT
GDTEditingEngine::getAccelerator( wxMouseEvent &a_Event ) const
{
	GDT_EDIT_SHORT retVal = No_Accel;

	// Check pressed key.
	if( a_Event.ControlDown() )
		retVal |= Accel_Control;
	if( a_Event.ShiftDown() )
		retVal |= Accel_Shift;
	if( a_Event.AltDown() )
		retVal |= Accel_Alt;

	return retVal;
}

// Get accelerator data based on key event state.
GDT_EDIT_SHORT
GDTEditingEngine::getAccelerator( wxKeyEvent &a_Event ) const
{
	GDT_EDIT_SHORT retVal = No_Accel;

	// Check pressed key.
	if( a_Event.ControlDown() )
		retVal |= Accel_Control;
	if( a_Event.ShiftDown() )
		retVal |= Accel_Shift;
	if( a_Event.AltDown() )
		retVal |= Accel_Alt;

	return retVal;
}

// Function to start object creating.
void
GDTEditingEngine::startCreatingObject( GDT_EDIT_SHORT a_Accel )
{
	// Create editable object based on current representation data.
	GDTEditableObject *pObject = createEditableObject( this, m_pCurrCntrlRep, m_pWorkingArea );
	if( !pObject )
		return;

	// Set editing control adding engine as current engine.
	m_pCurrEditingEngine = m_pAddControlEngine;
	m_CurCntrlEditState = edit_add_object_state;
	GDTEditableObjectsCont_t editableObjectsCont;
	editableObjectsCont.push_back( pObject );
	m_pCurrEditingEngine->setEditingObjects( editableObjectsCont );
	m_pCurrEditingEngine->start( m_StartEditablePoint, a_Accel );
	editableObjectsCont.clear();

	// Stop working if action is finished.
	if( m_pCurrEditingEngine->isEditingCompleted() )
	{
		// Set cursor.
		setCursor( m_CurrentEditablePoint, a_Accel );

		// Finish editing.
		finishEditing();

		if( m_pWorkingArea && m_bMouseCapturedChecker )
		{
			// m_pWorkingArea->ReleaseMouse();
			m_bMouseCapturedChecker = false;
		}
	}
}

// Function to interrupt editing.
void
GDTEditingEngine::interruptEditing()
{
	if( m_pCurrEditingEngine )
		m_pCurrEditingEngine->interrupt();

	finishEditing();
}

// Function to finalize editing.
void
GDTEditingEngine::finishEditing()
{
//	setCursor( m_CurrentEditablePoint, No_Accel );

	m_pCurrEditingEngine = GDT_NULL;
	m_CurCntrlEditState = no_editing_state;
	m_StartEditablePoint = GDT_Edit_Point( 0.0, 0.0 );
	m_CurrentEditablePoint = GDT_Edit_Point( 0.0, 0.0 );
	m_CurVertexType = no_vertex;
	m_CurEdgeType = no_edge;
	m_CurEditableObjectsCont.clear();
	m_CurEditableVertex = GDT_Edit_Point( 0.0, 0.0 );
	m_CurEditableLineStart = GDT_Edit_Point( 0.0, 0.0 );
	m_CurEditableLineEnd = GDT_Edit_Point( 0.0, 0.0 );
}

// Set cursor based on editing state.
void
GDTEditingEngine::setCursor( const GDT_Edit_Point &a_Point, GDT_EDIT_SHORT a_Accel )
{
	if( !m_pWorkingArea || !m_pDataStructure )
		return;

	if( /*(m_CurCntrlEditState == no_editing_state) ||*/
		(m_CurCntrlEditState == edit_select_state) )
	{
		setCursor( default_cursor );
		return;
	}

	// Check if some selected object is exists set correct cursor.
	GDTEditableObjectsCont_t selectedObjectsCont = m_pDataStructure->getSelected();
	if( !(selectedObjectsCont.empty()) )
	{
		// Check mouse position and set corresponding cursor.
		if( selectedObjectsCont.size() == 1 )
		{
			// Get selected object and check point position relative at vertex or edge.
			GDTEditableObject *pObj = *(selectedObjectsCont.begin());
			if( !pObj )
			{
				// Set default cursor and return from function.
				setCursor( default_cursor );
				return;
			}

			GDT_Edit_Point tempPoint;
			bool bTempChecker;

			VertexType vertexType;
			EdgeType edgeType;

			// Check point position.
			if( pObj->isPointOnVertex( a_Point, tempPoint, vertexType, bTempChecker ) )
			{
				// Check found vertex type and set corresponding cursor.
				if( (vertexType == top_left_vertex) || (vertexType == bottom_right_vertex) )
					setCursor( edit_right_to_left_vertex_cursor );
				else if( (vertexType == top_right_vertex) || (vertexType == bottom_left_vertex) )
					setCursor( edit_left_to_right_vertex_cursor );
				else if( (vertexType == line_start_vertex) || (vertexType == line_end_vertex) )
					setCursor( edit_line_vertex_cursor );
			}
			else if( (pObj->isPointOnEdge( a_Point, tempPoint, tempPoint, edgeType, bTempChecker )) && (edgeType != line_edge) )
			{
				// Check found edge type and set corresponding cursor.
				if( (edgeType == top_edge) || (edgeType == bottom_edge) )
					setCursor( edit_horizontal_edge_cursor );
				else if( (edgeType == left_edge) || (edgeType == right_edge) )
					setCursor( edit_vertical_edge_cursor );
/*
				else if( edgeType == line_edge )
					setCursor( move_cursor );
*/
			}
			else if( pObj->isPointOnObject( a_Point ) )
			{
				if( (a_Accel & Accel_Control) == Accel_Control )
					setCursor( copy_cursor );
				else
					setCursor( move_cursor );
			}
			else
			{
				setCursor( default_cursor );
			}
		}
		// Check mouse position to set moving or copying cursor.
		else if( m_pDataStructure->getObjectByCoords( a_Point ) )
		{
			if( (a_Accel & Accel_Control) == Accel_Control )
				setCursor( copy_cursor );
			else
				setCursor( move_cursor );
		}
		else
		{
			setCursor( default_cursor );
		}
	}
	// Just reset cursor.
	else
	{
		setCursor( default_cursor );
	}

/*
	// Set cursor to all selected controls.
	GDTEditableObjectsContIter_t selectedIt = selectedObjectsCont.begin();
	GDTEditableObjectsContIter_t selectedEndIt = selectedObjectsCont.end();
	for( ; selectedIt != selectedEndIt; ++selectedIt )
	{
		if( (*selectedIt) && (*selectedIt)->getObjectChecker() )
		{
			wxCursor currentCursor;
			getCursor( m_CurCursorType, currentCursor );
			(*selectedIt)->setCursor( currentCursor );
		}
	}
*/
}

// Set cursor based on received cursor type.
void
GDTEditingEngine::setCursor( CursorsTypes a_CursorType )
{
	// If application already in some editing state don't change cursor.
	if( !m_pWorkingArea || (m_CurCursorType == a_CursorType) )
		return;

	// Get cursor from container.
	CursorsContConstIter_t it = m_CursorsCont.find( a_CursorType );
	if( it != m_CursorsCont.end() )
	{
		m_pWorkingArea->SetCursor( *(it->second) );
		m_CurCursorType = a_CursorType;
	}
	else
	{
		m_pWorkingArea->SetCursor( *m_CursorsCont[default_cursor] );
		m_CurCursorType = default_cursor;
	}

	// Set cursor to controls.
	if( m_pDataStructure )
	{
		GDTEditableControlsCont_t controlsCont = m_pDataStructure->getEditableControlsStructure();
		GDTEditableControlsContIter_t it = controlsCont.begin();
		GDTEditableControlsContIter_t endIt = controlsCont.end();
		wxCursor currentCursor;
		getCursor( m_CurCursorType, currentCursor );
		for( ; it != endIt; ++it )
		{
			if( (*it) && (*it)->getObjectChecker() )
				(*it)->setCursor( currentCursor );
		}
	}
}

// Get cursor by type.
void
GDTEditingEngine::getCursor( CursorsTypes a_CursorType, wxCursor &a_RetCursor ) const
{
	CursorsContConstIter_t it = m_CursorsCont.find( a_CursorType );
	if( it != m_CursorsCont.end() )
		a_RetCursor = *(it->second);
}

// Get objects clipping rect.
wxRect
GDTEditingEngine::getObjectsClippingRect( const GDTEditableObjectsCont_t &a_ObjectsCont ) const
{
	wxRect updateRect( 0, 0, 0, 0 );

	GDTEditableObjectsContConstIter_t it = a_ObjectsCont.begin();
	GDTEditableObjectsContConstIter_t endIt = a_ObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		updateRect.Union( g_getUpdateRect( (*it), 0.0 ) );
	}

	return updateRect;
}

// Change custom state.
void
GDTEditingEngine::changeCustomState( const GDTEditableObjectsCont_t &a_ObjectrsCont ) const
{
	GDTEditableControl *pCurCtrl = GDT_NULL;

	// Get first object which has custom state.
	GDTEditableObjectsContConstIter_t it = a_ObjectrsCont.begin();
	GDTEditableObjectsContConstIter_t endIt = a_ObjectrsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Check if object has custom state, process it.
		if( (*it)->isEditableDataTypeSupported( cntrl_edit_custom_state ) )
		{
			pCurCtrl = static_cast<GDTEditableControl*>( *it );
			break;
		}
	}

	// Change current object's custom state.
	if( pCurCtrl && m_pCommandEngine )
	{
		ActionDataCustomState actionData;
		actionData.setWorkingArea( m_pWorkingArea );
		actionData.setCustomState( pCurCtrl->getCustomState() + 1 );
		GDTEditor::GDTEditableObjectsCont_t editableObjectsCont;
		editableObjectsCont.push_back( pCurCtrl );
		actionData.setEditableObjectsContainer( editableObjectsCont );
		editableObjectsCont.clear();

		// Call command to change object custom state.
		try
		{
			m_pCommandEngine->runCommand( ChangeCustomState_Control_Command, &actionData );
		}
		catch( GDTEditor::ErrorProcessor er )
		{
		}

		// Update property.
		if( m_pWorkingArea )
			m_pWorkingArea->SetEditableObjectProp( pCurCtrl );
	}
}

// Highlight controls which have custom state.
void
GDTEditingEngine::highlightCustomStateControls( bool a_bHighlightCheker )
{
	if( m_bCustomStateControlsHighlighted && a_bHighlightCheker )
		return;

	if( !m_pDataStructure )
		return;

	wxRect updateRect( 0, 0, 0, 0 );

	// Get all controls which have custom state.
	GDTEditableObjectsCont_t objectsCont = m_pDataStructure->getAllObjects();
	GDTEditableObjectsContIter_t it = objectsCont.begin();
	GDTEditableObjectsContIter_t endIt = objectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Check if object has custom state, process it.
		if( (*it)->isEditableDataTypeSupported( cntrl_edit_custom_state ) )
		{
			updateRect.Union( g_getRectangleByPoints( (*it)->getStartCoords(), (*it)->getEndCoords(), 0.0 ) );
			(*it)->setHighlightChecker( a_bHighlightCheker );
		}
	}

	updateRect.Inflate( g_roundToInt( UPDATE_OFFSET ) );

	// Update view.
	if( m_pWorkingArea )
		m_pWorkingArea->RefreshRect( updateRect );

	m_bCustomStateControlsHighlighted = a_bHighlightCheker;
}

// Functions to manipulate with data of data structure and undo redo stack.
void
GDTEditingEngine::saveDataOfDataStructureAndUndoRedoStack()
{
	if( !m_pDataStructure || !m_pUndoRedoEngine )
		return;

	// Save data of data structure.
	m_AllSavedObjects = m_pDataStructure->getAllObjects();
	m_AllSavedRemovedObjects = m_pDataStructure->getRemovedObjects();

	// Save data of undo redo stack.
	m_SavedUndoableCommandsCont = m_pUndoRedoEngine->getUndoRedoActions();
	m_iSavedUndoRedoCurrentIndex = m_pUndoRedoEngine->getCurrentIndex();
	m_SavedUndoRedoStackState = m_pUndoRedoEngine->getStackState();
}

void
GDTEditingEngine::restoreDataOfDataStructureAndUndoRedoStack()
{
	if( !m_pDataStructure || !m_pUndoRedoEngine )
		return;

	// Restore data of data structures.
	if( !(m_AllSavedObjects.empty()) )
		m_pDataStructure->addToStructure( m_AllSavedObjects );
	if( !(m_AllSavedRemovedObjects.empty()) )
		m_pDataStructure->setRemovedObjects( m_AllSavedRemovedObjects );

	// Restore data of undo redo stack.
	if( !(m_SavedUndoableCommandsCont.empty()) )
	{
		m_pUndoRedoEngine->setUndoRedoActions( m_SavedUndoableCommandsCont );
		m_pUndoRedoEngine->setCurrentIndex( m_iSavedUndoRedoCurrentIndex );
		m_pUndoRedoEngine->setStackState( m_SavedUndoRedoStackState );
	}
}

// Functions to manipulate with data of data structure, undo redo stack and data of custom object.
void
GDTEditingEngine::saveCustomObjectData()
{
	// Save custom data for current state.
	saveCustomObjectDataForGivenCustomDataRep( getCustomDataByState( m_iCurrCustomState ) );
}

void
GDTEditingEngine::restoreCustomObjectData()
{
	// Restore custom data for current state.
	restoreCustomObjectDataForGivenCustomDataRep( getCustomDataByState( m_iCurrCustomState ) );
}

void
GDTEditingEngine::saveCustomObjectDataForGivenCustomDataRep( CustomDataRepresentation *a_pCustDataRep )
{
	if( !m_pDataStructure || !m_pUndoRedoEngine || !a_pCustDataRep )
		return;

	// Save data of data structure.
	a_pCustDataRep->m_AllSavedObjects = m_pDataStructure->getAllObjects();
	a_pCustDataRep->m_AllSavedRemovedObjects = m_pDataStructure->getRemovedObjects();

	// Save data of undo redo stack.
	a_pCustDataRep->m_SavedUndoableCommandsCont = m_pUndoRedoEngine->getUndoRedoActions();
	a_pCustDataRep->m_iSavedUndoRedoCurrentIndex = m_pUndoRedoEngine->getCurrentIndex();
	a_pCustDataRep->m_SavedUndoRedoStackState = m_pUndoRedoEngine->getStackState();
}

void
GDTEditingEngine::restoreCustomObjectDataForGivenCustomDataRep( CustomDataRepresentation *a_pCustDataRep )
{
	if( !m_pDataStructure || !m_pUndoRedoEngine || !a_pCustDataRep )
		return;

	// Restore data of data structures.
	if( !(a_pCustDataRep->m_AllSavedObjects.empty()) )
		m_pDataStructure->addToStructure( a_pCustDataRep->m_AllSavedObjects );
	if( !(a_pCustDataRep->m_AllSavedRemovedObjects.empty()) )
		m_pDataStructure->setRemovedObjects( a_pCustDataRep->m_AllSavedRemovedObjects );

	// Restore data of undo redo stack.
	if( !(a_pCustDataRep->m_SavedUndoableCommandsCont.empty()) )
	{
		m_pUndoRedoEngine->setUndoRedoActions( a_pCustDataRep->m_SavedUndoableCommandsCont );
		m_pUndoRedoEngine->setCurrentIndex( a_pCustDataRep->m_iSavedUndoRedoCurrentIndex );
		m_pUndoRedoEngine->setStackState( a_pCustDataRep->m_SavedUndoRedoStackState );
	}

	// Clear data from current custom data representation object.
	destroyDataForGivenCustomDataRep( a_pCustDataRep, false );
}

// Destroy data of custom state of received custom object.
void
GDTEditingEngine::destroyDataForGivenCustomDataRep( GDTEditingEngine::CustomDataRepresentation *a_pCustDataRep,
												    bool a_bDeleteChecker )
{
	if( !a_pCustDataRep )
		return;

	if( a_bDeleteChecker )
	{
		// Destroy controls container.
		std::for_each( a_pCustDataRep->m_AllSavedObjects.begin(),
					   a_pCustDataRep->m_AllSavedObjects.end(),
					   DataStructure::destroyContMember );

		// Destroy removed controls container.
		std::for_each( a_pCustDataRep->m_AllSavedRemovedObjects.begin(),
					   a_pCustDataRep->m_AllSavedRemovedObjects.end(),
					   DataStructure::destroyContMember );

		// Destroy undoable controls container.
		std::for_each( a_pCustDataRep->m_SavedUndoableCommandsCont.begin(),
					   a_pCustDataRep->m_SavedUndoableCommandsCont.end(),
					   UndoRedoEngine::destroyUndoable );
	}

	a_pCustDataRep->m_AllSavedObjects.clear();
	a_pCustDataRep->m_AllSavedRemovedObjects.clear();
	a_pCustDataRep->m_SavedUndoableCommandsCont.clear();

	a_pCustDataRep->m_iSavedUndoRedoCurrentIndex = -1;
	a_pCustDataRep->m_SavedUndoRedoStackState = UndoRedoEngine::empty_undo_redo_stack;
}

// Function searches data of custom object based on received state and
//returns pointer of object which contains data or NULL.
GDTEditingEngine::CustomDataRepresentation*
GDTEditingEngine::getCustomDataByState( int a_iCustomState )
{
	CustomDataRepresContIter_t it = std::find_if( m_CustObjDataCont.begin(),
												  m_CustObjDataCont.end(),
												  FindCustDataByCustomState( a_iCustomState ) );
	if( it != m_CustObjDataCont.end() )
		return *it;

	return GDT_NULL;
}

// Change custom states after given.
void
GDTEditingEngine::changeCustomStatesAfterGiven( int a_iCustomState, bool m_bIncrement )
{
	std::for_each( m_CustObjDataCont.begin(), m_CustObjDataCont.end(),
				   ChangeCustomStateInData( a_iCustomState, m_bIncrement ) );
}

// Snap point to object coordinates.
GDT_Edit_Point
GDTEditingEngine::snapPointToObjectsCoords( const GDT_Edit_Point &a_NewSnapPoint ) const
{
	// New snapping point;
	GDT_Edit_Point newSnapPoint = a_NewSnapPoint;

	if( m_pDataStructure )
	{
		// Minimal distance between snapping point and object coordinate.
		GDT_EDIT_DOUBLE distance = MAXIMAL_DOUBLE_VALUE;

		// Get all objects from data structure and check their coordinates.
		GDTEditableObjectsCont_t editableObjectCont = m_pDataStructure->getAllObjects();
		GDTEditableObjectsContIter_t it = editableObjectCont.begin();
		GDTEditableObjectsContIter_t endIt = editableObjectCont.end();
		for( ; it != endIt; ++it )
		{
			if( !(*it) )
				continue;

			// Get coordinates of object and check them for snapping.
			std::string strType = (*it)->getType();

			if( (strType == Elem_Type_Box) || (strType == Elem_Type_Circle) )
			{
				GDT_Edit_Point checkPoint;

				checkPoint = (*it)->getStartCoords();
				checkAndSetDistanceAndSnapPoint( checkPoint, a_NewSnapPoint, distance, newSnapPoint );

				checkPoint = GDT_Edit_Point( (*it)->getStartCoords().x() + ((*it)->getWidth() / 2),
											 (*it)->getStartCoords().y() );
				checkAndSetDistanceAndSnapPoint( checkPoint, a_NewSnapPoint, distance, newSnapPoint );

				checkPoint = GDT_Edit_Point( (*it)->getEndCoords().x(), (*it)->getStartCoords().y() );
				checkAndSetDistanceAndSnapPoint( checkPoint, a_NewSnapPoint, distance, newSnapPoint );

				checkPoint = GDT_Edit_Point( (*it)->getEndCoords().x(),
											 (*it)->getStartCoords().y() + ((*it)->getHeight() / 2) );
				checkAndSetDistanceAndSnapPoint( checkPoint, a_NewSnapPoint, distance, newSnapPoint );

				checkPoint = (*it)->getEndCoords();
				checkAndSetDistanceAndSnapPoint( checkPoint, a_NewSnapPoint, distance, newSnapPoint );

				checkPoint = GDT_Edit_Point( (*it)->getStartCoords().x() + ((*it)->getWidth() / 2),
											 (*it)->getEndCoords().y() );
				checkAndSetDistanceAndSnapPoint( checkPoint, a_NewSnapPoint, distance, newSnapPoint );

				checkPoint = GDT_Edit_Point( (*it)->getStartCoords().x(), (*it)->getEndCoords().y() );
				checkAndSetDistanceAndSnapPoint( checkPoint, a_NewSnapPoint, distance, newSnapPoint );

				checkPoint = GDT_Edit_Point( (*it)->getStartCoords().x(),
											 (*it)->getStartCoords().y() + ((*it)->getHeight() / 2) );
				checkAndSetDistanceAndSnapPoint( checkPoint, a_NewSnapPoint, distance, newSnapPoint );

				checkPoint = GDT_Edit_Point( (*it)->getStartCoords().x() + ((*it)->getWidth() / 2),
											 (*it)->getStartCoords().y() + ((*it)->getHeight() / 2) );
				checkAndSetDistanceAndSnapPoint( checkPoint, a_NewSnapPoint, distance, newSnapPoint );
			}
			else if( strType == Elem_Type_Line )
			{
				GDT_Edit_Point lineStartPoint = (*it)->getStartCoords();
				GDT_Edit_Point lineEndPoint = (*it)->getEndCoords();
				checkAndSetDistanceAndSnapPoint( lineStartPoint, a_NewSnapPoint, distance, newSnapPoint );
				checkAndSetDistanceAndSnapPoint( lineEndPoint, a_NewSnapPoint, distance, newSnapPoint );
				GDT_Edit_Point lineCenterPoint( (lineStartPoint.x() + lineEndPoint.x()) * 0.5,
												(lineStartPoint.y() + lineEndPoint.y()) * 0.5 );
				checkAndSetDistanceAndSnapPoint( lineCenterPoint, a_NewSnapPoint, distance, newSnapPoint );
			}
			else if( (strType == Elem_Type_Text) ||
					 (strType == Elem_Type_Dot) )
			{
				checkAndSetDistanceAndSnapPoint( (*it)->getStartCoords(), a_NewSnapPoint, distance, newSnapPoint );
			}
			else
			{
				continue;
			}
		}
	}

	return newSnapPoint;
}

// Check and set new distance and snapping point.
void
GDTEditingEngine::checkAndSetDistanceAndSnapPoint( const GDT_Edit_Point &a_CheckPoint,
												   const GDT_Edit_Point &a_SnapPoint,
												   GDT_EDIT_DOUBLE &a_Distance,
												   GDT_Edit_Point &a_NewSnapPoint ) const
{
	if( checkIfCheckPointIsCloserToSnapPoint( a_CheckPoint, a_SnapPoint ) &&
		(a_Distance > getDistanceBetweenPointAndSnapPoint( a_CheckPoint, a_SnapPoint )) )
	{
		wxRect boundingRect = getCustomObjSnapPointBoundingRect( a_SnapPoint, SNAP_POINT_SEARCHING_RADIUS );

		bool bContains = boundingRect.Contains( a_CheckPoint );

		a_Distance = getDistanceBetweenPointAndSnapPoint( a_CheckPoint, a_SnapPoint );
		a_NewSnapPoint = a_CheckPoint;
	}
}

// Check if check point is closer to snap point.
bool
GDTEditingEngine::checkIfCheckPointIsCloserToSnapPoint( const GDT_Edit_Point &a_CheckPoint,
													    const GDT_Edit_Point &a_SnapPoint ) const
{
	// Get bounding rectangle of snapping point.
	wxRect boundingRect = getCustomObjSnapPointBoundingRect( a_SnapPoint, SNAP_POINT_SEARCHING_RADIUS );

	return boundingRect.Contains( a_CheckPoint );
}

// Calculate distance between check point and snapping point.
GDT_EDIT_DOUBLE
GDTEditingEngine::getDistanceBetweenPointAndSnapPoint( const GDT_Edit_Point &a_CheckPoint,
													   const GDT_Edit_Point &a_SnapPoint ) const
{
	return sqrt( pow( a_SnapPoint.x() - a_CheckPoint.x(), 2.0 ) +
				 pow( a_SnapPoint.y() - a_CheckPoint.y(), 2.0 ) );
}

// Reset snapping point of created custom object.
void
GDTEditingEngine::resetCustomObjSnapPoint( const GDT_Edit_Point &a_NewSnapPoint, bool a_bSnapToObjectsCoords )
{
	// Get old snapping point update rectangle.
	wxRect updateRect = getCustomObjSnapPointBoundingRect( m_CustomObjSnapPoint, SNAP_POINT_DRAWING_RADIUS + 1 );

	// Set new snapping point.
	m_CustomObjSnapPoint = a_NewSnapPoint;

	// Snap to objects if it is necessary.
	if( a_bSnapToObjectsCoords )
		m_CustomObjSnapPoint = snapPointToObjectsCoords( a_NewSnapPoint );

	// Marge old update rectangle with new one.
	updateRect.Union( getCustomObjSnapPointBoundingRect( m_CustomObjSnapPoint, SNAP_POINT_DRAWING_RADIUS + 1 ) );

	// Update view.
	if( m_pWorkingArea )
		m_pWorkingArea->RefreshRect( updateRect );
}

// Get created custom object snapping point bounding rectangle.
wxRect
GDTEditingEngine::getCustomObjSnapPointBoundingRect( const GDT_Edit_Point &a_SnapPoint,
													 GDT_EDIT_DOUBLE a_Distance ) const
{
	wxRect updateRect( 0, 0, 0, 0 );

	if( a_SnapPoint != GDT_Edit_Point( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD ) )
	{
		// Calculate update rectangle.
		updateRect = wxRect( (int)(a_SnapPoint.x() - a_Distance),
							 (int)(a_SnapPoint.y() - a_Distance),
							 (int)(a_Distance * 2.0),
							 (int)(a_Distance * 2.0) );
		return updateRect;
	}

	return updateRect;
}

// Calculate created custom object's coordinates.
void
GDTEditingEngine::calculateCustomObjectCoords()
{
	if( !m_pDataStructure )
		return;

	GDT_EDIT_DOUBLE startCoordX = MAXIMAL_DOUBLE_VALUE;
	GDT_EDIT_DOUBLE startCoordY = MAXIMAL_DOUBLE_VALUE;
	GDT_EDIT_DOUBLE endCoordX = -MAXIMAL_DOUBLE_VALUE;
	GDT_EDIT_DOUBLE endCoordY = -MAXIMAL_DOUBLE_VALUE;

	// Get clipping rect of objects from data structure.
	GDT_Edit_Point startCoord;
	GDT_Edit_Point endCoord;
	if( !(m_pDataStructure->getAllObjects().empty()) )
	{
		getStartAndEndCoordsForObjects( startCoord, endCoord, m_pDataStructure->getAllObjects() );
		getMinAndMaxOfCoordinates( startCoordX, startCoordY,
								   endCoordX, endCoordY,
								   startCoord, endCoord );
	}

	// Union clipping rectangle with clipping rectangles of objects from rest states.
	CustomDataRepresContConstIter_t it = m_CustObjDataCont.begin();
	CustomDataRepresContConstIter_t endIt = m_CustObjDataCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		if( !((*it)->m_AllSavedObjects.empty()) )
		{
				// Calculate start and end points.
				getStartAndEndCoordsForObjects( startCoord, endCoord, (*it)->m_AllSavedObjects );

				getMinAndMaxOfCoordinates( startCoordX, startCoordY,
										   endCoordX, endCoordY,
										   startCoord, endCoord );
		}
	}

	// Get created custom object start and end coordinates.
	m_CustObjStartCoords = GDT_Edit_Point( startCoordX, startCoordY );
	m_CustObjEndCoords = GDT_Edit_Point( endCoordX, endCoordY );

	// Set stationary snap point.
	if( !m_bSnapPointSets && (startCoordX != MAXIMAL_DOUBLE_VALUE) && (startCoordY != MAXIMAL_DOUBLE_VALUE) )
	{
		m_CustomObjStationarySnapPoint = m_CustObjStartCoords;
	}

	EditingEngine::normalizeRectangle( m_CustObjStartCoords, m_CustObjEndCoords );
}

// Create DC picture string data for custom object.
std::string
GDTEditingEngine::createDCPictureStringData( const std::string &a_strName ) const
{
	if( m_CustObjDataCont.size() != 1 )
		return "";

	// Get custom control data.
	CustomDataRepresentation *pCustDataRep = *(m_CustObjDataCont.begin());
	if( !pCustDataRep )
		return "";

	std::stringstream sstrFileData;
	std::string strCurSpacing = Spacing_In_Data_File;
	strCurSpacing += Spacing_In_Data_File;
	std::string strRemovingString = Spacing_In_Data_File;

	// Open picture.
	sstrFileData << strCurSpacing << Open_Picture_Group << std::endl;
	strCurSpacing += Spacing_In_Data_File;

	// Set picture name in data string (type).
	sstrFileData << strCurSpacing << Open_Pic_Name << a_strName << Close_Pic_Name << std::endl;

	// Set snapping point.
	if( m_CustomObjStationarySnapPoint != GDT_Edit_Point( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD ) )
	{
		sstrFileData << strCurSpacing;
		sstrFileData << Open_Snap_Shift_Size << Spacing_Between_Coords_In_Data_File;
		sstrFileData << Open_Snap_Shift_Size_W << g_roundToInt( m_CustomObjStationarySnapPoint.x() - m_CustObjStartCoords.x() ) << Close_Snap_Shift_Size_W;
		sstrFileData << Spacing_Between_Coords_In_Data_File;
		sstrFileData << Open_Snap_Shift_Size_H << g_roundToInt( m_CustomObjStationarySnapPoint.y() - m_CustObjStartCoords.y() ) << Close_Snap_Shift_Size_H;
		sstrFileData << Spacing_Between_Coords_In_Data_File << Close_Snap_Shift_Size << std::endl;
	}

	// Open elements group.
	sstrFileData << strCurSpacing << Open_Elements_Group << std::endl;
	strCurSpacing += Spacing_In_Data_File;

	// Look through all elements and set there data in string.
	GDTEditableObjectsContConstIter_t it = pCustDataRep->m_AllSavedObjects.begin();
	GDTEditableObjectsContConstIter_t endIt = pCustDataRep->m_AllSavedObjects.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Set element in string.
		sstrFileData << (*it)->setDataInString( strCurSpacing, false, m_CustObjStartCoords );
	}

	// Close elements group.
	strCurSpacing = strCurSpacing.substr( 0, strCurSpacing.size() - strRemovingString.size() );
	sstrFileData << strCurSpacing << Close_Elements_Group << std::endl;

	// Close picture.
	strCurSpacing = strCurSpacing.substr( 0, strCurSpacing.size() - strRemovingString.size() );
	sstrFileData << strCurSpacing << Close_Picture_Group << std::endl;

	return sstrFileData.str();
}

// Create custom control string data for custom object.
std::string
GDTEditingEngine::createCustomControlStringData( const std::string &a_strName ) const
{
	if( m_CustObjDataCont.size() <= 1 )
		return "";

	std::stringstream sstrFileData;
	std::string strCurSpacing = Spacing_In_Data_File;
	strCurSpacing += Spacing_In_Data_File;
	std::string strRemovingString = Spacing_In_Data_File;

	// Open control.
	sstrFileData << strCurSpacing << Open_Control_Group << std::endl;
	strCurSpacing += Spacing_In_Data_File;

	// Set custom control name in data string.
	sstrFileData << strCurSpacing << Open_Cntrl_Name << a_strName << Close_Cntrl_Name << std::endl;

	// Set custom control type in data string.
	sstrFileData << strCurSpacing << Open_Cntrl_Type << Cntrl_Type_Custom << Close_Cntrl_Type << std::endl;

	// Set snapping point.
	if( m_CustomObjStationarySnapPoint != GDT_Edit_Point( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD ) )
	{
		sstrFileData << strCurSpacing;
		sstrFileData << Open_Snap_Shift_Size << Spacing_Between_Coords_In_Data_File;
		sstrFileData << Open_Snap_Shift_Size_W << g_roundToInt( m_CustomObjStationarySnapPoint.x() - m_CustObjStartCoords.x() ) << Close_Snap_Shift_Size_W;
		sstrFileData << Spacing_Between_Coords_In_Data_File;
		sstrFileData << Open_Snap_Shift_Size_H << g_roundToInt( m_CustomObjStationarySnapPoint.y() - m_CustObjStartCoords.y() ) << Close_Snap_Shift_Size_H;
		sstrFileData << Spacing_Between_Coords_In_Data_File << Close_Snap_Shift_Size << std::endl;
	}

	// Set coordinates.
	sstrFileData << strCurSpacing;
	sstrFileData << Open_Cntrl_X1 << 0 << Close_Cntrl_X1 << Spacing_Between_Coords_In_Data_File;
	sstrFileData << Open_Cntrl_Y1 << 0 << Close_Cntrl_Y1 << Spacing_Between_Coords_In_Data_File;
	sstrFileData << Open_Cntrl_X2 << g_roundToInt( fabs( m_CustObjEndCoords.x() - m_CustObjStartCoords.x() ) ) << Close_Cntrl_X2 << Spacing_Between_Coords_In_Data_File;
	sstrFileData << Open_Cntrl_Y2 << g_roundToInt( fabs( m_CustObjEndCoords.y() - m_CustObjStartCoords.y() ) ) << Close_Cntrl_Y2 << std::endl;

	// Open pictures group.
	sstrFileData << strCurSpacing << Open_Pictures_Group << std::endl;
	strCurSpacing += Spacing_In_Data_File;

	// Set pictures data in string.
	int iStep = 1;
	CustomDataRepresContConstIter_t it = m_CustObjDataCont.begin();
	CustomDataRepresContConstIter_t endIt = m_CustObjDataCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Get custom control data.
		CustomDataRepresentation *pCustDataRep = *it;
		if( !pCustDataRep )
			continue;

		// Open picture.
		sstrFileData << strCurSpacing << Open_Picture_Group << std::endl;
		strCurSpacing += Spacing_In_Data_File;

		// Set picture name in data string (type).
		std::stringstream sstrStepName;
		sstrStepName << "State" << iStep;
		sstrFileData << strCurSpacing << Open_Pic_Name << sstrStepName.str() << Close_Pic_Name << std::endl;

		// Open elements group.
		sstrFileData << strCurSpacing << Open_Elements_Group << std::endl;
		strCurSpacing += Spacing_In_Data_File;

		// Look through all elements and set there data in string.
		GDTEditableObjectsContConstIter_t elemIt = pCustDataRep->m_AllSavedObjects.begin();
		GDTEditableObjectsContConstIter_t elemEndIt = pCustDataRep->m_AllSavedObjects.end();
		for( ; elemIt != elemEndIt; ++elemIt )
		{
			if( !(*elemIt) )
				continue;

			// Set element in string.
			sstrFileData << (*elemIt)->setDataInString( strCurSpacing, false, m_CustObjStartCoords );
		}

		// Close elements group.
		strCurSpacing = strCurSpacing.substr( 0, strCurSpacing.size() - strRemovingString.size() );
		sstrFileData << strCurSpacing << Close_Elements_Group << std::endl;

		// Close picture.
		strCurSpacing = strCurSpacing.substr( 0, strCurSpacing.size() - strRemovingString.size() );
		sstrFileData << strCurSpacing << Close_Picture_Group << std::endl;

		++iStep;
	}

	// Close pictures group.
	strCurSpacing = strCurSpacing.substr( 0, strCurSpacing.size() - strRemovingString.size() );
	sstrFileData << strCurSpacing << Close_Pictures_Group << std::endl;

	// Close control.
	strCurSpacing = strCurSpacing.substr( 0, strCurSpacing.size() - strRemovingString.size() );
	sstrFileData << strCurSpacing << Close_Control_Group << std::endl;

	return sstrFileData.str();
}

// Get start and end points for objects container.
void
GDTEditingEngine::getStartAndEndCoordsForObjects( GDT_Edit_Point &a_StartCoord, GDT_Edit_Point &a_EndCoord,
												  const GDTEditableObjectsCont_t &a_ObjectsCont ) const
{
	GDT_EDIT_DOUBLE startCoordX = MAXIMAL_DOUBLE_VALUE;
	GDT_EDIT_DOUBLE startCoordY = MAXIMAL_DOUBLE_VALUE;
	GDT_EDIT_DOUBLE endCoordX = -MAXIMAL_DOUBLE_VALUE;
	GDT_EDIT_DOUBLE endCoordY = -MAXIMAL_DOUBLE_VALUE;

	GDTEditableObjectsContConstIter_t it = a_ObjectsCont.begin();
	GDTEditableObjectsContConstIter_t endIt = a_ObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		GDT_Edit_Point startCoord = (*it)->getStartCoords();
		GDT_Edit_Point endCoord = (*it)->getEndCoords();
		if( (*it)->getCenteredShapeChecker() )
		{
			startCoord -= (*it)->getShiftPoint();
		}

		getMinAndMaxOfCoordinates( startCoordX, startCoordY,
								   endCoordX, endCoordY,
								   startCoord, endCoord );
	}

	a_StartCoord = GDT_Edit_Point( startCoordX, startCoordY );
	a_EndCoord = GDT_Edit_Point( endCoordX, endCoordY );
}

// Get min and max of coordinates.
void
GDTEditingEngine::getMinAndMaxOfCoordinates( GDT_EDIT_DOUBLE &a_StartCoordX,
											 GDT_EDIT_DOUBLE &a_StartCoordY,
											 GDT_EDIT_DOUBLE &a_EndCoordX,
											 GDT_EDIT_DOUBLE &a_EndCoordY,
											 const GDT_Edit_Point &a_StartCoord,
											 const GDT_Edit_Point &a_EndCoord ) const
{
	GDT_Edit_Point startCoord = a_StartCoord;
	GDT_Edit_Point endCoord = a_EndCoord;

/*
	if( startCoord.x() > endCoord.x() )
	{
		GDT_EDIT_DOUBLE tempCoord = startCoord.x();
		startCoord.x() = endCoord.x();
		endCoord.x() = tempCoord;
	}
	if( startCoord.y() > endCoord.y() )
	{
		GDT_EDIT_DOUBLE tempCoord = startCoord.y();
		startCoord.y() = endCoord.y();
		endCoord.y() = tempCoord;
	}
/*/
	EditingEngine::normalizeRectangle( startCoord, endCoord );
//*/

	if( a_StartCoordX > startCoord.x() )
		a_StartCoordX = startCoord.x();
	if( a_StartCoordY > startCoord.y() )
		a_StartCoordY = startCoord.y();
	if( a_EndCoordX < endCoord.x() )
		a_EndCoordX = endCoord.x();
	if( a_EndCoordY < endCoord.y() )
		a_EndCoordY = endCoord.y();
}

// Function checks if mouse over some selected control and returns it if it is exists.
bool
GDTEditingEngine::getSelectedControlByMousePos( GDTEditableControl *&a_pFoundControl, const GDT_Edit_Point &a_MousePoint ) const
{
	a_pFoundControl = GDT_NULL;

	// Check if data structure is exists.
	if( !m_pDataStructure )
		return false;

	// Get editable objects by mouse position.
	GDTEditableObjectsCont_t foundObjectsCont;
	m_pDataStructure->getEditableObjectsByCoords( foundObjectsCont, a_MousePoint );

	// Check and get control if it is exists in returned container.
	GDTEditableObjectsContIter_t it = foundObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = foundObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Check if current GDT object is control and selected save it and return from function.
		if( ((*it)->getFamilyType() == control_fam_type) && (*it)->isSelected() )
		{
			a_pFoundControl = static_cast<GDTEditableControl*>( *it );
			return true;
		}
	}

	return false;
}

} // namespace GDTEditor
