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
#ifndef GP_INTELLISENSE
#define GP_INTELLISENSE

#include <wx/string.h>

enum CurPosStatus
{
	CURPOS_INACTIVE,
	CURPOS_ACTIVE
};

enum HotspotClickOperation
{
	HSOP_NOP,
	HSOP_UNDEFINED,
	HSOP_OPEN_FILE_SYS,
	HSOP_OPEN_FILE_LOCAL,
	HSOP_GOTO_DECLARATION
};

class GpInterface;

class GpIntellisense{
public:
	virtual ~GpIntellisense(){}

	virtual void SetCurrentFile(wxCharBuffer& text, int FileSize, std::string& strFileName) = 0;

	virtual void RefreshInfo(wxCharBuffer& text, int CurPosFrom, int FileLastPos) = 0;

	virtual bool IsParamInfoRequest(wxCharBuffer& text, 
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
							int& iParamStopPos) = 0;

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
							   bool bIncludeCurrent = false) = 0;

	virtual bool IsHotspotValid(wxCharBuffer& text, 
								int CurPos, 
								int FileLastPos, 
								int iHotspotType ) = 0;

	virtual HotspotClickOperation HotspotClick(  wxCharBuffer& text, 
												 int CurPos, 
												 int FileLastPos, 
												 std::string& strName, 
												 std::string& strNameScope, 
												 std::string& strCurrentScope,
												 char& chPosLevel,
												 int& iPos,
												 std::string& strObjectName ) = 0;

virtual bool GetTypeDetails(std::string strFullTypeName, char* chTypeName, bool& bIsPtr) = 0;

protected:
    GpInterface *m_interface;
};

#endif// GP_INTELLISENSE
