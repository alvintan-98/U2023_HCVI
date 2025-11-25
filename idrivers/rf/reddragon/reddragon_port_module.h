#pragma once
/*************************************************************************\
* (c) Copyright 2019-2023 Cohu Inc.                                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reddragon_port_module.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "reddragon_module.h"
#include "rf/diag/RFDiag.h" // For RF_PORT_SWITCH

namespace REDDRAGON
{
	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// class REDDRAGON_PORT_MODULE
	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class REDDRAGON_PORT_MODULE : public REDDRAGON_MODULE
	{
    public:
        REDDRAGON_PORT_MODULE(LTXC::Xseries::RF_BrickModule&, UTL::RF_MODULE);

        // Reset module
        void reset(LTXC::Core::HWContext&, bool full=true);

        // ----------------------------------------------------------------------------------------------------------------------------------
        // ---------- MODULE SETUP ----------------------------------------------------------------------------------------------------------
        // Calls used by main driver(reddragon_write), optimized for throughput.
        void resetPort(LTXC::Core::HWContext&, UTL::RF_PORT port = UTL::RF_PORT_ALL);

        void setPortForSource(LTXC::Core::HWContext&, UTL::RF_PORT, UTL::RF_PORT_SRC_MODE, double srcInDSA, 
                              UTL::RF_PORT_SRC_GAIN, double dutDSA, unsigned srcPA, bool avoidOvershoot = true);

        void setPortForNoise(LTXC::Core::HWContext&, UTL::RF_PORT, double dutDSA, bool noiseOn, UTL::RF_PORT_RCV_MODE);

        void setPortForMeas(LTXC::Core::HWContext&, UTL::RF_PORT, UTL::RF_PORT_RCV_MODE, double dutDSA, UTL::RF_PORT_GAIN scalarGain, double vecDSA, 
                            UTL::RF_PORT_GAIN rfGain, UTL::RF_PORT_DISCRIMINATOR, UTL::RF_PORT_DIPLEXER, double ifDSA, UTL::RF_PORT_FILTER);
        void setPortMaxAttenBypass(LTXC::Core::HWContext&, UTL::RF_PORT, UTL::RF_PORT_GAIN);

        // ----------------------------------------------------------------------------------------------------------------------------------
        // Calls used by vector / sweptS driver (reddragon_support).
        void setPortVectorSwitch(LTXC::Core::HWContext&, UTL::RF_PORT, bool incident);	
        void isolateSrcIn(LTXC::Core::HWContext&);
        void setPortVectorTerm(LTXC::Core::HWContext&, UTL::RF_PORT, double vecDSA);
        void setPortGain(LTXC::Core::HWContext&, UTL::RF_PORT, UTL::RF_PORT_GAIN);
			
        // ----------------------------------------------------------------------------------------------------------------------------------
        // ---------- DCV SUPPORT -----------------------------------------------------------------------------------------------------------
        void setSrcIn(LTXC::Core::HWContext&, UTL::RF_PORT_SRC_MODE, double dsa, UTL::RF_PORT_SRC_GAIN);
        void setSrcOut(LTXC::Core::HWContext&, UTL::RF_PORT, double dsaOut); 
        void setSrcPA(LTXC::Core::HWContext&, unsigned code);
        unsigned getSrcPA(void);
      
        void setRcvIn(LTXC::Core::HWContext&, UTL::RF_PORT_RCV_MODE, UTL::RF_PORT, double dutDSA, double vecDSA, UTL::RF_PORT_GAIN);
        void setRcvRF(LTXC::Core::HWContext&, UTL::RF_PORT_GAIN, UTL::RF_PORT_DISCRIMINATOR);
        void setRcvIF(LTXC::Core::HWContext&, UTL::RF_PORT_DIPLEXER, double ifDSA, UTL::RF_PORT_FILTER);
        void terminateLO(LTXC::Core::HWContext&, bool);

        // Program individual dsa's of port module, used by DCV interface
        void setPortInputDSA (LTXC::Core::HWContext&, UTL::RF_PORT_SRC_MODE, double dsa);
        void setPortVectorDSA(LTXC::Core::HWContext&, UTL::RF_PORT, double dsa);
        void setPortOutputDSA(LTXC::Core::HWContext&, UTL::RF_PORT, double dsa);
        
        // flip swicth
        void flipSwitch(LTXC::Core::HWContext&, UTL::RF_PORT_SWITCH);

        // dump
        virtual void Dump();
        void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs="");

		// ---------- GDT SUPPORT -----------------------------------------------------------------------------------------------------------
        UTL::RF_PORT           GetMsrPort( void )  const    {   return gdtRcvPort;             }
        UTL::RF_PORT_RCV_MODE  GetMsrMode( int modNum ) const   {   return gdtPortVector[ modNum ];}
        UTL::RF_PORT_GAIN      GetMsrGain( int modNum )  const   {   return gdtPortGain[ modNum ];  }

        UTL::RF_PORT_DISCRIMINATOR GetMsrDiscriminator( void ) const { return gdtRcvDiscriminator;  }
        UTL::RF_PORT_DIPLEXER      GetMsrDiplexer     ( void ) const { return gdtRcvDiplexer;       }
        UTL::RF_PORT_FILTER        GetMsrIFFilter     ( void ) const { return gdtRcvFilter;         }

    private:
        // ---------- HARDWARE SETUP --------------------------------------------------------------------------------------------------------
        void setSrcIn(LTXC::Core::Register&, UTL::RF_PORT_SRC_MODE, double dsa, UTL::RF_PORT_SRC_GAIN);
        void enableNoise(LTXC::Core::Register&, bool noiseOn);
        int setSrcPA(LTXC::Core::Register&, unsigned srcPaPwr); //returns required PA delay

        void connSrcPort(LTXC::Core::Register&, UTL::RF_PORT);
        void setPortMode(LTXC::Core::Register&, UTL::RF_PORT, UTL::RF_PORT_RCV_MODE, double dutDSA, double vecDSA);
        void setPortMsrGain(LTXC::Core::Register&, UTL::RF_PORT, UTL::RF_PORT_GAIN);
        void setDutDsa(LTXC::Core::Register&, UTL::RF_PORT, double dutDSA);
        void setVecDsa(LTXC::Core::Register&, UTL::RF_PORT, double vecDSA);
        void connMsrPort(LTXC::Core::Register&, UTL::RF_PORT);

        void setMsrRf(LTXC::Core::Register&, UTL::RF_PORT_GAIN, UTL::RF_PORT_DISCRIMINATOR);
        void setMsrIf(LTXC::Core::Register&, UTL::RF_PORT_DIPLEXER, UTL::RF_PORT_FILTER);
        void setMsrIfDsa(LTXC::Core::Register&, double ifDSA);
        void terminateLO(LTXC::Core::Register&, bool);

        UTL::RF_PORT gdtRcvPort;
        UTL::RF_PORT_DISCRIMINATOR gdtRcvDiscriminator;
        UTL::RF_PORT_DIPLEXER gdtRcvDiplexer;
        UTL::RF_PORT_FILTER gdtRcvFilter;
        UTL::RF_PORT_RCV_MODE gdtPortVector[4];
        UTL::RF_PORT_GAIN gdtPortGain[4];
        UTL::RF_PORT_RCV_MODE RcvMode;

        // Setup PA code default and its cache
        const unsigned SrcPaDefault = 192;
        unsigned srcPaPwrCache = SrcPaDefault;

        // Cache source connection channel so we can isolate the Measure when necessary
        UTL::RF_PORT srcPortCache;
	};
}
