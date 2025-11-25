#pragma once

#include "secsapi.h"

/**
* SECS error type(Stream 9)
*/
enum S9ErrType
{
	
	/**
	* Unrecognized device type S9F1
	*/
    eUDN, 
	
	/**
	* Unrecognized stream type S9F3
	*/
    eUSN, 

	/**
	* Unrecognized function type S9F5
	*/
    eUFN, 

	/**
	* Illegal data S9F7
	*/
    eIDN, 

	/**
	* Transaction timer timeout S9F9
	*/
    eTTN, 

	/**
	* Data too long S9F11
	*/
    eDLN, 

	/**
	* Conversation timeout S9F13
	*/
    eCTN, 
};

/**
* Gets Stream 9 Error description
* @param    S9ErrType error code
*           Possible values are:
*               eUDN    Unrecognized device type S9F1
*               eUSN    Unrecognized stream type S9F3
*               eUFN    Unrecognized function type S9F5
*               eIDN    Illegal data S9F7
*               eTTN    Transaction timer timeout S9F9
*               eDLN    Data too long S9F11
*               eCTN    Conversation timeout S9F13
* @return   zero terminated string represents 
*           Stream 9 Error description
*/
const char* getS9ErrDesc(S9ErrType errType);
    
/**
* Gets the combined stream and function as an unsigned integer
* @param    S SECS message stream number
* @param    F SECS message function number
* @return   an unsigned integer, represents S * 1000 + F
*/
inline unsigned int getStreamFunction(SECS_BYTE S, SECS_BYTE F)
{ 
    return S * 1000 + F; 
}

/**
* Gets Stream 7 Acknowledge code ACKC7 description
* @param    ACKC7 code
* @return   zero terminated string represents ACKC7 description
*/
const char* getACKC7Desc(SECS_B ACKC7);

/**
* Gets Host Command Parameter Acknowledge Code HCACK description
* @param    HCACK code
* @return   zero terminated string represents HCACK description
*/
const char* getHCACKDesc(SECS_B HCACK);

