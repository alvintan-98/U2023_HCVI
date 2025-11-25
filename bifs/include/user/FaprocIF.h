// Container class for faproc communication bifs.

#pragma once

#include "UnisonVars.h"

namespace UTL
{
    /** @file
    @brief Defines @ref FAPROCAPIs "FAPROC.*" built-in prober/handler functions */
    /** @brief Class for @ref FAPROCAPIs "FAPROC.*" built-in prober/handler functions */
    class UTL_FAPROC
    {
    public:
	UTL_FAPROC();
	~UTL_FAPROC();

	/** @defgroup FAPROCAPIs FaprocIF
	    @{
	    @ingroup BIFS
	    @par Overview
                
	    These services allow the user to send queries and commands to faproc 
	    and communicate with robots.
	    These services are asynchronous in that the APIs send queries and commands to
	    faproc and then continues with program execution.  The APIs do not wait for faproc
	    to process the given command.<br>
        For more information see
        <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Handlers_and_Probers&topic=section_faModules">faModule</a>.
	*/
        /**
	   @par Synopsis
       
	   - Result = FAPROC.Invoke (Command);
	   - Result = FAPROC.Invoke (Command, Param);
       
	   @starttable
	   @startrow
	   @header{ Argument }
	   @header{ In/Out }
	   @header{ Acceptable Values }
	   @endrow
	   @startrow
	   @cell{ StringS or StringM Command }
	   @cell{ I }
	   @cell{ The command to invoke }
	   @endrow
	   @startrow
	   @cell{ StringS or StringM Param }
	   @cell{ I }
	   @cell{ The parameter that goes with the command }
	   @endrow
	    @startrow
	   @cell{ BoolS or BoolM Return }
	   @cell{ O }
	   @cell{ True if the call made it to faproc }
	   @endrow
	   @endtable
         
	   @par Description
        
	   This statement calls faproc with invoke and the given command and a parameter for the command.
	   
	   @starttable
	   @startrow
	   @header{ Argument }
	   @header{ Description }
	   @endrow
	   @startrow
	   @cell{ Command }
	   @cell{ The command sent with Invoke to faproc. }
	   @endrow
	    @startrow
	   @cell{ Param }
	   @cell{ The parameter for the command sent with Invoke to faproc. }
	   @endrow
	   @startrow
	   @cell{ Return }
	   @cell{ The result of calling Invoke. True if the call made it to faproc.  }
	   @endrow
	   @endtable
	   @par Context
	   Not context dependent.
	   @par Restrictions
	   No restrictions apply.
	   @par Errors
	   No errors apply.
	   @par Examples
	   @code
FAPROC.Invoke("Equipment Command", "IbcTMO");

FAPROC.Invoke("Current Equipment:GPIB:Query", "*IDN?"); // Current Equipment is a CURI built-in
FAPROC.Get("Current Equipment:GPIB:Query", result);
	   @endcode
        */

	static BoolS Invoke(const StringS &Command);

        /**
	   @par Synopsis
       
	   - Result = FAPROC.Invoke (Command);
	   - Result = FAPROC.Invoke (Command, Param);
       
	   @starttable
	   @startrow
	   @header{ Argument }
	   @header{ In/Out }
	   @header{ Acceptable Values }
	   @endrow
	   @startrow
	   @cell{ StringM Command }
	   @cell{ I }
	   @cell{ The command to invoke }
	   @endrow
	   @startrow
	   @cell{ StringM Param }
	   @cell{ I }
	   @cell{ The parameter that goes with the command }
	   @endrow
	   @startrow
	   @cell{ BoolM Return }
	   @cell{ O }
	   @cell{ True if the call made it to faproc }
	   @endrow
	   @endtable
         
	   @par Description
        
       This statement calls faproc with invoke and the given command and a parameter for the command per site.  
	   
	   @starttable
	   @startrow
	   @header{ Argument }
	   @header{ Description }
	   @endrow
	   @startrow
	   @cell{ Command }
	   @cell{ The command sent with Invoke to faproc. }
	   @endrow
	    @startrow
	   @cell{ Param }
	   @cell{ The parameter for the command sent with Invoke to faproc. }
	   @endrow
	   @startrow
	   @cell{ Return }
	   @cell{ The result of calling Invoke. True if the call made it to faproc.  }
	   @endrow
	   @endtable
	   @par Context
	   Not context dependent.
	   @par Restrictions
	   No restrictions apply.
	   @par Errors
	   No errors apply.
	   @par Examples
	   @code
FAPROC.Invoke(Command, perSiteParam);
	   @endcode
        */

	static BoolM Invoke(const StringM &Command);

	/** See @ref Invoke() */

	static BoolS Invoke(const StringS &Command, const StringS &Param);

	/** Multisite version of @ref Invoke() */

	static BoolM Invoke(const StringM &Command, const StringM &Param); 

        /**
	   @par Synopsis
       
	   - Result = FAPROC.Set (Token, Value);
       
	   @starttable
	   @startrow
	   @header{ Argument }
	   @header{ In/Out }
	   @header{ Acceptable Values }
	   @endrow
	   @startrow
	   @cell{ StringS or StringM Token }
	   @cell{ I }
	   @cell{ The token to set in faproc. }
	   @endrow
	   @startrow
	   @cell{ StringS or StringM or IntS or IntM Value}
	   @cell{ I }
	   @cell{ The value to set the token to in faproc. }
	   @endrow
	   @startrow
	   @cell{ BoolS or BoolM Return }
	   @cell{ O }
	   @cell{ True if the call made it to faproc }
	   @endrow
	   @endtable
         
	   @par Description
        
	   This statement calls faproc with set and the given token and value to set.
	   
	   @starttable
	   @startrow
	   @header{ Argument }
	   @header{ Description }
	   @endrow
	   @startrow
	   @cell{ Token }
	   @cell{ The token for faproc to set. }
	   @endrow
	    @startrow
	   @cell{ Value }
	   @cell{ The value for faproc to set the token to. }
	   @endrow
	   @startrow
	   @cell{ Return }
	   @cell{ The result of calling Set. True if the call made it to faproc.  }
	   @endrow
	   @endtable
	   @par Context
	   Not context dependent.
	   @par Restrictions
	   No restrictions apply.
	   @par Errors
	   No errors apply.
	   @par Examples
	   @code
result = FAPROC.Set("myVar", 1234);
	   @endcode
        */

	static BoolS Set(const StringS &Token, const IntS &Value);

        /**
	   @par Synopsis
       
	   - Result = FAPROC.Set (Token, Value);
       
	   @starttable
	   @startrow
	   @header{ Argument }
	   @header{ In/Out }
	   @header{ Acceptable Values }
	   @endrow
	   @startrow
	   @cell{ StringM Token }
	   @cell{ I }
	   @cell{ The token to set in faproc. }
	   @endrow
	   @startrow
	   @cell{ StringM or IntM Value}
	   @cell{ I }
	   @cell{ The value to set the token to in faproc. }
	   @endrow
	    @startrow
	   @cell{ BoolM Return }
	   @cell{ O }
	   @cell{ True if the call made it to faproc }
	   @endrow
	   @endtable
         
	   @par Description
        
	   This statement calls faproc with set and the given token and value to set per site.
	   
	   @starttable
	   @startrow
	   @header{ Argument }
	   @header{ Description }
	   @endrow
	   @startrow
	   @cell{ Token }
	   @cell{ The token for faproc to set per site. }
	   @endrow
	    @startrow
	   @cell{ Value }
	   @cell{ The value for faproc to set the token to per site. }
	   @endrow
	   @startrow
	   @cell{ Return }
	   @cell{ The result of calling Set per site. True if the call made it to faproc.  }
	   @endrow
	   @endtable
	   @par Context
	   Not context dependent.
	   @par Restrictions
	   No restrictions apply.
	   @par Errors
	   No errors apply.
	   @par Examples
	   @code
result = FAPROC.Set("myVar", myValM);
	   @endcode
        */

	static BoolM Set(const StringM &Token, const IntM &Value);

	/**  See @ref Set() */

	static BoolS Set(const StringS &Token, const StringS &Value);

	/** Multisite version of Set(). */

	static BoolM Set(const StringM &Token, const StringM &Value);

	/**
	   @par Synopsis
       
	   - Result = FAPROC.Get (Token, Value);
       
	   @starttable
	   @startrow
	   @header{ Argument }
	   @header{ In/Out }
	   @header{ Acceptable Values }
	   @endrow
	   @startrow
	   @cell{ StringS or StringM Token }
	   @cell{ I }
	   @cell{ The token to set in faproc. }
	   @endrow
	   @startrow
	   @cell{ StringS or StringM or IntS or IntM Value}
	   @cell{ O }
	   @cell{ The value of the token in faproc. }
	   @endrow
	    @startrow
	   @cell{ BoolS or BoolM Return }
	   @cell{ O }
	   @cell{ True if the call made it to faproc }
	   @endrow
	   @endtable
         
	   @par Description
        
	   This statement calls faproc with get and returns the value of the given token.
	   
	   @starttable
	   @startrow
	   @header{ Argument }
	   @header{ Description }
	   @endrow
	   @startrow
	   @cell{ Token }
	   @cell{ The token for faproc to get. }
	   @endrow
	    @startrow
	   @cell{ Value }
	   @cell{ The value of the token from faproc. }
	   @endrow
	   @startrow
	   @cell{ Return }
	   @cell{ The result of calling Invoke. True if the call made it to faproc.  }
	   @endrow
	   @endtable
	   @par Context
	   Not context dependent.
	   @par Restrictions
	   No restrictions apply.
	   @par Errors
	   No errors apply.
	   @par Examples
	   @code
result = FAPROC.Get("myVal", value);

FAPROC.Invoke("Current Equipment:GPIB:Query", "*IDN?"); // Current Equipment is a CURI built-in
FAPROC.Get("Current Equipment:GPIB:Query", result);
	   @endcode
        */

	static BoolS Get(const StringS &Token, StringSRef Value);

        /**
	   @par Synopsis
       
	   - Result = FAPROC.Get (Token, Value);
       
	   @starttable
	   @startrow
	   @header{ Argument }
	   @header{ In/Out }
	   @header{ Acceptable Values }
	   @endrow
	   @startrow
	   @cell{ StringM Token }
	   @cell{ I }
	   @cell{ The token to set in faproc. }
	   @endrow
	   @startrow
	   @cell{ StringM or IntM Value}
	   @cell{ O }
	   @cell{ The value of the token in faproc. }
	   @endrow
	    @startrow
	   @cell{ BoolM Return }
	   @cell{ O }
	   @cell{ True if the call made it to faproc }
	   @endrow
	   @endtable
         
	   @par Description
        
	   This statement calls faproc with get and returns the value of the given token per site.
	   
	   @starttable
	   @startrow
	   @header{ Argument }
	   @header{ Description }
	   @endrow
	   @startrow
	   @cell{ Token }
	   @cell{ The token for faproc to get per site. }
	   @endrow
	    @startrow
	   @cell{ Value }
	   @cell{ The value of the token from faproc per site. }
	   @endrow
	   @startrow
	   @cell{ Return }
	   @cell{ The result of calling Get per site. True if the call made it to faproc.  }
	   @endrow
	   @endtable
	   @par Context
	   Not context dependent.
	   @par Restrictions
	   No restrictions apply.
	   @par Errors
	   No errors apply.
	   @par Examples
	   @code
FAPROC.Get("myVal", value);
	   @endcode
	*/

	static BoolM Get(const StringM &Token, StringMRef Value);

	/** See @ref Get() */

	static BoolS Get(const StringS &Token, IntSRef Value);

	/** Multisite version of Get(const StringS &Token, IntSRef Value) */

	static BoolM Get(const StringM &Token, IntMRef Value);
	/** @} */

        /**
	   @par Synopsis
       
	   - Result = FAPROC.SendCommand(Command, SVal, IVal, BVal);
       
	   @starttable
	   @startrow
	   @header{ Argument }
	   @header{ In/Out }
	   @header{ Acceptable Values }
	   @endrow
	   @startrow
	   @cell{ StringS Command }
	   @cell{ I }
	   @cell{ The command string to send to faproc. }
	   @endrow
	   @startrow
	   @cell{ StringS SVal}
	   @cell{ I }
	   @cell{ The string value to send to faproc. }
	   @endrow
	   @startrow
	   @cell{ IntS IVal}
	   @cell{ I }
	   @cell{ The integer value to send to faproc. }
	   @endrow
	   @startrow
	   @cell{ BoolS BVal}
	   @cell{ I }
	   @cell{ The boolean value to send to faproc. }
	   @endrow
	   @startrow
	   @cell{ BoolS Return }
	   @cell{ O }
	   @cell{ True if the call made it to faproc }
	   @endrow
	   @endtable
         
	   @par Description
        
	   This statement passes the command and the arguments to the 
       onCommand entry point of the faModule. The user defines the 
       meaning of the command string and the arguments in the faModule;
       this API serves as a way to send the command from within the user 
       test program.
	   
	   @starttable
	   @startrow
	   @header{ Argument }
	   @header{ Description }
	   @endrow
	   @startrow
	   @cell{ StringS Command }
	   @cell{ The command string to send to faproc. }
	   @endrow
	   @startrow
	   @cell{ StringS SVal}
	   @cell{ The string value to send to faproc. }
	   @startrow
	   @cell{ IntS IVal}
	   @cell{ The integer value to send to faproc. }
	   @endrow
	   @startrow
	   @cell{ BoolS BVal}
	   @cell{ The boolean value to send to faproc. }
	   @endrow
	   @startrow
	   @cell{ Return }
	   @cell{ The result of calling Set. True if the call made it to faproc.  }
	   @endrow
	   @endtable
	   @par Context
	   Not context dependent.
	   @par Restrictions
	   No restrictions apply.
	   @par Errors
	   No errors apply.
	   @par Examples
	   @code
result = FAPROC.SendCommand("MyCmd", "myVar", 1234, false);
	   @endcode
        */

	static BoolS SendCommand(const StringS &Command, const StringS &SVal, const IntS &IVal, const BoolS BVal);
    };

    extern UTL_FAPROC FAPROC; /**< Instantiated class for @ref FAPROCAPIs "FAPROC.*" built-in prober/handler functions */
}

