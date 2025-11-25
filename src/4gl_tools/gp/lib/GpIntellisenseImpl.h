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
#ifndef GP_INTELLISENSE_IMPL
#define GP_INTELLISENSE_IMPL

#include "GpIntellisense.h"
#include <string>
#include <wx/string.h>
#include <vector>
#include <map>
#include <list>
#include <stack>
#include <set>
#include <stdexcept>

enum KWORD_TYPE //GlobalScopeStartStop
{
	KWORD_ANY			= 0,
	KWORD_NOT_TYPE		= 0x01,
	KWORD_VISIBILITY	= 0x02,
	KWORD_TYPE			= 0x04,
	NOT_SELF_SUFFICIENT	= 0x08,
	KWORD_CONST			= 0x10
};

enum GSSS //GlobalScopeStartStop
{
	GLOBAL_SCOPE_START,
	GLOBAL_SCOPE_STOP
};

enum TT //TOKEN_TYPE
{
	TOKEN_UNDEFINED,
	TOKEN_IF,
	TOKEN_FOR,
	TOKEN_WHILE,
	TOKEN_ELSE,
	TOKEN_ELSE_IF,
	TOKEN_SWITCH,
	TOKEN_CASE,
	TOKEN_NAMESPACE
};

enum SCOPE_TYPE//_S = Single Line	   _M = Multi Line
{
	SCOPE_NONE = -1,

	SCOPE_S_IF = 0x00,
	SCOPE_M_IF = 0x40,
	SCOPE_S_ELSE = 0x01,
	SCOPE_M_ELSE = 0x41,
	SCOPE_S_SIMPLE = 0x02,
	SCOPE_M_SIMPLE = 0x42
};

enum PPS//preprocessors ( #include ) ( #define, #undef ) ( #ifdef, #ifndef, #if, #endif, #else and #elif )
{
	PPS_NONE,

	PPS_INCLUDE,

	PPS_DEFINE,
	PPS_UNDEF,

	PPS_IFDEF,
	PPS_IFNDEF,
	PPS_IF,
	PPS_ENDIF,
	PPS_ELSE,
	PPS_ELIF
};

enum W2D
{
	W2D_NO_CHANGE,
	W2D_PARSE_NEW_FILE,
	W2D_INACTIVE,
	W2D_ACTIVE
};

enum PPS_STATE
{
	STATE_INACTIVE,
	STATE_FORCED_INACTIVE,
	STATE_ACTIVE
};

enum OBJECT_TYPE
{
	TYPE_ENUM,
	TYPE_STRUCT,
	TYPE_CLASS,
	TYPE_TYPEDEF,
	TYPE_VAR,
	TYPE_NAMESPACE
};

//+ enum
//+ {
//+ 	PP_IN_LINE_COMMENT,
//+ 	PP_IN_BLOCK_COMMENT
//+ };

#define INTL_WIDE_TOKEN_SIZE 1024
#define INTL_TOKEN_SIZE 128
#define INTL_TOKEN_SIZE_256 256
#define INTL_NUM_PARAMS 32

class GpDbManagerImpl;

struct stcVarData
{
	std::string strName;
	std::string strReverceName;
	std::string strType;
	int iLenght;
	unsigned char chLevel;
	int iPos;
	stcVarData() : iLenght(0), chLevel(0), iPos(0) {}
};

struct stcFile
{
	std::string strFileName;
	std::string strFilePath;
	bool bSystem;
	std::string strLastModDate;
};

struct stcPreprocessor
{
	PPS PpId;
	std::string strParam1;
	std::string strParam2;
};

struct stcObject
{
	int ObjID;
	std::string strObjName;
	std::string strObjType;
	std::string strObjComment;
	std::string strObjParent;

	std::string strFileName;
	int ObjPos;
};

class TextMap {
public:
	TextMap(std::string &mapString) : m_mapString(mapString), m_offset(0) {}

	void setOffset(size_t offset) { m_offset = offset; }

	std::string::reference operator[](size_t pos) {
		if (pos + m_offset >= m_mapString.size())
			throw std::runtime_error(std::string(__FUNCTION__) + " exceeded buffer length.");

		return m_mapString.operator[](pos + m_offset);
	}

	std::string::const_reference operator[](size_t pos) const {
		if (pos + m_offset >= m_mapString.size())
			throw std::runtime_error(std::string(__FUNCTION__) + " exceeded buffer length.");
			
		return m_mapString.operator[](pos + m_offset);
	}

private:
	std::string &m_mapString;
	size_t m_offset;
};

class GpIntellisenseImpl : public GpIntellisense {
public:
    GpIntellisenseImpl(GpInterface *interf, GpDbManagerImpl* dbManager);
	GpIntellisenseImpl(const GpIntellisenseImpl& gpIntel); //SPR160924
	GpIntellisenseImpl& operator=(const GpIntellisenseImpl &gpIntel);
    ~GpIntellisenseImpl();

	GpDbManagerImpl* m_dbManager;

	//Base Functions
	virtual void SetCurrentFile(wxCharBuffer& text, int FileSize, std::string& strFileName);

	virtual void RefreshInfo(wxCharBuffer& text, int CurPosFrom, int FileLastPos);

	bool IsParamInfoRequest(wxCharBuffer& text, 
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
							int& iParamStopPos);

	virtual bool ParserGetInfo(wxCharBuffer& text, 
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
								bool bRecalcPos = true,
								bool bIncludeCurrent = false
							  );

	virtual bool IsHotspotValid(wxCharBuffer& text, 
								int CurPos,
								int FileLastPos,
								int iHotspotType 
							  );

	virtual HotspotClickOperation HotspotClick(  wxCharBuffer& text, 
												 int CurPos, 
												 int FileLastPos, 
												 std::string& strName, 
												 std::string& strNameScope, 
												 std::string& strCurrentScope,
												 char& chPosLevel,
												 int& iPos,
												 std::string& strObjectName );


	bool UpdateFileMap(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo, std::string& strFileName, bool bEditedFile = true);
	void InitKeywords();
	bool isKeyword(const char* Token, unsigned char type = KWORD_ANY);

	bool isPPs(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo, int& iPPsPos, int& iPPsId, char* chParam1, char* chParam2);
	W2D WhatToDo(int iPPsPos, int iPPsId, char* chParam1, char* chParam2);
	bool isPPsDefined(int iCurrentPos, const char* strDefName);
	void UpdatePPsMaps(int iCurPos);
	void StackPPs(int iPPsPos, PPS iPPsId, char* chParam1, char* chParam2);

	bool ExtractLocalObjects(wxCharBuffer& text, int iFileSize, int iCurPos);
	bool ExtractObjects(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo, std::string strFileName, bool bEditedFile);
	int Parse_Define(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo, int iStartPos, int iObjDefPos, std::string strFileName, bool bEditedFile);
	int Parse_Struct(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo, int iStartPos, std::string strFileName, bool bEditedFile, OBJECT_TYPE type);
	int ParseMember(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo, int iStartPos, char* Token, bool is_alpha, std::string strFileName, bool bEditedFile, OBJECT_TYPE type, char chLocalLevel = 0);
	bool GetObjType(wxCharBuffer& text, int iCurPosTo, char* ObjType, int& iStopPos, char* PrevToken, int& iTokenStartPos, int& iTokenStopPos, bool& Prev_is_alpha);
	bool GetObjName(wxCharBuffer& text, int iCurPosTo, char* ObjName, int* iObjStart, int* iObjStop, int& iStopPos, char* PrevToken, int iTokenStartPos, int iTokenStopPos, bool& Prev_is_alpha, char chLocalLevel);
	bool GetFuncParams(wxCharBuffer& text, int& iStopPos, int iCurPosTo, char* FuncParams, int iParamsSize);
	bool GetEnums(wxCharBuffer& text, int& iStopPos, int iCurPosTo, std::list<std::string>& enumerators);
	bool GetStringToEOL(wxCharBuffer& text, int iCurPosTo, char* Token, int iTokenSize, int& iStartPos, int& iStopPos);
	bool GetNextToken(wxCharBuffer& text, int iCurPosTo, char* Token, int iTokenSize, int& iStartPos, int& iStopPos, 
						bool& bIsAlpha, bool bIgnoreCommentStringInactive = true, bool bIncludeDoubleColon = false);
	int AddToken(char* Dest, char* Source, int iCurrentSize, int iMaxSize, char chDivider = 0);
	bool SkipScope(wxCharBuffer& text, int& iStopPos, int iCurPosTo);
	bool GetToken(wxCharBuffer& text, int CurPos, char* Token, int& iStartPos, int& iStopPos, bool bForward = true);

//+ 	void ListIf(int idx, int value);
//+ 	void ListIfReplace(int idx, int value);
//+ 	int ListIf(int idx);
//+ 	bool ListIfRemove(int idx);
//+ 	std::list<int>::iterator L_idx(int idx);
	TT GetTokenIdReverce(wxCharBuffer& text, int CurPos, int iFileSize, bool bSkipBrackets = true);
	TT GetTokenIdReverce(wxCharBuffer& text, int CurPos, int& iStartPos, int iFileSize, bool bSkipBrackets = true);
	TT GetTokenIdReverce(wxCharBuffer& text, int CurPos, int& iStartPos, char* ReverceToken, int iFileSize, bool bSkipBrackets = true);
	bool GetTokenReverce(wxCharBuffer& text, int CurPos, int& iStartPos, char* ReverceToken, bool bSkipBrackets = true);
	bool GetTokenReverce(wxCharBuffer& text, int CurPos, int& iStartPos, bool bSkipBrackets = true);
	bool GetTokenReverce(wxCharBuffer& text, int CurPos, int& iStartPos, char* Token, char* ReverceToken, int& iLength, bool bSkipBrackets = true);
	bool GetRootToken(wxCharBuffer& text, char lastChar, int CurPos, int& iStartPos, char* Token, char* ReverceToken, int& iLength, int& iNestingNumber, int* iNestingPositions, bool bRecalcPos = true);
	bool ReverseFind(wxCharBuffer& text, const char* ReverceToken, int iTokenLength, unsigned char& Level, int& iStartPos);
	bool GetDecl(wxCharBuffer& text, int& iStartPos, char* Decl, bool& bIsPointer);
	bool SkipBrackets(wxCharBuffer& text, int CurPos, int& iStartPos, char chRndBracket, bool bForward);
	bool GetTypeForCurrentPosition( wxCharBuffer& text, 
									int iNestingStartPos, 
									int iNestingNumber, 
									int* iNestingPositions, 
									std::string  strCurrentScope, 
									std::string  Decl, 
									std::string& DeclNameForPosition, 
									std::string& DeclNativeNameForPosition, 
									bool& bIsPointer);
	bool GetObjectNameAndParams(wxCharBuffer& text, int iStartPos, bool& isFunc, char* chName, int iNameSize);
	bool GetParamsTypes(wxCharBuffer& text, int iStartPos);
	void GetType(std::string strFuncType, std::string strFuncName, std::string& strRetType, int& iFuncOverloadNum);
	void TrimParams();
	void MarkRoundBrackets(int iRoundStart, int iRoundEnd, unsigned char chLevel);
	void UpdateLevelsBefore(int iRoundStart, int iRoundEnd, int pos, unsigned char chLevel);
	bool isConstrOrDestr(std::string strCurrentObjectScope, char* ObjScope, char* ObjType, char* ObjName);
	std::string GetScopeSimple(std::string strCurrentObjectScope);

	//Support Functions
	bool isAlpha(char ch);
	bool isSpace(char ch);
	bool isDoubleColon(wxCharBuffer& text, int iCurPosTo, int iStartPos, int& iStopPos);
	bool GetTypeDetails(std::string strFullTypeName, char* chTypeName, bool& bIsPtr);
	void Trim(std::string str, std::string& trimmed, std::string& reverse, int& start);
	void RemoveSpaces(std::string& str);
	int GetPrevNotAlphaPos(wxCharBuffer& text, int iCurPos);
	int GetPrevValidCharPos(wxCharBuffer& text, int iCurPos, bool bAlphaOnly = false);
	int GetNextValidCharAndPos(wxCharBuffer& text, int iFileSize, int iCurPosFrom, char& ch);
	bool AfterRoundBracket(wxCharBuffer& text, int iCurPos, int& iBracketPos);
	bool CanIgnore(int pos);
	bool isComment(int pos);
	bool isString(int pos);
	bool isInactive(int pos);
	bool isNumber(stcVarData& param);
	bool isLineFirstValidChar(wxCharBuffer& text, int iPos);
	int SkipSpaces(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo);
	TT GetNextTokenID(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo);
	int GetNextLineStartPos(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo);
	int GetCurrentLineStartPos(wxCharBuffer& text, int iCurPos);
	void GetString(wxCharBuffer& text, int iCurPosTo, char* Token, int& iCurPosFrom);
	void GetWordUnderCursor(wxCharBuffer& text, int iCurPosTo, char* Token, int iCurPos, int& iWordStartPos, int& iWordStopPos);
	bool SkipExpression(wxCharBuffer& text, int iCurPosTo, int& iCurPos);

    // tasatrya, SPR147370, 07/09/2015
    int FindOneOfSymbolInText(const char* ch, wxCharBuffer& text, int iStartPos, int iBufLength, char& chFoundSymbol);

	SCOPE_TYPE LIST_LAST();
	void LIST_POP();
	void LIST_PUSH(SCOPE_TYPE value);
	void LIST_CLEAR();

	//SS = StartStop
	void SS_POS_ADD(int pos, int iScopeStartStop);
	void SS_POS_REMOVE_FROM(int pos);
	int SS_POS_GET_LAST();
	int SS_POS_GET_PREV(int pos);

	//LN = LocalName
	void LN_POS_ADD(int pos, std::string strScope);
	void LN_POS_REMOVE_FROM(int pos);
	std::string LN_POS_GET_PREV(int pos);

	//DEBUG
	void DEBUG_FILE_OUT(wxCharBuffer& text, int iCurPosTo);
	void DEBUG_LOCAL_FILE_OUT(wxCharBuffer& text, int iCurPosFrom, int iCurPosTo);
	void DEBUG_DEFS();
	void DEBUG_IF_LIST_OUT();
	void DEBUG_POS_MAP_OUT();

	std::string m_pTextGlobalMap;
	TextMap m_pTextMap;
	TextMap m_pLocalTextMap;
	int m_iMapStartPosStack[128];
	int m_iPosStackPtr;
	int m_iFreezePos;

	std::vector<stcVarData> m_FuncParams;
	int m_iParamsPos[INTL_NUM_PARAMS];
	int m_iCursorCurrentPos;
	std::string m_strCurrentFileName;

	stcFile m_stcFile;
	std::vector<stcFile> m_vecFile;

	std::map<std::string, unsigned char> m_mapKeywords;


	stcPreprocessor m_stcPPs;
	std::map<int,stcPreprocessor> m_mapPPs;

	std::multimap<int,stcPreprocessor> m_mapPPsDEFS;
	char m_chPPsStack[1024];
	int m_iPPsStackPtr;
	int m_bJustStarted;

	std::list<SCOPE_TYPE> m_listIf;
	std::map<int, int> m_mapGlobalScopeStartStopPositions;
	std::map<int, std::string> m_mapLocalScopePositionNames;

	std::string m_strCurrentScope;
	std::string m_strCurrentScopeSimple;
	std::stack<std::string> m_ScopeStack;

	std::set<std::string> m_setFiles;  //all parsed files 
	int m_intInheritanceAccess;

	
};

#endif// GP_INTELLISENSE_IMPL
