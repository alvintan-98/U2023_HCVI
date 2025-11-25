#include "GDTEditableObject.h"

#include <algorithm>
#include <stdio.h>

namespace GDTEditor
{

// Constructor.
ErrorProcessor::ErrorProcessor( const std::string &a_strErrorCode )
: m_strErrorCode( a_strErrorCode )
{
}

// Function to returns error code.
const std::string&
ErrorProcessor::getErrorCode() const
{
	return m_strErrorCode;
}

// Rounding function.
GDT_EDIT_INT g_roundToInt( GDT_EDIT_DOUBLE a_dData )
{
	return (GDT_EDIT_INT)(a_dData);
}

// Doubles compare function.
bool g_isDoublesEquale( GDT_EDIT_DOUBLE a_dNum1, GDT_EDIT_DOUBLE a_dNum2 )
{
	return (a_dNum1 == a_dNum2);
}

// Calculates and returns rectangle based on received points and offset.
wxRect g_getRectangleByPoints( const wxPoint &a_StartPoint,
							   const wxPoint &a_EndPoint,
							   GDT_EDIT_DOUBLE a_Offset,
							   bool a_bInflate )
{
	wxRect updateRectangle;

	// Normalize points.
	int iMinX;
	int iMinY;
	int iMaxX;
	int iMaxY;

	// Get maximal and minimal coordinates of rectangle.
	iMinX = gdt_edit_min( a_StartPoint.x, a_EndPoint.x );
	iMinY = gdt_edit_min( a_StartPoint.y, a_EndPoint.y );
	iMaxX = gdt_edit_max( a_StartPoint.x, a_EndPoint.x );
	iMaxY = gdt_edit_max( a_StartPoint.y, a_EndPoint.y );

	wxPoint startPoint;
	wxPoint endPoint;

	// Set new coordinates.
	startPoint.x = iMinX;
	startPoint.y = iMinY;
	endPoint.x = iMaxX;
	endPoint.y = iMaxY;

	updateRectangle.SetX( g_roundToInt( gdt_edit_min( startPoint.x, endPoint.x ) - a_Offset ) );
	updateRectangle.SetY( g_roundToInt( gdt_edit_min( startPoint.y, endPoint.y ) - a_Offset ) );
	updateRectangle.SetWidth( g_roundToInt( abs( startPoint.x - endPoint.x ) + 2 * a_Offset ) );
	updateRectangle.SetHeight( g_roundToInt( abs( startPoint.y - endPoint.y ) + 2 * a_Offset ) );

	if( a_bInflate )
	{
		if( updateRectangle.GetWidth() == 0 )
			updateRectangle.Inflate( g_roundToInt( UPDATE_OFFSET ), 0 );
		if( updateRectangle.GetHeight() == 0 )
			updateRectangle.Inflate( 0, g_roundToInt( UPDATE_OFFSET ) );
	}

	return updateRectangle;
}

// Calculate and return update rectangle.
wxRect g_getUpdateRect( GDTEditableObject *a_pObject,
					    GDT_EDIT_DOUBLE a_Offset,
						bool a_bInflate )
{
	if( !a_pObject )
		return wxRect( 0, 0, 0, 0 );

	GDT_Edit_Point startCoords = a_pObject->getStartCoords();
	GDT_Edit_Point endCoords = a_pObject->getEndCoords();

	if( a_pObject->getCenteredShapeChecker() )
	{
		startCoords -= a_pObject->getShiftPoint();
		endCoords = GDT_Edit_Point( startCoords.x() + a_pObject->getWidth(),
									startCoords.y() + a_pObject->getHeight() );
	}

	return g_getRectangleByPoints( startCoords, endCoords, a_Offset, a_bInflate );
}

// Convert std::string to wxString.
wxString g_stdStr2wxStr( const std::string &a_strStdStr )
{
	wxString strWxStr;
	wxMBConvUTF8 *pWxConv= new wxMBConvUTF8();
	strWxStr = wxString( pWxConv->cMB2WC( a_strStdStr.c_str() ), wxConvUTF8 );
	delete pWxConv;
	if( strWxStr.length() == 0 )
		strWxStr = wxString( wxString::FromAscii( a_strStdStr.c_str() ) );
	return strWxStr;
}

// Convert wxString to std::string.
std::string g_wxStr2stdStr( const wxString &a_strWxStr )
{
	std::string strStdStr;
	if( a_strWxStr.wxString::IsAscii())
	{
		strStdStr = a_strWxStr.wxString::ToAscii();
	}
	else
	{
		const wxWX2MBbuf tmpBuf = wxConvCurrent->cWX2MB( a_strWxStr );
		strStdStr = std::string( (const char*)tmpBuf, strlen( (const char*)tmpBuf ) );
	}
	return strStdStr;
}

/*
	Function to get sub string of string based on open and close tags
	and current index. Function will return new index.
*/
std::string::size_type g_getSubString( const std::string &a_strString,
									   const std::string &a_strOpenTag,
									   const std::string &a_strCloseTag,
									   std::string::size_type a_CurrentPos,
									   std::string &a_strSubString )
{
	a_strSubString.clear();

	std::string::size_type startPos;
	std::string::size_type endPos;

	// Find open tag.
	startPos = a_strString.find( a_strOpenTag, a_CurrentPos );
	if( startPos == std::string::npos )
		return startPos;
	startPos += a_strOpenTag.size();

	// Find close tag.
	endPos = a_strString.find( a_strCloseTag, startPos );
	if( endPos == std::string::npos )
		return endPos;

	// Get sub string.
	a_strSubString = a_strString.substr( startPos, endPos - startPos );

	return endPos;
}

// Function to separate string to sub strings based on received separator.
void g_separateStringToSubStrings( const std::string &a_strData,
								   SubStringsCont_t &a_SubStringsCont,
								   char a_cSeparator )
{
	// Copy data.
	std::string strData = a_strData;

	a_SubStringsCont.clear();

	while( strData.empty() == false )
	{
		// Find first separating symbol.
		// This symbol can be first. If not then we will try to get first name before symbol.
		std::basic_string<char>::size_type iIndex = strData.find( a_cSeparator );

		if( iIndex == 0 )
		{
			// If symbol is first just erase it and found next.
			strData.erase( 0, 1 );
			iIndex = strData.find( a_cSeparator );
		}

		std::string strSubString;
		if( iIndex != std::basic_string<char>::npos ) 
		{
			// Get current sub string.
			strSubString = strData.substr( 0, iIndex );
			// Erase sub string and symbol from data.
			strData.erase( 0, iIndex + 1 );
		}
		else
		{
			// If there is no such kind of symbol then set the string as current sub string.
			strSubString = strData;
			strData.erase();
		}

		// Check if sub string is not empty add it to sub strings list.
		if( !strSubString.empty() )
		{
			a_SubStringsCont.push_back( strSubString );
		}
	}
}

// Remove substring from string.
void g_removeSubStringFromString( std::string &a_strModifiedString,
								  char a_cFirstSymb, char a_cSecondSymb )
{
	std::string::size_type curPos = 0;
	std::string::size_type endPos = 0;

	while( curPos != std::string::npos )
	{
		// Find current first symbol.
		curPos = a_strModifiedString.find( a_cFirstSymb, curPos );
		// If simulation enums string contains this symbol continue to delete substring from it to , symbol.
		if( curPos != std::string::npos )
		{
			// Try to find current second symbol.
			endPos = a_strModifiedString.find( a_cSecondSymb, curPos );

			// Remove substring from simulation enums string.
			if( endPos != std::string::npos )
			{
				a_strModifiedString.erase( curPos, endPos - curPos );
			}
			else
			{
				a_strModifiedString.erase( curPos, a_strModifiedString.size() - curPos );
			}
		}
	}
}

// Make string case sensitive.
void g_makeStringCaseSensitive( const std::string &a_strOriginal,
							    std::string &a_strConverted )
{
	a_strConverted = a_strOriginal;

	if( a_strOriginal.empty() )
		return;

	std::transform( a_strOriginal.begin(), a_strOriginal.end(),
					a_strConverted.begin(), tolower );

	*(a_strConverted.begin()) = toupper( *a_strOriginal.begin() );

	if( a_strConverted == "Pushbutton" )
		a_strConverted = Cntrl_Type_PushButton;
	else if( a_strConverted == "Checkbutton" )
		a_strConverted = Cntrl_Type_CheckButton;
	else if( a_strConverted == "Combobox" )
		a_strConverted = Cntrl_Type_ComboBox;
	else if( a_strConverted == "Spintext" )
		a_strConverted = Cntrl_Type_SpinText;
}

// Check if file is writable.
bool g_isFileWritable( const std::string &a_strFilePath )
{
	FILE *pFile = fopen( a_strFilePath.c_str(), "a" );
	return (pFile != GDT_NULL);

	// return (access(a_strFilePath.c_str(), W_OK) != -1);
}

// Removes prefix from string.
void g_removePrefixFromString( std::string &a_strData, Library_Location_Checker &a_LocationChecker )
{
	std::string strPrefixGlobal = GLOBAL_LIB_PREFIX;
	std::string strPrefixLocal = LOCAL_LIB_PREFIX;
	std::string strPrefix;

	a_LocationChecker = no_library;

	// Try to find prefix.
	std::string::size_type searchPos = 0;
	searchPos = a_strData.find( strPrefixGlobal );
	if( searchPos == std::string::npos )
	{
		searchPos = a_strData.find( strPrefixLocal );
		if( searchPos != std::string::npos )
		{
			strPrefix = strPrefixLocal;
			a_LocationChecker = local_library;
		}
		else
		{
			return;
		}
	}
	else
	{
			strPrefix = strPrefixGlobal;
			a_LocationChecker = global_library;
	}

	// Get real data.
	a_strData = a_strData.substr( strPrefix.size(), a_strData.size() - strPrefix.size() );
}

GDT_EDIT_INT g_iControlsCurrID = 0;
GDT_EDIT_INT g_iElementsCurrID = 0;
GDT_EDIT_INT g_iPicturesCurrID = 0;

} // namespace GDTEditor
