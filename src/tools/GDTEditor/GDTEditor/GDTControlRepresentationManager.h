#pragma once

#include "GDTEditableControlRepresentation.h"

#include <map>
#include <vector>
#include <string>
#include <algorithm>

namespace GDTEditor
{

class GDTEditableControlRepresentation;

class GDTControlRepresentationManager
{
public:
	typedef std::vector<GDTEditableControlRepresentation*> RepresentationsCont_t;
	typedef RepresentationsCont_t::iterator RepresentationsContIter_t;
	typedef RepresentationsCont_t::const_iterator RepresentationsContConstIter_t;

private:
	typedef std::map<std::string, GDTEditableControlRepresentation*> TypeToRepresentationCont_t;
	typedef TypeToRepresentationCont_t::iterator TypeToRepresentationIter_t;
	typedef TypeToRepresentationCont_t::const_iterator TypeToRepresentationConstIter_t;

	typedef std::vector<std::string> ObjectNamesCon_t;
	typedef ObjectNamesCon_t::iterator ObjectNamesConIter_t;
	typedef ObjectNamesCon_t::const_iterator ObjectNamesConConstIter_t;

	// Static function to destroy representation data.
	static void destroyRepresentationsData( std::pair<std::string, GDTEditableControlRepresentation*> a_Data )
	{
		delete a_Data.second;
		a_Data.second = GDT_NULL;
	}

	// Static function to destroy representation data.
	static void destroyRemovableReprData( GDTEditableControlRepresentation *a_pRepData )
	{
		delete a_pRepData;
		a_pRepData = GDT_NULL;
	}

	// Functor to find representation data from container.
	class FindRepByObjName
	{
	public:
		FindRepByObjName( const std::string &a_strObjName )
			: m_strObjName( a_strObjName )
		{
		}

		bool operator()( const GDTEditableControlRepresentation* a_pRepData ) const
		{
			if( !a_pRepData )
				return false;

			return (a_pRepData->getName() == m_strObjName);
		}

	private:
		std::string m_strObjName;
	};

	class RemoveDataFromCont
	{
	public:
		RemoveDataFromCont( const ObjectNamesCon_t &a_ObjNamesCont )
			: m_ObjNamesCont( a_ObjNamesCont )
		{
		}

		bool operator()( GDTEditableControlRepresentation* a_pRepData ) const
		{
			if( !a_pRepData )
				return false;

			return (std::find( m_ObjNamesCont.begin(),
							   m_ObjNamesCont.end(),
							   a_pRepData->getName() ) ==
					m_ObjNamesCont.end());
		}

	private:
		ObjectNamesCon_t m_ObjNamesCont;
	};

	class RemoveSeparatorsFromString
	{
	public:
		RemoveSeparatorsFromString()
		{
		}

		bool operator()( char a_cData ) const
		{
			return ((a_cData == ' ') || (a_cData == '\t') || (a_cData == '\n'));
		}
	};

public:
	// Default constructor.
	GDTControlRepresentationManager();
	// Destructor.
	~GDTControlRepresentationManager();

	// Get representation data by received type.
	const GDTEditableControlRepresentation* getRepresentationData( const std::string &a_strType ) const;

	// Functions to return containers of representations data.`
	const RepresentationsCont_t& getControlsRepDataCont() const;
	const RepresentationsCont_t& getCustControlsRepDataCont() const;
	const RepresentationsCont_t& getDCElemsRepDataCont() const;
	const RepresentationsCont_t& getDCPicturesRepDataCont() const;

	// Save data in custom controls library.
	void saveDataInCustomControlsLibrary( const std::string &a_strData,
										  const std::string &a_strName,
										  bool a_bLocation,
										  Control_Family_Type a_FamType );

	// Remove data from custom controls library.
	void removeDataFromCustomControlsLibrary( const std::string &a_strName,
											  Control_Family_Type a_FamType,
											  Library_Location_Checker a_LibraryLocation,
											  bool &a_bGlobalRestored );

	// Reload data from library file.
	void reloadDataFromLibraryFile();

	// Return library path based on received variable: for true global path, for false local.
	wxString getLibraryPath( bool a_bLocation = true ) const;

private:
	// Creates representation data.
	void createRepresentationData();

	// Load data from library file.
	void loadDataFromLibraryFile( const wxString a_strFilePath, bool a_bLocation = true );

	// Create custom controls.
	void createCustomControls( const std::string &a_strCustControlsData, bool a_bLocation = true );

	// Create DC pictures.
	void createDCPictures( const std::string &a_strDCPicturesData, bool a_bLocation = true );

	// Returns representation data by object name.
	GDTEditableControlRepresentation* getRepresentationDataByName( const RepresentationsCont_t &a_RepDatCont,
																   const std::string &a_strObjName ) const;

	// Get file data.
	std::string getFileData( bool a_bLocation = true ) const;

	// Set file data.
	void setFileData( const std::string &a_strData, bool a_bLocation = true ) const;

	// Get boundary positions of searched string.
	// Return true if string is found.
	bool getBoundaryPositionsOfString( std::string::size_type &a_StartPos,
									   std::string::size_type &a_EndPos,
									   const std::string &a_strSearchedString,
									   const std::string &a_strDataString,
									   Control_Family_Type a_FamType ) const;

	// Calculate position where new data can be added.
	std::string::size_type calculatePositionForNewData( const std::string &a_strDataString,
														Control_Family_Type a_FamType ) const;
private:
	// Container from type to editable controls representation data.
	TypeToRepresentationCont_t m_TypeToRepDataCont;

	// Containers of representations separated by types.
	RepresentationsCont_t m_ControlsRepDataCont;
	RepresentationsCont_t m_CustControlsRepDataCont;
	RepresentationsCont_t m_DCElemsRepDataCont;
	RepresentationsCont_t m_DCPicturesRepDataCont;

	// Removable representation data container.
	RepresentationsCont_t m_RemovableRepDataCont;

	// Names of custom objects read from libraries.
	ObjectNamesCon_t m_CustomControlsNamesCont;
	ObjectNamesCon_t m_DCPicturesNamesCont;
};

} // namespace GDTEditor
