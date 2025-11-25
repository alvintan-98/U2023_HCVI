#include "Command.h"

namespace GDTEditor
{

//////////////////////////////////////////////////////////////////////////
// ActionData

// Default constructor.
ActionData::ActionData()
: m_StartPoint( 0, 0 )
, m_EndPoint( 0, 0 )
, m_ControlWidth( 0.0 )
, m_ControlHeight( 0.0 )
, m_pEditingEngine( GDT_NULL )
, m_pCommandEngine( GDT_NULL )
, m_pDataStructure( GDT_NULL )
, m_pWorkingArea( GDT_NULL )
, m_KeyAccelerator( No_Accel )
, m_bCallFromPropChecker( false )
, m_bCallFromGlobalPropChecker( false )
{
}

// Destructor.
ActionData::~ActionData()
{
}

// Functions to manipulate with action point.
void
ActionData::setStartPoint( const GDT_Edit_Point &a_Point )
{
	m_StartPoint = a_Point;
}

const GDT_Edit_Point&
ActionData::getStartPoint() const
{
	return m_StartPoint;
}

void
ActionData::setEndPoint( const GDT_Edit_Point &a_Point )
{
	m_EndPoint = a_Point;
}

const GDT_Edit_Point&
ActionData::getEndPoint() const
{
	return m_EndPoint;
}

// Functions to manipulate with width.
void
ActionData::setControlWidth( GDT_EDIT_DOUBLE a_ControlWidth )
{
	m_ControlWidth = a_ControlWidth;
}

GDT_EDIT_DOUBLE
ActionData::getControlWidth() const
{
	return m_ControlWidth;
}

// Functions to manipulate with width.
void
ActionData::setControlHeight( GDT_EDIT_DOUBLE a_ControlHeight )
{
	m_ControlHeight = a_ControlHeight;
}

GDT_EDIT_DOUBLE
ActionData::getControlHeight() const
{
	return m_ControlHeight;
}

// Functions to manipulate with editable objects container.
void
ActionData::setEditableObjectsContainer( const GDTEditableObjectsCont_t &a_EditingObjectsCont )
{
	m_EditingObjectsCont = a_EditingObjectsCont;
}

const GDTEditableObjectsCont_t&
ActionData::getEditableObjectsContainer() const
{
	return m_EditingObjectsCont;
}

// Functions to manipulate with editing engine.
void
ActionData::setEditingEngine( GDTEditingEngine *a_pEditingEngine )
{
	m_pEditingEngine = a_pEditingEngine;
}

GDTEditingEngine*
ActionData::getEditingEngine() const
{
	return m_pEditingEngine;
}

// Functions to manipulate with command engine.
void
ActionData::setCommandEngine( CommandEngine *a_pCommandEngine )
{
	m_pCommandEngine = a_pCommandEngine;
}

CommandEngine*
ActionData::getCommandEngine()
{
	return m_pCommandEngine;
}

// Functions to manipulate with data structure.
void
ActionData::setDataStructure( DataStructure *a_pDataStructure )
{
	m_pDataStructure = a_pDataStructure;
}

DataStructure*
ActionData::getDataStructure()
{
	return m_pDataStructure;
}

// Functions to manipulate with working area.
void
ActionData::setWorkingArea( WorkingAreaWindow *a_pWorkingArea )
{
	m_pWorkingArea = a_pWorkingArea;
}

WorkingAreaWindow*
ActionData::getWorkingArea() const
{
	return m_pWorkingArea;
}

// Functions to manipulate with key accelerator.
void
ActionData::setKeyAccelerator( GDT_EDIT_SHORT a_KeyAccelerator )
{
	m_KeyAccelerator = a_KeyAccelerator;
}

GDT_EDIT_SHORT
ActionData::getKeyAccelerator() const
{
	return m_KeyAccelerator;
}

// Function to manipulate with properties calling checker.
void
ActionData::setFromPropCallChecker( bool a_bCallFromPropChecker )
{
	m_bCallFromPropChecker = a_bCallFromPropChecker;
}

bool
ActionData::getFromPropCallChecker() const
{
	return m_bCallFromPropChecker;
}

// Function to manipulate with global properties calling checker.
void
ActionData::setFromGloablPropCallChecker( bool a_bCallFromGlobalPropChecker )
{
	m_bCallFromGlobalPropChecker = a_bCallFromGlobalPropChecker;
}

bool
ActionData::getFromGlobalPropCallChecker() const
{
	return m_bCallFromGlobalPropChecker;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataAdd

// Default constructor.
ActionDataAdd::ActionDataAdd()
: ActionData()
, m_bCustomDataRepChecker( false )
, m_pCustomDataRep( GDT_NULL )
{
}

// Destructor.
ActionDataAdd::~ActionDataAdd()
{
	m_ObjectToCoordsCont.clear();
}

// Functions to manipulate with container of object to coordinates.
void
ActionDataAdd::setObjectToCoordsCont( const ActionData::ObjectToCoordsCont_t &a_ObjectToCoordsCont )
{
	m_ObjectToCoordsCont = a_ObjectToCoordsCont;
}

const ActionData::ObjectToCoordsCont_t&
ActionDataAdd::getObjectToCoordsCont() const
{
	return m_ObjectToCoordsCont;
}

// Functions to manipulate with custom data representation checker.
void
ActionDataAdd::setCustomDataRepChecker( bool a_bCustomDataRepChecker )
{
	m_bCustomDataRepChecker = a_bCustomDataRepChecker;
}

bool
ActionDataAdd::getCustomDataRepChecker() const
{
	return m_bCustomDataRepChecker;
}

// Functions to manipulate with custom data representation.
void
ActionDataAdd::setCustomDataRep( GDTEditingEngine::CustomDataRepresentation *a_pCustomDataRep )
{
	m_pCustomDataRep = a_pCustomDataRep;
}

GDTEditingEngine::CustomDataRepresentation*
ActionDataAdd::getCustomDataRep() const
{
	return m_pCustomDataRep;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataMove

// Default constructor.
ActionDataMove::ActionDataMove()
: ActionData()
, m_MovingDistance( 0.0, 0.0 )
{
}

// Functions to manipulate with moving distance.
void
ActionDataMove::setMovingDistance( GDT_Edit_Point a_MovingDistance )
{
	m_MovingDistance = a_MovingDistance;
}

GDT_Edit_Point
ActionDataMove::getMovingDistance() const
{
	return m_MovingDistance;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataRename

// Default constructor.
ActionDataRename::ActionDataRename()
: ActionData()
, m_strName( "" )
{
}

// Functions to manipulate with names.
void
ActionDataRename::setName( const std::string &a_strName )
{
	m_strName = a_strName;
}

const std::string&
ActionDataRename::getName() const
{
	return m_strName;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataToolTip

// Default constructor.
ActionDataToolTip::ActionDataToolTip()
: ActionData()
, m_strToolTipData("")
{
}

// Functions to manipulate with tool tip data.
void
ActionDataToolTip::setToolTipData( const std::string &a_strToolTipData )
{
	m_strToolTipData = a_strToolTipData;
}

const std::string&
ActionDataToolTip::getToolTipData() const
{
	return m_strToolTipData;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataCharsCount

// Default constructor.
ActionDataCharsCount::ActionDataCharsCount()
: ActionData()
, m_CharsCount( 0 )
{
}

// Functions to manipulate with chars count.
void
ActionDataCharsCount::setCharsCount( GDT_EDIT_INT a_CharsCount )
{
	m_CharsCount = a_CharsCount;
}

GDT_EDIT_INT
ActionDataCharsCount::getCharsCount() const
{
	return m_CharsCount;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataSelect

// Default constructor.
ActionDataSelect::ActionDataSelect()
: ActionData()
, m_bSelectByCoordsChecker( true )
, m_bSelectIntersected( false )
{
}

// Functions to manipulate with selection checker.
void
ActionDataSelect::setByCoordsSelectionChecker( bool a_bSelectByCoordsChecker )
{
	m_bSelectByCoordsChecker = a_bSelectByCoordsChecker;
}

bool
ActionDataSelect::getByCoordsSelectionChecker() const
{
	return m_bSelectByCoordsChecker;
}

// Functions to manipulate with intersected selection checker.
void
ActionDataSelect::setSelectIntersectedChecker( bool a_bSelectIntersected )
{
	m_bSelectIntersected = a_bSelectIntersected;
}

bool
ActionDataSelect::getSelectIntersectedChecker() const
{
	return m_bSelectIntersected;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataSimulateEnums

// Default constructor.
ActionDataSimulateEnums::ActionDataSimulateEnums()
: ActionData()
, m_strSimulateEnums( "" )
{
}

// Functions to manipulate with simulates enums.
void
ActionDataSimulateEnums::setSimulateEnums( const std::string &a_strSimulateEnums )
{
	m_strSimulateEnums = a_strSimulateEnums;
}

const std::string&
ActionDataSimulateEnums::getSimulateEnums() const
{
	return m_strSimulateEnums;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataCustomState

// Default constructor.
ActionDataCustomState::ActionDataCustomState()
: ActionData()
, m_iCustomState( 0 )
{
}

// Functions to manipulate with custom state checker.
void
ActionDataCustomState::setCustomState( int a_iCustomState )
{
	m_iCustomState = a_iCustomState;
}

int
ActionDataCustomState::getCustomState() const
{
	return m_iCustomState;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataVisibility

// Default constructor.
ActionDataVisibility::ActionDataVisibility()
: ActionData()
, m_bIsVisible( true )
{
}

// Functions to manipulate with visibility checker.
void
ActionDataVisibility::setVisiblityChecker( bool a_bIsVisible )
{
	m_bIsVisible = a_bIsVisible;
}

bool
ActionDataVisibility::getVisiblityChecker() const
{
	return m_bIsVisible;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataColor

// Default constructor.
ActionDataColor::ActionDataColor()
: ActionData()
, m_ColorIndex( default_color_index )
{
}

// Functions to manipulate with color index.
void
ActionDataColor::setColorIndex( Color_Index a_ColorIndex )
{
	m_ColorIndex = a_ColorIndex;
}

Color_Index
ActionDataColor::getColorIndex() const
{
	return m_ColorIndex;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataLineStyle

// Default constructor.
ActionDataLineStyle::ActionDataLineStyle()
: ActionData()
, m_LineStyle( no_style )
{
}

// Functions to manipulate with line style.
void
ActionDataLineStyle::setLineStyle( Line_Style a_LineStyle )
{
	m_LineStyle = a_LineStyle;
}

Line_Style
ActionDataLineStyle::getLineStyle() const
{
	return m_LineStyle;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataLineWidth

// Default constructor.
ActionDataLineWidth::ActionDataLineWidth()
: ActionData()
, m_iLineWidth( 0 )
{
}

// Functions to manipulate with line width.
void
ActionDataLineWidth::setLineWidth( int a_iLineWidth )
{
	m_iLineWidth = a_iLineWidth;
}

int
ActionDataLineWidth::getLineWidth() const
{
	return m_iLineWidth;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataFilling

// Default constructor.
ActionDataFilling::ActionDataFilling()
: ActionData()
, m_bFill( false )
{
}

// Functions to manipulate with filling checker.
void
ActionDataFilling::setFillingChecker( bool a_bFill )
{
	m_bFill = a_bFill;
}

bool
ActionDataFilling::getFillingChecker() const
{
	return m_bFill;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataTextPoints

// Default constructor.
ActionDataTextPoints::ActionDataTextPoints()
: ActionData()
, m_iPoints( 0 )
{
}

// Functions to manipulate with points.
void
ActionDataTextPoints::setPoints( int a_iPoints )
{
	m_iPoints = a_iPoints;
}

int
ActionDataTextPoints::getPoints() const
{
	return m_iPoints;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataTextString

// Default constructor.
ActionDataTextString::ActionDataTextString()
: ActionData()
, m_strTextString( "" )
{
}

// Functions to manipulate with text string.
void
ActionDataTextString::setTextString( const std::string &a_strTextString )
{
	m_strTextString = a_strTextString;
}

const std::string&
ActionDataTextString::getTextString() const
{
	return m_strTextString;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataTextFont

// Default constructor.
ActionDataTextFont::ActionDataTextFont()
: ActionData()
, m_FontFam( default_font )
{
}

// Functions to manipulate with text font.
void
ActionDataTextFont::setTextFont( Font_Family a_FontFam )
{
	m_FontFam = a_FontFam;
}

Font_Family
ActionDataTextFont::getTextFont() const
{
	return m_FontFam;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataTagData

// Default constructor.
ActionDataTagData::ActionDataTagData()
: ActionData()
, m_strTagData( "" )
{
}

// Functions to manipulate with tag data.
void
ActionDataTagData::setTagData( const std::string &a_strTagData )
{
	m_strTagData = a_strTagData;
}

const std::string&
ActionDataTagData::getTagData() const
{
	return m_strTagData;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataLoadSave

// Default constructor.
ActionDataLoadSave::ActionDataLoadSave()
: ActionData()
, m_strFilePath( "" )
{
}

// Functions to manipulate with file path.
void
ActionDataLoadSave::setFilePath( const std::string &a_strFilePath )
{
	m_strFilePath = a_strFilePath;
}

const std::string&
ActionDataLoadSave::getFilePath() const
{
	return m_strFilePath;
}

//////////////////////////////////////////////////////////////////////////
// ActionDataCopyCutPaste

// Default constructor.
ActionDataCopyCutPaste::ActionDataCopyCutPaste()
: ActionData()
, m_strClipboard( "" )
, m_CopyCutShiftPoint( 0.0, 0.0 )
, m_PasteShiftPoint( 0.0, 0.0 )
{
}

// Functions to manipulate with file path.
void
ActionDataCopyCutPaste::setClipboard( const std::string &a_strClipboard )
{
	m_strClipboard = a_strClipboard;
}

const std::string&
ActionDataCopyCutPaste::getClipboard() const
{
	return m_strClipboard;
}

// Functions to manipulate with shift points.
void
ActionDataCopyCutPaste::setCopyCutShiftPoint( const GDT_Edit_Point &a_ShiftPoint )
{
	m_CopyCutShiftPoint = a_ShiftPoint;
}

const GDT_Edit_Point&
ActionDataCopyCutPaste::getCopyCutShiftPoint() const
{
	return m_CopyCutShiftPoint;
}

void
ActionDataCopyCutPaste::setPasteShiftPoint( const GDT_Edit_Point &a_ShiftPoint )
{
	m_PasteShiftPoint = a_ShiftPoint;
}

const GDT_Edit_Point&
ActionDataCopyCutPaste::getPasteShiftPoint() const
{
	return m_PasteShiftPoint;
}

//////////////////////////////////////////////////////////////////////////
// Command

// Constructor with command unique name.
Command::Command( const std::string &a_strCommandName )
: m_strCommandName( a_strCommandName )
, m_pDataStructure( GDT_NULL )
, m_bIsUndoable( false )
{
}

// Destructor.
Command::~Command()
{
}

// Command working.
void
Command::work( ActionData * /*a_pActionData*/ )
{
}

// Get undoable object.
Undoable*
Command::getUndoable()
{
	return GDT_NULL;
}

// Functions to sets and get data structure.
void
Command::setDataStructure( DataStructure *a_pDataStructure )
{
	m_pDataStructure = a_pDataStructure;
}

// Normalize object coordinates.
void
Command::normalizeObjectCoordinates( GDTEditableObject *&a_pObject,
									 GDT_EDIT_DOUBLE a_Measure,
									 bool a_bChangeEnd,
									 bool a_bByX )
{
	// Get start and end coordinates of object.
	GDT_Edit_Point startCoords = a_pObject->getStartCoords();
	GDT_Edit_Point endCoords = a_pObject->getEndCoords();

	bool bCoordsChanged = false;

	if( a_bByX )
	{
		// Check and normalize coordinates of object.
		if( startCoords.x() > endCoords.x() )
		{
			if( a_bChangeEnd )
				endCoords.x() = startCoords.x() + a_Measure;
			else
				startCoords.x() = endCoords.x() - a_Measure;
			bCoordsChanged = true;
		}
	}
	else
	{
		// Check and normalize coordinates of object.
		if( startCoords.y() > endCoords.y() )
		{
			if( a_bChangeEnd )
				endCoords.y() = startCoords.y() + a_Measure;
			else
				startCoords.y() = endCoords.y() - a_Measure;
			bCoordsChanged = true;
		}
	}

	// Set new coordinates.
	if( bCoordsChanged )
	{
		if( a_bChangeEnd )
			a_pObject->setEndCoords( endCoords );
		else
			a_pObject->setStartCoords( startCoords );
	}
}

} // namespace GDTEditor
