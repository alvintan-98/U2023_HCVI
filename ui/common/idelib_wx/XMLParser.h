/*                                       vim:set ts=4 sw=4 noai sr sta et cin:
 * XMLParser.h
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
#define XMLPARSER_H_INCLUDED

#include "expat.h"

/**
 * Base class for event handlers.
 */
class XMLEvtHandler
{
public:

	XMLEvtHandler();

	virtual void OnPostCreate(void);
	virtual void OnStartElement(const XML_Char* name, const XML_Char** attrs);
	virtual void OnEndElement(const XML_Char* name);
	virtual void OnCharacterData(const XML_Char* data, int len);
	virtual void OnProcessingInstruction(const XML_Char* target, const XML_Char* data);
	virtual void OnComment(const XML_Char* data);
	virtual void OnStartCdataSection(void);
	virtual void OnEndCdataSection(void);
	virtual void OnDefault(const XML_Char* data, int len);
	virtual bool OnUnknownEncoding(const XML_Char* name, XML_Encoding* pInfo);
	virtual void OnStartNamespaceDecl(const XML_Char* prefix, const XML_Char* uri);
	virtual void OnEndNamespaceDecl(const XML_Char* prefix);
	virtual void OnXmlDecl(const XML_Char* version, const XML_Char* encoding, bool isStandalone);
	virtual void OnStartDoctypeDecl(const XML_Char* doctype, const XML_Char* sysId, const XML_Char* pubId, bool hasInternalSubset);
	virtual void OnEndDoctypeDecl(void);
};

class XMLParser
{
private:

	XML_Parser     m_parser;
	XMLEvtHandler* m_pHandler;

public:

	XMLParser(XMLEvtHandler* pHandler);

	~XMLParser();

	/**
	 * Create a new parser.
	 */
	bool Create(const XML_Char* encoding = NULL, const XML_Char* sep = NULL);

	/**
	 * Destroy the current parser, if any.
	 */
	void Destroy(void);

	/**
	 * Parse the data pointed to by buf.
	 */
	bool Parse(const char* buf, size_t len, bool isFinal = true);
#ifdef UNUSED_IDE_LIB_CODE
	bool Parse(const char* buf, bool isFinal = true);
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
	/**
	 * Parse internal buffer.
	 */
	bool Parse(size_t len, bool isFinal = true);
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
	/**
	 * Get the internal buffer.
	 */
	void* GetBuffer(size_t len);
#endif // UNUSED_IDE_LIB_CODE

	/**************************** Parser callback enable/disable methods **/

	/**
	 * Enable/Disable the start element handler.
	 */
	void EnableStartElementHandler(bool enable = true);

	/**
	 * Enable/Disable the end element handler.
	 */
	void EnableEndElementHandler(bool enable = true);

	/**
	 * Enable/Disable the element handlers.
	 */
	void EnableElementHandler(bool enable = true);

	/**
	 * Enable/Disable the character data handler.
	 */
	void EnableCharacterDataHandler(bool enable = true);

#ifdef UNUSED_IDE_LIB_CODE
	/**
	 * Enable/Disable the processing instruction handler.
	 */
	void EnableProcessingInstructionHandler(bool enable = true);
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
	/**
	 * Enable/Disable the comment handler.
	 */
	void EnableCommentHandler(bool enable = true);
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
	/**
	 * Enable/Disable the start CDATA section handler
	 */
	void EnableStartCdataSectionHandler(bool enable = true);
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
	/**
	 * Enable/Disable the end CDATA section handler.
	 */
	void EnableEndCdataSectionHandler(bool enable = true);
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
	/**
	 * Enable/Disable the CDATA section handlers.
	 */
	void EnableCdataSectionHandler(bool enable = true);
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
	/**
	 * Enable/Disable default handler.
	 */
	void EnableDefaultHandler(bool enable = true, bool expand = true);
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
	/**
	 * Enable/Disable unknown encoding handler.
	 */
	void EnableUnknownEncodingHandler(bool enable = true);
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
	/**
	 * Enable/Disable start namespace handler.
	 */
	void EnableStartNamespaceDeclHandler(bool enable = true);
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
	/**
	 * Enable/Disable end namespace handler.
	 */
	void EnableEndNamespaceDeclHandler(bool enable = true);
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
	/**
	 * Enable/Disable namespace handlers.
	 */
	void EnableNamespaceDeclHandler(bool enable = true);
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
	/**
	 * Enable/Disable the XML declaration handler.
	 */
	void EnableXmlDeclHandler(bool enable = true);
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
	/**
	 * Enable/Disable the start DOCTYPE declaration handler.
	 */
	void EnableStartDoctypeDeclHandler(bool enable = true);
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
	/**
	 * Enable/Disable the end DOCTYPE declaration handler.
	 */
	void EnableEndDoctypeDeclHandler(bool enable = true);
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
	/**
	 * Enable/Disable the DOCTYPE declaration handler.
	 */
	void EnableDoctypeDeclHandler(bool enable = true);
#endif // UNUSED_IDE_LIB_CODE

	/************************************* Parser error reporting methods **/

#ifdef UNUSED_IDE_LIB_CODE
	enum XML_Error GetErrorCode(void);
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
	long GetCurrentByteIndex(void);
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
	int  GetCurrentLineNumber(void);
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
	int  GetCurrentColumnNumber(void);
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
	int  GetCurrentByteCount(void);
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
	const char* GetInputContext(int* pOffset, int* pSize);
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
	const XML_LChar* GetErrorString();
#endif // UNUSED_IDE_LIB_CODE

	/*************************************************** Parser Interface **/

#ifdef UNUSED_IDE_LIB_CODE
	static const XML_LChar* GetExpatVersion(void);
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
	static const XML_LChar* GetErrorString(enum XML_Error err);
#endif // UNUSED_IDE_LIB_CODE

	/*** to get access to the expat XML_nnn( XML_Parser) functions, 126465 VG *****/
        XML_Parser *XML_GetParser() { return &m_parser; }
};

#endif /* XMLPARSER_H_INCLUDED */
