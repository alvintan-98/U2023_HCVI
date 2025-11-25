/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit test tests all the functionality of the RedDragon support functions.
// Each TEST() should leave the instrument in its default state to avoid interaction between tests.

#include <iomanip>
#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"
#include "support_lib/rf/rfUnitTestDebug.h"

#define REDDRAGON_SUPPORT_TEST 1
using namespace REDDRAGON;

// ---------------------------------------------------------------------------

#ifdef REDDRAGON_SUPPORT_TEST
TEST(RedDragonSupportTest)
{
    PrintTestName();

    subTestHeader("Checking GetRcvPortDiscriminator()");
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(DBL_MAX,1));

    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(6e9 + 1,1));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(6e9 + 0,1));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_3_2GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(6e9 - 1,1));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_3_2GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(4e9 + 1,1));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_3_2GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(4e9 + 0,1));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_1_6GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(4e9 - 1,1));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_1_6GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(2e9 + 1,1));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_1_6GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(2e9 + 0,1));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_BYPASS == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(2e9 - 1,1));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_BYPASS == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0,1));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_BYPASS == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(-DBL_MAX,1));

    //Harmonic 2
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(DBL_MAX,2));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(2.7e9  ,2));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_3_2GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(2.7e9-1,2));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_3_2GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(1.6e9,2));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_1_6GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(1.6e9-1,2));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_1_6GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.6e9 ,2));

    //Harmonic 3
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(DBL_MAX,3));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(1.8e9  ,3));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_3_2GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(1.8e9-1,3));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_3_2GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(1.2e9,3));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_1_6GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(1.2e9-1,3));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_1_6GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.6e9 ,3));

    //Harmonic 4
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(DBL_MAX,4));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(1.4e9  ,4));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_3_2GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(1.4e9-1  ,4));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_3_2GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.9e9  ,4));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_1_6GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.9e9-1,4));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_1_6GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.6e9  ,4));

    //Harmonic 5
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(DBL_MAX,5));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(1.1e9  ,5));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_3_2GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(1.1e9-1,5));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_3_2GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.7e9,5));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_1_6GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.7e9-1,5));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_1_6GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.6e9 ,5));

    //Harmonic 6
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(DBL_MAX,6));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.9e9  ,6));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_3_2GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.9e9-1,6));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_3_2GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.6e9,6));

    //Harmonic 7
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(DBL_MAX,7));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.8e9  ,7));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_3_2GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.8e9-1,7));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_3_2GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.6e9,7));

    //Harmonic 8
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(DBL_MAX,8));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.7e9  ,8));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_3_2GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.7e9-1,8));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_3_2GHZ == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.6e9,8));

    //Harmonic 9
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(DBL_MAX,9));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.6e9  ,9));

     //Harmonic 10
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(DBL_MAX,10));
    VERBOSE_CHECK(RF_PORT_DISCRIMINATOR_5GHZ   == REDDRAGON_SUPPORT::GetRcvPortDiscriminator(0.6e9  ,10));

}
#endif // REDDRAGON_SUPPORT_TEST

// ---------------------------------------------------------------------------
