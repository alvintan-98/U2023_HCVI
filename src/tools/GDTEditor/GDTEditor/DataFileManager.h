#pragma once

#include "GDTEditableObject.h"

#include <string>
#include <vector>

namespace GDTEditor
{

class WorkingAreaWindow;
class DataStructure;
class GDTEditingEngine;

typedef std::vector<std::string> DataOfEditableObjects_t;
typedef DataOfEditableObjects_t::iterator DataOfEditableObjectsIter_t;
typedef DataOfEditableObjects_t::const_iterator DataOfEditableObjectsConstIter_t;

class DataFileManager
{

public:
	// Default constructor.
	DataFileManager();

	// Destructor.
	~DataFileManager();

	// Load.
	void load( WorkingAreaWindow *a_pWorkingArea,
			   GDTEditingEngine *a_pEditingEngine,
			   DataStructure *a_pDataStructure,
			   const std::string &a_strDataString,
			   const GDT_Edit_Point &a_ShiftPoint =
			   GDT_Edit_Point( 0.0, 0.0 ),
			   bool a_bIncrementID = true );

	// Save.
	void save( DataStructure *a_pDataStructure,
			   std::string &a_strDataString,
			   bool a_bSelected = false,
			   bool a_bFromCopyCut = false );

protected:
	// Loading.

	// Separate the base data string to controls and pictures sub strings.
	void separateToControlsAndPicturesData( const std::string &a_strDataString,
											std::string &a_strControlsData,
											std::string &a_strPicturesData );

	// Function to combine data of controls and custom controls and return corresponding containers.
	void combineControlsAndCustomControls( const std::string &a_strControlsData,
										   DataOfEditableObjects_t &a_ControlsCont,
										   DataOfEditableObjects_t &a_CustomControlsCont );

	// Function to combine data of pictures and elements.
	void combinePicturesAndElements( const std::string &a_strPicturesData,
									 DataOfEditableObjects_t &a_PicturesCont,
									 DataOfEditableObjects_t &a_ElemsCont );

	// Function to combine elements.
	void combineElements( const std::string &a_strElemsData,
						  DataOfEditableObjects_t &a_ElemsCont );

	// Function to create controls.
	void createControls( DataOfEditableObjects_t &a_ControlsCont,
						 WorkingAreaWindow *a_pWorkingArea,
						 GDTEditingEngine *a_pEditingEngine,
						 DataStructure *a_pDataStructure,
						 bool a_bIncrementID = true );

	// Function to create custom controls.
	void createCustomControls( DataOfEditableObjects_t &a_CustomControlsCont,
							   WorkingAreaWindow *a_pWorkingArea,
							   GDTEditingEngine *a_pEditingEngine,
							   DataStructure *a_pDataStructure,
							   bool a_bIncrementID = true );

	// Function to create pictures.
	void createPictures( DataOfEditableObjects_t &a_PicturesCont,
						 WorkingAreaWindow *a_pWorkingArea,
						 GDTEditingEngine *a_pEditingEngine,
						 DataStructure *a_pDataStructure,
						 bool a_bIncrementID = true );

	// Function to create elements.
	void createElems( DataOfEditableObjects_t &a_ElemsCont,
					  WorkingAreaWindow *a_pWorkingArea,
					  GDTEditingEngine *a_pEditingEngine,
					  DataStructure *a_pDataStructure,
					  bool a_bIncrementID = true );

	// Function to create objects.
	void createObjects( DataOfEditableObjects_t &a_ObjectsCont,
						WorkingAreaWindow *a_pWorkingArea,
						GDTEditingEngine *a_pEditingEngine,
						DataStructure *a_pDataStructure,
						Control_Family_Type a_FamilyType,
						bool a_bAddToStructure = true,
						bool a_bIncrementID = true );

	// Separate custom objects to simple elements.
	void separateCustomObjectToElements( const DataOfEditableObjects_t &a_CustomObjectsCont,
										 DataOfEditableObjects_t &a_CustomElementsCont,
										 Control_Family_Type a_FamType );

	// Get current state from data string.
	int getCurrentStateFromDataString( const std::string &a_strDataString );

	// Get current state elements from custom control data string.
	std::string getCurrentStateElements( const std::string &a_strDataString, int a_iCurState );

	// Get shift point from data string.
	GDT_Edit_Point getShiftPointFromDataString( const std::string a_strDataString, Control_Family_Type a_FamType );

	// Change single coordinate.
	void changeSigleCoordinate( std::string &a_strDataString, GDT_EDIT_DOUBLE a_Shift,
								const std::string &a_strOpenTag, const std::string &a_strCloseTag );

	// Change coordinates by shift point in data string.
	void changeCoordsByShiftPoint( std::string &a_strDataString, const GDT_Edit_Point &a_ShiftPoint );

protected:
	// Created objects container.
	GDTEditableObjectsCont_t m_CreatedObjectsCont;

	// Loading shift point.
	GDT_Edit_Point m_LoadingShiftPoint;
};

} // namespace GDTEditor
