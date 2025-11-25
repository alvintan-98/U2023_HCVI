#pragma once
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/// @cond INTERNAL
#include <stdlib.h>
#include <string>
#include <errno.h>
#include <sys/stat.h>
#include <utime.h>
#include "dev/ini.h"


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
//
#include <dev/PinSupport.h>
#include <dev/UTLRFCommon.h>

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE UTL
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
namespace UTL
{

	//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// CLASS UTL_RF_CONNECTION_MAP
	//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	//
	class UTL_RF_CONNECTION_MAP
	{
		public :
			typedef enum {
				// RF Model for RF-Brick connections available for Digitizers.
				//  Not all ports may be available for a given brick. 
				//  Order has precidence and importance in most drivers.

                RF32MSB1_J7,
                RF32MSB2_J7,
                RF32MSB1_J12,
                RF32MSB2_J12,
                RF32MSB2_J9,
                RF32MSB1_J9,
                RF32MSB2_J8,
                RF32MSB1_J8,
                
                RF32MSB2_J1,
                RF32MSB1_J1,
                RF32MSB2_J13,
                RF32MSB1_J13,
                RF32MSB1_J2,
                RF32MSB2_J2,
                RF32MSB1_J14,
                RF32MSB2_J14,

                NUM_RFBRICK_CONNECTIONS
                
			}   RFBRICK_CONNECTION;

			static UTL_RF_CONNECTION_MAP &get();

			bool	RFConnectionMapExists();    // checks to see id a valid RF configuration.
			void	UpdateHSBResources();		//	go through table and resolve the resources

			//	return a S/AWG resource with system or user coax for a generator's I or Q
			int GetAWGConnectionResource        ( RF_GENERATOR num, bool Qinput, bool &user_coax, int muxInput );
			int GetAWGLoopbackConnectionResource( RF_GENERATOR num, bool Qinput = false );

            //	return a DIG resource with system or user coax for a brick's connection
			int GetDIGConnectionResource    ( RFBRICK_CONNECTION num, bool &user_coax );

			int GetRF32DIGConnectionResource ( int  digNum, bool &user_coax );
			int GetRAVENDIGConnectionResource( int  digNum, bool &user_coax ); // raven only
			
			int GetRDDIGConnectionResource( int  digNum, bool &user_coax );
			int GetREDDRAGONDIGConnectionResource(int digNum, bool &user_coax);

            // Return the MSB number for a given DIG connection or 0 if invalid.
			int GetDIGMSBNum( int  digNum );

			//----------------------------------------------------------------
            // Obsolete interface only here for TPRA support of initial U1909 build drivers.
            //  These interface must do as good of a job as there prior versions.
			bool IsAwgHSBSlotInMap( int slot );
			bool IsDigHSBSlotInMap( int slot );
			bool ReadRFConnectionMap();
			void UpdateHSBInstances();		//	go through table and resolve the resources
			int GetAWGConnectionResource(RF_GENERATOR, bool Qinput, bool &user_coax);
			int GetAWGConnectionInstance(RF_GENERATOR, bool Qinput, bool &user_coax);
			int GetRF32DIGConnectionInstance(int digNum, bool &user_coax);
			int GetRAVENDIGConnectionInstance(int digNum, bool &user_coax);
			//----------------------------------------------------------------

		protected : // FIXME Make private in U2109 first build also remove virtual.
			// SPR 175256 private constructor / destructor to stop memory leak.
			UTL_RF_CONNECTION_MAP();
			virtual ~UTL_RF_CONNECTION_MAP(); // Virtual for TPRA support of U1909-UD20190901 to U1909-UD20200430 inline methods.
	};

	//	rf connection map to HSBs
	//
	extern	UTL_RF_CONNECTION_MAP	*rfConnMap;

}
/// @endcond

