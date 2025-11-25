/*                                       vim:set ts=4 sw=4 noai sr sta et cin:
 * XMLParser.cpp
 * by Keith Gaughan <kmgaughan@eircom.net>
 *
 * A C++ wrapper around the Expat parser library.
 *
 * Copyright (c) Keith Gaughan, 2004.
 * All Rights Reserved.
 *
 * Permission is granted to anyone to use this software for any purpose on any
 * computer system, and to alter it and redistribute it, subject to the
 * following restrictions:
 *
 *  1. The author is not responsible for the consequences of use of this
 *     software, no matter how awful, even if they arise from flaws in it.
 *
 *  2. The origin of this software must not be misrepresented, either by
 *     explicit claim or by omission. Since few users ever read sources,
 *     credits must appear in the documentation.
 *
 *  3. Altered versions must be plainly marked as such, and must not be
 *     misrepresented as being the original software. Since few users ever
 *     read sources, credits must appear in the documentation.
 *
 *  4. The author reserves the right to change the licencing details on any
 *     future releases of this package.
 *
 *  5. This notice may not be removed or altered.
 */

#ifndef XMLPARSER_H_INCLUDED
#include "XMLParser.h"
#endif

#ifndef XmlParse_INCLUDED
#include "expat.h"
#endif
#ifndef  _ASSERT_H
#include <assert.h>
#endif
#ifndef _STRING_H
#include <string.h>
#endif

/********************************************** Internal Parser Callbacks **/

extern "C" {

static void StartElementHandler(void* pUserData, const XML_Char* name, const XML_Char** attrs)
{
	XMLEvtHandler* ph = static_cast<XMLEvtHandler*>(pUserData);
	ph->OnStartElement(name, attrs);
}

static void EndElementHandler(void* pUserData, const XML_Char* name)
{
	XMLEvtHandler* ph = static_cast<XMLEvtHandler*>(pUserData);
	ph->OnEndElement(name);
}

static void CharacterDataHandler(void* pUserData, const XML_Char* data, int len)
{
	XMLEvtHandler* ph = static_cast<XMLEvtHandler*>(pUserData);
	ph->OnCharacterData(data, len);
}

};

/****************************************** Parser Wrapper Implementation **/

XMLParser::XMLParser(XMLEvtHandler* pHandler)
{
	m_parser   = NULL;
	m_pHandler = pHandler;
}

XMLParser::~XMLParser()
{
	Destroy();
}

bool XMLParser::Create(const XML_Char* encoding, const XML_Char* sep)
{
	// Destroy the old parser.
	Destroy();

	// If the encoding or seperator are empty, then NULL.
	if (encoding != NULL && *encoding == '\0')
		encoding = NULL;
	if (sep != NULL && *sep == '\0')
		sep = NULL;

	// Create the new one, if possible, and initialise.
	m_parser = XML_ParserCreate_MM(encoding, NULL, sep);
	if (m_parser == NULL)
		return false;
	m_pHandler->OnPostCreate();

	// Set the user data used in callbacks.
	XML_SetUserData(m_parser, (void*) m_pHandler);
	return true;
}

void XMLParser::Destroy()
{
	if (m_parser != NULL)
		XML_ParserFree(m_parser);
	m_parser = NULL;
}

bool XMLParser::Parse(const char* buf, size_t len, bool isFinal)
{
	assert(m_parser != NULL);
	return XML_Parse(m_parser, buf, len, isFinal) != 0;
}

#ifdef UNUSED_IDE_LIB_CODE
bool XMLParser::Parse(const char* buf, bool isFinal)
{
	return Parse(buf, strlen(buf), isFinal);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
bool XMLParser::Parse(size_t len, bool isFinal)
{
	assert(m_parser != NULL);
	return XML_ParseBuffer(m_parser, len, isFinal) != 0;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void* XMLParser::GetBuffer(size_t len)
{
	assert(m_parser != NULL);
	return XML_GetBuffer(m_parser, len);
}
#endif // UNUSED_IDE_LIB_CODE

/******************************** Parser callback enable/disable methods **/

void XMLParser::EnableStartElementHandler(bool enable)
{
	assert(m_parser != NULL);
	XML_SetStartElementHandler(m_parser, enable ? StartElementHandler : NULL);
}

void XMLParser::EnableEndElementHandler(bool enable)
{
	assert(m_parser != NULL);
	XML_SetEndElementHandler(m_parser, enable ? EndElementHandler : NULL);
}

void XMLParser::EnableElementHandler(bool enable)
{
	assert(m_parser != NULL);
	EnableStartElementHandler(enable);
	EnableEndElementHandler(enable);
}

void XMLParser::EnableCharacterDataHandler(bool enable)
{
	assert(m_parser != NULL);
	XML_SetCharacterDataHandler(m_parser, enable ? CharacterDataHandler : NULL);
}

#ifdef UNUSED_IDE_LIB_CODE
void XMLParser::EnableProcessingInstructionHandler(bool enable)
{
	assert(m_parser != NULL);
	XML_SetProcessingInstructionHandler(m_parser,
	enable ? ProcessingInstructionHandler : NULL);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void XMLParser::EnableCommentHandler(bool enable)
{
	assert(m_parser != NULL);
	XML_SetCommentHandler(m_parser, enable ? CommentHandler : NULL);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void XMLParser::EnableStartCdataSectionHandler(bool enable)
{
	assert(m_parser != NULL);
	XML_SetStartCdataSectionHandler(m_parser, enable ? StartCdataSectionHandler : NULL);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void XMLParser::EnableEndCdataSectionHandler(bool enable)
{
	assert(m_parser != NULL);
	XML_SetEndCdataSectionHandler(m_parser, enable ? EndCdataSectionHandler : NULL);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void XMLParser::EnableCdataSectionHandler(bool enable)
{
	assert(m_parser != NULL);
	EnableStartCdataSectionHandler(enable);
	EnableEndCdataSectionHandler(enable);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void XMLParser::EnableDefaultHandler(bool enable, bool expand)
{
	assert(m_parser != NULL);
	if (expand)
		XML_SetDefaultHandlerExpand(m_parser, enable ? DefaultHandler : NULL);
	else
		XML_SetDefaultHandler(m_parser, enable ? DefaultHandler : NULL);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void XMLParser::EnableUnknownEncodingHandler(bool enable)
{
	assert(m_parser != NULL);
	XML_SetUnknownEncodingHandler(m_parser, enable ? UnknownEncodingHandler : NULL, NULL);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void XMLParser::EnableStartNamespaceDeclHandler(bool enable)
{
	assert(m_parser != NULL);
	XML_SetStartNamespaceDeclHandler(m_parser, enable ? StartNamespaceDeclHandler : NULL);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void XMLParser::EnableEndNamespaceDeclHandler(bool enable)
{
	assert(m_parser != NULL);
	XML_SetEndNamespaceDeclHandler(m_parser, enable ? EndNamespaceDeclHandler : NULL);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void XMLParser::EnableNamespaceDeclHandler(bool enable)
{
	EnableStartNamespaceDeclHandler(enable);
	EnableEndNamespaceDeclHandler(enable);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void XMLParser::EnableXmlDeclHandler(bool enable)
{
	assert(m_parser != NULL);
	XML_SetXmlDeclHandler(m_parser, enable ? XmlDeclHandler : NULL);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void XMLParser::EnableStartDoctypeDeclHandler(bool enable)
{
	assert(m_parser != NULL);
	XML_SetStartDoctypeDeclHandler(m_parser, enable ? StartDoctypeDeclHandler : NULL);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void XMLParser::EnableEndDoctypeDeclHandler(bool enable)
{
	assert(m_parser != NULL);
	XML_SetEndDoctypeDeclHandler(m_parser, enable ? EndDoctypeDeclHandler : NULL);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void XMLParser::EnableDoctypeDeclHandler(bool enable)
{
	assert(m_parser != NULL);
	EnableStartDoctypeDeclHandler(enable);
	EnableEndDoctypeDeclHandler(enable);
}
#endif // UNUSED_IDE_LIB_CODE

/************************************* Parser error reporting methods **/

#ifdef UNUSED_IDE_LIB_CODE
enum XML_Error XMLParser::GetErrorCode(void) 
{
	assert(m_parser != NULL);
	return XML_GetErrorCode(m_parser);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
long XMLParser::GetCurrentByteIndex(void) 
{
	assert(m_parser != NULL);
	return XML_GetCurrentByteIndex(m_parser);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
int XMLParser::GetCurrentLineNumber(void) 
{
	assert(m_parser != NULL);
	return XML_GetCurrentLineNumber(m_parser);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
int XMLParser::GetCurrentColumnNumber(void) 
{
	assert(m_parser != NULL);
	return XML_GetCurrentColumnNumber(m_parser);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
int XMLParser::GetCurrentByteCount(void) 
{
	assert(m_parser != NULL);
	return XML_GetCurrentByteCount(m_parser);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
const char* XMLParser::GetInputContext(int* pOffset, int* pSize)
{
	assert(m_parser != NULL);
	return XML_GetInputContext(m_parser, pOffset, pSize);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
const XML_LChar* XMLParser::GetErrorString() 
{
	return XML_ErrorString(GetErrorCode());
}
#endif // UNUSED_IDE_LIB_CODE

/******************************************************* Parser Interface **/

#ifdef UNUSED_IDE_LIB_CODE
const XML_LChar* XMLParser::GetExpatVersion(void)
{
	return XML_ExpatVersion();
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
const XML_LChar* XMLParser::GetErrorString(enum XML_Error err) 
{
	return XML_ErrorString(err);
}
#endif // UNUSED_IDE_LIB_CODE

/*********************************** Event Handler Default Implementation **/

XMLEvtHandler::XMLEvtHandler()
{
}

void XMLEvtHandler::OnPostCreate(void)
{
}

void XMLEvtHandler::OnStartElement(const XML_Char* , const XML_Char** )
{
}

void XMLEvtHandler::OnEndElement(const XML_Char* )
{
}

void XMLEvtHandler::OnCharacterData(const XML_Char* , int )
{
}

void XMLEvtHandler::OnProcessingInstruction(const XML_Char* , const XML_Char* )
{
}

void XMLEvtHandler::OnComment(const XML_Char* )
{
}

void XMLEvtHandler::OnStartCdataSection(void)
{
}

void XMLEvtHandler::OnEndCdataSection(void)
{
}

void XMLEvtHandler::OnDefault(const XML_Char* , int )
{
}

bool XMLEvtHandler::OnUnknownEncoding(const XML_Char* , XML_Encoding* )
{
	return false;
}

void XMLEvtHandler::OnStartNamespaceDecl(const XML_Char* , const XML_Char* )
{
}

void XMLEvtHandler::OnEndNamespaceDecl(const XML_Char* )
{
}

void XMLEvtHandler::OnXmlDecl(const XML_Char* , const XML_Char* , bool )
{
}

void XMLEvtHandler::OnStartDoctypeDecl(const XML_Char* , const XML_Char* , const XML_Char* , bool )
{
}

void XMLEvtHandler::OnEndDoctypeDecl(void)
{
}
