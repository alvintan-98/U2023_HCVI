/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		
 *
 * FILE NAME:		$Workfile: log.h $
 *
 * FILE VERSION:	$Revision: 1.1 $  $Date: 2004/08/23 09:04:04 $
 *
 * PROJECT:			P030620 - LTX SECS GEM Integration
 *
 * REFERENCES:		
 *
 * NOTES:			None.
 *
 * MODIFICATION RECORD:
 *
 * $History: log.h $
 * 
 **************************************************************************************************
 */

#include "IpcMsg.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IpcMsg::IpcMsg
(
	void
)
{
}

IpcMsg::IpcMsg
(
	char			u8Tag
)
:
	m_strBuffer(&u8Tag, 1)
{

}

IpcMsg::IpcMsg
(
	char			u8Tag,
	char *			pcText,
	unsigned		uLen
)
:
	m_strBuffer(&u8Tag, 1)
{
	append(pcText, uLen);
}

IpcMsg::~IpcMsg()
{
}

///
///
/// \return		none
void 
IpcMsg::append
(
	const char *	pcText,
	unsigned		uLen
)
{
	m_strBuffer.append(pcText, uLen);
}

///
///
/// \return		none
const char * 
IpcMsg::getPtr
(
	void
)
{
	return m_strBuffer.empty() ? NULL : m_strBuffer.c_str();
}

///
///
/// \return		none
const char * 
IpcMsg::getDataPtr
(
	void
)
{
	return m_strBuffer.empty() ? NULL : m_strBuffer.c_str() + sizeof(char);
}

///
///
/// \return		none
char 
IpcMsg::getTag
(
	void
)
{
	return m_strBuffer[0];
}

///
///
/// \return		none
int 
IpcMsg::getLen
(
	void
)
{
	return m_strBuffer.length();
}

///
///
/// \return		none
int 
IpcMsg::getDataLen
(
	void
)
{
	return m_strBuffer.length() - sizeof(char);
}

///
///
/// \return		none
void
IpcMsg::erase
(
	void
)
{
	m_strBuffer.assign("");
}

/**************************************************************************************************
 *
 *			T H E   E N D
 *
 **************************************************************************************************
 */
