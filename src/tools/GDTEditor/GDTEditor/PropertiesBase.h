#pragma once

#include "DataStructure.h"

#include "wx/grid.h"

#include <map>
#include <vector>

#define COLUMN_SIZE							120
#define COLUMN_SIZE_NUMBER					50
#define COLUMN_SIZE_STRING					120
#define COLUMN_SIZE_BOOL					40
#define COLUMN_SIZE_CHOICE					50
#define COLUMN_LABEL_SIZE					20
#define ROW_SIZE							20
#define ROW_LABEL_SIZE						110
#define ROW_LABEL_INCREASING_SIZE			10

#define NEW_EDIT_TYPE_CODE

namespace GDTEditor
{
	class WorkingAreaWindow;
	class CommandEngine;
	class GDTEditableObject;
}

class PropertiesBase : public wxGrid
{

typedef std::set<GDTEditor::Editable_Property> EditablePropTypeCont_t;
typedef EditablePropTypeCont_t::iterator EditablePropTypeContIter_t;
typedef EditablePropTypeCont_t::const_iterator EditablePropTypeContConstIter_t;

public:

enum PropertiesTypes{ no_prop, controls_prop, graphics_prop, components_prop };

protected:

enum PropertyObjectType{ controls_property_object, global_property_object };

enum CoordsSizezType{ x1_type, y1_type, x2_type, y2_type, width_type, height_type };

typedef std::map<GDTEditor::Editable_Property, int> PropTypeToIndexCont_t;
typedef PropTypeToIndexCont_t::iterator PropTypeToIndexContIter_t;
typedef PropTypeToIndexCont_t::const_iterator PropTypeToIndexContConstIter_t;

typedef std::map<GDTEditor::GDTEditableObject*, int> ObjectToIndexCont_t;
typedef ObjectToIndexCont_t::iterator ObjectToIndexContIter_t;
typedef ObjectToIndexCont_t::const_iterator ObjectToIndexContConstIter_t;

// Static function to find property type of given row index.
template <class T>
class CheckIndexInContainer
{
public:
	CheckIndexInContainer( int a_iIndex )
		: m_iIndex( a_iIndex )
	{
	}

	bool operator()( std::pair<T, int> a_Data ) const
	{
		if( a_Data.second == m_iIndex )
			return true;
		return false;
	}

private:
	int m_iIndex;
};

public:
	// Constructor.
	PropertiesBase( wxWindow *a_pParent, wxWindowID a_ID,
					PropertiesTypes a_PropType = no_prop,
					const wxPoint &a_Pos = wxDefaultPosition,
					const wxSize &a_Size = wxDefaultSize,
					signed int a_Style = wxWANTS_CHARS,
					const wxString &a_strName = wxPanelNameStr );
	// Destructor.
	~PropertiesBase();

	// Create column and set size.
	virtual void Initialize();

	// Set editable controls from received container.
	virtual void SetEditableControls( const GDTEditor::GDTEditableControlsCont_t &a_ObjectsCont );

	// Set editable custom controls from received container.
	virtual void SetEditableCustomControls( const GDTEditor::GDTEditableCustControlsCont_t &a_ObjectsCont );

	// Set editable DC elements from received container.
	virtual void SetEditableDCElems( const GDTEditor::GDTEditableDCElemsCont_t &a_ObjectsCont );

	// Set editable DC pictures from received container.
	virtual void SetEditableDCPictures( const GDTEditor::GDTEditableDCPicturesCont_t &a_ObjectsCont );

	// Set editable object.
	virtual void SetEditableObject( GDTEditor::GDTEditableObject *a_pObject = GDT_NULL,
									GDTEditor::Editable_Property a_PropType = GDTEditor::no_prop );

	// Set editable objects container.
	virtual void SetEditableObjects( const GDTEditor::GDTEditableObjectsCont_t a_ObjectsCont,
									 GDTEditor::Editable_Property a_PropType = GDTEditor::no_prop );

	// Delete data of received object.
	virtual void DeleteDataOfObject( GDTEditor::GDTEditableObject *a_pObject );

	// Delete all data.
	virtual void DeleteAllData();

	// Set working area.
	void SetWorkingArea( GDTEditor::WorkingAreaWindow *a_pWorkingArea );

protected:
	// Returns editable property based on received row and column indexes.
	virtual GDTEditor::Editable_Property GetEditableProperty( int a_iRowIndex, int a_iColIndex );

	// Get row and column indexes based on received editable property.
	virtual void GetIndexesOfType( GDTEditor::Editable_Property a_PropType, int &a_iRowIndex, int &a_iColIndex );

	// Set current editable object by received index.
	virtual void SetCurrentObject( int a_iIndex );

	// Create properties data based on current editable object.
	virtual void CreatePropertiesData();

	// Destroy rows and data of them.
	virtual void DestroyAllData();

	// Select changed object.
	virtual void SelectCurrentObject();

	// Process cells changing event.
	void OnCellValueChanged( wxGridEvent &a_Event );

	// Process cells editor shown event.
	void OnCellEditorShown( wxGridEvent &a_Event );

	// Process cells editor hidden event.
	void OnCellEditorHidden( wxGridEvent &a_Event );

	// Change property value based on current editable object and received property type.
	void ChangePropertyValue( GDTEditor::Editable_Property a_PropType );

	// Set data in property or call corresponding command.

	// Set name.
	void SetName( int a_iRowIndex, int a_iColIndex,
				  bool a_bCallCommand = false,
				  const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set x1.
	void SetX1( int a_iRowIndex, int a_iColIndex,
				bool a_bCallCommand = false,
				const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set y1.
	void SetY1( int a_iRowIndex, int a_iColIndex,
				bool a_bCallCommand = false,
				const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set x2.
	void SetX2( int a_iRowIndex, int a_iColIndex,
				bool a_bCallCommand = false,
				const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set y2.
	void SetY2( int a_iRowIndex, int a_iColIndex,
				bool a_bCallCommand = false,
				const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set tool tip.
	void SetToolTip( int a_iRowIndex, int a_iColIndex,
					 bool a_bCallCommand = false,
					 const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set width.
	void SetWidth( int a_iRowIndex, int a_iColIndex,
				   bool a_bCallCommand = false,
				   const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set height.
	void SetHeight( int a_iRowIndex, int a_iColIndex,
					bool a_bCallCommand = false,
					const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set combobox chars count.
	void SetComboCharsCount( int a_iRowIndex, int a_iColIndex,
							 bool a_bCallCommand = false,
							 const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set simulate enums.
	void SetSimulateEnums( int a_iRowIndex, int a_iColIndex,
						   bool a_bCallCommand = false,
						   const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set custom state.
	void SetCustomState( int a_iRowIndex, int a_iColIndex,
						 bool a_bCallCommand = false,
						 const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set offset x.
	void SetOffsetX( int a_iRowIndex, int a_iColIndex,
					 bool a_bCallCommand = false,
					 const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set offset y.
	void SetOffsetY( int a_iRowIndex, int a_iColIndex,
					 bool a_bCallCommand = false,
					 const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set visibility.
	void SetVisibility( int a_iRowIndex, int a_iColIndex,
						bool a_bCallCommand = false,
						const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set color.
	void SetColor( int a_iRowIndex, int a_iColIndex,
				   bool a_bCallCommand = false,
				   const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set line style.
	void SetLineStyle( int a_iRowIndex, int a_iColIndex,
					   bool a_bCallCommand = false,
					   const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set line width.
	void SetLineWidth( int a_iRowIndex, int a_iColIndex,
					   bool a_bCallCommand = false,
					   const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set filling.
	void SetFilling( int a_iRowIndex, int a_iColIndex,
					 bool a_bCallCommand = false,
					 const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set text string.
	void SetTextString( int a_iRowIndex, int a_iColIndex,
						bool a_bCallCommand = false,
						const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set text font.
	void SetTextFont( int a_iRowIndex, int a_iColIndex,
					  bool a_bCallCommand = false,
					  const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set text points.
	void SetTextPoints( int a_iRowIndex, int a_iColIndex,
						bool a_bCallCommand = false,
						const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Set tag.
	void SetTag( int a_iRowIndex, int a_iColIndex,
				 bool a_bCallCommand = false,
				 const wxString &a_strValue = GDT_EMPTY_WX_STRING );

	// Call command to change coordinates or sizes.
	void ChangeCoordsOrSizes( const wxString &a_strValue,
							  CoordsSizezType a_Type );

	// Intersect received editable data container with existing.
	void IntersectEditableDataContainers( const GDTEditor::EditableDataTypesCont_t &a_EditableDataTypeCont );

#ifdef NEW_EDIT_TYPE_CODE
	// Initialize editable data type container.
	void InitEditableDataTypeCont();

	// Check if received editable data is included in existing data container.
	bool IsEditableDataTypeExists( GDTEditor::Editable_Property a_EditableDataType );
#else
	// Check if received editable data is included in existing data container.
	bool IsEditableDataTypeExists( GDTEditor::Editable_Data_Of_Controls a_EditableDataType );
#endif

	// Calls when edit control is hidden.
	virtual void EditControlHidden();

protected:
	// Properties type.
	PropertiesTypes m_PropType;

	// Working area.
	GDTEditor::WorkingAreaWindow *m_pWorkingArea;

	// Command engine.
	GDTEditor::CommandEngine *m_pCommandEngine;

	// Current editable object.
	GDTEditor::GDTEditableObject *m_pCurrentObject;

	// Container from property type to index.
	PropTypeToIndexCont_t m_FromPropTypeToIndexCont;

	// Property object type.
	PropertyObjectType m_ObjType;

	// Editable objects container.
	GDTEditor::GDTEditableObjectsCont_t m_ObjectsCont;

#ifdef NEW_EDIT_TYPE_CODE
	// Container of editable data of object.
	EditablePropTypeCont_t m_EditableDataTypeCont;

	// Checkers for controls and elements coordinates.
	bool m_bControlCoordsExists;
	bool m_bElementCoordsExists;
#else
	// Container of editable data of objects.
	GDTEditor::EditableDataTypesCont_t m_EditableDataTypeCont;
#endif

	// Checker to ignoring 0.
	bool m_bIgnore0Checker;
};
