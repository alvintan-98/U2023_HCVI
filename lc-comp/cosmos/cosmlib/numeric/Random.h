/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

#include "sys/types.h"

/*!
 * @file
 * @brief Thread safe wrappers around RNG functions
 * @ingroup CosmLib 
 *  
 * @{
*/

// Purpose: Provide thread safe wrappers around rand/drand48/random/etc

namespace LTXC
{
	namespace Cosmos {

        /** See man drand48 */
        int drand48_r(double *result);
        /** See man lrand48 */
        int lrand48_r(long int *result);
        /** See man mrand48 */
        int mrand48_r(long int *result);

        /** See man rand */
        int rand_r();
        /** See man random */
        int random_r(int32_t * result);
    }
}
/** @} end CosmLib */
