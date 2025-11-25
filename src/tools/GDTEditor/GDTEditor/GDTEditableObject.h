#pragma once

#include "GDTEditableObjectGeometry.h"
#include "GDTEditableControlRepresentation.h"

#include "wx/control.h"
#include "wx/dc.h"

#include <string>
#include <vector>

namespace GDTEditor
{

// TODO: Strange code to synchronize size with old project.
#define OLD_MARGIN_SIZE			2
// End TODO:

class WorkingAreaWindow;
class GDTEditableObject;
class GDTEditingEngine;

typedef std::vector<GDTEditableObject*> GDTEditableObjectsCont_t;
typedef GDTEditableObjectsCont_t::iterator GDTEditableObjectsContIter_t;
typedef GDTEditableObjectsCont_t::const_iterator GDTEditableObjectsContConstIter_t;

class GDTEditableObject : public GDTEditableObjectGeometry
{
public:
	// Default constructor.
	GDTEditableObject();

	// Copy constructor.
	GDTEditableObject( const GDTEditableObject &a_Obj );

	// Virtual destructor (the base implementation should be in the child class).
	virtual ~GDTEditableObject();

	// Assignment operator.
	GDTEditableObject& operator=( const GDTEditableObject &a_Obj );

	// Set control representation object.
	// The new object should be created based on received data.
	void setControlRepresentationObj( const GDTEditableControlRepresentation *a_pControlRepres );
	// Returns control representation object.
	const GDTEditableControlRepresentation* getControlRepresentationObj() const;

	// Set GDT editing engine.
	void setGDTEditingEngine( GDTEditingEngine *a_pGDTEditingEngine );

	// Set parent for object.
	void setWorkingAreWindow( WorkingAreaWindow *a_pWorklingAreaWindow );

	// Returns control family type.
	Control_Family_Type getFamilyType() const;

	// Returns type.
	std::string getType() const;

	// For editable data types.
	EditableDataTypesCont_t getEditableDataTypes() const;
	bool isEditableDataTypeSupported( Editable_Data_Of_Controls a_EditDataType ) const;

	// Functions to set and get unique ID.
	void setID( GDT_EDIT_INT a_iID );

	// For name.
	virtual void setName( const std::string &a_strName );
	virtual const std::string& getName() const;

	// Manipulate with moving mode.
	virtual void setMovingMode( bool a_bMovingMode );

	// Manipulate with resizing mode.
	virtual void setResizingMode( bool a_bResizingMode );

	// Manipulate with resizing mode.
	virtual void setHighlightChecker( bool a_bHighlightChecker );
	bool isSubObject() const;

	// For custom states count.
	void setCustomStatesCount( int a_iCountOfStates );
	int getCustomStatesCount() const;

	// For custom state.
	void setCustomState( int a_iCurrentState );
	int getCustomState() const;

	bool getAllowShiftPointOnCreateChecker() const;

	// Set data from string.
	// In error case should throw IncorrectDataStringExpt exception.
	virtual void setDataFromString( const std::string &a_strDataString,
									const GDT_Edit_Point &a_ShiftPoint = GDT_Edit_Point( 0.0, 0.0 ) );

	// Set data to string.
	virtual std::string setDataInString( const std::string &a_strSpacing = "",
										 bool a_bFromCopyCut = false,
										 const GDT_Edit_Point &a_ShiftPoint =
										 GDT_Edit_Point( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD ) );

	// Draw GDT control.
	virtual void draw( wxDC &a_DrawingDC, bool a_bSelected = false, const GDT_Edit_Point &a_ShiftPoint = GDT_Edit_Point( 0.0, 0.0 ) ) const;

	// Function to return object.
	virtual const wxControl* getObject() const;

	// Function to create object which should represent control.
	virtual wxControl* createObject();

	// Update view after initializing.
	virtual void updateWorkingArea();

	// Prepare object to work.
	virtual void prepareObject();
	// Restore object before destroying.
	virtual void restoreObject();

	// Functions to work with editing object existing state.
	virtual void createEditingObject();
	virtual void destroyEditingObject();

	// For tool tip.
	virtual void setToolTip( const std::string &a_strToolTip );
	virtual const std::string& getToolTip() const;

	// For chars count.
	virtual void setCharsCount( GDT_EDIT_INT a_CharsCount );
	virtual GDT_EDIT_INT getCharsCount() const;

	// For simulate enums.
	virtual void setSimulateEnumes( const std::string &a_strSimulateEnums );
	virtual const std::string& getSimulateEnumes() const;

	// For visibility.
	virtual void setVisible( bool a_bIsVisible );
	virtual bool isVisible() const;

	// For tag data.
	virtual void setTagData( const std::string &a_strTagData );
	virtual const std::string& getTagData() const;

	// For text string.
	virtual void setTextString( const std::string &a_strTextString );
	virtual const std::string& getTextString() const;

	// For color.
	virtual void setColorIndex( Color_Index a_ColorInrex );
	virtual Color_Index getColorIndex() const;

	// For line style.
	virtual void setLineStyle( Line_Style a_LineStyle );
	virtual Line_Style getLineStyle() const;

	// For line width.
	virtual void setLineWidth( unsigned int a_uiLineWidth );
	virtual unsigned int getLineWidth() const;

	// For filling checker.
	virtual void setFillingChecker( bool a_bFill );
	virtual bool getFillingChecker() const;

	// For text font.
	virtual void setTextFontFamily( Font_Family a_TextFontFam );
	virtual Font_Family getTextFontFamily() const;

	// For font points.
	virtual void setTextFontPoints( unsigned int a_uiTextFontPoints );
	virtual unsigned int getTextFontPoints() const;

	// Function to set cursor on control.
	virtual void setCursor( const wxCursor &a_Cursor );

	// Functions to manipulate with selection checker.
	virtual void select( bool a_bIsSelected );
	virtual bool isSelected() const;

protected:
	// Get selected rect.
	virtual void getSelectedRect( GDT_Edit_Point &a_StartPoint, GDT_Edit_Point &a_EndPoint ) const;

	// Load elements from representation data.
	virtual void loadFromRepData();

	// Set simulate enums for controls.
	void setSimulateEnumesForControls();

protected:
	// Control representation object.
	GDTEditableControlRepresentation *m_pControlRepres;

	// GDT editing engine.
	GDTEditingEngine *m_pGDTEditingEngine;

	// Working area window.
	WorkingAreaWindow *m_pWorkingAreaWindow;

	// Unique ID.
	GDT_EDIT_INT m_iID;

	// Name of object.
	std::string m_strName;

	// Tool tip data.
	std::string m_strToolTip;

	// Supported chars count.
	GDT_EDIT_INT m_CharsCount;

	// Simulation enums data.
	std::string m_strSimulateEnums;

	// Simulation enums data for controls.
	std::string m_strSimulateEnumsForControls;

	// Visibility checker.
	bool m_bIsVisible;

	// Tag data.
	std::string m_strTagData;

	// Text string.
	std::string m_strTextString;

	// Color index.
	Color_Index m_ColorInrex;

	// Line style.
	Line_Style m_LineStyle;

	// Line width.
	unsigned int m_uiLineWidth;

	// Filling checker
	bool m_bFill;

	// Text font family index.
	Font_Family m_TextFontFam;

	// Font points.
	int m_uiTextFontPoints;

	// Sub object checker.
	bool m_bIsSubObject;

	// Count of supported states.
	int m_iCountOfStates;

	// Current state.
	int m_iCurrentState;

	// Selection checker.
	bool m_bIsSelected;

	// Check if object in moving mode.
	bool m_bMovingMode;

	// CHeck if object in resizing mode.
	bool m_bResizingMode;

	// Highlighting checker.
	bool m_bHighlightChecker;

	// Checker to take into account shift point on create.
	bool m_bAllowShiftPointOnCreateChecker;
};

} // namespace GDTEditor
