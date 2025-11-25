//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2011 by LTX-Credence.                                               //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module : Guided Programming module for TestTool
// Created: 07 28 2011
// Description:
//             
//
// History:
//            2011/08/29  amovsisy C++ Parser development.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "GpInterfaceImpl.h"
#include "GpIntellisenseImpl.h"
#include "GpDbManagerImpl.h"
#include <iostream> 
#include <fstream> 

//+ #ifdef _WINDOWS
//+ #include "test.h"
//+ extern AppFrame* pTest;
//+ #endif

//DEBUG---------------------------------------------------------------

//#define DEBUG_ENABLE	

			    
#ifdef DEBUG_ENABLE
//#define DEBUG_MAP_FILE_OUT    //DEBUG_FileMap.cpp
//#define DEBUG_LOCAL_MAP_FILE_OUT    //DEBUG_FileLocalMap.cpp
#define DEBUG_PARSED_FILES      //DEBUG_ParsedFiles.txt
//#define DEBUG_OBJECTS_OUT     //DEBUG_Objects.h
//#define DEBUG_FUNC_LIST_OUT   //DEBUG_FuncParams.cpp
//#define DEBUG_DEFS_OUT        //DEBUG_Defs.cpp
//#define DEBUG_IFLIST_OUT      //DEBUG_IfList.cpp
//#define DEBUG_POSITIONS_OUT   //DEBUG_Positions.log
#endif
//END OF DEBUG--------------------------------------------------------

using namespace std;
std::string dummy;
GpIntellisenseImpl::GpIntellisenseImpl(GpInterface *interf, GpDbManagerImpl* dbManager)
: m_pTextGlobalMap()
, m_pTextMap(m_pTextGlobalMap)
, m_pLocalTextMap(m_pTextGlobalMap)
{
    m_interface = interf;
	m_dbManager = dbManager;

	m_iPosStackPtr = 0;
	m_iMapStartPosStack[m_iPosStackPtr] = 0;
	m_intInheritanceAccess = GpDbManager::INHERITANCE_PUBLIC;  // SPR 166443 valgrind uninit condition
	InitKeywords();
}

GpIntellisenseImpl::GpIntellisenseImpl(const GpIntellisenseImpl& gpIntel)   //SPR160924
: m_pTextGlobalMap(gpIntel.m_pTextGlobalMap)
, m_pTextMap(m_pTextGlobalMap)
, m_pLocalTextMap(m_pTextGlobalMap)
{
	if (&gpIntel == this) return;
	m_interface = gpIntel.m_interface;
	m_dbManager = gpIntel.m_dbManager;

	m_iPosStackPtr = 0;
	m_iMapStartPosStack[m_iPosStackPtr] = 0;
	m_intInheritanceAccess = gpIntel.m_intInheritanceAccess;
	InitKeywords();
}

GpIntellisenseImpl& GpIntellisenseImpl::operator=(const GpIntellisenseImpl &gpIntel) //SPR160924
{
	if (&gpIntel == this) return *this;
    m_interface = gpIntel.m_interface;
	m_dbManager = gpIntel.m_dbManager;

	m_pTextGlobalMap = gpIntel.m_pTextGlobalMap;
	m_iPosStackPtr = 0;
	m_iMapStartPosStack[m_iPosStackPtr] = 0;
	InitKeywords();
	m_intInheritanceAccess = gpIntel.m_intInheritanceAccess;
    return *this;

}

GpIntellisenseImpl::~GpIntellisenseImpl()
{
}

void GpIntellisenseImpl::InitKeywords()
{
m_mapKeywords["and"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["and_eq"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["alignas"]			= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["alignof"]			= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["asm"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["auto"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["bitand"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["bitor"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["bool"]				= KWORD_ANY					 | KWORD_TYPE;
m_mapKeywords["break"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["case"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["catch"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["char"]				= KWORD_ANY					 | KWORD_TYPE;
m_mapKeywords["char16_t"]			= KWORD_ANY					 | KWORD_TYPE;
m_mapKeywords["char32_t"]			= KWORD_ANY					 | KWORD_TYPE;
m_mapKeywords["class"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["compl"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["const"]				= KWORD_ANY					 | KWORD_TYPE  | NOT_SELF_SUFFICIENT | KWORD_CONST;
m_mapKeywords["constexpr"]			= KWORD_ANY; //?????????
m_mapKeywords["const_cast"]			= KWORD_ANY;
m_mapKeywords["continue"]			= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["decltype"]			= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["default"]			= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["delete"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["double"]				= KWORD_ANY					 | KWORD_TYPE;
m_mapKeywords["dynamic_cast"]		= KWORD_ANY;
m_mapKeywords["else"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["enum"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["explicit"]			= KWORD_ANY;
m_mapKeywords["export"]				= KWORD_ANY;
m_mapKeywords["extern"]				= KWORD_ANY					 | KWORD_TYPE | NOT_SELF_SUFFICIENT;
m_mapKeywords["false"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["float"]				= KWORD_ANY					 | KWORD_TYPE;
m_mapKeywords["for"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["friend"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["goto"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["if"]					= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["inline"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["int"]				= KWORD_ANY					 | KWORD_TYPE;
m_mapKeywords["long"]				= KWORD_ANY					 | KWORD_TYPE;
m_mapKeywords["mutable"]			= KWORD_ANY					 | KWORD_TYPE;
m_mapKeywords["namespace"]			= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["new"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["noexcept"]			= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["not"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["not_eq"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["nullptr"]			= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["operator"]			= KWORD_ANY;
m_mapKeywords["or"]					= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["or_eq"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["private"]			= KWORD_ANY | KWORD_NOT_TYPE | KWORD_VISIBILITY;
m_mapKeywords["protected"]			= KWORD_ANY | KWORD_NOT_TYPE | KWORD_VISIBILITY;
m_mapKeywords["public"]				= KWORD_ANY | KWORD_NOT_TYPE | KWORD_VISIBILITY;
m_mapKeywords["register"]			= KWORD_ANY;
m_mapKeywords["reinterpret_cast"]	= KWORD_ANY;
m_mapKeywords["return"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["short"]				= KWORD_ANY					 | KWORD_TYPE;
m_mapKeywords["signed"]				= KWORD_ANY					 | KWORD_TYPE;
m_mapKeywords["sizeof"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["static"]				= KWORD_ANY					 | KWORD_TYPE  | NOT_SELF_SUFFICIENT;
m_mapKeywords["static_assert"]		= KWORD_ANY;
m_mapKeywords["static_cast"]		= KWORD_ANY;
m_mapKeywords["struct"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["switch"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["template"]			= KWORD_ANY;
m_mapKeywords["this"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["thread_local"]		= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["throw"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["true"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["try"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["typedef"]			= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["typeid"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["typename"]			= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["union"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["unsigned"]			= KWORD_ANY					 | KWORD_TYPE;
m_mapKeywords["using"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["virtual"]			= KWORD_ANY					 | KWORD_TYPE;
m_mapKeywords["void"]				= KWORD_ANY					 | KWORD_TYPE;
m_mapKeywords["volatile"]			= KWORD_ANY					 | KWORD_TYPE;
m_mapKeywords["wchar_t"]			= KWORD_ANY					 | KWORD_TYPE;
m_mapKeywords["while"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["xor"]				= KWORD_ANY | KWORD_NOT_TYPE;
m_mapKeywords["xor_eq"]				= KWORD_ANY | KWORD_NOT_TYPE;
}

//************************************************************************************************************************************
//************************************************************************************************************************************
//************************************************************************************************************************************

void GpIntellisenseImpl::SetCurrentFile(wxCharBuffer& text, int FileSize, std::string& strFileName)
{
	try
	{
	m_strCurrentFileName = strFileName;
	m_iCursorCurrentPos = FileSize;

	m_iPosStackPtr = 0;
	m_iMapStartPosStack[m_iPosStackPtr] = 0;
	m_bJustStarted = true;

//DEBUG---------------------------------------------------------------
#ifdef DEBUG_OBJECTS_OUT                               //DO NOT REMOVE
ofstream out("DEBUG_Objects.h"); 
out.close();
#endif
//+ #ifdef DEBUG_PARSED_FILES                               //DO NOT REMOVE
//+ ofstream out("DEBUG_ParsedFiles.txt"); 
//+ out.close();
//+ #endif
//END OF DEBUG--------------------------------------------------------

D_TSTART()
//************************************************
	UpdateFileMap(text, 0, FileSize, strFileName);
//************************************************
D_TSTOP(0)

#ifdef DEBUG_POSITIONS_OUT
DEBUG_POS_MAP_OUT();
#endif
//END OF DEBUG--------------------------------------------------------
	}
	catch(...)
	{
		// just don't crash
	}
}

void GpIntellisenseImpl::RefreshInfo(wxCharBuffer& text, int CurPosFrom, int FileLastPos)
{
	try
	{
	CurPosFrom = CurPosFrom; //suppress compile warning
	m_iCursorCurrentPos = FileLastPos;

	m_iPosStackPtr = 0;
	m_iMapStartPosStack[m_iPosStackPtr] = 0;
	m_bJustStarted = true;
//+ 	strFileName = "Objects.h";

//DEBUG---------------------------------------------------------------
#ifdef DEBUG_OBJECTS_OUT                               //DO NOT REMOVE
ofstream out("DEBUG_Objects.h"); 
out.close();
#endif
//END OF DEBUG--------------------------------------------------------

D_TSTART()
//************************************************
//+ 	UpdateFileMap(text, CurPosFrom, FileLastPos, m_strCurrentFileName);
	UpdateFileMap(text, 0, FileLastPos, m_strCurrentFileName);
//************************************************
D_TSTOP(0)


//DEBUG---------------------------------------------------------------
#ifdef DEBUG_MAP_FILE_OUT
DEBUG_FILE_OUT(text, FileLastPos);
#endif
//END OF DEBUG--------------------------------------------------------
	}
	catch(...)
	{
		// just don't crash
	}
}

bool GpIntellisenseImpl::IsParamInfoRequest(wxCharBuffer& text, 
											int iCurPos, 
											int iFileSize,
											std::string& strGlobalScope, 
											std::string& strScope, 
											std::string& strFunc, 
											int& iFuncOverloadNum, 
											int& iFuncParamsStartPos, 
											int& iFuncParamsStopPos, 
											int& iParamNum, 
											int& iParamStartPos, 
											int& iParamStopPos)
{
	try
	{
	unsigned char ch;
	unsigned char chLevel;
	bool bInFuncParamBrackets = false;
	int pos = iCurPos;
	int iParam = 0;
	//int iStartBracketPos = 0;
	bool bFirstFound = false;
	int iBracketsNum = 0;

	iParamStartPos = iCurPos;

	if( (iCurPos <= 0) || (iFileSize <= 0) || (iCurPos > iFileSize))
		return false;

	if(m_pTextMap[iCurPos] == 0x3f)	//if inactive
		return false;

	bInFuncParamBrackets = (m_pTextMap[pos-1] & 0x40) ? true : false;
	if(!bInFuncParamBrackets)	//if not in brackets
		return false;


//+ 	RefreshInfo(text, iCurPos, iFileSize);

	//check if we are in func params space
	bInFuncParamBrackets = false;
	iBracketsNum = 0;
	pos = iCurPos;
	while(1)
	{
		pos--;
		if(pos < 0)
			break;

		chLevel = m_pTextMap[pos] & 0x3f;
		bInFuncParamBrackets = (m_pTextMap[pos] & 0x40) ? true : false;
		ch = text.operator [](pos);  //get current char

		if(!bInFuncParamBrackets)
			break;

		if(chLevel == 0x3f)	//if inactive code (#ifdef)
			break;

		if(chLevel < 2)	//if comment or string
			continue;

		if(ch == '(')
		{
			iBracketsNum--;
			continue;
		}
		if(ch == ')')
		{
			iBracketsNum++;
			continue;
		}

		if(ch == ',')
		{
			if(!bFirstFound)
			{
				bFirstFound = true;
				iParamStartPos = pos + 1;
			}
			iParam++;
			continue;
		}
	}
	pos++;

	if(iBracketsNum >= 0)
		return false;

	iParamNum = iParam; //zero based param number
	iFuncParamsStartPos = pos;
	if(!bFirstFound)
	{
		iParamStartPos = iFuncParamsStartPos + 1;
	}


//--------------------------------------
	int CurPosFrom = iParamStartPos;
	int CurPosTo = iParamStartPos; //current pos
	GetTokenReverce(text, iFuncParamsStartPos, CurPosTo);
//+ 	CurPosTo--;
//+ CurPosTo = 8233; //current pos
	unsigned char lastChar = '.';
	bool bIsPtr; 
	std::string strTmpScope;
	std::string strRequestName;
	std::string strDeclName;
	std::string strVarName;
	int iDefFindPos;
	bool bFoundInDB;
	CurPosStatus iCurrentPositionStatus;

	char chPosLevel;
	ParserGetInfo( text, 
				   lastChar, 
				   iFileSize, 
				   CurPosTo,
				   iCurrentPositionStatus,
				   bIsPtr, 
				   strTmpScope,
				   strRequestName,
				   strDeclName,
				   strVarName,
				   chPosLevel,
				   iDefFindPos,
				   bFoundInDB
				   );

	char chName[INTL_TOKEN_SIZE_256+1] = {0};
	bool bIsFunc;
	string strFuncType;
	string strFuncName;
	string strRetType;
	string strType;
	char strTypeName[64];
	int iOverloadNum;
	m_iCursorCurrentPos = iFileSize;
	strType = "";
//+ 	m_dbManager->GetNameType(strRequestName, "", strType);
	if(strRequestName != "")
		strTmpScope = "";
	m_dbManager->GetNameType(strRequestName, strTmpScope, strType);

	if(strType == "")
	{
		strType = strTmpScope;
		strScope = strTmpScope; 
	}
	else
		strScope = strRequestName;

	strGlobalScope = LN_POS_GET_PREV(iCurPos-1);

	int iCCP = m_iCursorCurrentPos;
	m_iCursorCurrentPos = iFileSize;
	GetObjectNameAndParams(text, CurPosTo, bIsFunc, chName, INTL_TOKEN_SIZE_256); 	//get obj name and obj params if function
	if( isKeyword(chName) )
		return false;

	m_iCursorCurrentPos = iCCP;
	TrimParams();
	GetParamsTypes(text, CurPosTo);
	GetType(strType, chName, strRetType, iOverloadNum);
	GetTypeDetails(strRetType, strTypeName, bIsPtr);
	strType = strTypeName;
//+ 	iFuncParamsStopPos = GetFuncParamsEndPos(text, iFuncParamsStartPos, iFileSize);
	iFuncParamsStopPos = iCurPos;
//+ 	iParamStartPos = iCurPos;  //just to try

//+ 	strScope = strRequestName; 
	strFunc = chName; 
	iFuncOverloadNum = iOverloadNum; 
	iFuncParamsStartPos++; 
	//iParamNum; 
	//iParamStartPos; 
//D_DISPLAY_1("%d", iOverloadNum, 2)
//D_DISPLAY_1("%d", iParamNum, 3)
	//iParamStopPos;
	}
	catch(...)
	{
		// just don't crash
	}
	return true;
}

bool GpIntellisenseImpl::ParserGetInfo(wxCharBuffer& text, 
									   char lastChar, 
									   int CurPosFrom, 
									   int CurPosTo,
									   CurPosStatus& iCurrentPositionStatus, 
									   bool& bIsPtr, 
									   std::string& strScope,
									   std::string& strRequestName,
									   std::string& strDeclName,
									   std::string& strVarName,
									   char& chPosLevel,
									   int& iDefFindPos,
									   bool& bFoundInDB,
									   bool bRecalcPos,
									   bool bIncludeCurrent
									   )
{
D_TSTART()

//************************************************

	m_dbManager->RemoveLocalDb();
	chPosLevel = m_pTextMap[CurPosTo] & 0x3f;
	ExtractLocalObjects(text, CurPosFrom, CurPosTo);

//************************************************
	CurPosFrom = CurPosFrom; //suppress compile warning
	m_iCursorCurrentPos = CurPosTo;

/////////////////////////////
//+ CurPosFrom = 0;	   //DO NOT FORGET TO COMMENT
/////////////////////////////
	m_iPosStackPtr = 0;
	m_iMapStartPosStack[m_iPosStackPtr] = 0;
	m_bJustStarted = true;


//************************************************
//+ 	UpdateFileMap(text, CurPosFrom, CurPosTo);
//************************************************

//+ //DEBUG---------------------------------------------------------------
//+ #ifdef DEBUG_POSITIONS_OUT
//+ DEBUG_POS_MAP_OUT();
//+ #endif
//+ //END OF DEBUG--------------------------------------------------------

//DEBUG---------------------------------------------------------------
#ifdef DEBUG_MAP_FILE_OUT
DEBUG_FILE_OUT(text, CurPosTo);
#endif
//END OF DEBUG--------------------------------------------------------

	iCurrentPositionStatus = CURPOS_ACTIVE;
	if( (CurPosTo > 0) && CanIgnore(CurPosTo-1) )	//if currently we are in comment or string  or inactive
	{
		iCurrentPositionStatus = CURPOS_INACTIVE;
		return false;
	}

	int iStartPos;
	char Decl[INTL_WIDE_TOKEN_SIZE];
	std::string DeclNameForPosition;
	std::string DeclNativeNameForPosition;
	char ReverceToken[INTL_WIDE_TOKEN_SIZE];
	char Token[INTL_WIDE_TOKEN_SIZE];
	unsigned char chCurrentLevel;
	int iLength;
	int iNestingNumber;
	int iNestingStartPos;
	int iNestingPositions[64];
	bool bDeclFound = false;
	std::string strType;
	std::string strCurrentScope = "";

	bIsPtr = false;

	if(!GetRootToken(text, lastChar, CurPosTo, iStartPos, Token, ReverceToken, iLength, iNestingNumber, iNestingPositions, bRecalcPos))
	{
		//for GP Test Module (DO NOT DELETE ) ----
		strVarName = "";
		iDefFindPos = -1;
		bFoundInDB = false;
		//------------
		strRequestName = "";

		chCurrentLevel = m_pTextMap[CurPosTo-1] & 0x3f;
		if(chCurrentLevel >= 2)   // added the equal sign to fix SPR 161543 
			strCurrentScope = LN_POS_GET_PREV(CurPosTo-1);
		else
			strCurrentScope = "";

		strScope = strCurrentScope;

		return false;
	}
//+ D_DISPLAY(Token, 1)
	//for GP Test Module (DO NOT DELETE ) ----
	strVarName = Token;
	//------------

	if(strVarName == "this")
	{

		chCurrentLevel = m_pTextMap[CurPosTo] & 0x3f;
		if(chCurrentLevel > 2)
		{
			strCurrentScope = LN_POS_GET_PREV(CurPosTo);

			if(strCurrentScope == "::")
				strCurrentScope = "";
		}
		else
			strCurrentScope = "";

		strScope = strCurrentScope;
		strRequestName = strCurrentScope;

		return true;
	}

	iNestingStartPos = iStartPos;
	chCurrentLevel = m_pTextMap[CurPosTo-1] & 0x3f;
	bDeclFound = false;
	if(chCurrentLevel > 2)   //if local scope
	{
		strCurrentScope = LN_POS_GET_PREV(CurPosTo-1);
		if(strCurrentScope == "::")
			strCurrentScope = "";
	}
	else
		strCurrentScope = "";


	strScope = strCurrentScope;

	iStartPos = CurPosTo;
	if(bIncludeCurrent)
		iStartPos++;
	while( ReverseFind(text, ReverceToken, iLength, chCurrentLevel, iStartPos) )
	{
		if(chCurrentLevel == 2)	//if global scope
			break;

		if( GetDecl(text, iStartPos, Decl, bIsPtr))
		{
D_DISPLAY_2("%s - %s", Decl, bIsPtr ? "ptr" : "ref",  2)
D_DISPLAY_POS(iStartPos, 3)
			//for test----
			strDeclName = Decl;
			iDefFindPos = iStartPos;
			//------------
			bDeclFound = true;
			break;
		}
	}
	if(!bDeclFound)	//the token is not declared in text. Try to find it in DB.
	{
		if(strVarName == "this")
		{
			strcpy(Token, strCurrentScope.c_str());
		}

		//for test----
		strDeclName = "";
		iDefFindPos = -1;
		//------------
		iDefFindPos = -1;

		strType = "";
		m_dbManager->GetNameType(Token, strCurrentScope, strType);
		if(strType == "")
		{
D_DISPLAY("NOT FOUND", 2)
D_DISPLAY("NOT FOUND", 3)
//Check if function --------------------------
			char chName[INTL_TOKEN_SIZE_256+1] = {0};
			bool bIsFunc;
			std::string strRetType;
			char strTypeName[64];
			int iFuncOverloadNum;

			GetObjectNameAndParams(text, iStartPos, bIsFunc, chName, INTL_TOKEN_SIZE_256); 	//get obj name and obj params if function
			TrimParams();
			GetParamsTypes(text, iStartPos);
			GetType(strType, chName, strRetType, iFuncOverloadNum);
			GetTypeDetails(strRetType, strTypeName, bIsPtr);
			strType = strTypeName;
			if(strType == "")
//--------------------------
				return false;
		}
		strcpy(Decl, strType.c_str());
D_DISPLAY(Decl, 2)
D_DISPLAY("from DB", 3)
	}

	//If we are here it means we have type for the root token.
	//Now we can try to find type for current position i.e. for currently typed  . or ->
	GetTypeForCurrentPosition(	text, 
								iNestingStartPos, 
								iNestingNumber, 
								iNestingPositions, 
								strScope,
								Decl, 
								DeclNameForPosition, 
								DeclNativeNameForPosition, 
								bIsPtr);
 	
	strRequestName = DeclNameForPosition;
D_TSTOP(1)
	if(strRequestName =="")
		return false;
	return true;


//*****************************
//+ wxMessageBox (_("Pont1"), _("Release Debug"), wxOK | wxICON_EXCLAMATION);
//+ D_DISPLAY_1("%s", ReverceToken, 3)
//+ D_DISPLAY_POS(iStartPos, 4)
//+ D_DISPLAY_2("%s  %s", Decl, Token, 3)
//+ D_DISPLAY_POS(iStartPos, 2)
//+ D_TSTOP()
//+ D_DISPLAY_1("%s", "", 3)
//+ D_DISPLAY("NOT FOUND", 4)
//+ D_DISPLAY("NOT FOUND", 2)
//+ D_DISPLAY_2("%s (ptr) [%s]", strRequestName.c_str(), DeclNativeNameForPosition.c_str(), 1)
//+ D_DISPLAY_2("%s [%s]", strRequestName.c_str(), DeclNativeNameForPosition.c_str(), 1)
//*****************************
}

bool GpIntellisenseImpl::IsHotspotValid(wxCharBuffer& text, 
										int CurPos,
										int FileLastPos,
										int iHotspotType )
{
	char Token[INTL_TOKEN_SIZE+1] = {0};
	int iStartPos;
	int iStopPos;
	bool is_alpha;
	int pos;
	if(iHotspotType == 0) //PREPROCESSOR
	{
		pos = GetCurrentLineStartPos(text, CurPos);
		iStopPos = pos - 1;
//+ 		if( !GetNextToken(text, iCurPosTo, Token, iStartPos, iStopPos, is_alpha) )
		if( !GetNextToken(text, FileLastPos, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
			return false;
		if( !GetNextToken(text, pos+100, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
			return false;

		if(!strcmp(Token, "include"))
			return true;

		return false;
	}

	return true;
}
									  

HotspotClickOperation GpIntellisenseImpl::HotspotClick(  wxCharBuffer& text, 
														 int CurPos, 
														 int FileLastPos, 
														 std::string& strName, 
														 std::string& strNameScope, 
														 std::string& strCurrentScope,
														 char& chPosLevel,
														 int& iPos,
														 std::string& strObjectName)
{
	try
	{
	if(FileLastPos <= 0)
		return HSOP_NOP;

	char Token[INTL_TOKEN_SIZE+1] = {0};
	char Token_1[INTL_TOKEN_SIZE+1] = {0};
	int iStartPos;
	int iStopPos;
	bool is_alpha;
	int pos;
	bool bIsFunc = false;

	iPos = -1;
	strObjectName = "";
	
//+ 	if( (CurPos > 0) && CanIgnore(CurPos-1) )	//if currently we are in comment or string  or inactive
//+ 	{
//+ 		return HSOP_NOP;
//+ 	}

	if( isComment(CurPos-1) || isInactive(CurPos-1) )	//if currently we are in comment or inactive
	{
		return HSOP_NOP;
	}

	HotspotClickOperation hsOper = HSOP_NOP;

	pos = GetCurrentLineStartPos(text, CurPos);
	iStopPos = pos - 1;
	if( !GetNextToken(text, FileLastPos, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
		return HSOP_NOP;

	if(isString(CurPos-1))
	{
		if( !is_alpha && (Token[0] != '#'))
		{
			return HSOP_NOP;
		}
	}

	if( !is_alpha && (Token[0] == '#') )
	{
		if( !GetNextToken(text, FileLastPos, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
			return HSOP_NOP;

		if(!strcmp(Token, "include"))
		{
			if( !GetNextToken(text, FileLastPos, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha, false) )
				return HSOP_NOP;

			if(Token[0] == '\"')
				hsOper = HSOP_OPEN_FILE_LOCAL;
			else if(Token[0] == '<')
				hsOper = HSOP_OPEN_FILE_SYS;
			else
				return HSOP_NOP;

			GetString(text, FileLastPos, Token, iStopPos);
			strName = Token;

			return hsOper;
		}
	}

	int iWordStartPos;
	int iWordStopPos;
	GetWordUnderCursor(text, FileLastPos, Token, CurPos, iWordStartPos, iWordStopPos);

	int iTmpEndPos = iWordStopPos;
	if( GetNextToken(text, FileLastPos, Token_1, INTL_TOKEN_SIZE, iStartPos, iTmpEndPos, is_alpha) )
	{
		if(Token_1[0] == '=')
		{
			if( GetNextToken(text, FileLastPos, Token_1, INTL_TOKEN_SIZE, iStartPos, iTmpEndPos, is_alpha, false) )
			{
				if(Token_1[0] == '\"')
				{
					GetString(text, FileLastPos, Token_1, iTmpEndPos);
					strObjectName = Token_1;
				}
			}
		}
		else if(Token_1[0] == '(')
			bIsFunc = true;
	}

	CurPosStatus iCurrentPositionStatus; 
	bool bIsPtr; 
	std::string strScope;
	std::string strRequestName;
	std::string strDeclName;
	std::string strVarName;
	int iDefFindPos;
	bool bFoundInDB;


	bool bIsRootToken = true;
	//-------------
 		pos = iWordStartPos-1;
//+ 		temp_ch = text.operator [](CurPos);
//+ 		if(isAlpha(temp_ch) || isSpace(temp_ch))
			pos = GetPrevNotAlphaPos(text, pos);

		char temp_ch = text.operator [](pos);
		if(temp_ch == '>')
		{
			if(pos <= 1)
				bIsRootToken = true;
			temp_ch = text.operator [](pos-1);
			if(temp_ch == '-')
				bIsRootToken = false;
		}
		else if(temp_ch == ':')
		{
			if(pos <= 1)
				bIsRootToken = true;
			temp_ch = text.operator [](pos-1);
			if(temp_ch == ':')
				bIsRootToken = false;
		}
		else if(temp_ch == '.')
			bIsRootToken = false;
		else
			bIsRootToken = true;
	//-------------



//+ 		if(0)
		if(bIsRootToken)
		{
			ParserGetInfo(text,'.',FileLastPos,iWordStopPos+1,		iCurrentPositionStatus,bIsPtr,strScope,strRequestName,
												strDeclName,strVarName,chPosLevel,iDefFindPos,bFoundInDB, false, true);
			if(strRequestName != "")
				strRequestName = strScope;

//+ 			char CharLevel = m_pTextMap[iDefFindPos] & 0x3f;
//+ 			if(CharLevel == 2)
			if(bIsFunc)
				iDefFindPos = -1;
		}
		else
		{
			ParserGetInfo(text,'.',FileLastPos,iWordStopPos,		iCurrentPositionStatus,bIsPtr,strScope,strRequestName,
												strDeclName,strVarName,chPosLevel,iDefFindPos,bFoundInDB,true,true);
			iDefFindPos = -1;
		}
	iPos = iDefFindPos;


//+ 	if(iPos == -1)
	if(1)
	{
		strName = Token;
		if(strRequestName == "::std")
			strRequestName = "";
		strNameScope = strRequestName;
		strCurrentScope = strScope;
//+ 		strCurrentScope = strRequestName;
		return HSOP_UNDEFINED;
	}

	return HSOP_GOTO_DECLARATION;
	}
	catch(...)
	{
		/// just don't crash
	}
	return HSOP_NOP;
}

//************************************************************************************************************************************
//************************************************************************************************************************************
//************************************************************************************************************************************

bool GpIntellisenseImpl::GetTypeForCurrentPosition(wxCharBuffer& text, 
												   int iNestingStartPos, 
												   int iNestingNumber, 
												   int* iNestingPositions, 
												   std::string  strCurrentScope, 
												   std::string  Decl, 
												   std::string& DeclNameForPosition, 
												   std::string& DeclNativeNameForPosition, 
												   bool& bIsPointer)
{
	iNestingStartPos = iNestingStartPos; //suppress compile warning
	int pos;
	char chName[INTL_TOKEN_SIZE_256];
	bool bIsFunc;
	string strFuncType;
	string strFuncName;
	string strRetType;
	string strType;
	bool bIsPtr = false;
	char strTypeName[64];
	int iFuncOverloadNum;

//-----------------------
	memset(strTypeName,'\0',64);
	strType = "";
	m_dbManager->GetNameType(Decl, strCurrentScope, strType);
//-----------------------

	if(!iNestingNumber)	 //if something like    abc.  or   abc->   ( not abc.def. )
	{
		DeclNameForPosition	= Decl;
		return true;
	}

	for(int i=iNestingNumber-1; i>=0; i--)
	{
		pos = iNestingPositions[i];
		GetObjectNameAndParams(text, pos, bIsFunc, chName, INTL_TOKEN_SIZE_256);	//get obj name and obj params if function
		TrimParams();
		GetParamsTypes(text, pos);
		GetType(strType, chName, strRetType, iFuncOverloadNum);
		GetTypeDetails(strRetType, strTypeName, bIsPtr);
		//strType = strRetType;
	}
	//"strType = strTypeName;" was in the for loop but since always the last value is assigned to strType
	// I took it outside the loop and also added an if statement to make sure that strType won't be empty
	// to fix SPR 160894.
	if(strTypeName[0] != '\0')
		strType = strTypeName;
			
	DeclNameForPosition = strType;
	DeclNativeNameForPosition = strRetType;
	bIsPointer = bIsPtr;
	return true;
}

void GpIntellisenseImpl::TrimParams()
{
	std::string trimmed;
	std::string reverse;
	int start;
	for (std::vector<stcVarData>::iterator param = m_FuncParams.begin(); param != m_FuncParams.end(); ++param)
	{
		Trim(param->strName, trimmed, reverse, start);
		param->strName = trimmed;
		param->strReverceName = reverse;
		param->iPos += start;
	}
	if( (m_FuncParams.size() == 1) && (trimmed.empty()) )//in case we have only one param and that is empty
		m_FuncParams.clear();//it means that we don't have any param for current function
}

void GpIntellisenseImpl::Trim(std::string str, std::string& trimmed, std::string& reverse, int& start)
{
	size_t idx = 0;
	size_t iStart=0;
	size_t iEnd=0;

	trimmed.clear();
	reverse.clear();
	for(std::string::iterator ch = str.begin(); ch != str.end(); ++ch)
		if( isSpace(*ch) )
			*ch = ' ';

	iStart = str.find_first_not_of(" ");
	if (iStart == string::npos)
		return;

	// search backwards for the first non-space, also skip postpended brackets
	int count = 0;
	for(idx = str.size()-1; ((idx > iStart) && (str[idx] == ' ' || count)); idx--)
	{
		if (str[idx] == ']')
			count++;
		else if (str[idx] == '[')
			count--;
	}
	iEnd = idx;

	trimmed = str.substr(iStart, iEnd-iStart+1);
	reverse = trimmed;
	std::reverse(reverse.begin(), reverse.end());
	start = iStart;
}

void GpIntellisenseImpl::GetType(string strFuncType, string strFuncName, string& strRetType, int& iFuncOverloadNum)
{
//+ 	string requestType = "UTL_VI";
//+ 	string requestFunc = "GetConfigI";
//+ 	m_FuncParams;

	std::list<FuncDesc> funcLst;

	std::string retval;
	std::list<std::string> params;
	std::string param;
	std::string scope;
	char strTypeName[64];
	bool bIsPtr;
	int iOverloadNum = -1;
	iFuncOverloadNum = -1;

	strRetType="";

	if(m_FuncParams.empty())
		return;

	scope = "";
	m_dbManager->GetTypeFunctionList(strFuncType, scope, strFuncName, funcLst);

	std::list<FuncDesc> :: iterator it;
	std::list<std::string> :: iterator itt;

	int iFuncNumber = funcLst.size();
	if(iFuncNumber == 0)
	{
		m_dbManager->GetNameType(strFuncName, strFuncType, strRetType);
		//strRetType = strType;
//+ 		strRetType = strFuncType + "::" + strFuncName;
//+ 		if(strRetType == "::Aaa::b")
//+ 			strRetType = "::B";
		return;
	}

//DEBUG---------------------------------------------------------------
#ifdef DEBUG_FUNC_LIST_OUT
if(1)
{
	std::string fi;
	std::string co;
	ofstream out("DEBUG_FuncParams.cpp"); 
	if(!out) { 
		cout << "Cannot open file.\n"; 
	}
	else
	{
		for(it = funcLst.begin(); it != funcLst.end(); it++)
		{
			retval = it->retval;
			params = it->params;

			out << retval << "\t" << strFuncName << " ( " ; 

			fi = "";
			co = " ";
			for(itt = params.begin(); itt != params.end(); itt++)
			{
				fi+=co;
				co=", ";
				param = *itt;
				if(param == "void")
					param = "";
				GetTypeDetails(param, strTypeName, bIsPtr);
				fi+=strTypeName;
			}
			out << fi << " ) " << endl; 

//+ 	out << 10 << " " << 123.23 << endl; 
//+ 	out << "This is a short text file."; 

		}
		out.close();
	}
}
#endif
//END OF DEBUG--------------------------------------------------------
	iOverloadNum = -1;
	for(it = funcLst.begin(); it != funcLst.end(); it++)
	{
		iOverloadNum++;

		retval = it->retval;
		params = it->params;

		if( params.empty() && m_FuncParams.empty() )
		{
			GetTypeDetails(retval, strTypeName, bIsPtr);
			m_dbManager->GetNameType(strTypeName, "", strRetType);
			//strRetType = strTypeName;
			iFuncOverloadNum = iOverloadNum;
			return;
		}

		if(params.size() != m_FuncParams.size())
			continue;

		int idx = 0;
		bool bMatch = true;
		auto funcParamsIter = m_FuncParams.begin();
		for(itt = params.begin(); itt != params.end(); itt++, funcParamsIter++)
		{
			param = *itt;
			if(param == "void")
				param = "";
			GetTypeDetails(param, strTypeName, bIsPtr);
			string ParamName;
			ParamName = funcParamsIter->strName;
			string strParamType;
			strParamType = funcParamsIter->strType;
			if(strParamType == "")
			{
				if(!m_dbManager->CheckNameType(ParamName, strTypeName))
				{
					bMatch = false;
					break;	 //maybe next overload will match
				}
				strParamType = strTypeName;
			}
			else if(strParamType == "double")
			{
				if(strcmp(strTypeName, "FloatM"))
 				{
					bMatch = false;
					break;	 //maybe next overload will match
				}
				strParamType = strTypeName;
			}
			else if(strParamType == "integer")
			{
				if(strcmp(strTypeName, "IntM"))
 				{
					bMatch = false;
					break;	 //maybe next overload will match
				}
				strParamType = strTypeName;
			}
			else if(strParamType == "string")
			{
				if(strcmp(strTypeName, "StringM"))
 				{
					bMatch = false;
					break;	 //maybe next overload will match
				}
				strParamType = strTypeName;
			}


			if(strParamType != strTypeName)
			{
				bMatch = false;
				break;	 //maybe next overload will match
			}
			idx++;
		}
		if(bMatch)
		{
			GetTypeDetails(retval, strTypeName, bIsPtr);
			strRetType = strTypeName;
			iFuncOverloadNum = iOverloadNum;
			return;
		}
	}
	iFuncOverloadNum = -1;
}
bool GpIntellisenseImpl::isNumber(stcVarData& param) // should overwrite this function
{
	char ch;
	//bool bIsFloat = false;
	int iPoints = 0;
	bool bSigned = false;

	string s1;
	s1=param.strType;
	string s2;
	s2=param.strName;

	//ch = m_pTextMap[param.iPos-1];   // ch variable is not used SPR160924 25.02.2016 Lidia 
	//ch = m_pTextMap[param.iPos];
	//ch = m_pTextMap[param.iPos+1];
	if(m_pTextMap[param.iPos] == 1)   //string
	{
		param.strType = "string";
		return true;
	}

	for(int i=0; i<(int)param.strName.size(); i++)
	{
		ch = param.strName[i];
		if( (i==0) && ( ( ch == '-' ) || ( ch == '+' ) ) )
		{
			bSigned = true;
			continue;
		}
		if( (ch < '0') || (ch > '9') )
		{
			if(ch == '.')
			{
				iPoints++;
				continue;
			}
			return false;
		}
	}
	if(iPoints == 0)
	{
		if(bSigned)
			param.strType = "unsigned";
		else
			param.strType = "integer";
		return true;
	}
	else if(iPoints == 1)
	{
		param.strType = "double";
		return true;
	}
	return true;
}

bool GpIntellisenseImpl::GetParamsTypes(wxCharBuffer& text, int iStartPos)
{
	char Decl[INTL_WIDE_TOKEN_SIZE];
	bool bIsPointer;

	for (std::vector<stcVarData>::iterator param = m_FuncParams.begin(); param != m_FuncParams.end(); ++param)
	{
		iStartPos = param->iPos;
		if(isNumber(*param))	  //check on 1480
			continue;

		while( ReverseFind( text, 
							param->strReverceName.c_str(), 
							param->strReverceName.size(), 
							param->chLevel, 
							iStartPos ) 
		)
		{
			if( GetDecl(text, iStartPos, Decl, bIsPointer))
			{
				param->strType = Decl;
				break;	//declaration for [p]-th found
			}
		}
	}

	return true;
}

bool GpIntellisenseImpl::GetObjectNameAndParams(wxCharBuffer& text, int iStartPos, bool& isFunc, char* chName, int iNameSize)
{
	int pos = iStartPos-1;
	char ch;
	bool bIsFunc = false;
	int idx = 0;
	unsigned char chFuncLevel = 0;
	//int iFuncStartPos=0;

    int start_pos = pos;
	m_FuncParams.clear();

//Get Name
	while(1)
	{
		pos++;
		if(pos > m_iCursorCurrentPos)
			break;

		ch = text.operator [](pos);

		if(idx == 0)
		{
			if( isSpace(ch) || CanIgnore(pos) )
				continue;
			else if(isAlpha(ch) || (ch=='~'))
			{
				chName[idx] = ch;
				idx++;
				chFuncLevel = m_pTextMap[pos] & 0x3f;
				//iFuncStartPos = pos;
				continue;
			}
		}
		else //if(idx!=0) 
		{
			if(idx >= iNameSize - 1)
			{
				return false;
			}

			if(isAlpha(ch))
			{
				chName[idx] = ch;
				idx++;
				continue;
			}
			else
			{
				break;
			}
		}
	}
	chName[idx] = 0; // the name is ready

    //This can be declaration like MyClass aaa(  i.e. this should display constructor params.
    int prev_pos = GetPrevValidCharPos(text, start_pos);
    char temp_ch = text.operator [](prev_pos);
    
    if(isAlpha(temp_ch))
    {
        int iWordStartPos;
        int iWordStopPos;
        int CurPos = prev_pos;
        int LastPos = start_pos+1;
        //Replace the variable name by class name so we could display constructor(s) params
        GetWordUnderCursor(text, LastPos, chName, CurPos, iWordStartPos, iWordStopPos);
    }

	int iRetValue = idx;

//Get Params
	bool bParamsStart = false;
	char chParam[INTL_TOKEN_SIZE_256+1] = {0};
	char chReverseParam[INTL_TOKEN_SIZE_256+1] = {0};
	int iNumParams=0;
	int iNumOfBrackets=0;
	//int iParamsStartPos=0;
	//int iParamsStopPos=0;

	pos--;
	while(1)
	{
		pos++;
		if(pos > m_iCursorCurrentPos)
			break;
		if(iNumParams > INTL_NUM_PARAMS-2)
			break;

		ch = text.operator [](pos);

		if(!bParamsStart)
		{
			if( isSpace(ch) || CanIgnore(pos) )
				continue;
			else if(ch == '(')	  //params start 
			{
				bIsFunc = true;
				bParamsStart = true;
				iNumOfBrackets++;
				//iParamsStartPos = pos;

				m_iParamsPos[iNumParams] = pos+1;
				m_iParamsPos[iNumParams+1] = m_iCursorCurrentPos; //m_iCursorCurrentPos is a file size
				iNumParams++;  //this is the params start so there can be param
				continue;
			}
			else
				break;
		}
		else 
		{
			if( isSpace(ch) || CanIgnore(pos) )
				continue;
			else if(ch == ',')
			{
				m_iParamsPos[iNumParams] = pos+1;
				m_iParamsPos[iNumParams+1] = m_iCursorCurrentPos; //m_iCursorCurrentPos is a file size
				iNumParams++;
			}
			else if(ch == '(')
			{
				iNumOfBrackets++;
			}
			else if(ch == ')')	   // if iNumOfBrackets == 0 then this is params end
			{
				iNumOfBrackets--;
				if(iNumOfBrackets == 0)
				{
					//iParamsStopPos = pos;
					m_iParamsPos[iNumParams] = pos+1; //this is not a start of any param but we have to store it for latter use
					break;
				}
			}
			else if( (ch == ';') || (ch == '{') || (ch == '}') )
			{
				return false;
			}
			else
			{
				continue;
			}
		}
	}

	for(int p = 0; p < iNumParams; p++)
	{
		idx=0;
		std::string strName;
		for(int pp = m_iParamsPos[p]; pp < m_iParamsPos[p+1]-1; pp++)
		{  
			ch = text.operator [](pp);
			strName.push_back(isComment(pp) ? ' ' : ch);
		}

		stcVarData param;
		param.strName = strName;
		param.strReverceName = strName;
		std::reverse (param.strReverceName.begin(), param.strReverceName.end());
		param.chLevel = chFuncLevel;//+ 		param.iPos = iFuncStartPos;
		param.iPos = m_iParamsPos[p];
		param.strType = "";
		m_FuncParams.push_back(param);
	}

	isFunc = bIsFunc;
	if(iRetValue)
		return true;

	return false;
}

bool GpIntellisenseImpl::GetDecl(wxCharBuffer& text, int& iStartPos, char* Decl, bool& bIsPointer)
{
	char ch;
	char ReverseDecl[INTL_WIDE_TOKEN_SIZE];
	int pos = iStartPos;
	int idx = 0;
	bool bFound = false;
	int DeclStartPos=-1;
	int iTokenStartPos;
	bIsPointer = false;
	bool bInRoundBrackets = false;

	while(1)
	{
		pos--;

		if(pos < 0)	//we are at beginning of text
		{
			if(idx)
				bFound = true;
			break;
		}

		ch = text.operator [](pos);
		bInRoundBrackets = (m_pTextMap[pos] & 0x80) ? true : false;

		if(idx == 0)
		{
			if( isSpace(ch) || CanIgnore(pos) )
				continue;
			else
			{
				if(isAlpha(ch))
				{
					ReverseDecl[idx] = ch;
					idx++;
					DeclStartPos = pos;
					continue;
				}
				else if(ch == ',')
				{
					if(bInRoundBrackets)
						break;
					if(!GetTokenReverce(text, pos, iTokenStartPos))
						return false;
					pos = iTokenStartPos;
					bIsPointer = false;
					continue;
				}
				else if(ch == '*')
				{
					bIsPointer = true;
					continue;
				}
				else if(ch == '&')
				{
					continue;
				}
				else
				{
					break; // if any other char (????)
				}
			}
		}
		else //if(idx!=0)
		{
			if( isComment(pos) )
			{
				bFound = true;
				break;
			}
			
			if(isAlpha(ch) || ch == ':')
			{
				ReverseDecl[idx] = ch;
				idx++;
				DeclStartPos = pos;
				continue;
			}
			else
			{
				bFound = true;
				break;
			}
		}

	}//while

	if(bFound)
	{
		ReverseDecl[idx] = 0;
		string str;
		str = ReverseDecl;
		for(int i = 0; i < idx; i++)
		{
			Decl[i] = ReverseDecl[idx - i - 1];
		}
		Decl[idx] = 0;
//+ 		if( (str == "eteled") ||	//  delete abc;
//+ 			(str == "esle") 		//  else abc;
//+ 		)
		if( isKeyword(Decl, KWORD_NOT_TYPE) )
			return false; 
		iStartPos = DeclStartPos;
	}

	return bFound;
}

bool GpIntellisenseImpl::ReverseFind(wxCharBuffer& text, const char* ReverceToken, int iTokenLength, unsigned char& Level, int& iStartPos)
{
	char ch;
	int pos = iStartPos;
	int CurrentLevel = Level;
	int idx = 0;
	bool bFound = false;
	bool bWait = false;
	bool bOkToCompare=false;
	int iBrStartPos;
	char CharLevel;
	int iGlobalScopeStart = 0;
	int iGlobalScopeStop;
	bool bGlobalScope = false;

	if(ReverceToken[idx] == 0)
		return false;

	if(pos <= 0)
		return false;

//+  	CharLevel = m_pTextMap[pos-1] & 0x3f;
 	CharLevel = m_pTextMap[pos] & 0x3f;
	if(CharLevel == 2)
	{
//+ 		iGlobalScopeStart = SS_POS_GET_LAST();
		iGlobalScopeStart = SS_POS_GET_PREV(pos);
		bGlobalScope = true;
	}

	pos++;
	while(1)
	{
		pos--;

		if(pos < 0)
			break;

	//*******************************
		if( bGlobalScope && (pos < iGlobalScopeStart) )
		{
			iGlobalScopeStop = SS_POS_GET_PREV(pos);
			iGlobalScopeStart = SS_POS_GET_PREV(iGlobalScopeStop);

			if(iGlobalScopeStop <= iGlobalScopeStart)
				return false;


			pos = iGlobalScopeStop+1;

			idx = 0;
			bWait = true;

			continue;
		}
	//*******************************

		CharLevel = m_pTextMap[pos] & 0x3f;

		if( CanIgnore(pos) && (idx == 0) )
			continue;
		if( (CurrentLevel < CharLevel) )
			continue;
		else if(CurrentLevel > CharLevel )
		{
			CurrentLevel = CharLevel;
			if(CurrentLevel == 2)
			{
				bGlobalScope = true;

//+ 				iGlobalScopeStop = SS_POS_GET_LAST();
				iGlobalScopeStart = SS_POS_GET_PREV(pos);

				idx = 0;
				bWait = true;
				pos++;

				continue;
			}
		}

		ch = text.operator [](pos);

		if(idx==0)
		{
			if( isSpace(ch) || 
				ch == ';' || 
				ch == ',' || 
				ch == ')' || 
				ch == '(' || 
				ch == '[' || 
				ch == ']' || 
				ch == '=' 
				)
			{
				bOkToCompare=true;
				bWait = false;
				continue;
			}
			else if( ch == ']' 
//+ 					 || ch == ')'  //TBD the problem is that we can have VI asd(something); or (VI asd)
					 )
			{
//				if(SkipBrackets(text, pos, iBrStartPos, (ch == ')') ? true : false, false))	//reverse
                if(SkipBrackets(text, pos, iBrStartPos, ch, false))	//reverse  // tasatrya, SPR147370, 07/09/2015
				{
					pos = iBrStartPos;
					continue;
				}
				else
					break;
			}
			else if(bWait)
			{
				continue;
			}
			else if( bOkToCompare && (ch == ReverceToken[0]) )
			{
				idx++;
				continue;
			}
			else
			{
				bOkToCompare=false;
				continue;
			}
		}
		else //if(idx!=0)
		{
			if( idx == iTokenLength )
			{
				if( isSpace(ch) || isComment(pos) || 
					ch == ',' || 
					ch == '*' || 
					ch == '&' 
					)
				{
					bFound = true;
					break;
				}
				else
				{
					idx = 0;
					bWait = true;
					continue;
				}
			}

			if( ch == ReverceToken[idx] )
			{
				idx++;
				continue;
			}
			else
			{
				idx = 0;
				bWait = true;
				continue;
			}
		}
	}

 	//Level = m_pTextMap[pos] & 0x3f; 
	//level shouldn't be updated here becuase pos is changed
	// and is pointing to were the variable is declared instead of were the variable is used.SPR 161831 

	if(bFound)
	{
		iStartPos = pos+1;
	}
	return bFound;

}

bool GpIntellisenseImpl::GetRootToken(wxCharBuffer& text, char lastChar, int CurPos, int& iStartPos, char* Token, char* ReverceToken, int& iLength, int& iNestingNumber, int* iNestingPositions, bool bRecalcPos)
{
	int pos;
	char ch;
	char temp_ch;
	bool bFound = false;
	bool bPtr = false;

	iNestingNumber = 0;

	if(CurPos <= 0)
		return false;

//+ 	pos = CurPos;
//+ 	temp_ch = text.operator [](pos);
//+ 	if( (temp_ch == '>') || (temp_ch == '.') || (temp_ch == ':') )

//+ 		pos = GetPrevValidCharPos(text, CurPos-1);

	if(bRecalcPos)
	{
	temp_ch = text.operator [](CurPos);
	if((temp_ch == '.') || (temp_ch == ';') || (temp_ch == '(') || (temp_ch == ')') || (temp_ch == '}') || (temp_ch == 0) )
		CurPos--;

	if(CurPos <= 0)
		return false;


	pos = CurPos;
	temp_ch = text.operator [](CurPos);
	if(isAlpha(temp_ch) || isSpace(temp_ch))
    {
		//+ pos = GetPrevNotAlphaPos(text, CurPos-1);
        pos = GetPrevValidCharPos(text, CurPos-1);
	temp_ch = text.operator [](pos);
        if(isAlpha(temp_ch)) //we don't want alpha char
        {
            temp_ch = '.';
            pos++;
        }
    }
	if(temp_ch == '~')
	{
        pos = GetPrevValidCharPos(text, CurPos-1);
		temp_ch = text.operator [](pos);
        if(isAlpha(temp_ch)) //we want not alpha char
            return false;
	}

	if(temp_ch == '>')
	{
		if(pos <= 1)
			return false;
		temp_ch = text.operator [](pos-1);
		if(temp_ch == '-')
			bPtr = true;
	}
	else if(temp_ch == ':')
	{
		if(pos <= 1)
			return false;
		temp_ch = text.operator [](pos-1);
		if(temp_ch == ':')
			bPtr = true;
	}
	else if(temp_ch != '.')
		return false;

	if(bPtr)
		pos--;
//-------------
	}
	else
		pos =  CurPos + 1;

	// a.b.c.   will return c
	// a.       will return a
	if(!GetTokenReverce(text, pos, iStartPos, Token, ReverceToken, iLength))
		return false;

	pos = iStartPos;

	while(1)
	{
		pos--;

		if(pos < 0)	//we are at beginning of text
		{
			break;
		}

		ch = text.operator [](pos);

		if( isSpace(ch) || isComment(pos) )
			continue;
		else if(ch == '.')
		{
			iNestingPositions[iNestingNumber] = pos+1;
			bFound = true;
		}
		else if(ch == '>')
		{
			temp_ch = text.operator [](pos-1);
			if(temp_ch == '-')
			{
				iNestingPositions[iNestingNumber] = pos+1;
				pos--;
				bFound = true;
			}
		}
		else
		{
			break;
		}

		if(bFound)
		{
			if(!GetTokenReverce(text, pos, iStartPos, Token, ReverceToken, iLength))
				return false;
			iNestingNumber++;
			pos = iStartPos;
			bFound = false;
		}
	}

	return true;
}
	

void GpIntellisenseImpl::GetWordUnderCursor(wxCharBuffer& text, int iCurPosTo, char* Token, int iCurPos, int& iWordStartPos, int& iWordStopPos)
{
	int pos;
	int idx = 0;
	char ch;
	Token[0] = 0;

	iWordStartPos = 0;
	iWordStopPos = 0;

	for(pos = iCurPos; pos >= 0; pos-- )
	{
		ch = text.operator [](pos);  //get current char
		if(!isAlpha(ch))
		{
			iWordStartPos = pos+1;
			break;
		}
	}

	for(pos = iWordStartPos; pos < iCurPosTo; pos++ )
	{
		ch = text.operator [](pos);  //get current char
		if(!isAlpha(ch))
		{
			iWordStopPos = pos-1;
			break;
		}

		Token[idx] = ch;
		idx++;
	}

	Token[idx] = 0;
}

void GpIntellisenseImpl::GetString(wxCharBuffer& text, int iCurPosTo, char* Token, int& iCurPosFrom)
{
	int pos;
	int idx = 0;
	Token[0] = 0;
	char StingEndChar;
	char ch;

	if(iCurPosFrom > iCurPosTo)
		return;

	ch = text.operator [](iCurPosFrom);  //get current char

	if(ch == '\"')
		StingEndChar = '\"';
	else if(ch == '<')
		StingEndChar = '>';
	else 
		return;

	for(pos = iCurPosFrom+1; pos < iCurPosTo; pos++ )
	{
		ch = text.operator [](pos);  //get current char
		if(ch == StingEndChar)
			break;

		Token[idx] = ch;
		idx++;
	}

	Token[idx] = 0;
	iCurPosFrom = pos;
}

bool GpIntellisenseImpl::GetStringToEOL(wxCharBuffer& text, int iCurPosTo, char* Token, int iTokenSize, int& iStartPos, int& iStopPos)
{
	//char chScope;
	int iCurPosFrom;
	int pos;
	int idx = 0;


	iCurPosFrom = iStopPos + 1;
//+ 	if(iStopPos > 0)
//+ 		iCurPosFrom++;

	Token[0] = 0;
	iStopPos = iCurPosTo;

	if(iCurPosFrom > iCurPosTo)
		return false;

	for(pos = iCurPosFrom; pos < iCurPosTo; pos++ )
	{
//+ 		chScope = m_pTextMap[pos];

		char ch = text.operator [](pos);  //get current char

		if( (ch == ' ') || (ch == 0x09) )	  //space or tab
			continue;
		else
		{
			iStartPos = pos;
			break;
		}
	}

	idx = 0;
	for(pos = iStartPos; pos < iCurPosTo; pos++ )
	{
		char ch = text.operator [](pos);  //get current char

		if( ch == 0x0d || ch == 0x0a)
		{
			break;
		}

		if( idx < (iTokenSize - 1) )
			Token[idx] = ch;
		idx++;
	}

	if(idx < iTokenSize)
		Token[idx] = 0;
	else
		Token[iTokenSize-1] = 0;

	pos--;
	iStopPos = pos;

	return true;
}


bool GpIntellisenseImpl::GetNextToken(wxCharBuffer& text, int iCurPosTo, char* Token, int iTokenSize, int& iStartPos, 
									  int& iStopPos, bool& bIsAlpha, bool bIgnoreCommentStringInactive, bool bIncludeDoubleColon)
{
	//char chScope;
	int iCurPosFrom;
	int pos;
	int idx = 0;


	iCurPosFrom = iStopPos + 1;
//+ 	if(iStopPos > 0)
//+ 		iCurPosFrom++;

	bIsAlpha = false;
	Token[0] = 0;
	iStopPos = iCurPosTo - 1;

	if(iCurPosFrom >= iCurPosTo)
		return false;

	for(pos = iCurPosFrom; pos < iCurPosTo; pos++ )
	{
//+ 		chScope = m_pTextMap[pos];

		char ch = text.operator [](pos);  //get current char

		if( isSpace(ch) || (bIgnoreCommentStringInactive && CanIgnore(pos)) )
			continue;
		
		if( isAlpha(ch) )
		{
			iStartPos = pos;
			bIsAlpha = true;
			break;
		}
		else
		{
			Token[0] = ch;
			Token[1] = 0;

			iStartPos = pos;
			iStopPos = pos;

			bIsAlpha = false;
			return true;

		}
	}
	if(!bIsAlpha)
	{
		return true;
	}

	idx = 0;
	for(pos = iStartPos; pos < iCurPosTo; pos++ )
	{
		char ch = text.operator [](pos);  //get current char

		if( /*isSpace(ch) ||*/ isComment(pos)/* || !isAlpha(ch)*/)
		{
			break;
		}
//-------------------------------
		if( isSpace(ch) || !isAlpha(ch))
		{
			if(!bIncludeDoubleColon)
				break;

			int iNextValidCharPos;
			if(!isDoubleColon(text, iCurPosTo, pos, iNextValidCharPos))
				break;

			pos = GetNextValidCharAndPos(text, iCurPosTo, iNextValidCharPos, ch);
			if( !isAlpha(ch) )
				break;

			pos--;

			if( idx < (iTokenSize - 1) )
				Token[idx] = ':';
			idx++;

			if( idx < (iTokenSize - 1) )
				Token[idx] = ':';
			idx++;

			continue;

		}
//-------------------------------

		if( idx < (iTokenSize - 1) )
			Token[idx] = ch;
		idx++;
	}

	if(idx < iTokenSize)
		Token[idx] = 0;
	else
		Token[iTokenSize-1] = 0;

	pos--;
	iStopPos = pos;

	return true;
}

bool GpIntellisenseImpl::isDoubleColon(wxCharBuffer& text, int iCurPosTo, int iStartPos, int& iStopPos)
{
	char ch;
	int pos;
	iStopPos = iStartPos;

	pos = GetNextValidCharAndPos(text, iCurPosTo, iStartPos-1, ch);

	if(pos == -1)
		return false;

	if(ch != ':')
		return false;

	pos++;

	if(pos >= iCurPosTo)
		return false;

	ch = text.operator [](pos);

	if(ch != ':')
		return false;

	iStopPos = pos;

	return true;
}

bool GpIntellisenseImpl::GetToken(wxCharBuffer& text, int CurPos, char* Token, int& iStartPos, int& iStopPos, bool bForward)
{
	bForward = bForward; //suppress compile warning
	bool bFound = false;

	char ch;
	int pos = CurPos;
	int idx;

	Token[0] = 0;

	while(1)
	{
		ch = text.operator [](pos);
		pos++;

		if( (ch == 0x0d) || (ch == 0x0a) )
			break;

		if( isSpace(ch) || isComment(pos) )
		{
			continue;
		}

		pos--;
		iStartPos = pos;
		bFound = true;
		break;
	}

	if(!bFound)
		return false;

	idx = 0;
	while(1)
	{
		ch = text.operator [](pos);
		pos++;

		if( (ch == 0x0d) || (ch == 0x0a) )
			break;

		if( isSpace(ch) || isComment(pos - 1) )
			break;

		Token[idx] = ch;
		idx++;
	}
	Token[idx] = 0;

	iStopPos = pos - 2;
	return true;
}

TT GpIntellisenseImpl::GetTokenIdReverce(wxCharBuffer& text, int CurPos, int iFileSize, bool bSkipBrackets)
{
	int iStartPos;
	char ReverceToken[INTL_WIDE_TOKEN_SIZE];
	TT iTokenID;

	iTokenID = GetTokenIdReverce(text, CurPos, iStartPos, ReverceToken, iFileSize, bSkipBrackets);

	return iTokenID;
}

TT GpIntellisenseImpl::GetTokenIdReverce(wxCharBuffer& text, int CurPos, int& iStartPos, int iFileSize, bool bSkipBrackets)
{
	char ReverceToken[INTL_WIDE_TOKEN_SIZE];
	TT iTokenID;

	iTokenID = GetTokenIdReverce(text, CurPos, iStartPos, ReverceToken, iFileSize, bSkipBrackets);

	return iTokenID;
}

TT GpIntellisenseImpl::GetTokenIdReverce(wxCharBuffer& text, int CurPos, int& iStartPos, char* ReverceToken, int iFileSize, bool bSkipBrackets)
{
	char Token[INTL_WIDE_TOKEN_SIZE];
	int iLength;
	bool bRet;
	TT iID;

	if( (CurPos < 0) || (CurPos > iFileSize) )
		return TOKEN_UNDEFINED;

	bRet = GetTokenReverce(text, CurPos, iStartPos, Token, ReverceToken, iLength, bSkipBrackets);
	if(!bRet)
		return TOKEN_UNDEFINED;

	ReverceToken[0]=0;	 //clear string
	GetTokenReverce(text, CurPos, iStartPos, ReverceToken); //TBD have to speed up this !!!!!!!

	if(!strcmp(ReverceToken, "fi"))	//if
		iID = TOKEN_IF;
	else if(!strcmp(ReverceToken, "rof"))  //for
		iID = TOKEN_FOR;
	else if(!strcmp(ReverceToken, "elihw"))  //while
		iID = TOKEN_WHILE;
	else if(!strcmp(ReverceToken, "esle"))  //else
		iID = TOKEN_ELSE;
	else if(!strcmp(ReverceToken, "hctiws"))  //switch
		iID = TOKEN_SWITCH;
	else if(!strcmp(ReverceToken, "esac"))  //case
		iID = TOKEN_CASE;
	else if(!strcmp(ReverceToken, "ecapseman"))  //namespace
		iID = TOKEN_NAMESPACE;
	else
		iID = TOKEN_UNDEFINED;

	return iID;
}

bool GpIntellisenseImpl::GetTokenReverce(wxCharBuffer& text, int CurPos, int& iStartPos, char* ReverceToken, bool bSkipBrackets)
{
	char Token[INTL_WIDE_TOKEN_SIZE];
	int iLength;
	bool bRet;

	bRet = GetTokenReverce(text, CurPos, iStartPos, Token, ReverceToken, iLength, bSkipBrackets);
	return bRet;
}

bool GpIntellisenseImpl::GetTokenReverce(wxCharBuffer& text, int CurPos, int& iStartPos, bool bSkipBrackets)
{
	char ReverceToken[INTL_WIDE_TOKEN_SIZE];
	char Token[INTL_WIDE_TOKEN_SIZE];
	int iLength;
	bool bRet;

	bRet = GetTokenReverce(text, CurPos, iStartPos, Token, ReverceToken, iLength, bSkipBrackets);
	return bRet;
}

bool GpIntellisenseImpl::GetTokenReverce(wxCharBuffer& text, int CurPos, int& iStartPos, char* Token, char* ReverceToken, int& iLength, bool bSkipBrackets)
{
	char ch;
	int pos = CurPos;
	int idx;
	int count=0;
	int iBrStartPos;

	Token[0] = 0;
	ReverceToken[0] = 0;

	while(1)
	{
		pos--;

		if(pos < 0)
		{
			return false;
		}

		ch = text.operator [](pos);

		if( isSpace(ch) || isComment(pos) )
		{
			continue;
		}
		else if( !bSkipBrackets && (ch == ')' ) )
		{
			return false;
		}
		else if( ch == ']' ||
				 ch == ')'
				 )
		{
//			if(SkipBrackets(text, pos, iBrStartPos, (ch == ')') ? true : false, false))	//reverse
            if(SkipBrackets(text, pos, iBrStartPos, ch, false))	//reverse // tasatrya, SPR147370, 07/09/2015
			{
				pos = iBrStartPos;
				continue;
			}
			else
				break;
		}
		else
			break;
	}

	pos++;
	while(1)
	{
		pos--;

		if(pos < 0)
		{
			break;
		}

		ch = text.operator [](pos);

		if(isAlpha(ch) || (ch == '~'))
		{
			count++;
			continue;
		}
		else
		{
			break;
		}
	}

	if(!count)
		return false;

	iStartPos = pos + 1;

	for( idx = 0; idx < count; idx++ )
	{
		ch = text.operator [](iStartPos + idx);
		Token[idx] = ch;
		ReverceToken[count-idx-1] = ch;
	}
	Token[count] = 0;
	ReverceToken[count] = 0;
	iLength = count;
	
	return true;
}

bool GpIntellisenseImpl::SkipBrackets(wxCharBuffer& text, int CurPos, int& iStartPos, char chRndBracket, bool bForward)
{
	int pos;
	char ch;

    char chClose;
    char chOpen;

    if (chRndBracket == '(' || chRndBracket == ')')
    {
        chOpen  = '(';
        chClose = ')';
    }
    else if (chRndBracket == '[' || chRndBracket == ']')
    {
        chOpen  = '[';
        chClose = ']';
    }
    else if (chRndBracket == '{' || chRndBracket == '}')
    {
        chOpen  = '{';
        chClose = '}';
    }
    else
    {
        return false;
    }

	int count = 0;

	if(bForward)
	{
		pos = CurPos-1;
		while(1)
		{
			pos++;
			if(pos >= m_iCursorCurrentPos) // ????????????????
				return false;  
			ch = text.operator [](pos);
			if( ch == chOpen )
			{
				count++;
				continue;
			}
			else if( ch == chClose )
			{
				count--;
				if(!count)
				{
					iStartPos = pos;
					return true;
				}
				continue;
			}
			else
				continue;
		}
	}
	else //ReverseGetWordUnderCursor
	{
		pos = CurPos+1;
		while(1)
		{
			pos--;
			if(pos < 0)
				return false;  //ERROR no matching bracket
			ch = text.operator [](pos);
			if( ch == chClose )
			{
				count++;
				continue;
			}
			else if( ch == chOpen )
			{
				count--;
				if(!count)
				{
					iStartPos = pos;
					return true;
				}
				continue;
			}
			else
				continue;
		}
	}
	return false;
}


//level = 0 - comment
//level = 1 - string
//level > 1 - scope level. support 125 scope nesting ( 127 - 1(comment) - 1(string) )
//level 1xxx xxxx - we are in round brackets
//level 0xxx xxxx - we are not in round brackets
bool GpIntellisenseImpl::UpdateFileMap(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo, std::string& strFileName, bool bEditedFile)
{
	try
	{
//+ 	char chScope = 1;
	unsigned char chScope = 2; // 0 - comment; 1 - string; 0x3f inactive
	int pos;
	bool bWatchComment = false;
	bool bSkipLineComment = false;
	bool bWaitBlockCommentEnd = false;
	bool bWaitStringEnd = false;
	int iRoundStart = -1;
	int iRoundEnd = -1;
	//int idx = 0;
	bool bWatchGlobalScopeLeave = false;
	bool bWatchScope = false;
	int iRoundBracketsNum = 0;
	char ReverceToken[INTL_WIDE_TOKEN_SIZE];
	int iTokenStartPos;
	bool bOneCommandScope = false;
	int brpos;
	int iBrStartPos;
	bool bNewLineStart=false;
	bool bWatchFirstValidChar=true;
	int iPPsStartPos = -1;
	bool bTryPPs=false;
	bool bSkipInactive = false;
	int iPPsPos;
	int iPPsId;
	char chParam1[INTL_WIDE_TOKEN_SIZE];
	char chParam2[INTL_WIDE_TOKEN_SIZE];
	int iFileSize = iCurPosTo;
	bool bCheckFor_Else_ = false;
	int iLastScopeEnd = -1;
	int i_else_Start = -1;
	bool bScopeTokenFound = false;
	bool bNamespaceScope = true;
	int iWhat2Do = W2D_NO_CHANGE;
	//int iFileMapSpaceUsage = iCurPosTo;	//debug usage only
//+ 	bool bRoundBracketStart = false;
	unsigned char chScopeRoundBracketMask = 0x00; 

    int iCursorCurrentPos = iCurPosTo; 

	if(bEditedFile) //recalculate iCurPosFrom
	{
		SS_POS_REMOVE_FROM(iCurPosFrom);
		if(iCurPosFrom <= 0)
			SS_POS_ADD(0, GLOBAL_SCOPE_START);
		iCurPosFrom = SS_POS_GET_LAST();

//+ 		m_mapPPsDEFS.erase( m_mapPPsDEFS.begin(), m_mapPPsDEFS.end() ); 

	}

	LIST_CLEAR();

	if ((iFileSize + m_iMapStartPosStack[m_iPosStackPtr]) > ((int)m_pTextGlobalMap.size()))
		m_pTextGlobalMap.resize(iFileSize + m_iMapStartPosStack[m_iPosStackPtr], 0);

//Recalc CursorFromPos and Level to start with.
	if(iCurPosFrom > 0) // if we are starting not from beginning of file
	{
		if(AfterRoundBracket(text, iCurPosFrom, brpos))
		{
//			if(SkipBrackets(text, brpos, iBrStartPos, true, false)) //true is for ')'   false = reverse
            if(SkipBrackets(text, brpos, iBrStartPos, '(', false)) //true is for ')'   false = reverse // tasatrya, SPR147370, 07/09/2015
				iCurPosFrom = iBrStartPos;
			else
				iCurPosFrom = 1; //the next command will -1 so the actual pos = 0
		}


		chScope = m_pTextMap[iCurPosFrom-1];

//+ 		idx = iCurPosFrom - 1;
//+ 		while(idx > 0)	//find out what level we are in.
//+ 		{
//+ 			chScope = m_pTextMap[idx];
//+ 			bool bInRoundBrackets = (m_pTextMap[idx] & 0x80) ? true : false;
//+ 			if( (chScope > 1) && !bInRoundBrackets )	//the prev char is not in comment so we can break because the level is found
//+ 				break;
//+ 			idx--;   //current char is in comment so continue backward
//+ 		}
//+ 		if(idx == 0)
//+ 			chScope = 1;
//+ 		iCurPosFrom = idx;   //recalculated posFrom 
	}
D_DISPLAY_POS(iCurPosFrom, 4)
//--------------------------------------------------------------------------
//+ 	if(	m_bJustStarted)
#ifdef DEBUG_DEFS_OUT
DEBUG_DEFS();
#endif

//+ if(	bEditedFile)
//+ 	m_setFiles.clear();
//+ std::set<std::string>::iterator it;
//+ it = m_setFiles.find(strFileName);
//+ if(it == m_setFiles.end())
//+ {
//+ 	m_dbManager->RemoveDynamicDb(false, strFileName);
//+ 	m_setFiles.insert(strFileName);
//+ }

	if(	bEditedFile)
	{
//+ 		m_dbManager->RemoveDynamicDb();
//+ 		strFileName = m_strCurrentFileName;
		m_iPPsStackPtr=-1;
		UpdatePPsMaps(iCurPosFrom);
//+ 		m_bJustStarted = false;
	}
#ifdef DEBUG_DEFS_OUT
DEBUG_DEFS();
#endif

//+ 	if(iCurPosFrom == 0)
//+ 	{
//+ 		bWatchFirstValidChar = true;
//+ 	}

	for(pos = iCurPosFrom; pos < iCurPosTo; pos++ )
	{
		m_pTextMap[pos] = chScope | chScopeRoundBracketMask;

//+ 		if(bRoundBracketStart)
//+ 		{
//+ 			unsigned char chActualLevel;
//+ 			//chActualLevel = chScope & 0x3f;
//+ 			chActualLevel = chScope | 0x40;
//+ 			m_pTextMap[pos] = chActualLevel;
//+ 		}


//+ char* pAlt = &m_pTextMap[pos];
//+ char ccc = pAlt[0];
//+ pAlt[0] = 0x7;
//+ ccc = m_pTextMap[pos];
//+ pAlt[0] = chScope;
//+ ccc = m_pTextMap[pos];

		unsigned char ch = text.operator [](pos);  //get current char

		if(bSkipInactive) 
		{
			m_pTextMap[pos] = (unsigned char)0x3f;	//inactive code

			if(ch == 0x0a)
			{
				bNewLineStart=true;
				if(bTryPPs)
				{
					bTryPPs = false;
					if(isPPs(text, iPPsStartPos, pos, iPPsPos, iPPsId, chParam1, chParam2))
					{
						iWhat2Do = WhatToDo(iPPsPos, iPPsId, chParam1, chParam2);
						if(iWhat2Do == W2D_ACTIVE)
						{
							bSkipInactive = false;
							if(bNewLineStart)
							{
								bWatchFirstValidChar=true;
								bNewLineStart = false;
							}
							continue;
						}
					}
				}
			}
			if(bWatchFirstValidChar)
			{
				if(!isSpace(ch)) 
				{
					bWatchFirstValidChar = false;
					if(ch == '#') //can be preprocessor
					{
						bTryPPs = true;
						iPPsStartPos = pos;
					}
				}
			}
			if(bNewLineStart)
			{
				bWatchFirstValidChar=true;
				bNewLineStart = false;
			}
//+ 			continue;
		}

		if( (ch == 0x0a) && !bSkipInactive)
		{
			bNewLineStart=true;
			if(bTryPPs)
			{
				bTryPPs = false;
				if(isPPs(text, iPPsStartPos, pos, iPPsPos, iPPsId, chParam1, chParam2))
				{
					if(m_iPosStackPtr > 0)
						iPPsPos = m_iFreezePos;

					StackPPs(iPPsPos, (PPS)iPPsId, chParam1, chParam2);
					iWhat2Do = WhatToDo(iPPsPos, iPPsId, chParam1, chParam2);
//+ 					if(0)
					if(iWhat2Do == W2D_PARSE_NEW_FILE)
					{
						std::string fileName = chParam1;

						int fileSize;
						wxCharBuffer fileContents;

						bool process = m_interface->GetFileTextRaw(fileName, fileContents, fileSize, strFileName, false);
						if(process && m_interface->GetFileModified(fileName))
						{
                            m_dbManager->RemoveDynamicDb(false, fileName);
                            
							if(m_iPosStackPtr == 0)
								m_iFreezePos = iPPsPos;

							int iTextMapStartPos = m_iMapStartPosStack[m_iPosStackPtr] + pos + 1;

							m_iPosStackPtr++;

							m_iMapStartPosStack[m_iPosStackPtr] = iTextMapStartPos;
							m_pTextMap.setOffset(iTextMapStartPos);

							//iFileMapSpaceUsage = iTextMapStartPos + fileSize; //just statistics. Should be < INTL_MAP_SIZE 4000000

						//************************************************
							UpdateFileMap(fileContents, 0, fileSize, fileName, false);
						//************************************************
							m_iPosStackPtr--;

							iTextMapStartPos = m_iMapStartPosStack[m_iPosStackPtr];
							m_pTextMap.setOffset(iTextMapStartPos);

						}
					}
					else if(iWhat2Do == W2D_INACTIVE)
					{
						bSkipInactive = true;
						continue;
					}
					else if(iWhat2Do == W2D_ACTIVE)
					{
						bSkipInactive = false;
					}
				}
			}
		}

//Wait for String or Char end
		if(bWaitStringEnd && !bSkipInactive)
		{
			char ch1 = text.operator [](pos+1);

			if(ch == 0x0d || ch == 0x0a)
			{
				if(bNewLineStart)
				{
					bWatchFirstValidChar=true;
					bNewLineStart = false;
				}
				bWaitStringEnd = false;	//cancel wait string end. For now assume that string can't be multiline
			}
			else if( (ch == '"') && (ch1 != '\\') )
			{
				m_pTextMap[pos] = 1 | chScopeRoundBracketMask;   //char in string
				bWaitStringEnd = false;	//cancel wait string end.
			}
			else
				m_pTextMap[pos] = 1 | chScopeRoundBracketMask;   //char in string

			continue;

		}
//Line comment
		if(bSkipLineComment)
		{
			if(ch == 0x0d || ch == 0x0a)
			{
				if(bNewLineStart)
				{
					bWatchFirstValidChar=true;
					bNewLineStart = false;
				}
				bSkipLineComment = false;
			}
			else
				m_pTextMap[pos] = 0 | chScopeRoundBracketMask;   //char in comment

			continue;

		}
//Block comment
		if(bWaitBlockCommentEnd)
		{
			m_pTextMap[pos] = 0 | chScopeRoundBracketMask;   //char in comment
			if(!bWatchComment)
			{
				if(ch == '*')
					bWatchComment=true;
				continue;
			}
			else
			{
				if(ch == '/')
				{
					bWatchComment=false;
					bWaitBlockCommentEnd=false;
					continue;
				}
				else if(ch != '*')
					bWatchComment=false;
				continue;
			}
			continue;
		}


//Check for Preprocessor
		if(bWatchFirstValidChar && !bSkipInactive)
		{
			if(!isSpace(ch)) 
			{
				bWatchFirstValidChar = false;
				if(ch == '#') //can be preprocessor
				{
					bTryPPs = true;
					iPPsStartPos = pos;
				}
			}
		}

		if(bNewLineStart && !bSkipInactive)
		{
			bWatchFirstValidChar=true;
			bNewLineStart = false;
		}

//+ 		if(bWatchScope) 
//+ 		{
//+ 			if(ch != '{')  //if not [ ){ ] combination
//+ 				bWatchScope = false;
//+ 		}

//Check for Line comment start
		if(ch == '/')
		{
			if(bWatchComment)
			{
				char prev_ch = 0;
				if(pos > 0)
					prev_ch = text.operator [](pos-1);  //get current char

				if(prev_ch == '/')
				{
					m_pTextMap[pos-1] = 0 | chScopeRoundBracketMask;   //prev char in comment
					m_pTextMap[pos] = 0 | chScopeRoundBracketMask;   //char in comment
					bWatchComment = false;
					bSkipLineComment = true;
				}
				else
				{
					bWatchComment = false;
					bSkipLineComment = false;
				}
			}
			else
				bWatchComment = true;

			continue;
		}
//Check for Block comment start
		else if(ch == '*')
		{
			if(bWatchComment)
			{
				char prev_ch = 0;
				if(pos > 0)
					prev_ch = text.operator [](pos-1);  //get current char

				if(prev_ch == '/')
				{
					m_pTextMap[pos-1] = 0 | chScopeRoundBracketMask;   //prev char in comment
					m_pTextMap[pos] = 0 | chScopeRoundBracketMask;   //char in comment
					bWatchComment = false;
					bWaitBlockCommentEnd = true;
				}
				else
				{
					bWatchComment = false;
					bWaitBlockCommentEnd = false;
				}
			}

			continue;
		}
		else if(bSkipInactive)
			continue;

//Check if String or Char
		else if( (ch == '"') || (ch == '\'') ) //string or char
		{
			m_pTextMap[pos] = 1 | chScopeRoundBracketMask;
			bWaitStringEnd = true;

			if(bCheckFor_Else_)   // 
			{
				bCheckFor_Else_ = false;

				while(LIST_LAST() == SCOPE_S_IF)
				{
					LIST_POP();
					chScope--;
					if(chScope < 2) //ERROR (scope can be >= 2   extra close [}] bracket)
					{
						chScope = 2;
						LIST_CLEAR();
						break;
					}
				}
				UpdateLevelsBefore(iLastScopeEnd, -1, pos, chScope);
			}
			//CHAR handling
			if( (ch == '\'') && (pos < iCurPosTo-3) )
			{
				char ch1 = text.operator [](pos+1);
				if(ch1 == '\\')
				{
					ch1 = text.operator [](pos+3);
					if(ch1 == '\'')
					{
						m_pTextMap[pos] = 1 | chScopeRoundBracketMask;
						m_pTextMap[pos+1] = 1 | chScopeRoundBracketMask;
						m_pTextMap[pos+2] = 1 | chScopeRoundBracketMask;
						m_pTextMap[pos+3] = 1 | chScopeRoundBracketMask;
						pos+=3;
						bWaitStringEnd = false;
						continue;
					}
					else //ERROR
					{
						m_pTextMap[pos] = chScope | chScopeRoundBracketMask;
						m_pTextMap[pos+1] = chScope | chScopeRoundBracketMask;
						pos+=1;
						bWaitStringEnd = false;
						continue;
					}
				}
				else
				{
					ch1 = text.operator [](pos+2);
					if(ch1 == '\'')
					{
						m_pTextMap[pos] = 1 | chScopeRoundBracketMask;
						m_pTextMap[pos+1] = 1 | chScopeRoundBracketMask;
						m_pTextMap[pos+2] = 1 | chScopeRoundBracketMask;
						pos+=2;
						bWaitStringEnd = false;
						continue;
					}
					else //ERROR
					{
						m_pTextMap[pos] = chScope | chScopeRoundBracketMask;
						bWaitStringEnd = false;
						continue;
					}
				}
			}

			continue;
		}
		else if(ch == '(') 
		{
			//m_pTextMap[pos] = chScope; //for now it is current scope 
			unsigned char prevCh;

			if(iRoundBracketsNum == 0)   //if ( start
			{
				bScopeTokenFound = false;
				iRoundStart = pos;
				iRoundEnd = -1;
				int dummyPos;
				int iScopeTokenId;
				int iPrevTokenId;

				iScopeTokenId = GetTokenIdReverce(text, iRoundStart, iTokenStartPos, ReverceToken, iFileSize, false);

				iPrevTokenId = GetTokenIdReverce(text, iTokenStartPos, dummyPos, ReverceToken, iFileSize, false);

				dummyPos = GetPrevValidCharPos(text, iRoundStart-1);
				prevCh = text.operator [](dummyPos);  //get current char

				switch(iScopeTokenId)
				{
				//----------------------
				case TOKEN_IF:

					bScopeTokenFound = true;

					if(iPrevTokenId == TOKEN_ELSE) // [else if] detected
					{
						int sid = LIST_LAST();
						if(sid == SCOPE_S_ELSE)
						{
							LIST_POP();
							LIST_PUSH(SCOPE_S_IF);
						}
						else //ERROR (detected [else if] without preceding [if])
						{
							//Although ERROR detected, we can continue
							LIST_PUSH(SCOPE_S_IF);
						}
					}
					else // just [if] detected
					{
						LIST_PUSH(SCOPE_S_IF);
					}

					break;

				//----------------------
				case TOKEN_FOR:
				case TOKEN_WHILE:
				case TOKEN_SWITCH:
				case TOKEN_CASE:
					bScopeTokenFound = true;
					LIST_PUSH(SCOPE_S_SIMPLE);
					break;

				//----------------------
				default:
					bScopeTokenFound = false;
					break;
				}
			}

			if(bScopeTokenFound)
			{
				if(iRoundBracketsNum == 1)   
				{
					//-------------------
					chScopeRoundBracketMask = 0x40;
					m_pTextMap[pos] = chScope | chScopeRoundBracketMask;

//+ 					bRoundBracketStart =true;
//+ 					unsigned char chActualLevel;
//+ 					//chActualLevel = chScope & 0x3f;
//+ 					chActualLevel = chScope | 0x40;
//+ 					m_pTextMap[pos] = chActualLevel;
					//-------------------
				}
			}
			else
			{
				if( (iRoundBracketsNum == 0) && (prevCh != ')') )   
				{
					//-------------------
					chScopeRoundBracketMask = 0x40;
					m_pTextMap[pos] = chScope | chScopeRoundBracketMask;

//+ 					bRoundBracketStart =true;
//+ 					unsigned char chActualLevel;
//+ 					//chActualLevel = chScope & 0x3f;
//+ 					chActualLevel = chScope | 0x40;
//+ 					m_pTextMap[pos] = chActualLevel;
					//-------------------
				}
			}

			iRoundBracketsNum++;

			continue;
		}
		else if(ch == ')') //if ) end
		{

			//m_pTextMap[pos] = chScope; //for now it is current scope

			iRoundBracketsNum--;
			if(iRoundBracketsNum < 0) //ERROR (Round Brackets Mismatch)
			{
				iRoundBracketsNum = 0;
			}

			if(bScopeTokenFound)
			{
				if(iRoundBracketsNum == 1)   
				{
					//-------------------
					m_pTextMap[pos] = chScope | chScopeRoundBracketMask;
					chScopeRoundBracketMask = 0x00;

//+ 					bRoundBracketStart =false;
//+ 					unsigned char chActualLevel;
//+ 					//chActualLevel = chScope & 0x3f;
//+ 					chActualLevel = chScope | 0x40;
//+ 					m_pTextMap[pos] = chActualLevel;
					//-------------------
				}
			}
			else
			{
				if(iRoundBracketsNum == 0)   
				{
					//-------------------
					m_pTextMap[pos] = chScope | chScopeRoundBracketMask;
					chScopeRoundBracketMask = 0x00;

//+ 					bRoundBracketStart =false;
//+ 					unsigned char chActualLevel;
//+ 					//chActualLevel = chScope & 0x3f;
//+ 					chActualLevel = chScope | 0x40;
//+ 					m_pTextMap[pos] = chActualLevel;
					//-------------------
				}
			}

			if(iRoundBracketsNum == 0)
			{
				iRoundEnd = pos;

				if(bScopeTokenFound)
				{
					bScopeTokenFound = false;
					iRoundEnd = pos;

					bWatchScope = true;
					bOneCommandScope = true;
				}
				else
				{
					bWatchGlobalScopeLeave = true;
				}
			}

			continue;
		}
		else if(ch == '{') //if scope start
		{
			if(iRoundBracketsNum > 0)   //ERROR  ( extra round bracket) 
			{
				chScopeRoundBracketMask = 0x00;
//+ 				bRoundBracketStart =false;

				iRoundBracketsNum = 0;
			}

			if(chScope == 2) //if currently we are in global scope
			{
				int iTokenStartPos = 0;
				int iScopeTokenId = GetTokenIdReverce(text, pos, iTokenStartPos, iFileSize);
				int iScopeTokenId1 = GetTokenIdReverce(text, iTokenStartPos, iFileSize);

				if(iScopeTokenId == TOKEN_NAMESPACE || iScopeTokenId1 == TOKEN_NAMESPACE)
				{
					bNamespaceScope = true;

					m_pTextMap[pos] = chScope | chScopeRoundBracketMask; 

					bWatchScope = false;
					bOneCommandScope = false;
					iRoundStart = -1;
					iRoundEnd = -1;

					continue;
				}

				chScope++; //assume that if we are in global scope and [{] detected then level will increase

				m_pTextMap[pos] = chScope | chScopeRoundBracketMask; 

				LIST_PUSH(SCOPE_S_SIMPLE);

				UpdateLevelsBefore(iRoundStart, iRoundEnd, pos, chScope);

				if(bEditedFile)
				{
					if(iRoundStart > 0)
						SS_POS_ADD(iRoundStart, GLOBAL_SCOPE_STOP);
					else
						SS_POS_ADD(pos, GLOBAL_SCOPE_STOP);
				}

				bWatchScope = false;
				bOneCommandScope = false;
				iRoundStart = -1;
				iRoundEnd = -1;

				continue;
			}

			chScope++;

			m_pTextMap[pos] = chScope | chScopeRoundBracketMask;

 			if(bWatchScope)
			{
				bWatchScope = false;

				bOneCommandScope = false;

				UpdateLevelsBefore(iRoundStart, iRoundEnd, pos, chScope);

				iRoundStart = -1;
				iRoundEnd = -1;

				int sid = LIST_LAST();
				sid |= 0x40;
				LIST_POP();
				LIST_PUSH((SCOPE_TYPE)sid);
			}

			continue;
		}
		else if(ch == '}') //if scope end
		{
			if(iRoundBracketsNum > 0)   //ERROR  ( extra round bracket) 
			{
				chScopeRoundBracketMask = 0x00;
//+ 				bRoundBracketStart =false;

				iRoundBracketsNum = 0;
			}

			m_pTextMap[pos] = chScope | chScopeRoundBracketMask;   //scope end
			chScope--;

			if(chScope < 2) //ERROR (scope can be >= 2   extra close [}] bracket)
			{
				chScope = 2;
				if(bNamespaceScope)
					bNamespaceScope = false;
				else
				{
					//ERROR	(scope can be >= 2   extra close [}] bracket)
				}
				LIST_CLEAR();
				continue;
			}

			if( (chScope == 2) && bEditedFile)
				SS_POS_ADD(pos+1, GLOBAL_SCOPE_START);

			int sid = LIST_LAST();
			LIST_POP();	//POP Current
			iLastScopeEnd = pos;

			if(sid == SCOPE_M_IF)   //[if] or [else if] scope clossed 
			{
				bCheckFor_Else_ = true;
			}
			else if(sid == SCOPE_M_ELSE)   //[else] scope clossed 
			{
				bCheckFor_Else_ = false;

//+ 				if( (LIST_LAST() == SCOPE_TYPE::SCOPE_S_IF) || 
//+ 					(LIST_LAST() == SCOPE_TYPE::SCOPE_M_IF) )	 // The Previous Scope
				if(LIST_LAST() == SCOPE_S_IF) 
				{
					bCheckFor_Else_ = true;
					LIST_POP();	//POP Previous
					chScope--;
				}
			}
			else if(sid == SCOPE_M_SIMPLE)   //[while/for] scope clossed 
			{
				bCheckFor_Else_ = false;

//+ 				if( (LIST_LAST() == SCOPE_TYPE::SCOPE_S_IF) || 
//+ 					(LIST_LAST() == SCOPE_TYPE::SCOPE_M_IF) )	 // The Previous Scope
				if(LIST_LAST() == SCOPE_S_IF) 
				{
					bCheckFor_Else_ = true;
					LIST_POP();	//POP Previous
					chScope--;
				}
			}
			else //ERROR
			{
			}

			continue;
		}
		else
		{
			if(ch == ';')
			{
				chScopeRoundBracketMask = 0x00;
//+					bRoundBracketStart =false;
//+ 				iRoundBracketsNum = 0;

				if(!bScopeTokenFound)
				{
					if(iRoundBracketsNum > 0)   //ERROR  ( extra round bracket) 
					{
						iRoundBracketsNum = 0;
					}
				}
			}

			m_pTextMap[pos] = chScope | chScopeRoundBracketMask;   //current scope
//+ 			if(bRoundBracketStart)
//+ 			{
//+ 				unsigned char chActualLevel;
//+ 				//chActualLevel = chScope & 0x3f;
//+ 				chActualLevel = chScope | 0x40;
//+ 				m_pTextMap[pos] = chActualLevel;
//+ 			}

			bWatchComment=false;  //bWatchComment is set when '/' detected. If we are here i.e. current char is not
								  // '/' or '*' that means that comment is not started so reset bWatchComment

			if( isSpace(ch) )   //between ')' and '{' can be only space or tab or 0x0d or 0x0a
				continue;

			//-------------------------------------------------------------
			//if we are here then that is valid char
			//-------------------------------------------------------------

			if(bCheckFor_Else_)	//else
			{
				bCheckFor_Else_ = false;

				int tid = GetNextTokenID(text, pos, iCurPosTo);

				if( (tid == TOKEN_ELSE) || (tid == TOKEN_ELSE_IF))    
				{
					LIST_PUSH(SCOPE_S_ELSE);

					if(tid == TOKEN_ELSE)
					{
						bWatchScope = true;
						bOneCommandScope = true;
					}

					for(int ep = 0; ep < 4; ep++)
					{
						m_pTextMap[pos] = chScope | chScopeRoundBracketMask;
						pos++;
					}
					i_else_Start = pos;
					pos--;

					iRoundStart = -1;
					iRoundEnd = -1;

					continue;
				}
				else //if(tid != TOKEN_ELSE)    
				{
					while(LIST_LAST() == SCOPE_S_IF)
					{
						LIST_POP();
						chScope--;
						if(chScope < 2) //ERROR (scope can be >= 2   extra close [}] bracket)
						{
							chScope = 2;
							LIST_CLEAR();
							break;
						}
					}
					UpdateLevelsBefore(iLastScopeEnd+1, -1, pos, chScope);
				}
			}

			if(bWatchScope)
			{
				bWatchScope = false;

				//This is the FIRST char in OneCommandScope so it is equivalent to [{]   for block scope

				chScope++;

				m_pTextMap[pos] = chScope | chScopeRoundBracketMask;   //current scope

				if(LIST_LAST() == SCOPE_S_ELSE) 
					UpdateLevelsBefore(i_else_Start, -1, pos, chScope);
				else 
					UpdateLevelsBefore(iRoundStart, iRoundEnd, pos, chScope);
			}

			if(bOneCommandScope)   //we are between if(...) and possible "{"  . bOneCommandScope will reset if "{" found.
			{
				int sid = LIST_LAST();

				if(ch == ';') //This is the LAST char in OneCommandScope so it is equivalent to [}]   for block scope
				{
					bOneCommandScope = false;
				iRoundStart = -1;
				iRoundEnd = -1;

					m_pTextMap[pos] = chScope | chScopeRoundBracketMask;   //scope end
					chScope--;

					if(chScope < 2) //ERROR (scope can be >= 2   extra close [}] bracket)
					{
						chScope = 2;
						LIST_CLEAR();
						continue;
					}

					LIST_POP();	//POP Current
					iLastScopeEnd = pos;

					if(sid == SCOPE_S_IF)   //[if] or [else if] scope clossed 
					{
						bCheckFor_Else_ = true;
					}
					else if(sid == SCOPE_S_ELSE)   //[else] scope clossed 
					{
						bCheckFor_Else_ = false;

//+ 						if( (LIST_LAST() == SCOPE_S_IF) || 
//+ 							(LIST_LAST() == SCOPE_M_IF) )	 // The Previous Scope
						if(LIST_LAST() == SCOPE_S_IF)	 // The Previous Scope
						{
							bCheckFor_Else_ = true;
							LIST_POP();	//POP Previous
							chScope--;
						}
					}
					else if(sid == SCOPE_S_SIMPLE)   //[while/for] scope clossed 
					{
						bCheckFor_Else_ = false;

						if( (LIST_LAST() == SCOPE_S_IF) || 
							(LIST_LAST() == SCOPE_M_IF) )	 // The Previous Scope
						{
							bCheckFor_Else_ = true;
							LIST_POP();	//POP Previous
							chScope--;
						}
					}
					else //ERROR
					{
					}

					continue;
				}
				else  //ch != ';' and  bOneCommandScope  
				{
					m_pTextMap[pos] = chScope | chScopeRoundBracketMask;

					continue;
				}
			}
			if(bWatchGlobalScopeLeave)
			{
				bWatchGlobalScopeLeave = false;
				iRoundStart = -1;
				iRoundEnd = -1;
			}
		}
	}
//DEBUG---------------------------------------------------------------
#ifdef DEBUG_MAP_FILE_OUT
DEBUG_FILE_OUT(text, iFileSize);
#endif
//END OF DEBUG--------------------------------------------------------

//DEBUG---------------------------------------------------------------
#ifdef DEBUG_OBJECTS_OUT
	ofstream out("DEBUG_Objects.h", ios::app); 
	out << endl; 
	out << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl; 
	out << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl; 
	out << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl; 
	out << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl; 
	out << "FILE = " << strFileName << endl; 
	out << "MAP SPACE USAGE = " << iFileMapSpaceUsage << " bytes" << endl; 
	out << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl; 
	out << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl; 
	out << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl; 
	out << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%" << endl; 
	out << endl; 
	out.close();
#endif
//END OF DEBUG--------------------------------------------------------

	std::string strFN = strFileName;
	if(bEditedFile)
		LN_POS_REMOVE_FROM(0);

//************************************************
//+ 	m_dbManager->RemoveDynamicDb(strFileName);

    //sboyajya-SPR166316
    //m_iCursorCurrentPos variable should be initialized with size of analyzed file.
    m_iCursorCurrentPos = iCursorCurrentPos;

	ExtractObjects(text, 0, iFileSize, strFileName, bEditedFile);

//************************************************
	LIST_CLEAR();

#ifdef DEBUG_DEFS_OUT
DEBUG_DEFS();
#endif
	}
	catch(...)
	{
		// just don't crash
	}
	return true;
}

//zero based idx
//+ void GpIntellisenseImpl::ListIf(int idx, int value)
//+ {
//+ 	int size = m_listIf.size();
//+ 	if(size < idx)
//+ 	{
//+ 		m_listIf.push_back(value);
//+ 		return;
//+ 	}
//+ 
//+ 	std::list<int>::iterator it;
//+ 	it = m_listIf.begin();
//+ 	std::advance(it, idx);
//+ 	m_listIf.insert(it, value);
//+ }

//zero based idx
//+ int GpIntellisenseImpl::ListIf(int idx)
//+ {
//+ 	int size = m_listIf.size();
//+ 	if(size < idx)
//+ 		return -1;
//+ 
//+ 	std::list<int>::iterator it;
//+ 	it = m_listIf.begin();
//+ 	std::advance(it, idx);
//+ 	return *it;
//+ }

//zero based idx
//+ bool GpIntellisenseImpl::ListIfRemove(int idx)
//+ {
//+ 	int size = m_listIf.size();
//+ 	if(size < idx)
//+ 		return false;
//+ 
//+ 	std::list<int>::iterator it;
//+ 	it = m_listIf.begin();
//+ 	std::advance(it, idx);
//+ 	m_listIf.erase(it);
//+ 	return true;
//+ }

//zero based idx
//+ void GpIntellisenseImpl::ListIfReplace(int idx, int value)
//+ {
//+ 	int size = m_listIf.size();
//+ 	if(idx < 0)
//+ 		return;
//+ 
//+ 	if(size < idx)
//+ 		return;
//+ 
//+ 	std::list<int>::iterator it;
//+ 	it = m_listIf.begin();
//+ 	std::advance(it, idx);
//+ 	it = m_listIf.erase(it);
//+ 	m_listIf.insert(it,value);
//+ }

//+ std::list<int>::iterator GpIntellisenseImpl::L_idx(int idx)
//+ {
//+ 	//NOT IMPLEMENTED
//+ 	return itIf;
//+ }

//DEBUG---------------------------------------------------------------
#ifdef DEBUG_IFLIST_OUT
void GpIntellisenseImpl::DEBUG_IF_LIST_OUT()  //DEBUG_IfList.cpp
{
	std::list<int>::iterator it;
	std::string str;

	ofstream out("DEBUG_IfList.cpp"); 
	if(!out) { 
		cout << "Cannot open file.\n"; 
	}
	else
	{
		for (it=m_listIf.begin(); it!=m_listIf.end(); ++it)
		{
			if(*it == SCOPE_TYPE::SCOPE_S_IF)
				out << "SCOPE_TYPE::SCOPE_S_IF" << endl;

			else if(*it == SCOPE_TYPE::SCOPE_M_IF)
				out << "SCOPE_TYPE::SCOPE_M_IF" << endl;

			else if(*it == SCOPE_TYPE::SCOPE_S_ELSE)
				out << "SCOPE_TYPE::SCOPE_S_ELSE" << endl;

			else if(*it == SCOPE_TYPE::SCOPE_M_ELSE)
				out << "SCOPE_TYPE::SCOPE_M_ELSE" << endl;

			else if(*it == SCOPE_TYPE::SCOPE_S_SIMPLE)
				out << "SCOPE_TYPE::SCOPE_S_SIMPLE" << endl;

			else if(*it == SCOPE_TYPE::SCOPE_M_SIMPLE)
				out << "SCOPE_TYPE::SCOPE_M_SIMPLE" << endl;

			else
				out << "????????" << endl;

		}

		out.close();
	}
	int x=0;
}
#endif

#ifdef DEBUG_POSITIONS_OUT
void GpIntellisenseImpl::DEBUG_POS_MAP_OUT()  //DEBUG_Positions.log
{
	int iRow = 0;
	int iCol = 0;
	int pos;
	int id;
	std::string str;
	std::map<int, int>::iterator it;

	ofstream out("DEBUG_Positions.log"); 
	if(!out) { 
		cout << "Cannot open file.\n"; 
	}
	else
	{
		for (it=m_mapGlobalScopeStartStopPositions.begin(); it!=m_mapGlobalScopeStartStopPositions.end(); ++it)
		{
			pos = (*it).first;
			id = (*it).second;
			#ifdef _WINDOWS
			pTest->GetRowCol(pos, iRow, iCol);
			#endif

			str = (id == GLOBAL_SCOPE_START) ? "GLOBAL SCOPE START" : (id == GLOBAL_SCOPE_STOP) ? "GLOBAL SCOPE STOP" : "???????????";
			out << pos << " [" << iRow << ":" << iCol << "]    " << str << endl;
		}


		out.close();
	}
}
#endif

//END OF DEBUG--------------------------------------------------------
bool GpIntellisenseImpl::ExtractLocalObjects(wxCharBuffer& text, int iFileSize, int iCurPos)
{
	if(iCurPos < 1)
		return true;

	int pos;
	char chLevel;
	char chCurrentLevel;

	int iScopeStartPos = SS_POS_GET_PREV(iCurPos);

	char ch = text.operator [](iScopeStartPos);  //for local scope we have to parse only function definition 
	if(ch != '(')								 //so if the first char of the scope is not '(' them
		return true;							 //just return.


	if(iFileSize < 0)
		return false;

	int iLocalSize = iCurPos - iScopeStartPos + 1;
	m_pLocalTextMap.setOffset(iFileSize);

	int idx = iLocalSize - 1;
	//
	// Make sure the global map is big enough for this data
	if ((int)m_pTextGlobalMap.size() < (iFileSize + iLocalSize))
		m_pTextGlobalMap.resize(iFileSize + iLocalSize, 0);

	chCurrentLevel = m_pTextMap[iCurPos] & 0x3f;

	for(pos = iCurPos; pos >= iScopeStartPos; pos--)
	{
		m_pLocalTextMap[idx] = 0;
		chLevel = m_pTextMap[pos] & 0x3f;
		if( (chLevel < 2) || (chLevel > chCurrentLevel) )
		{
			idx--;
			continue;
		}

		if(chLevel < chCurrentLevel)
			chCurrentLevel = chLevel;

		if( (chLevel > 1) && (chLevel = chCurrentLevel))
			m_pLocalTextMap[idx] = 1;


		idx--;

	}

//DEBUG---------------------------------------------------------------
#ifdef DEBUG_LOCAL_MAP_FILE_OUT
DEBUG_LOCAL_FILE_OUT(text, iScopeStartPos, iCurPos);
#endif
//END OF DEBUG--------------------------------------------------------

	char Token[INTL_TOKEN_SIZE+1] = {0};
	bool is_alpha;
	int iStartPos;
	int iStopPos;

	idx = 0;
	iStopPos = iScopeStartPos - 1;	//  GetNextToken will increment pos
	int iDiff = iScopeStartPos - 1;

//+ 	for(pos = iScopeStartPos; pos < iCurPos; pos++)
	while(1)
	{
		if(iStopPos >= iCurPos)
			break;

		if(m_pLocalTextMap[idx] == 0)
		{
			iStopPos++;
			idx = iStopPos - iDiff;
//+ 			idx++;
			continue;
		}

//------------------------

//+ 		if( !GetNextToken(text, pos, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
		if( !GetNextToken(text, iCurPos, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
			break;

		if( !is_alpha && (Token[0] == '#') )
		{
			if(isLineFirstValidChar(text, iStartPos))
			{
				iStopPos = GetNextLineStartPos(text, iStopPos, iFileSize);
				idx = iStopPos - iDiff;
				continue;
			}
		}

		if( !is_alpha )
		{
//+ 			if(Token[0] == '=')
//+ 			{
//+ 				SkipExpression(text, iStopPos, iCurPos);
//+ 			}

			idx = iStopPos - iDiff;
			continue;
		}

		if(is_alpha)
		{

				chLevel = m_pTextMap[iStopPos+1] & 0x3f;
				iStopPos = ParseMember(text, iStopPos, iCurPos, iStartPos, Token, is_alpha, m_strCurrentFileName, true, TYPE_VAR, chLevel);
				idx = iStopPos - iDiff;
		}
//------------------------
	}





	return true;
}

bool GpIntellisenseImpl::isLineFirstValidChar(wxCharBuffer& text, int iPos)
{
	char ch;
	int pos;
	bool bAnotherCharFound = false;

	for(pos = iPos-1; pos >= 0; pos-- )
	{
		ch = text.operator [](pos);  //get current char

		if(isComment(pos) || ch == ' ' || ch == 0x0d)
			continue;

		if(ch == 0x0a)
			break;
		else
		{
			bAnotherCharFound = true;
			break;
		}
	}

	if(bAnotherCharFound)
		return false;
	return true;
}

bool GpIntellisenseImpl::ExtractObjects(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo, std::string strFileName, bool bEditedFile)
{
	char Token[INTL_TOKEN_SIZE+1] = {0};
	int iStartPos;
	int iStopPos;
	bool is_alpha;
	bool bCheckDestructor = false;

	//bool bObjectFound = false;
	std::string strCurrentObjectName;
	//int iObjDefPos;

	if(iCurPosFrom < 0)
		return true;
	if(iCurPosFrom >= iCurPosTo)
		return true;

	while(!m_ScopeStack.empty())
		m_ScopeStack.pop();

	m_strCurrentScope = "::";
	m_strCurrentScopeSimple = "";

	iStopPos = iCurPosFrom-1; //  GetNextToken will increment pos

	while(1)
	{
		if(iStopPos >= (iCurPosTo-1))
			break;

		if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
			break;

		unsigned char chScope = m_pTextMap[iStopPos];
		if(!strcmp(m_strCurrentScope.c_str(), "::") && chScope > 2)
			continue;

		if( !is_alpha )
		{
			if(Token[0] == '}')
			{
				if(!m_ScopeStack.empty())
				{
					//SPR161334
					size_t found;
					// m_strCurrentScope = m_ScopeStack.top();
					// m_strCurrentScopeSimple = GetScopeSimple(m_strCurrentScope);
					m_ScopeStack.pop();
					if(m_ScopeStack.empty())
					{
						m_strCurrentScope = "::";
						m_strCurrentScopeSimple = "";
					}
					else
					{
					m_strCurrentScope = m_ScopeStack.top();
					m_strCurrentScopeSimple = GetScopeSimple(m_strCurrentScope);
					found=m_strCurrentScope.find_last_of(":");		
					if (found - 1 > 0)
						m_strCurrentScope = m_strCurrentScope.substr(0, found-1);
					}
					if(m_strCurrentScope == "::")
						m_intInheritanceAccess = GpDbManager::INHERITANCE_PUBLIC;
				}
				else //ERROR
				{
				}
				continue;
			}
			else if(Token[0] == ';')
			{
				continue;
			}
			else if(Token[0] == '#')
			{
				int iTpos = iStopPos;
				if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
					break;
				if(!strcmp(Token, "define") && (iTpos == iStartPos - 1) )
				{
					iStopPos = Parse_Define(text, iStopPos, iCurPosTo, iStartPos, iTpos, strFileName, bEditedFile);
					continue;
				}
				iStopPos = GetNextLineStartPos(text, iStopPos, iCurPosTo);
				iStopPos--;
				continue;
			}
			else if(Token[0] == '~')
			{
				bCheckDestructor = true;
			}
		}

		if(is_alpha || bCheckDestructor)
		{
			bCheckDestructor = false;

			if( bEditedFile && !strcmp(Token, "using") ) //check for [using namespace]
			{
				if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
					break;
				if(!strcmp(Token, "namespace") )
				{
					if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
						break;
					
					std::string namespaceName = Token;
					m_dbManager->AddUsingNamespace(namespaceName, iStopPos );
					
					continue;
				}
				continue;
			}
			else if(!strcmp(Token, "struct"))
			{
				m_intInheritanceAccess = GpDbManager::INHERITANCE_PUBLIC;
				iStopPos = Parse_Struct(text, iStopPos, iCurPosTo, iStartPos, strFileName, bEditedFile, TYPE_STRUCT);
				continue;
			}
			else if(!strcmp(Token, "class"))
			{
				m_intInheritanceAccess = GpDbManager::INHERITANCE_PRIVATE;
				iStopPos = Parse_Struct(text, iStopPos, iCurPosTo, iStartPos, strFileName, bEditedFile, TYPE_CLASS);
				continue;
			}
			else if(!strcmp(Token, "namespace"))
			{
				int iCurPosTo_TempSave = iCurPosTo;
				int iStartPos_TempSave = iStartPos;
				int iStopPos_TempSave = iStopPos;
				
				if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
					break;
				//handle situation when namespace doesn't have name. 
				//In this case all members of that unnamed namespace are in global scope.
				if(Token[0] == '{') 
				{
					iStopPos = ParseMember(text, iStopPos, iCurPosTo, iStartPos, Token, is_alpha, strFileName, bEditedFile, TYPE_VAR);
					continue;
				}
				//if we are here then namespace is named
				iCurPosTo = iCurPosTo_TempSave;
				iStartPos = iStartPos_TempSave;
				iStopPos = iStopPos_TempSave;

				m_intInheritanceAccess = GpDbManager::INHERITANCE_PUBLIC;
				iStopPos = Parse_Struct(text, iStopPos, iCurPosTo, iStartPos, strFileName, bEditedFile, TYPE_NAMESPACE);
				continue;
			}
			else if(!strcmp(Token, "enum"))
			{
				iStopPos = Parse_Struct(text, iStopPos, iCurPosTo, iStartPos, strFileName, bEditedFile, TYPE_ENUM);
				continue;
			}
			else if(!strcmp(Token, "union"))
			{
				iStopPos = Parse_Struct(text, iStopPos, iCurPosTo, iStartPos, strFileName, bEditedFile, TYPE_ENUM);
				continue;
			}
			else if(!strcmp(Token, "typedef"))
			{
				iStopPos = ParseMember(text, iStopPos, iCurPosTo, iStartPos, Token, is_alpha, strFileName, bEditedFile, TYPE_TYPEDEF);
				continue;
			}
			else
			{
				iStopPos = ParseMember(text, iStopPos, iCurPosTo, iStartPos, Token, is_alpha, strFileName, bEditedFile, TYPE_VAR);
			}
		}
	}

	return true;
}

int GpIntellisenseImpl::GetNextLineStartPos(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo)
{
	char ch;
	int pos;
	for(pos = iCurPosFrom; pos < iCurPosTo; pos++ )
	{
		ch = text.operator [](pos);  //get current char
		if(ch == 0x0a)
			return pos+1;
	}
	return pos;
}

int GpIntellisenseImpl::GetCurrentLineStartPos(wxCharBuffer& text, int iCurPos)
{
	char ch;
	int pos;
	for(pos = iCurPos; pos > 0; pos-- )
	{
		ch = text.operator [](pos);  //get current char
		if(ch == 0x0a)
			return pos+1;
	}
	return 0;
}

bool GpIntellisenseImpl::SkipScope(wxCharBuffer& text, int& iStopPos, int iCurPosTo)
{
	int BrNum = 0;
	int pos;

	if(iStopPos > iCurPosTo)
		return false;

	for(pos = iStopPos; pos < iCurPosTo; pos++ )
	{
		char ch = text.operator [](pos);  //get current char

		if(CanIgnore(pos))
			continue;
		
		if( ch =='}' )
		{
			BrNum--;
			if(BrNum == 0)
				break;
		}
		else if( ch =='{' )
		{
			BrNum++;
		}
	}
	iStopPos = pos;
	return true;
}


int GpIntellisenseImpl::Parse_Struct(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo, int iStartPos, std::string strFileName, bool bEditedFile, OBJECT_TYPE type)
{
	char Token[INTL_TOKEN_SIZE+1] = {0};
	char  strBuffer[INTL_WIDE_TOKEN_SIZE+1] = {0};
	int iStopPos;
	bool is_alpha;
	int iTempStartPos;
	int iTempStopPos;
	int iTempStopPos_1;
	int iObjStartPos;
	int iObjStopPos;
//+ 	bool Temp_is_alpha;

	//bool bObjectFound = false;

	std::string strObjectName = "";
	std::string strObjParentName = "";
	std::string strObjParentAccessType = "";
	std::string strObjParent = "";
	std::string strCurrentObjectScope = m_strCurrentScope;
	int iObjDefPos;

	iObjDefPos = iStartPos;
	iStopPos = iCurPosFrom;

	iTempStartPos = iStartPos;
	iTempStopPos = iStopPos;
//+ 	Temp_is_alpha = is_alpha;

	if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) ) //get struct name
		return iStopPos;

	iObjStartPos = iStartPos;
	iObjStopPos = iStopPos;

	if(!is_alpha)  //we expect the Name of struct
	{
		if(Token[0] == '{')
		{
			// check if that is old style strct declaration i.e. " struct{...} StructName; "

			SkipScope(text, iStopPos, iCurPosTo);

			iTempStopPos_1 = iStopPos;

			if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) ) //here we expect StructName 
				return iStopPos;
			if(!is_alpha)
				return iTempStopPos_1;
			else if( !isKeyword(Token) )
			{
				strObjectName = Token;

				iObjStartPos = iStartPos;
				iObjStopPos = iStopPos;

				iStartPos = iTempStartPos;
				iStopPos = iTempStopPos;
//+ 				is_alpha = Temp_is_alpha;
			}
			else
				return iTempStopPos_1;
				

		}
		else
			return iStopPos;
	}

	strObjectName = Token;

	if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) ) //here we expect : or { 
		return iStopPos;

	if(!is_alpha)
	{
		if(Token[0] == ':')
		{
			while(1)
			{
				if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) ) //here we expect public/private/protected 
					return iStopPos;

				if(!is_alpha)
				{
					if(Token[0] == ',')
						continue;
					break;
				}

				if( !isKeyword(Token, KWORD_VISIBILITY) )
					break;

				strObjParentAccessType = Token;
				if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha, true, true) ) //here we expect parent name
					return iStopPos;
//+ //-------------------
//+ int ppp = iStopPos;
//+ char ccc;
//+ GetNextValidCharAndPos(text, iCurPosTo, ppp, ccc);
//+ //-------------------

				if(!is_alpha)
				{
					if(Token[0] == ',')
						continue;
					break;
				}

				strObjParentName = Token;
				sprintf( strBuffer, "%s %s", strObjParentAccessType.c_str(), strObjParentName.c_str());
				strObjParent = strBuffer;
			}
		}
		else if(Token[0] != '{')
			return iStopPos;
	}

	if(is_alpha)
		return iStopPos;

	if(Token[0] == '{')
	{
		if( (type == TYPE_STRUCT) || (type == TYPE_CLASS) || (type == TYPE_NAMESPACE) )
		{
			GpDbManager::TYPE_KIND typeKind;
			typeKind = (type == TYPE_STRUCT) ? 		GpDbManager::TYPE_STRUCT : 
					   (type == TYPE_NAMESPACE) ? 	GpDbManager::TYPE_NAMESPACE :
													GpDbManager::TYPE_CLASS ;
			m_dbManager->AddType(	strObjectName, 
									m_strCurrentScope, 
									strObjParent, 
									strFileName, 
									iObjDefPos, 
									iObjStartPos,
									iObjStopPos,
									typeKind);  //register struct
//DEBUG---------------------------------------------------------------
#ifdef DEBUG_OBJECTS_OUT
	ofstream out("DEBUG_Objects.h", ios::app); 
			int iRow = 0;
			int iCol = 0;
#ifdef _WINDOWS
			pTest->GetRowCol(iObjDefPos, iRow, iCol);
#endif
			//strObjGender = (iObjID==OBJ_CLASS)? "class" : (iObjID==OBJ_STRUCT)? "struct" : "????";
			
		if(type == TYPE_STRUCT)
			out << "Gender = " << "struct" << endl; 
		else
			out << "Gender = " << "class" << endl; 
			out << "Scope  = " << m_strCurrentScope << endl; 
			out << "Name   = " << strObjectName << endl; 
			out << "Parent = " << strObjParentName << endl; 
			out << "File   = " << strFileName << endl; 
			out << "Pos    = " << iObjDefPos << " [" << iRow << ":" << iCol << "]" << endl << endl; 
			out << "---------------------------------------------" << endl; 
	out.close();
#endif
//END OF DEBUG--------------------------------------------------------

		    //m_ScopeStack.push(m_strCurrentScope);
			std::string tmpstr = m_strCurrentScope;
			m_strCurrentScopeSimple = strObjectName;
			if(!strcmp(tmpstr.c_str(), "::"))
				m_strCurrentScope = tmpstr + strObjectName;
			else
				m_strCurrentScope = tmpstr + "::" + strObjectName;

			m_ScopeStack.push(m_strCurrentScope);

			if(bEditedFile)
				LN_POS_ADD(iObjStartPos, m_strCurrentScope);

			return iStopPos;
		}
		else if(type == TYPE_ENUM)
		{
			std::list<std::string> enumerators;
			GetEnums(text, iStopPos, iCurPosTo, enumerators);
			m_dbManager->AddEnum(	strObjectName, 
									enumerators, 
									m_strCurrentScope, 
									strFileName, 
									iObjDefPos,
									iObjStartPos,
									iObjStopPos
									);  //register enum
//DEBUG---------------------------------------------------------------
#ifdef DEBUG_OBJECTS_OUT
	ofstream out("DEBUG_Objects.h", ios::app); 
			int iRow = 0;
			int iCol = 0;
#ifdef _WINDOWS
			pTest->GetRowCol(iObjDefPos, iRow, iCol);
#endif
			//strObjGender = (iObjID==OBJ_CLASS)? "class" : (iObjID==OBJ_STRUCT)? "struct" : "????";

			std::list<std::string>::iterator eit;
			std::string strEnums;
			for ( eit=enumerators.begin() ; eit != enumerators.end(); eit++ )
			{
				strEnums += *eit;
				strEnums += " | ";
			}
			
			out << "Gender = " << "enum" << endl; 
			out << "Scope  = " << m_strCurrentScope << endl; 
			out << "Name   = " << strObjectName << endl; 
			out << "Enums  = " << strEnums << endl; 
			out << "Parent = " << strObjParentName << endl; 
			out << "File   = " << strFileName << endl; 
			out << "Pos    = " << iObjDefPos << " [" << iRow << ":" << iCol << "]" << endl << endl; 
			out << "---------------------------------------------" << endl; 
	out.close();
#endif
//END OF DEBUG--------------------------------------------------------

			return iStopPos;
		}

	}
	else if(Token[0] == ':')
	{
		while(1)
		{
			iCurPosFrom = iStopPos+1;
			if(iCurPosFrom > iCurPosTo)
				break;
			if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
				return iStopPos;

			if(is_alpha)
			{
			}
		}
	}
	else if(Token[0] == ';')
	{
		return iStopPos;
	}
	else
	{
		return iCurPosFrom;
	}
	return iCurPosFrom;


}

std::string GpIntellisenseImpl::GetScopeSimple(std::string strCurrentObjectScope)
{
	size_t found;
	found=strCurrentObjectScope.find_last_of(":");
	return strCurrentObjectScope.substr(found+1);

	//str.substr(0,found);
}

bool GpIntellisenseImpl::isConstrOrDestr(std::string strCurrentObjectScope, char* ObjScope, char* ObjType, char* ObjName)
{
	size_t found;
	std::string str, str1,str2, str3;
	bool bVirtual = false;

	if(ObjType[0] == 0)
		return false;


	bVirtual = false;
	str = ObjType;
	found=str.find_first_of(" ");
	if(found > 0)
	{
		str1 = str.substr(0, found);
		if(str1 == "virtual")
			bVirtual = true;

		found++;
	}
	else
		found = 0;

	if(!strcmp(&ObjType[found], strCurrentObjectScope.c_str()) )
	{
		ObjScope[0] = 0;
		strcpy(ObjName, &ObjType[found]);
		if(bVirtual)
			strcpy(ObjType, "virtual void");
		else
			strcpy(ObjType, "void");
		return true;
	}

	bVirtual = false;
	str = ObjType;
	found=str.find_first_of("~");
	if(found > 0)
	{
		str1 = str.substr(0, found);
		if(str1 == "virtual")
			bVirtual = true;
	}

	if(found != std::string::npos)  //SPR160924
	{
		if(!strcmp(&ObjType[found+1], strCurrentObjectScope.c_str()) )
		{
			ObjScope[0] = 0;
			strcpy(ObjName, &ObjType[found]);
			if(bVirtual)
				strcpy(ObjType, "virtual void");
			else
				strcpy(ObjType, "void");
			return true;
		}
	}

	str = ObjType;
	found=str.find_first_of(":");
	if(found == std::string::npos)  //SPR160924
		return false;

	if(ObjType[found+1] == ':')
	{
		str1 = str.substr(0, found);
		if(ObjType[found+2] == '~')
		{
			str2 = str.substr(found+3);
			str3 = str.substr(found+2);
		}
		else
		{
			str2 = str.substr(found+2);
			str3 = str2;
		}
		if(str1 == str2)
		{
			strcpy(ObjScope, str1.c_str());
			strcpy(ObjName, str3.c_str());
			strcpy(ObjType, "void");
			return true;
		}
	}

	return false;
}

int GpIntellisenseImpl::Parse_Define(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo, int iStartPos, int iObjDefPos, std::string strFileName, bool bEditedFile)
{
	char Token1[INTL_TOKEN_SIZE+1] = {0};
//+ 	int iStartPos;
	int iStopPos;
	bool is_alpha;
	std::string strDefName;
	std::string strDef;
	int iTokenStartPos;
	int iTokenStopPos;

	iStopPos = iCurPosFrom;

	if( !GetNextToken(text, iCurPosTo, Token1, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
		return -1;
	strDefName = Token1;
	iTokenStartPos = iStartPos;
	iTokenStopPos = iStopPos;

	GetStringToEOL(text, iCurPosTo, Token1, INTL_TOKEN_SIZE, iStartPos, iStopPos);
	strDef = Token1;

	m_dbManager->AddType(	strDefName, 
							m_strCurrentScope, 
							strDef, 
							strFileName, 
							iObjDefPos, 
							iTokenStartPos,
							iTokenStopPos,
							GpDbManager::TYPE_DEFINE);  //register struct

//+ 	iStopPos = GetNextLineStartPos(text, iCurPosFrom, iCurPosTo);
//+ 	iStopPos--;
	return iStopPos;
}


bool GpIntellisenseImpl::SkipExpression(wxCharBuffer& text, int iCurPosTo, int& iCurPos)
{
	char Token[INTL_TOKEN_SIZE+1] = {0};
	int iStartPos;
	int iStopPos = iCurPos;
	bool is_alpha;

	while(1)
	{
		if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
		{
			iCurPos = iStopPos;
			return false;
		}

		if(iStopPos >= iCurPosTo)
		{
			iCurPos = iStopPos;
			return false;
		}

		if(!is_alpha)
		{
			if(Token[0] == ';')
			{
				iCurPos = iStopPos;
				return true;
			}
		}
	}

	return true;
}

int GpIntellisenseImpl::ParseMember(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo, int iStartPos, char* Token, bool is_alpha, std::string strFileName, bool bEditedFile, OBJECT_TYPE type, char chLocalLevel)
{
	char ObjType[INTL_TOKEN_SIZE+1] = {0};
	char ObjName[INTL_TOKEN_SIZE+1] = {0};
	char ObjScope[INTL_WIDE_TOKEN_SIZE+1] = {0};
	char TempToken[INTL_WIDE_TOKEN_SIZE+1] = {0};
	char FuncParams[INTL_WIDE_TOKEN_SIZE+1] = {0};
	int iStopPos;
	int iTokenStartPos;
	int iTokenStopPos;
	bool bIsFuncDefParams = false;
	bool bFuncDefinition = false;
	bool bSkipConstrDestr = false;
	int iObjStart[128] = {0};  //SPR160924
	int iObjStop[128] = {0};

//+ 	bool is_alpha = false;

	//bool bObjectFound = false;
	int iCurrentObjectScopeStartPos = 0;
	std::string strCurrentObjectScope = m_strCurrentScope;
	std::string strCurrentObjectName;
	std::string strCurrentObjectType;
	int iObjDefPos;

	iObjDefPos = iStartPos;
	iStopPos = iCurPosFrom;

	if( isKeyword(Token, KWORD_VISIBILITY) )
	{
		int iSart,iStop;
		GetToken(text, iStopPos+1, TempToken, iSart, iStop);
		if(TempToken[0] == ':')	
		{
			if(!strcmp(Token, "public"))
				m_intInheritanceAccess = GpDbManager::INHERITANCE_PUBLIC;
			else if(!strcmp(Token, "private"))
				m_intInheritanceAccess = GpDbManager::INHERITANCE_PRIVATE;
			else //if(strcmp(Token, "protected"))
				m_intInheritanceAccess = GpDbManager::INHERITANCE_PROTECTED;

			return iStop;
		}

	}
	else if(type == TYPE_TYPEDEF)
	{
		if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) ) //get typedef name
			return iStopPos;
	}

//+%%%%%%%%%%%%%%%%
	if(!strcmp(Token, "struct")) //typedef struct{...} aaa;
	{
		m_intInheritanceAccess = GpDbManager::INHERITANCE_PUBLIC;
		iStopPos = Parse_Struct(text, iStopPos, iCurPosTo, iStartPos, strFileName, bEditedFile, TYPE_STRUCT);
		return iStopPos;
	}
//%%%%%%%%%%%%%%%%
    
	if( !GetObjType(text, iCurPosTo, ObjType, iStopPos, Token, iTokenStartPos, iTokenStopPos, is_alpha) )
	{
		if(!isConstrOrDestr(m_strCurrentScopeSimple, ObjScope, ObjType, ObjName))
			return iStopPos;

		bSkipConstrDestr = true;

		if(ObjScope[0] != 0)
		{
			if(!strcmp(m_strCurrentScope.c_str(), "::"))
				strCurrentObjectScope = m_strCurrentScope + ObjScope;
			else
				strCurrentObjectScope = m_strCurrentScope + "::" + ObjScope;
		}

		iCurrentObjectScopeStartPos = iStopPos;
	}
	strCurrentObjectType = ObjType;

	if(!bSkipConstrDestr)
	{
		if( !GetObjName(text, iCurPosTo, ObjName, &iObjStart[0], &iObjStop[0], iStopPos, Token, iTokenStartPos, iTokenStopPos, is_alpha, chLocalLevel) )
		{
			if(!strcmp(m_strCurrentScope.c_str(), "::"))
				strCurrentObjectScope = m_strCurrentScope + ObjName;
			else
				strCurrentObjectScope = m_strCurrentScope + "::" + ObjName;

			iCurrentObjectScopeStartPos = iStopPos;

			if(!is_alpha && (Token[0] == ':') )		//can be scope		// scope::func()
			{
				if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
					return iStopPos;
				if(!is_alpha && (Token[0] == ':') )		//scope
				{
					if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
						return iStopPos;
					iTokenStartPos = iStartPos;
					iTokenStopPos = iStopPos;
					if( !GetObjName(text, iCurPosTo, ObjName, &iObjStart[0], &iObjStop[0], iStopPos, Token, iTokenStartPos, iTokenStopPos, is_alpha, chLocalLevel) )
						return iStopPos;
				}
			}
			else
				return iStopPos;
		}
		else
		{
			iCurrentObjectScopeStartPos = iStopPos;
		}
	}
	strCurrentObjectName = ObjName;

//+ 	if(is_alpha)
//+ 	{
//+ 		strCurrentObjectName = Token;
//+ 	}
//+ 	else
//+ 	{
//+ 		return iStopPos;
//+ 	}
//+ 
//+ 	if( !GetNextToken(text, iCurPosTo, Token, iStartPos, iStopPos, is_alpha) )
//+ 		return iStopPos;

//+ 	if(!is_alpha && (Token[0] == '(') )		//function
//+ 	{
//+ 		int tmpPos = iStopPos;
//+ 		if(!GetFuncParams(text, iStopPos, iCurPosTo, FuncParams, INTL_WIDE_TOKEN_SIZE))
//+ 		{
//+ 			iStopPos = tmpPos;
//+ 			return iStopPos;
//+ 		}
//+ 	}

	bIsFuncDefParams = false;
	if(!is_alpha && (Token[0] == '(') )		//may be function def/decl or variable decl like  type var(5)
	{
		int tmpPos = iStopPos;
		if(GetFuncParams(text, iStopPos, iCurPosTo, FuncParams, INTL_WIDE_TOKEN_SIZE))
		{
//+ 			iStopPos = tmpPos;
			bIsFuncDefParams = true;
		}
	}

	if(bIsFuncDefParams)		//function
	{
//+%%%%%%%%%%%%%%%%%%%%%% inline func decl/def
		//if(bEditedFile)
		//{
//%%%%%%%%%%%%%%%%%%%%%%%
			if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
				return iStopPos;
            
//+%%%%%%%%%%%%%%%%%%%%%% //int func() const {}
            if(!strcmp(Token, "const")) //int func() const {}
            {
                if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) ) 
                    return iStopPos; 
            }
//%%%%%%%%%%%%%%%%%%%%%%%

			if(!is_alpha && (Token[0] == '{') )		//func(){
			{
//+%%%%%%%%%%%%%%%%%%%%%% inline func decl/def
				m_ScopeStack.push(strCurrentObjectScope);
//%%%%%%%%%%%%%%%%%%%%%%%
				LN_POS_ADD(iCurrentObjectScopeStartPos, strCurrentObjectScope);
				//m_ScopeStack.push(strCurrentObjectScope);  // commented this line because it pushed the same scope twice 
														     // and caused issues when we had multiple namespaces ( SPR 161543 )
				bFuncDefinition = true;
			}
//+%%%%%%%%%%%%%%%%%%%%%% inline func decl/def
		//}
//%%%%%%%%%%%%%%%%%%%%%%%

//------------------------------------
// tasatrya, SPR147370, 07/09/2015
        if (Token[0] == ':')
        {
            char chFound = '\0';
            int iSP = iStartPos;
            int iCPT = iCurPosTo;
            FindOneOfSymbolInText("{;", text, iSP, iCPT, chFound);
            if (chFound == '{')
            {
                // tasatrya, SPR147370, 07/09/2015
                if (!SkipBrackets(text, iStartPos, iStopPos, '{', true))
                {
                    return iStopPos;
                }
            }
            else
            {
                iStopPos = FindOneOfSymbolInText(";", text, iStartPos, iCurPosTo, chFound);
            }
        }
//------------------------------------
		size_t found;
		std::string strObjName;
		found=strCurrentObjectName.find_first_of(";");
		if (found!=string::npos)
			strObjName.append(strCurrentObjectName,0,found);
        else
            strObjName = strCurrentObjectName;
        
		RemoveSpaces(strObjName);

//+ 		m_intInheritanceAccess = GpDbManager::INHERITANCE_PUBLIC;
		if(bFuncDefinition)	//func definition found
			m_dbManager->AddFunction(strCurrentObjectType, 
									 strObjName, 
									 FuncParams, 
									 (GpDbManager::INHERITANCE_ACCESS)m_intInheritanceAccess, 
									 strCurrentObjectScope,
									 strFileName, 
									 iObjDefPos,
									 iObjStart[0],
									 iObjStop[0],
									 GpDbManager::POSITION_DEFINITION);
		else //func declaration found
			m_dbManager->AddFunction(strCurrentObjectType, 
									 strObjName, 
									 FuncParams, 
									 (GpDbManager::INHERITANCE_ACCESS)m_intInheritanceAccess, 
									 strCurrentObjectScope,
									 strFileName, 
									 iObjDefPos,  
									 iObjStart[0],
									 iObjStop[0],
									 GpDbManager::POSITION_DECLARATION);

//DEBUG---------------------------------------------------------------
#ifdef DEBUG_OBJECTS_OUT
	ofstream out("DEBUG_Objects.h", ios::app); 
			int iRow = 0;
			int iCol = 0;
#ifdef _WINDOWS
			pTest->GetRowCol(iObjDefPos, iRow, iCol);
#endif
			//strObjGender = (iObjID==OBJ_CLASS)? "class" : (iObjID==OBJ_STRUCT)? "struct" : "????";
			
			out << "Gender = " << "function" << endl; 
			if(bFuncDefinition)
				out << "DEFINITION" << endl; 
			else
				out << "DECLARATION" << endl; 
			out << "Scope  = " << strCurrentObjectScope << endl; 
			out << "Type   = " << strCurrentObjectType << endl; 
			out << "Name   = " << strCurrentObjectName << endl; 
			out << "Params = " << FuncParams << endl; 
			out << "File   = " << strFileName << endl; 
			out << "Pos    = " << iObjDefPos << " [" << iRow << ":" << iCol << "]" << endl << endl; 
			out << "---------------------------------------------" << endl; 
	out.close();
#endif
//END OF DEBUG--------------------------------------------------------
	}
	else
	{
		bool bIsPtr;
		char chObjType[INTL_TOKEN_SIZE + 1] = {0};
		std::string strCurrentObjectRealType;
		GetTypeDetails(strCurrentObjectType, chObjType, bIsPtr);
		strCurrentObjectRealType = chObjType;

		size_t found;
		size_t sp = 0;
		std::string strObjName;
		size_t size = strCurrentObjectName.size();

		found=strCurrentObjectName.find_first_of(";");
		int iObjNum = 0;
		while (found!=string::npos)
		{
			strObjName="";
			strObjName.append(strCurrentObjectName,sp,found-sp);
			RemoveSpaces(strObjName);

			if(type == TYPE_TYPEDEF)
			{
				GpDbManager::TYPE_KIND typeKind;
				typeKind = GpDbManager::TYPE_TYPEDEF;
				m_dbManager->AddType(	strObjName, 
										m_strCurrentScope, 
										strCurrentObjectType, 
										strFileName, 
										iObjDefPos, 
										iObjStart[iObjNum],
										iObjStop[iObjNum],
										typeKind);  //register typedef
			}
			else if(chLocalLevel == 0)
			{
				m_dbManager->AddVariable(	strCurrentObjectType, 
											strCurrentObjectRealType, 
											strObjName, 
											(GpDbManager::INHERITANCE_ACCESS)m_intInheritanceAccess, 
											m_strCurrentScope,
											strFileName, 
											iObjDefPos, 
											iObjStart[iObjNum],
											iObjStop[iObjNum],
											GpDbManager::POSITION_DECLARATION );
			}
			else
			{
				m_dbManager->AddVariableLocal( strCurrentObjectType,
											   strCurrentObjectRealType, 
											   strObjName, 
											   chLocalLevel,
											   strFileName,
											   iObjDefPos, 
											   iObjStart[iObjNum],
											   iObjStop[iObjNum] );
			}

//DEBUG---------------------------------------------------------------
#ifdef DEBUG_OBJECTS_OUT
	ofstream out("DEBUG_Objects.h", ios::app); 
			int iRow = 0;
			int iCol = 0;
#ifdef _WINDOWS
			pTest->GetRowCol(iObjDefPos, iRow, iCol);
#endif
			//strObjGender = (iObjID==OBJ_CLASS)? "class" : (iObjID==OBJ_STRUCT)? "struct" : "????";
			
			if(chLocalLevel != 0)
			{
			out << "Gender = " << "variable  LOCAL" << endl;
			out << "Level  = " << (int)chLocalLevel << endl;
			}
			else
			out << "Gender = " << "variable" << endl; 
			out << "Scope  = " << m_strCurrentScope << endl; 
			out << "Type   = " << strCurrentObjectType << endl; 
			out << "Name   = " << strObjName << endl; 
			out << "StartPos = " << iObjStart[iObjNum] << endl; 
			out << "StopPos  = " << iObjStop[iObjNum] << endl; 
			out << "File   = " << strFileName << endl; 
			out << "Pos    = " << iObjDefPos << " [" << iRow << ":" << iCol << "]" << endl << endl; 
			out << "---------------------------------------------" << endl; 
	out.close();
#endif
//END OF DEBUG--------------------------------------------------------

			iObjNum++;
			sp = found+1;
			found=strCurrentObjectName.find_first_of(";",sp);
		}
/*
		strObjName="";
		strObjName.append(strCurrentObjectName,sp,size-sp);
		RemoveSpaces(strObjName);

		if(chLocalLevel == 0)
		{
			m_dbManager->AddVariable(strCurrentObjectType, 
									 strObjName, 
									 (GpDbManager::INHERITANCE_ACCESS)m_intInheritanceAccess, 
									 m_strCurrentScope, 
									 strFileName, 
									 iObjDefPos, 
									 iObjStart[iObjNum],
									 iObjStop[iObjNum],
									 GpDbManager::POSITION_DECLARATION );
		}
		else
		{
			m_dbManager->AddVariableLocal( strCurrentObjectType,
										   strObjName, 
										   chLocalLevel,
										   strFileName,
										   iObjDefPos, 
										   iObjStart[iObjNum],
										   iObjStop[iObjNum] );
		}

//DEBUG---------------------------------------------------------------
#ifdef DEBUG_OBJECTS_OUT
	ofstream out("DEBUG_Objects.h", ios::app); 
			int iRow = 0;
			int iCol = 0;
#ifdef _WINDOWS
			pTest->GetRowCol(iObjDefPos, iRow, iCol);
#endif
			//strObjGender = (iObjID==OBJ_CLASS)? "class" : (iObjID==OBJ_STRUCT)? "struct" : "????";
			
			if(chLocalLevel != 0)
			{
			out << "Gender = " << "variable  LOCAL" << endl;
			out << "Level  = " << (int)chLocalLevel << endl;
			}
			else
			out << "Gender = " << "variable" << endl; 
			out << "Scope  = " << m_strCurrentScope << endl; 
			out << "Type   = " << strCurrentObjectType << endl; 
			out << "Name   = " << strObjName << endl; 
			out << "StartPos = " << iObjStart[iObjNum] << endl; 
			out << "StopPos  = " << iObjStop[iObjNum] << endl; 
			out << "File   = " << strFileName << endl; 
			out << "Pos    = " << iObjDefPos << " [" << iRow << ":" << iCol << "]" << endl << endl; 
			out << "---------------------------------------------" << endl; 
	out.close();
#endif
//END OF DEBUG--------------------------------------------------------
*/
	}

	return iStopPos;
}

void GpIntellisenseImpl::RemoveSpaces(std::string& str)
{
	std::string strBuf;
	size_t size = str.size();
	char ch;

	strBuf = str;
	str = "";

	for(size_t i = 0; i < size; i++)
	{
		ch = strBuf[i];
		if( (ch == ' ') || (ch == '\t') )
			continue;
		str += ch;
	}
}

bool GpIntellisenseImpl::GetFuncParams(wxCharBuffer& text, int& iStopPos, int iCurPosTo, char* FuncParams, int iParamsSize)
{
	char Token[INTL_TOKEN_SIZE+1] = {0};
	int iStartPos;
	bool is_alpha;
	int idx = 0;
	bool bNext = true;
	bool bDefaultParam = false;
	int iDefaultParamRoundBrNum = 0;

	FuncParams[0] = 0;

	while(1)
	{
		if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
			break;

		if(!is_alpha)
		{
			if( (Token[0] == ')') && (iDefaultParamRoundBrNum == 0) )
			{
				Token[0] = 0;
				idx += AddToken(&FuncParams[idx], Token, idx, iParamsSize, '|');
				break;
			}

			if(Token[0] == ',')
			{
				Token[0] = 0;
				idx += AddToken(&FuncParams[idx], Token, idx, iParamsSize, '|');
				bNext = true;
				bDefaultParam = false;
				iDefaultParamRoundBrNum = 0;
				continue;
			}
			else if(Token[0] == ':')
			{
				idx += AddToken(&FuncParams[idx], Token, idx, iParamsSize);
				bNext = true;
				continue;
			}
//+%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%            
			else if( (Token[0] == '<') ||	  //if param is template def for example "int func(std::vector<double> &data);
				     (Token[0] == '>')
                   )
			{
				idx += AddToken(&FuncParams[idx], Token, idx, iParamsSize);
				bNext = true;
				continue;
			}
//+%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%            
			else if((Token[0] == '&') ||
					(Token[0] == '*')
					)
			{
				idx += AddToken(&FuncParams[idx], Token, idx, iParamsSize, ' ');
				bNext = false;
				continue;
			}
			else if(Token[0] == '=')
			{
				idx += AddToken(&FuncParams[idx], Token, idx, iParamsSize, ' ');
				bNext = false;
				bDefaultParam = true;
				continue;
			}
			else if(bDefaultParam)
			{
				idx += AddToken(&FuncParams[idx], Token, idx, iParamsSize);
				bNext = false;

				if(Token[0] == '(')
				{
					iDefaultParamRoundBrNum++;
				}
				else if(Token[0] == ')')
				{
					iDefaultParamRoundBrNum--;
				}

				continue;
			}
			else
				return false;
		}
		if(bNext)
			idx += AddToken(&FuncParams[idx], Token, idx, iParamsSize);
		else
			idx += AddToken(&FuncParams[idx], Token, idx, iParamsSize, ' ');

		bNext = false;
	}

	int iNumParams = 0;
	bool bAreParamDefs = false;
	if(FuncParams[0] == 0)
		bAreParamDefs = true;
	else
	{
		int n = 0;
		while(1)
		{
			unsigned char cc = FuncParams[n];
			if(cc == 0)
				break;

			if(cc == '|')
			{
				bAreParamDefs = true;	 //for now we will consider that valid param defs for function def/decl should have '|'
				iNumParams++;
			}
			n++;

		}
		if(iNumParams)
		{
			FuncParams[n-1] = 0;
		}
	}

	if(bAreParamDefs)
		return true;
	return false;
}

bool GpIntellisenseImpl::GetEnums(wxCharBuffer& text, int& iStopPos, int iCurPosTo, std::list<std::string>& enumerators)
{
	char Token[INTL_TOKEN_SIZE+1] = {0};
	int iStartPos;
	bool is_alpha;
	//int idx = 0;
	bool bNext = true;

	enumerators.clear();

	while(1)
	{
		if( !GetNextToken(text, iCurPosTo, Token, INTL_TOKEN_SIZE, iStartPos, iStopPos, is_alpha) )
			break;

		if(!is_alpha)
		{
			if(Token[0] == '}')
			{
				break;
			}

			if(Token[0] == ',')
			{
				bNext = true;
				continue;
			}
		}

		if(bNext)
			enumerators.push_back(Token);
		bNext = false;
	}
	return true;
}

bool GpIntellisenseImpl::GetObjName(wxCharBuffer& text, int iCurPosTo, char* ObjName, int* iObjStart, int* iObjStop, int& iStopPos, char* PrevToken, int iTokenStartPos, int iTokenStopPos, bool& Prev_is_alpha, char chLocalLevel)
{
	//char Token[INTL_TOKEN_SIZE];
	int iStartPos;
	//bool is_alpha;
	int idx;
	int iObjNum = 0;;
	bool bFound;
	bool bArray;
	bool bEqual;
	int iEqualRoundBrNum = 0;
	int iBrStopPos;
	char chSemicolon[2] = {';',0};
//+ 	chSemicolon[0] = ';';
//+ 	chSemicolon[1] = 0;

	ObjName[0] = 0;

	if(!Prev_is_alpha)
		return false;
	else if( isKeyword(PrevToken) )
		return false;
	else if( (PrevToken[0] >= '0') && (PrevToken[0] <= '9') )  //name can't start with digit
		return false;

	idx = 0;
	bFound = false;
	bArray = false;
	bEqual = false;
	while(1)
	{
		if(bArray)
		{
			if(!Prev_is_alpha)
			{
				if(PrevToken[0] == ']')
				{
					bArray = false;
				}
			}
			idx += AddToken(&ObjName[idx], PrevToken, idx, INTL_TOKEN_SIZE);
			if( !GetNextToken(text, iCurPosTo, PrevToken, INTL_TOKEN_SIZE, iStartPos, iStopPos, Prev_is_alpha) )
				return false;
			continue;

		}
		if(bEqual)
		{
			if(!Prev_is_alpha && !CanIgnore(iStopPos))
			{
				if(PrevToken[0] == '{')
				{
					SkipScope(text, iStopPos, iCurPosTo);
				}
				else
				{
					char chScope = m_pTextMap[iStopPos];
					unsigned char cch = text.operator [](iStopPos);
					bool bInScopeRoundBrackets = (chScope & 0x80 ) ? true : false;
					bool bInFuncRoundBrackets = (chScope & 0x40 ) ? true : false;
//+ 					if(bInScopeRoundBrackets && bInFuncRoundBrackets)

					if(PrevToken[0] == '(')
						iEqualRoundBrNum++;
					else if(PrevToken[0] == ')')
						iEqualRoundBrNum--;

//+ 				if(!iEqualRoundBrNum)
//+ 				if(!bInFuncRoundBrackets)
					if( (!bInScopeRoundBrackets && !bInFuncRoundBrackets) || 
						(bInScopeRoundBrackets && bInFuncRoundBrackets) ||
						(bInScopeRoundBrackets && !bInFuncRoundBrackets) )
					{
						if( (PrevToken[0] == ',') ||  (PrevToken[0] == ';') ||  (PrevToken[0] == ')') )
						{
							bEqual = false;
						}
					}
				}
			}
			if(bEqual)
			{
				if( !GetNextToken(text, iCurPosTo, PrevToken, INTL_TOKEN_SIZE, iStartPos, iStopPos, Prev_is_alpha) )
					return false;
			}
			continue;
		}

		if(!Prev_is_alpha)
		{
			switch(PrevToken[0])
			{
			case 0:
				if(!strcmp(ObjName,""))
					return false;
				idx += AddToken(&ObjName[idx], chSemicolon, idx, INTL_TOKEN_SIZE);
				return true;
				break;
			case '[':
				idx += AddToken(&ObjName[idx], PrevToken, idx, INTL_TOKEN_SIZE);
				bArray = true;
				break;
			case '=':
				bEqual = true;
				break;
			case ',':
				idx += AddToken(&ObjName[idx], chSemicolon, idx, INTL_TOKEN_SIZE);
				if(chLocalLevel > 2)
				{
					char chScope = m_pTextMap[iStopPos];
					unsigned char cch = text.operator [](iStopPos);
					bool bInScopeRoundBrackets = (chScope & 0x80 ) ? true : false;
					if(bInScopeRoundBrackets)
						bFound = true;
					else
						bFound = false;
				}
				else
					bFound = false;
				break;
			case ';':
				idx += AddToken(&ObjName[idx], chSemicolon, idx, INTL_TOKEN_SIZE);
				bFound = true;
				break;
			case '(':
//+%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%  int func() const {}
//				if(SkipBrackets(text, iStopPos, iBrStopPos, true, true))	//reverse
                if(SkipBrackets(text, iStopPos, iBrStopPos, '(', true))	//reverse // tasatrya, SPR147370, 07/09/2015
				{
					char TempToken[INTL_TOKEN_SIZE+1] = {0};
					int iTmpPos = iBrStopPos;
					bool bTempPrevIsAlpha;
					if( !GetNextToken(text, iCurPosTo, TempToken, INTL_TOKEN_SIZE, iStartPos, iTmpPos, bTempPrevIsAlpha) )
						return false;
					if(!bTempPrevIsAlpha)
					{
						if(TempToken[0] == ',')
						{
							Prev_is_alpha = bTempPrevIsAlpha;
							iStopPos = iBrStopPos;
							bFound = false;
							break;
						}
					}
				}
				idx += AddToken(&ObjName[idx], chSemicolon, idx, INTL_TOKEN_SIZE);
				bFound = true;
				break;
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
			case ')':
				if(chLocalLevel > 2)
				{
					char chScope = m_pTextMap[iStopPos];
					unsigned char cch = text.operator [](iStopPos);
					bool bInScopeRoundBrackets = (chScope & 0x80 ) ? true : false;
//+ 					bool bInFuncRoundBrackets = (chScope & 0x40 ) ? true : false;
//+ 					if(bInScopeRoundBrackets && bInFuncRoundBrackets)
					if(bInScopeRoundBrackets)
					{
						idx += AddToken(&ObjName[idx], chSemicolon, idx, INTL_TOKEN_SIZE);
						bFound = true;
					}
					else
						return false;
				}
				else
					return false;
				break;
			default:
				return false;
				break;
			}
			if(bFound && !bArray && !bEqual)
				break;
		}
		else
		{
			if(bFound)
				break;

			if(idx > 0)
				idx += AddToken(&ObjName[idx], PrevToken, idx, INTL_TOKEN_SIZE, ' ');
			else
				idx += AddToken(&ObjName[idx], PrevToken, idx, INTL_TOKEN_SIZE);

			*(iObjStart + iObjNum) = iTokenStartPos;
			*(iObjStop + iObjNum) = iTokenStopPos;
			iObjNum++;

			bFound = true;
		}

		if( !GetNextToken(text, iCurPosTo, PrevToken, INTL_TOKEN_SIZE, iStartPos, iStopPos, Prev_is_alpha) )
			break;

		iTokenStartPos = iStartPos;
		iTokenStopPos = iStopPos;

	}

//////////////////////////////////////////////////////////////////////////
if(chLocalLevel > 2)
{
	char chScope = m_pTextMap[iStopPos];
//+ 	unsigned char cch = text.operator [](iStopPos);
	bool bInScopeRoundBrackets = (chScope & 0x80 ) ? true : false;
	bool bInFuncRoundBrackets = (chScope & 0x40 ) ? true : false;
//+ 	if(bInScopeRoundBrackets && bInFuncRoundBrackets)
	if(bInScopeRoundBrackets && !bInFuncRoundBrackets)
	{
		if(PrevToken[0] != ';')
			return false;
	}
}
//////////////////////////////////////////////////////////////////////////


	if(ObjName[0] == 0)
		return false;
	return true;
}

bool GpIntellisenseImpl::GetObjType(wxCharBuffer& text, int iCurPosTo, char* ObjType, int& iStopPos, char* PrevToken, int& iTokenStartPos, int& iTokenStopPos, bool& Prev_is_alpha)
{
	int iStartPos = iCurPosTo;  //SPR160924
	int iTemplateStartPos = iCurPosTo;
	//bool is_alpha;
	int idx;
	bool bFound;
	bool bTemplate;
	bool bCheckCONST = false;
	bool bType = false;
	bool bSelfSuff = true;
	bool bError = false;
	bool bNextNoDivider = false;

	ObjType[0] = 0;

	std::string strFirstToken = PrevToken;
//+ 	bool bFirstIsAlpha = Prev_is_alpha;
//+ 	int iFirstStopPos = iStopPos;


	if(!Prev_is_alpha && (PrevToken[0] != '~'))
		return false;
	else if( (PrevToken[0] >= '0') && (PrevToken[0] <= '9') )
		return false;
	else if( isKeyword(PrevToken, KWORD_NOT_TYPE) )
		return false;

	idx = 0;
	bFound = false;
	bTemplate = false;

	if( isKeyword(PrevToken, KWORD_TYPE) )
		bType = true;

	if( isKeyword(PrevToken, NOT_SELF_SUFFICIENT) )
		bSelfSuff = false;

	while(1)
	{
		if(bTemplate)
		{
			if(!Prev_is_alpha)
			{
				if(PrevToken[0] == '>')
				{
					bTemplate = false;
				}
				else if( (PrevToken[0] != ',') && (PrevToken[0] != ':') )
				{
					iStopPos = iTemplateStartPos;
					return false;
				}
			}
			idx += AddToken(&ObjType[idx], PrevToken, idx, INTL_TOKEN_SIZE);
			if( !GetNextToken(text, iCurPosTo, PrevToken, INTL_TOKEN_SIZE, iStartPos, iStopPos, Prev_is_alpha) )
				return false;

			if(!bTemplate)
			{
				bFound = true;
				break;
			}

			continue;

		}

		if(!Prev_is_alpha)
		{
			switch(PrevToken[0])
			{
			case '*':
			case '&':
				idx += AddToken(&ObjType[idx], PrevToken, idx, INTL_TOKEN_SIZE, ' ');
				bCheckCONST = true;
				break;
			case ':':
			case '~':
				idx += AddToken(&ObjType[idx], PrevToken, idx, INTL_TOKEN_SIZE);
				bFound = false;
				bNextNoDivider = true;
				break;
			case '<':
				idx += AddToken(&ObjType[idx], PrevToken, idx, INTL_TOKEN_SIZE);
				iTemplateStartPos = iStopPos;
				bTemplate = true;
				break;
			case '[':
				{
					int iBrStartPos;
//					if(SkipBrackets(text, iStopPos, iBrStartPos, false, true))	
                    if(SkipBrackets(text, iStopPos, iBrStartPos, '[', true))	// tasatrya, SPR147370, 07/09/2015
					{
						iStopPos = iBrStartPos;
						if( !GetNextToken(text, iCurPosTo, PrevToken, INTL_TOKEN_SIZE, iStartPos, iStopPos, Prev_is_alpha) )
							return false;
						continue;
					}
				}
				break;
			case '=':
				SkipExpression(text, iCurPosTo, iStopPos);
				bError = true;
				break;
			default:
				bError = true;
				break;
			}
		}
		else
		{
			if(bFound)
				break;

			if(idx > 0)
			{
				if(bType && !isKeyword(PrevToken, KWORD_TYPE) )
				{
					bFound = true;
					break;
				}
			}

			if( (idx > 0) && !bNextNoDivider)
				idx += AddToken(&ObjType[idx], PrevToken, idx, INTL_TOKEN_SIZE, ' ');
			else
				idx += AddToken(&ObjType[idx], PrevToken, idx, INTL_TOKEN_SIZE);

			bNextNoDivider = false;

			if(!bType)
			{
				if( !GetNextToken(text, iCurPosTo, PrevToken, INTL_TOKEN_SIZE, iStartPos, iStopPos, Prev_is_alpha) )
					return false;

				if(!Prev_is_alpha)
					continue;

				bFound = true;
				break;
			}
		}

		if(bError)
		{
			bFound = false;
			break;
		}

		if( !GetNextToken(text, iCurPosTo, PrevToken, INTL_TOKEN_SIZE, iStartPos, iStopPos, Prev_is_alpha) )
			break;

		if(bCheckCONST)
		{
			if(Prev_is_alpha && !isKeyword(PrevToken, KWORD_CONST))
			{
				bFound = true;
				break;
			}
		}


		if(!bSelfSuff)
		{
			bSelfSuff = true;
			bType = false;
			if( isKeyword(PrevToken, KWORD_TYPE) )
				bType = true;
		}
	}

	iTokenStartPos = iStartPos;
	iTokenStopPos = iStopPos;

	if(!bFound)
		return false;
	return true;
}

int GpIntellisenseImpl::AddToken(char* Dest, char* Source, int iCurrentSize, int iMaxSize, char chDivider)
{
	if(iCurrentSize > iMaxSize)
		return 0;

	char* destBuf = &Dest[0];

//+ 	if(Source[0] == 0)
//+ 		return 0;

	int idx = 0;

	if(chDivider != 0)
	{
		iCurrentSize++;
		if(iCurrentSize > iMaxSize)
			return idx;

		Dest[0] = chDivider;
		destBuf = &Dest[1];
	}

	while(1)
	{
		destBuf[idx] = Source[idx];

		if(Source[idx] == 0)
			break;

		idx++;
		iCurrentSize++;

		if(iCurrentSize > iMaxSize)
			return idx;
	}

	if(chDivider != 0)
		idx++;

	return idx;
}

bool GpIntellisenseImpl::isKeyword(const char* Token, unsigned char type)
{
	map<std::string,unsigned char>::iterator it;

	it=m_mapKeywords.find(Token);
	if(it == m_mapKeywords.end())//keyword not found
		return false;

	if(type == KWORD_ANY)
		return true;

	unsigned char tt = (*it).second;
	if(tt & type)
		return true;

	return false;
}

bool GpIntellisenseImpl::AfterRoundBracket(wxCharBuffer& text, int iCurPos, int& iBracketPos)
{
	char ch;
	int pos = iCurPos;
	iBracketPos = 0;
	while(1)
	{
		pos--;
		if(pos < 0)
			break;

		if( !isComment(pos) )
		{
			ch = text.operator [](pos);

			if(ch == ';')
			{
				return false;
			}
			else if(ch == ')')
			{
				iBracketPos = pos;
				return true;
			}
			//else continue
		}
	}
	return false;
}

int GpIntellisenseImpl::GetPrevNotAlphaPos(wxCharBuffer& text, int iCurPos)
{
	char ch;
	int pos = iCurPos + 1;
	while(1)
	{
		pos--;
		if(pos < 0)
			break;

		ch = text.operator [](pos);
		if(!isAlpha(ch) && !isComment(pos) && !isSpace(ch))
		{
			return pos;
		}
	}

	return pos;
}

//Returns the prev valid char posintion starting from (iCurPos - 1)
int GpIntellisenseImpl::GetPrevValidCharPos(wxCharBuffer& text, int iCurPos, bool bAlphaOnly)
{
	char ch;
	int pos = iCurPos + 1;
	while(1)
	{
		pos--;
		if(pos < 0)
			break;

		ch = text.operator [](pos);
		if(!isComment(pos) && !isSpace(ch))
		{
			return pos;
		}
//+ 		if( isAlpha(ch) && !isComment(pos) )
//+ 		{
//+ 			iValidCharPos = pos;
//+ 			return ch;
//+ 		}
	}
	return -1;
}

//Returns the next valid char posintion starting from (iCurPosFrom + 1)
int GpIntellisenseImpl::GetNextValidCharAndPos(wxCharBuffer& text, int iFileSize, int iCurPosFrom, char& ch)
{
	int pos = iCurPosFrom;
	ch = 0;

	while(1)
	{
		pos++;
		if(pos >= iFileSize)
			break;

		ch = text.operator [](pos);
		if(!isComment(pos) && !isSpace(ch))
		{
			return pos;
		}
	}
	return -1;
}

bool GpIntellisenseImpl::isAlpha(char ch)
{
	if( (ch >= 0x30 && ch <= 0x39) || //0...9
		(ch >= 0x41 && ch <= 0x5a) || //A...Z
		(ch >= 0x61 && ch <= 0x7a) || //a...z
		(ch == 0x5f)				  //_
		)
		return true;
	return false;
}

bool GpIntellisenseImpl::isSpace(char ch)
{
	if( ch == ' ' || 
		ch == 0x0d || 
		ch == 0x0a || 
		ch == 0x09	  //tab
		)
		return true;
	return false;
}

bool GpIntellisenseImpl::CanIgnore(int pos)
{
	unsigned char chLevel = m_pTextMap[pos] & 0x3f;
	return (chLevel == 0) || (chLevel == 1) || (m_pTextMap[pos] == (unsigned char)0x3f);	//comment or string or inactive
}

bool GpIntellisenseImpl::isComment(int pos)
{
	unsigned char chLevel = m_pTextMap[pos] & 0x3f;
	return chLevel == 0; //comment
//+ 	return (m_pTextMap[pos] == 0); //comment
}

bool GpIntellisenseImpl::isString(int pos)
{
	unsigned char chLevel = m_pTextMap[pos] & 0x3f;
	return chLevel == 1; //comment
//+ 	return (m_pTextMap[pos] == 1); //string
}

bool GpIntellisenseImpl::isInactive(int pos)
{
	return m_pTextMap[pos] == (unsigned char)0x3f;	//inactive
}

bool GpIntellisenseImpl::GetTypeDetails(std::string strFullTypeName, char* chTypeName, bool& bIsPtr)
{

	size_t start;
	size_t end;
	size_t findStart;
	bIsPtr = false;

//+ 	for(int i=0; i<9; i++)
//+ 	{
//+ 		if(i==0)
//+ 			strFullTypeName = "const ABCD";
//+ 		else if(i==1)
//+ 			strFullTypeName = " const ABCD";
//+ 		else if(i==2)
//+ 			strFullTypeName = " ABCD const";
//+ 		else if(i==3)
//+ 			strFullTypeName = " ABCD const ";
//+ 		else if(i==4)
//+ 			strFullTypeName = "const ABCD const";
//+ 		else if(i==5)
//+ 			strFullTypeName = " const ABCD const ";
//+ 		else if(i==6)
//+ 			strFullTypeName = " const ABCconstD const ";
//+ 		else if(i==7)
//+ 			strFullTypeName = " const constABCD const ";
//+ 		else if(i==8)
//+ 			strFullTypeName = " const constABCDconst const ";



	start = strFullTypeName.find("const");
	size_t size = strFullTypeName.size();
	findStart = 0;

	while(start != string::npos)
	{
		end = start+5;

		if( ( (start == 0) || ( (start > 0) && isSpace(strFullTypeName[start-1] )))  &&
			( (end == size) || (end < size) && isSpace(strFullTypeName[end]))
		  )
			strFullTypeName.erase(start, 5);
		else
			findStart = end;

		start = strFullTypeName.find("const", findStart);
		size = strFullTypeName.size();
	}
//+ 
	start = strFullTypeName.find("extern");
	size = strFullTypeName.size();
	findStart = 0;

	while(start != string::npos)
	{
		end = start+6;

		if( ( (start == 0) || ( (start > 0) && isSpace(strFullTypeName[start-1] )))  &&
			( (end == size) || (end < size) && isSpace(strFullTypeName[end]))
		  )
			strFullTypeName.erase(start, 6);
		else
			findStart = end;

		start = strFullTypeName.find("extern", findStart);
		size = strFullTypeName.size();
	}

	size = strFullTypeName.size();
	size_t pos;
	for(pos=0; pos<size; pos++)
	{
		if(strFullTypeName[pos] == '&')
			strFullTypeName[pos] = ' ';
		else if(strFullTypeName[pos] == '*')
		{
			bIsPtr = true;
			strFullTypeName[pos] = ' ';
		}
	}
	int idx=0;
	for(pos=0; pos<size; ++pos)
	{
		if(isSpace(strFullTypeName[pos]))
		{
			if(!idx)
				continue;
			else
				break;
		}
		else
		{
			chTypeName[idx] = strFullTypeName[pos];
			idx++;
		}
	}
	chTypeName[idx] = 0;


//+ 	}
	if(idx)
		return true;
	return false;
}

void GpIntellisenseImpl::DEBUG_LOCAL_FILE_OUT(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo)
{
	char chFlag;
	string levels = "";
	int idx;

	ofstream out("DEBUG_FileLocalMap.cpp"); 
	if(!out) { 
		cout << "Cannot open file.\n"; 
		return; 
	} 

	idx = 0;
	for(int pos = iCurPosFrom; pos < iCurPosTo; pos++ )
	{
		chFlag = m_pLocalTextMap[idx];
		idx++;
		unsigned char ch = text.operator [](pos);


		if(chFlag == 0)
		{
			levels += "0";
		}
		else if(chFlag == 1)
		{
			levels += "1";
		}
		else
			levels += "?";

		if( ch == 0x09 )
			levels += "\t";

		if( ch == 0x0d )
			continue;

		out << ch; 

		if( ch == 0x0a )
		{
			levels += "\n";
			out << levels; 
			levels = "";
		}
	}
	out << "\n"; 
	out << levels; 

	out.close();

 }

void GpIntellisenseImpl::DEBUG_FILE_OUT(wxCharBuffer& text, int iCurPosTo)
{
	int pos = iCurPosTo;
	char chScope;
	bool bInScopeRoundBrackets = false;
	bool bInFuncRoundBrackets = false;
	string levels = "";
	ofstream out("DEBUG_FileMap.cpp"); 
	if(!out) { 
		cout << "Cannot open file.\n"; 
		return; 
	} 

	for(pos = 0; pos < iCurPosTo; pos++ )
	{
		chScope = m_pTextMap[pos];
		unsigned char ch = text.operator [](pos);
		bInScopeRoundBrackets = (chScope & 0x80 ) ? true : false;
		bInFuncRoundBrackets = (chScope & 0x40 ) ? true : false;
		chScope &= 0x3f;


		if(chScope == 0x3f)
		{
			levels += "X";	//inactive code #ifdef ...
		}
		else if(chScope == 0)
		{
			if(bInScopeRoundBrackets && bInFuncRoundBrackets)
				levels += "|";	//inactive code #ifdef ...
			else if(bInScopeRoundBrackets)
				levels += "/";	//inactive code #ifdef ...
			else if(bInFuncRoundBrackets)
				levels += "\\";	//inactive code #ifdef ...
			else
				levels += "0";	//comment
		}
		else if(chScope == 1)
		{
			if(bInScopeRoundBrackets && bInFuncRoundBrackets)
				levels += "$";	
			else if(bInScopeRoundBrackets)
				levels += "S";	 // NOT USED
			else if(bInFuncRoundBrackets)
				levels += "s";	 // NOT USED
			else
				levels += "1";	 //string
		}
		else if(chScope == 2)
		{
			if(bInScopeRoundBrackets && bInFuncRoundBrackets)
				levels += "!";	
			else if(bInScopeRoundBrackets)
				levels += "A";
			else if(bInFuncRoundBrackets)
				levels += "a";
			else
				levels += "2";
		}
		else if(chScope == 3)
		{
			if(bInScopeRoundBrackets && bInFuncRoundBrackets)
				levels += "@";	
			else if(bInScopeRoundBrackets)
				levels += "B";
			else if(bInFuncRoundBrackets)
				levels += "b";
			else
				levels += "3";
		}
		else if(chScope == 4)
		{
			if(bInScopeRoundBrackets && bInFuncRoundBrackets)
				levels += "#";	
			else if(bInScopeRoundBrackets)
				levels += "C";
			else if(bInFuncRoundBrackets)
				levels += "c";
			else
				levels += "4";
		}
		else if(chScope == 5)
		{
			if(bInScopeRoundBrackets && bInFuncRoundBrackets)
				levels += "%";	
			else if(bInScopeRoundBrackets)
				levels += "D";
			else if(bInFuncRoundBrackets)
				levels += "d";
			else
				levels += "5";
		}
		else if(chScope == 6)
		{
			if(bInScopeRoundBrackets && bInFuncRoundBrackets)
				levels += "^";	
			else if(bInScopeRoundBrackets)
				levels += "E";
			else if(bInFuncRoundBrackets)
				levels += "e";
			else
				levels += "6";
		}
		else if(chScope == 7)
		{
			if(bInScopeRoundBrackets && bInFuncRoundBrackets)
				levels += "&";	
			else if(bInScopeRoundBrackets)
				levels += "F";
			else if(bInFuncRoundBrackets)
				levels += "f";
			else
				levels += "7";
		}
		else if(chScope == 8)
		{
			if(bInScopeRoundBrackets && bInFuncRoundBrackets)
				levels += "*";	
			else if(bInScopeRoundBrackets)
				levels += "G";
			else if(bInFuncRoundBrackets)
				levels += "g";
			else
				levels += "8";
		}
		else if(chScope == 9)
		{
			if(bInScopeRoundBrackets && bInFuncRoundBrackets)
				levels += "(";	
			else if(bInScopeRoundBrackets)
				levels += "H";
			else if(bInFuncRoundBrackets)
				levels += "h";
			else
				levels += "9";
		}
		else
			levels += "?";

		if( ch == 0x09 )
			levels += "\t";

		if( ch == 0x0d )
			continue;

		out << ch; 

		if( ch == 0x0a )
		{
			levels += "\n";
			out << levels; 
			levels = "";
		}
	}
	out << "\n"; 
	out << levels; 

//+ 	out << 10 << " " << 123.23 << endl; 
//+ 	out << "This is a short text file."; 

	out.close();

 }

//UPDATE DATABASE %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
//UPDATE DATABASE %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
//UPDATE DATABASE %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
//UPDATE DATABASE %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
void GpIntellisenseImpl::UpdatePPsMaps(int iCurPos)
{
	if(iCurPos < 0)
		return;

	multimap<int, stcPreprocessor>::iterator ittUpDefs;
	map<int, stcPreprocessor>::iterator ittUp;
//+ 	ittLow = m_mapPPsDEFS.lower_bound (iCurPos);
	if(iCurPos == 0)
		ittUpDefs = m_mapPPsDEFS.begin();
	else
		ittUpDefs = m_mapPPsDEFS.upper_bound (iCurPos);
	m_mapPPsDEFS.erase( ittUpDefs, m_mapPPsDEFS.end() ); 

	ittUp = m_mapPPs.upper_bound (iCurPos);
	m_mapPPs.erase( ittUp, m_mapPPs.end() );    
}

bool GpIntellisenseImpl::isPPsDefined(int iCurrentPos, const char* strDefName)
{
	multimap<int, stcPreprocessor>::iterator ittLow;
	multimap<int, stcPreprocessor>::reverse_iterator rit;

//+ 	ittLow = m_mapPPsDEFS.lower_bound (iCurrentPos);
	if(m_iPosStackPtr > 0)
		iCurrentPos = 10000;

	for ( rit=m_mapPPsDEFS.rbegin() ; rit != m_mapPPsDEFS.rend(); rit++ )
	{
		int iDefPos = rit->first;
		if(iDefPos <= iCurrentPos)
		{
//+ 			string sss;
//+ 			sss=(rit->second).strParam1;
//+ 			int id=(rit->second).PpId;
			if(!strcmp(strDefName, (rit->second).strParam1.c_str()))
			{
				if((rit->second).PpId == PPS_UNDEF)
					return false;
				return true;
			}
		}
	}

	return false;
}

#ifdef DEBUG_DEFS_OUT
void GpIntellisenseImpl::DEBUG_DEFS()
{
	int iRow = 0;
	int iCol = 0;
	std::string fi;
	std::string co;
	ofstream out("DEBUG_Defs.cpp"); 
	if(!out) 
	{ 
		cout << "Cannot open file  DEBUG_Defs.cpp \n";
		return;
	}


	multimap<int, stcPreprocessor>::iterator it;

	for ( it=m_mapPPsDEFS.begin() ; it != m_mapPPsDEFS.end(); it++ )
	{
		int iDefPos = it->first;
		string sss1;
		sss1=(it->second).strParam1;
		string sss2;
		sss2=(it->second).strParam2;
		int id=(it->second).PpId;
		string pps;
		if(id == PPS_DEFINE)
			pps = "#define";
		else if(id == PPS_UNDEF)
			pps = "#undef";
		else
			pps = "??????";

#ifdef _WINDOWS
		pTest->GetRowCol(iDefPos, iRow, iCol);
#endif
		out << iDefPos << "\t[" << iRow << ":" << iCol << "]\t" << pps << "\t[" << sss1 << "]\t[" << sss2 << "]" << endl ;

	}
	out.close();

}
#endif


W2D GpIntellisenseImpl::WhatToDo(int iPPsPos, int iPPsId, char* chParam1, char* )
{
	if(iPPsId == PPS_NONE)
		return W2D_NO_CHANGE;

	if(iPPsId == PPS_INCLUDE)
	{
//+ 		m_stcFile.strFileName = chParam1;
//+ 		m_vecFile.push_back (m_stcFile);

		return W2D_PARSE_NEW_FILE;
	}

//+ 	m_stcPPs.PpId = iPPsId;
//+ 	m_stcPPs.strParam1 = chParam1;
//+ 	m_stcPPs.strParam2 = chParam2;

	switch(iPPsId)
	{
	case PPS_DEFINE:
//+ 		m_mapPPsDEFS.insert ( pair<int, stcPreprocessor>(iPPsPos,m_stcPPs) );
		return W2D_NO_CHANGE;
		break;
	case PPS_UNDEF:
//+ 		m_mapPPsDEFS.insert ( pair<int, stcPreprocessor>(iPPsPos,m_stcPPs) );
		return W2D_NO_CHANGE;
		break;

	case PPS_IFDEF:
//+ 		m_mapPPs[iPPsPos] = m_stcPPs;
		m_iPPsStackPtr++;

		if(m_iPPsStackPtr > 0)
		{
			if( (m_chPPsStack[m_iPPsStackPtr-1] == (char)STATE_INACTIVE) ||
				(m_chPPsStack[m_iPPsStackPtr-1] == (char)STATE_FORCED_INACTIVE) )
			{
				m_chPPsStack[m_iPPsStackPtr] = (char)STATE_FORCED_INACTIVE;
				return W2D_INACTIVE;
			}
		}

		if(isPPsDefined(iPPsPos, chParam1))
		{
			m_chPPsStack[m_iPPsStackPtr] = (char)STATE_ACTIVE;
			return W2D_ACTIVE;
		}
		else
		{
			m_chPPsStack[m_iPPsStackPtr] = (char)STATE_INACTIVE;
			return W2D_INACTIVE;
		}
		break;
	case PPS_IFNDEF:
//+ 		m_mapPPs[iPPsPos] = m_stcPPs;
		m_iPPsStackPtr++;

		if(m_iPPsStackPtr > 0)
		{
			if( (m_chPPsStack[m_iPPsStackPtr-1] == (char)STATE_INACTIVE) ||
				(m_chPPsStack[m_iPPsStackPtr-1] == (char)STATE_FORCED_INACTIVE) )
			{
				m_chPPsStack[m_iPPsStackPtr] = (char)STATE_FORCED_INACTIVE;
				return W2D_INACTIVE;
			}
		}

		if(isPPsDefined(iPPsPos, chParam1))
		{
			m_chPPsStack[m_iPPsStackPtr] = (char)STATE_INACTIVE;
			return W2D_INACTIVE;
		}
		else
		{
			m_chPPsStack[m_iPPsStackPtr] = (char)STATE_ACTIVE;
			return W2D_ACTIVE;
		}
		break;
	case PPS_ENDIF:
//+ 		m_mapPPs[iPPsPos] = m_stcPPs;

		if(m_iPPsStackPtr > 0)
		{
			if( (m_chPPsStack[m_iPPsStackPtr-1] == (char)STATE_INACTIVE) ||
				(m_chPPsStack[m_iPPsStackPtr-1] == (char)STATE_FORCED_INACTIVE) )
			{
				m_chPPsStack[m_iPPsStackPtr] = (char)STATE_FORCED_INACTIVE;
				m_iPPsStackPtr--;
				return W2D_INACTIVE;
			}
		}
		m_iPPsStackPtr--;
		if(m_iPPsStackPtr < -1)
			m_iPPsStackPtr = -1; //ERROR
		return W2D_ACTIVE;
		break;
	case PPS_ELSE:
//+ 		m_mapPPs[iPPsPos] = m_stcPPs;

		if(m_iPPsStackPtr > 0)
		{
			if( (m_chPPsStack[m_iPPsStackPtr-1] == (char)STATE_INACTIVE) ||
				(m_chPPsStack[m_iPPsStackPtr-1] == (char)STATE_FORCED_INACTIVE) )
			{
				m_chPPsStack[m_iPPsStackPtr] = (char)STATE_FORCED_INACTIVE;
				return W2D_INACTIVE;
			}
		}

		if(m_iPPsStackPtr >= 0)
		{
			if(m_chPPsStack[m_iPPsStackPtr] == (char)STATE_INACTIVE)
			{
				m_chPPsStack[m_iPPsStackPtr] = (char)STATE_ACTIVE;
				return W2D_ACTIVE;
			}
			else if(m_chPPsStack[m_iPPsStackPtr] == (char)STATE_FORCED_INACTIVE)
			{
				m_chPPsStack[m_iPPsStackPtr] = (char)STATE_FORCED_INACTIVE;
				return W2D_INACTIVE;
			}
			else //if(m_chPPsStack[m_iPPsStackPtr] == (char)PPS_STATE::STATE_ACTIVE)
			{
				m_chPPsStack[m_iPPsStackPtr] = (char)STATE_FORCED_INACTIVE;
				return W2D_INACTIVE;
			}
		}

		break;
	case PPS_IF:
//+ 		m_mapPPs[iPPsPos] = m_stcPPs;
		return W2D_NO_CHANGE;
		break;
	case PPS_ELIF:
//+ 		m_mapPPs[iPPsPos] = m_stcPPs;
		return W2D_NO_CHANGE;
		break;
	default:
		return W2D_NO_CHANGE;
		break;
	}

	return W2D_NO_CHANGE;

//+ 	int PPsid;
//+ 	std::string str1;
//+ 	std::string str2;
//+ 	multimap<int, stcPreprocessor>::iterator itt;
//+ 	for ( itt=m_mapPPs.begin() ; itt != m_mapPPs.end(); itt++ )
//+ 	{
//+ 		pos = (*itt).first;
//+ 		PPsid = (*itt).second.PpId;
//+ 		str1 = (*itt).second.strParam1;
//+ 		str2 = (*itt).second.strParam2;
//+ 		pos=pos;
//+ 	}
}


void GpIntellisenseImpl::StackPPs(int iPPsPos, PPS iPPsId, char* chParam1, char* chParam2)
{
	if(iPPsId == PPS_NONE)
		return;;


	if(iPPsId == PPS_INCLUDE)
	{
		if(chParam1[0] == '"')
		{
			m_stcFile.bSystem = false;
		}
		else if(chParam1[0] == '<')
		{
			m_stcFile.bSystem = true;
		}
		else
			return;

		int length=1;
		while(chParam1[length])
		{
			chParam1[length-1] = chParam1[length];
			length++;
		}
		if(length>1)
			chParam1[length-2] = 0;
		m_stcFile.strFileName = chParam1;
		m_vecFile.push_back (m_stcFile);

//+ 		std::string str;
//+ 		vector<stcFile>::iterator it;
//+ 		for (it = m_vecFile.begin(); it != m_vecFile.end(); it++)
//+ 		{
//+ 			str = (*it).strFileName;
//+ 			pos = pos;
//+ 		}
		return;
	}

	m_stcPPs.PpId = iPPsId;
	m_stcPPs.strParam1 = chParam1;
	m_stcPPs.strParam2 = chParam2;

	switch(iPPsId)
	{
	case PPS_DEFINE:
		m_mapPPsDEFS.insert ( pair<int, stcPreprocessor>(iPPsPos,m_stcPPs) );
		return;
		break;
	case PPS_UNDEF:
		m_mapPPsDEFS.insert ( pair<int, stcPreprocessor>(iPPsPos,m_stcPPs) );
		return;
		break;

	case PPS_IFDEF:
		m_mapPPs[iPPsPos] = m_stcPPs;
		return;
		break;
	case PPS_IFNDEF:
		m_mapPPs[iPPsPos] = m_stcPPs;
		return;
		break;
	case PPS_ENDIF:
		m_mapPPs[iPPsPos] = m_stcPPs;
		return;
		break;
	case PPS_ELSE:
		m_mapPPs[iPPsPos] = m_stcPPs;
		return;
		break;
	case PPS_IF:
		m_mapPPs[iPPsPos] = m_stcPPs;
		return;
		break;
	case PPS_ELIF:
		m_mapPPs[iPPsPos] = m_stcPPs;
		return;
		break;
	default:
		return;
		break;
	}

	return;

//+ 	int PPsid;
//+ 	std::string str1;
//+ 	std::string str2;
//+ 	multimap<int, stcPreprocessor>::iterator itt;
//+ 	for ( itt=m_mapPPs.begin() ; itt != m_mapPPs.end(); itt++ )
//+ 	{
//+ 		pos = (*itt).first;
//+ 		PPsid = (*itt).second.PpId;
//+ 		str1 = (*itt).second.strParam1;
//+ 		str2 = (*itt).second.strParam2;
//+ 		pos=pos;
//+ 	}
}

bool GpIntellisenseImpl::isPPs(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo, int& iPPsPos, int& iPPsId, char* chParam1, char* chParam2)
{
	iCurPosTo=iCurPosTo; //suppress compile warning
	iPPsId = PPS_NONE;
	chParam1[0] = 0;
	chParam2[0] = 0;

	if(iCurPosFrom == -1)
		return false;

	char Token[INTL_WIDE_TOKEN_SIZE];
	int iStartPos;
	int iStopPos;

	GetToken(text, iCurPosFrom, Token, iStartPos, iStopPos);

	if(!strcmp(Token, "#include"))
		iPPsId = PPS_INCLUDE;
	else if(!strcmp(Token, "#define"))
		iPPsId = PPS_DEFINE;
	else if(!strcmp(Token, "#undef"))
		iPPsId = PPS_UNDEF;
	else if(!strcmp(Token, "#ifdef"))
		iPPsId = PPS_IFDEF;
	else if(!strcmp(Token, "#ifndef"))
		iPPsId = PPS_IFNDEF;
	else if(!strcmp(Token, "#if"))
		iPPsId = PPS_IF;
	else if(!strcmp(Token, "#endif"))
		iPPsId = PPS_ENDIF;
	else if(!strcmp(Token, "#else"))
		iPPsId = PPS_ELSE;
	else if(!strcmp(Token, "#elif"))
		iPPsId = PPS_ELIF;
	else
		return false;

	if(iPPsId == PPS_NONE)
		return false;

	iPPsPos = iStartPos;

	GetToken(text, iStopPos+1, chParam1, iStartPos, iStopPos);
	GetToken(text, iStopPos+1, chParam2, iStartPos, iStopPos);

	return true;
}

//+ void GpIntellisenseImpl::MarkRoundBrackets(int iRoundStart, int iRoundEnd, unsigned char chLevel)
//+ {
//+ 	unsigned char chActualLevel;
//+ 
//+ 	if(iRoundStart > -1 && iRoundEnd > -1)
//+ 	{
//+ 		for(int i = iRoundStart; i <= iRoundEnd; i++)
//+ 		{
//+ 			if(m_pTextMap[i] > 1)
//+ 			{
//+ 				//chActualLevel = chLevel & 0x3f;
//+ 				chActualLevel = chLevel | 0x40;
//+ 				m_pTextMap[i] = chActualLevel;
//+ 			}
//+ 		}
//+ 	}
//+ }

void GpIntellisenseImpl::UpdateLevelsBefore(int iRoundStart, int iRoundEnd, int pos, unsigned char chLevel)
{
	unsigned char chStoredLevel;
	unsigned char chActualLevel;

	if(iRoundStart > -1 && pos > -1)
	{
		for(int i = iRoundStart; i <= pos; i++)
		{
			chStoredLevel = m_pTextMap[i] & 0x3f;
			if(chStoredLevel > 1)
			{
				chActualLevel = chLevel;
				if(m_pTextMap[i] & 0x40)
					chActualLevel |= 0x40;

				m_pTextMap[i] = chActualLevel;
			}
		}

		if(iRoundEnd < 0)
			return;

		for(int ii = iRoundStart; ii <= iRoundEnd; ii++)
		{
			chStoredLevel = m_pTextMap[ii] & 0x3f;
			if(chStoredLevel > 1)
			{
				chActualLevel = m_pTextMap[ii];
				chActualLevel |= 0x80;
				m_pTextMap[ii] = chActualLevel;	
			}
		}
	}
}

int GpIntellisenseImpl::SkipSpaces(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo)
{
	if( (iCurPosFrom < 0) || (iCurPosTo < 0) )
		return -1;

	int pos;

	for(pos = iCurPosFrom; pos < iCurPosTo; pos++ )
	{
		char ch = text.operator [](pos);  //get current char

		if(isSpace(ch))
			continue;
		return pos;
	}
	return -1;
}

TT GpIntellisenseImpl::GetNextTokenID(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo)
{
	if( (iCurPosFrom < 0) || (iCurPosTo < 0) )
		return TOKEN_UNDEFINED;

	TT tokenID = TOKEN_UNDEFINED;
	int pos;
	int posNext;
	std::string token;

	for(pos = iCurPosFrom; pos < iCurPosTo; pos++ )
	{
		char ch = text.operator [](pos);  //get current char

		if(isSpace(ch))
			break;

		if(isAlpha(ch))
		{
			token.push_back(ch);
		}
		else
			break;
	}

	if(token =="else")
		tokenID = TOKEN_ELSE;
	else if(token =="if")
		tokenID = TOKEN_IF;
	else if(token =="for")
		tokenID = TOKEN_FOR;
	else if(token =="while")
		tokenID = TOKEN_WHILE;
	else if(token =="switch") 
		tokenID = TOKEN_SWITCH;
	else if(token =="case")
		tokenID = TOKEN_CASE;
	else
		tokenID = TOKEN_UNDEFINED;

	if(tokenID == TOKEN_ELSE) //check for [else if]
	{
		posNext = SkipSpaces(text, pos, iCurPosTo);

		if(posNext < 0)
			return tokenID;

		for(pos = posNext; pos < iCurPosTo; pos++ )
		{
			char ch = text.operator [](pos);  //get current char

			if(isSpace(ch))
				break;

			if(isAlpha(ch))
			{
				token.push_back(ch);
			}
			else
				break;
		}

		if(token =="if")
			tokenID = TOKEN_ELSE_IF;
	}

	return tokenID;
}

//LIST------------------------------------
//zero based idx
SCOPE_TYPE GpIntellisenseImpl::LIST_LAST()
{
	if(m_listIf.empty())
		return SCOPE_NONE;

//+ 	std::list<int>::reverse_iterator rit;
//+ 	rit = m_listIf.rbegin();
//+ 	return *it;
	return *(m_listIf.rbegin());
}

void GpIntellisenseImpl::LIST_POP()
{
	if(!m_listIf.empty())
		m_listIf.pop_back(); //SCOPE_TYPE::SCOPE_S_ELSE

//DEBUG---------------------------------------------------------------
#ifdef DEBUG_IFLIST_OUT
DEBUG_IF_LIST_OUT();  //DEBUG_IfList.cpp
#endif
//END OF DEBUG--------------------------------------------------------

}

void GpIntellisenseImpl::LIST_PUSH(SCOPE_TYPE value)
{
	m_listIf.push_back(value);

//DEBUG---------------------------------------------------------------
#ifdef DEBUG_IFLIST_OUT
DEBUG_IF_LIST_OUT();  //DEBUG_IfList.cpp
#endif
//END OF DEBUG--------------------------------------------------------
}

void GpIntellisenseImpl::LIST_CLEAR()
{
	m_listIf.clear();
}


//POSITIONS------------------------------------
//-----------------------------

void GpIntellisenseImpl::SS_POS_ADD(int pos, int iScopeStartStop)
{
	m_mapGlobalScopeStartStopPositions[pos] = iScopeStartStop;
}

void GpIntellisenseImpl::LN_POS_ADD(int pos, std::string strScope)
{
	m_mapLocalScopePositionNames[pos] = strScope;
}

//-----------------------------

void GpIntellisenseImpl::SS_POS_REMOVE_FROM(int pos)
{
	if(pos <= 0)
	{
		m_mapGlobalScopeStartStopPositions.clear();
		return;
	}

	map<int, int>::iterator ittUp;
	ittUp = m_mapGlobalScopeStartStopPositions.lower_bound (pos);
	m_mapGlobalScopeStartStopPositions.erase( ittUp, m_mapGlobalScopeStartStopPositions.end() );    
}

void GpIntellisenseImpl::LN_POS_REMOVE_FROM(int pos)
{
	if(pos <= 0)
	{
		m_mapLocalScopePositionNames.clear();
		return;
	}

	map<int, std::string>::iterator ittUp;
	ittUp = m_mapLocalScopePositionNames.lower_bound (pos);
	m_mapLocalScopePositionNames.erase( ittUp, m_mapLocalScopePositionNames.end() );    
}

//-----------------------------

int GpIntellisenseImpl::SS_POS_GET_LAST()
{
	map<int, int>::iterator it;

	int size = m_mapGlobalScopeStartStopPositions.size();

	if(size == 0)
		return 0;

	it = m_mapGlobalScopeStartStopPositions.end();

	it--;
	return (*it).first;
}


//-----------------------------

int GpIntellisenseImpl::SS_POS_GET_PREV(int pos)
{
	if(pos <= 0)
		return 0;

	map<int, int>::iterator it;

	int size = m_mapGlobalScopeStartStopPositions.size();

	if(size == 0)
		return 0;

	it = m_mapGlobalScopeStartStopPositions.lower_bound (pos);

 	if(it == m_mapGlobalScopeStartStopPositions.begin())
	{
		return 0;
	}

	it--;
	return (*it).first;
}

std::string GpIntellisenseImpl::LN_POS_GET_PREV(int pos)
{
	if(pos <= 0)
		return "::";

	map<int, std::string>::iterator it;

	int size = m_mapLocalScopePositionNames.size();

	if(size == 0)
		return "::";

	it = m_mapLocalScopePositionNames.lower_bound (pos);

 	if(it == m_mapLocalScopePositionNames.begin())
	{
		return "::";
	}

	it--;
	return (*it).second;
}

// tasatrya, SPR147370, 07/09/2015
// Finds the char ch in the test beginning from iStartPos position. 
// Return the found position or -1 if not found.
int GpIntellisenseImpl::FindOneOfSymbolInText(const char* ch, wxCharBuffer& text, int iStartPos, int iBufLength, char& chFoundSymbol)
{
    if (iStartPos >= iBufLength)
    {
        return 0;
    }
    int len = strlen(ch);
    int i;
    for (i = iStartPos; i < iBufLength; ++i)
    {
        for (int j = 0; j < len; ++j)
        {
            if (*(ch + j) == text.operator[](i))
            {
                chFoundSymbol = *(ch + j);
                return i;
            }
        }
    }
    return i;
}
//-----------------------------
