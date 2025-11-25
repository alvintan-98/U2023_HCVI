#ifndef SECSHelper_h_included
#define SECSHelper_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       SECSHelper.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           28/4/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Represents SECS messages data item dictionary elements.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           28/4/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
    #ifdef CGEMAPI_EXPORTS
        #define CGEMAPI_API __declspec(dllexport)
    #else
        #define CGEMAPI_API __declspec(dllimport)
    #endif
#else
    #define CGEMAPI_API
#endif

#include "secsapi.h"
#include "TypeDef.h"

/**
* Maximum process program id text length
*/
#define MAX_PPID                80 

/**
* Maximum alarm text length
*/
#define MAX_ALTX                40

/**
* Maximum alarm name length
*/
#define MAX_ALARM_NAME          40


/**
* Maximum terminal message text length
*/
#define MAX_TERMINAL_TEXT       160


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
* Host command acknowledge code
*/
enum eHCACK 
{
	
	/**
	* Acknowledge, OK
	*/
    HCACK_OK = 0,

	/**
	* Command does not exist
	*/
    HCACK_CMD_NOT_EXIST = 1,

	/**
	* Cannot perform now
	*/
    HCACK_CAN_NOT_PERFORM_NOW = 2,

	/**
	* At least one parameter is invalid
	*/
    HCACK_WRONG_PARAM = 3,

	/**
	* Acknowledge, deferred run
	*/
    HCACK_DEFERRED_RUN = 4,

	/**
	* Rejected, already in desired condition
	*/
    HCACK_REJECT = 5,

	/**
	* No such object exists
	*/
    HCACK_NO_OBJECT_EXIST = 6,

	/**
	* Other host command acknowledge
	*/
    HCACK_OTHER = 7
};

/**
* Represents SECS messages data item dictionary elements.
*/
class CGEMAPI_API SECSHelper  
{
public:
    
    /**
    * Constructor
    */
	SECSHelper();
    
    /**
    * Destructor
    */
	virtual ~SECSHelper();
    
    /**
    * Gets Host Command Parameter Acknowledge Code HCACK description
    *
    * @param    HCACK code
    *
    * @return   zero terminated string represents HCACK description
    */
    static const char* getHCACKDesc(SECS_B HCACK);

    /**
    * Gets Stream 7 Acknowledge code ACKC7 description
    *
    * @param    ACKC7 code
    *
    * @return   zero terminated string represents ACKC7 description
    */
    static const char* getACKC7Desc(SECS_B ACKC7);

    /**
    * Gets Stream 10 Acknowledge code ACKC10 description
    *
    * @param    ACKC10 code
    *
    * @return   zero terminated string represents ACKC10 description
    */
    static const char* getACKC10Desc(SECS_B ACKC10);

    /**
    * Gets Stream 9 Error description
    *
    * @param    S9ErrType error code
    *           Possible values are:
    *           
    *               eUDN    Unrecognized device type S9F1
    *               eUSN    Unrecognized stream type S9F3
    *               eUFN    Unrecognized function type S9F5
    *               eIDN    Illegal data S9F7
    *               eTTN    Transaction timer timeout S9F9
    *               eDLN    Data too long S9F11
    *               eCTN    Conversation timeout S9F13
    *
    * @return   zero terminated string represents 
    *           Stream 9 Error description
    */
    static const char* getS9ErrDesc(S9ErrType errType);
    
    /**
    * Gets the combined stream and function as an unsigned integer
    *
    * @param    S SECS message stream number
    *
    * @param    F SECS message function number
    *
    * @return   an unsigned integer, represents S * 1000 + F
    */
    static uint32 getStreamFunction(SECS_BYTE S, SECS_BYTE F)
    { 
        return S * 1000 + F; 
    }

};

#endif // #ifndef SECSHelper_h_included
