#pragma once

#include "PropertiesBase.h"

#include <vector>

class DataKeeping
{
	typedef std::list< std::pair<GDTEditor::GDTEditableObject*, wxString> > DataCont_t;
	typedef DataCont_t::iterator DataContIter_t;
	typedef DataCont_t::const_iterator DataContConstIter_t;

	typedef std::vector<wxString> ValueCont_t;
	typedef ValueCont_t::iterator ValueContIter_t;
	typedef ValueCont_t::const_iterator ValueContConstIter_t;

	class FindValueFunctor
	{
	public:
		FindValueFunctor( const wxString &a_strValue )
			: m_strValue( a_strValue )
		{
		}

		bool operator()( std::pair<GDTEditor::GDTEditableObject*, wxString> a_Data )
		{
			return (a_Data.second == m_strValue);
		}

	private:
		wxString m_strValue;
	};

	static bool numericStringCompare( const wxString &a_str1, const wxString &a_str2 );

public:
	typedef std::vector<GDTEditor::GDTEditableObject*> ObjectsCont_t;
	typedef ObjectsCont_t::iterator ObjectsContIter_t;
	typedef ObjectsCont_t::const_iterator ObjectsContConstIter_t;

public:
	// Default constructor.
	DataKeeping();
	// Destructor.
	~DataKeeping();

	// Adds the object pointer and column value to container.
	void addData( GDTEditor::GDTEditableObject *a_pObject, const wxString &a_strValue );

	// Sorts values and returns sorted container of objects pointers.
	ObjectsCont_t sortData();

	// Clears the data containers in class.
	void clearData();

private:
	// Container for main data keeping.
	DataCont_t m_DataCont;

	// Container to keeping values
	ValueCont_t m_ValueCont;
};

class PropertiesGlobal : public PropertiesBase
{

typedef std::vector<GDTEditor::Editable_Property> PropTypesCont_t;
typedef PropTypesCont_t::iterator PropTypesContIter_t;
typedef PropTypesCont_t::const_iterator PropTypesContConstIter_t;

typedef std::map<GDTEditor::Editable_Property, wxString> PropTypeToCaptionCont_t;
typedef PropTypeToCaptionCont_t::iterator PropTypeToCaptionContIter_t;
typedef PropTypeToCaptionCont_t::const_iterator PropTypeToCaptionContConstIter_t;

// Functor to change selected rows container.
class ChangeSelectedRowsContainer
{
public:
	ChangeSelectedRowsContainer( const wxArrayInt &a_CompareCont )
		: m_CompareCont( a_CompareCont )
	{
	}

	bool operator()( int a_iData );

private:
	wxArrayInt m_CompareCont;
};

public:
	// Constructor.
	PropertiesGlobal( wxWindow *a_pParent, wxWindowID a_ID,
					  PropertiesTypes a_PropType = no_prop,
					  const wxPoint &a_Pos = wxDefaultPosition,
					  const wxSize &a_Size = wxDefaultSize,
					  signed int a_Style = wxWANTS_CHARS,
					  const wxString &a_strName = wxPanelNameStr );
	// Destructor.
	~PropertiesGlobal();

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

	// Delete data of received object.
	virtual void DeleteDataOfObject( GDTEditor::GDTEditableObject *a_pObject );

	// Select rows of corresponding objects.
	void SelectRowsOfObgects( const GDTEditor::GDTEditableObjectsCont_t &a_ObjectsCont,
							  bool a_bSelect = true );

	// Clear all selections.
	void ClearAllSelections();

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

	// Function to set editable objects container.
	template <class T>
	void SetEditableObjects( const T &a_ObjectsCont );

	// Create controls columns.
	void CreateControlsColumns();

	// Create graphics columns.
	void CreateGraphicsColumns();

	// Create components columns.
	void CreateComponentsColumns();

	// Create columns.
	void CreateColumns( const PropTypesCont_t &a_PropTypesCont );

	// Set cell in read only mode.
	void SetInReadOnly( int a_iRowIndex, int a_iColIndex );

	// Initialize columns captions.
	void InitColumnsCaptions();

	// Set row label size based on received index.
	void SetRowLabelCustomSize( int a_iIndex );

	// Functions to process grid events.
	void OnCellLeftClick( wxGridEvent &a_Event );
	void OnSelectCell( wxGridEvent &a_Event );
	void OnLabelLeftClick( wxGridEvent &a_Event );
	void OnSelectRange( wxGridRangeSelectEvent &a_Event );
	void OnGridKeyDown( wxKeyEvent &a_Event );

	// Process set focus event.
	void OnSetFocus( wxFocusEvent &a_Event );

	// Select or deselect objects.
	void SelectObjects( const GDTEditor::GDTEditableObjectsCont_t &a_ObjectsCont,
						bool a_bSelect = true );

	// Clear selection from properties and objects.
	void ClearSelectionFromPropertiesAndObjects();

	// Get objects container by received indexes container.
	void GetObjectsByIndexes( const wxArrayInt &a_IndexesCont,
							  GDTEditor::GDTEditableObjectsCont_t &a_ObjectsCont ) const;

	// Calls when edit control is hidden.
	virtual void EditControlHidden();

private:
	// Container from editable object to row index.
	ObjectToIndexCont_t m_ObjToIndexCont;

	// Container from property type to column caption.
	PropTypeToCaptionCont_t m_PropTypeToCaptionCont;

	// Container of selected rows indexes.
	wxArrayInt m_SelectedRowsCont;

	// Checker to ignore selection changing.
	bool m_bIgnoreSelectionChanging;
};
