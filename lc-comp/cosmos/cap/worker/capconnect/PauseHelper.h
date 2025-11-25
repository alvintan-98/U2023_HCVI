/*************************************************************************\    
* (c) Copyright 2023-2023 Cohu Inc, unpublished work.                     *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Cohu.  All use, disclosure, and/or           *
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Cohu.  All Rights Reserved.                                        *
\*************************************************************************/    

#pragma once

/*! @file
 *  
 * Cosmos::PauseHelper.
 *   Provides a pause handle intended to be used with Unison system debug of
 *     Multiple Instance Unison to allow any/all instances 
 *      to pause and to be continued 
 *
*/
//-----------------------------------------------------------------------------
#include <string>

namespace LTXC
{
	namespace Cosmos {
        namespace CapConnect {

            class PauseHelper {
                std::string _name;
                int         _state;
                
            public:
                PauseHelper(const std::string &name, bool activate=true);
                ~PauseHelper();

                const std::string &name() const { return _name; }
                int            getState() const { return _state; }
                void           setState(int st) { _state = st; }

                bool waitForContinue(double tout); // Waits for timeout(false) or continuation(true), tout in seconds. -time = no timeout.

                void reactivate(); // activated upon creation.
                void  terminate(); // terminated upon destruction.

                PauseHelper(const PauseHelper&) = delete; // No copies
                PauseHelper &operator=(const PauseHelper&) = delete; // No assignment
            };
        }
	}
}

//-----------------------------------------------------------------------------
