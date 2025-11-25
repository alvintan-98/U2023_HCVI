#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "UnisonDriver.h"
#include "UTLRFSupport.h"

namespace mmWave_HMM 
{
    class HMM_GDT_Instrument : public UTL_RF_GDT_Instrument 
    {
        public:
            HMM_GDT_Instrument( int hw_type )  : UTL_RF_GDT_Instrument( hw_type )
            { 
            }

            ~HMM_GDT_Instrument()
            {
            }

            virtual void InitializeSpecific( void );
            void ApplyProperties(const PinM& Pin);

            //get generator settings
            virtual void GetGeneratorSettings( const RF_GENERATOR genNum, double &frequency, double &level );

            void GetHmmIFFilter( const RF_PORT chan, FloatS  &ifFilter, UnsignedS &filterType );
            double GetHmmIFDSA   ( const RF_PORT chan );
            bool GetHmmInUse   ( const RF_PORT portNum );
    };
}
