//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_port_module.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-06-22 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RF32_PORT_MODULE_H
#define RF32_PORT_MODULE_H

#include "../diag/RFDiag.h"
#include "rf32_module.h"

namespace UTL
{

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CONSTANTS
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // # of discriminators
  const unsigned short RF32_DISCRIMINATORS = 3;

  // # of filters
  const unsigned short RF32_FILTERSS = 5;

  // default PA code (max gain)
  const unsigned short RF32_PA_CODE_MAX_GAIN_V02 = 0xFF;
	const unsigned short RF32_PA_CODE_MAX_GAIN_V30 = 0xDB;


  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // class RF32_PORT_MODULE
  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class RF32_PORT_MODULE : public RF32_MODULE
  {
    public:
  
      // constructor
      RF32_PORT_MODULE(LTXC::Xseries::RF_BrickModule&, RF_BRICK brick, RF_MODULE module);
    
      RF32_MODULE_TYPE GetType() { return RF32_MODULE_PORT; }

      // ---------- MODULE SETUP ----------------------------------------------------------------------------------------------------------------------------------------------------------------------
  
      // set source input path
      void SetSrcIn(const RF_PORT_SRC_MODE mode, const double dsa, const RF_PORT_SRC_GAIN gain, const unsigned short pa_code = 0x00);
  
      // set source output path
      void SetSrcOut(const RF_PORT port, const double dsa);
  
      // set receive input section
      void SetRcvIn(const RF_PORT port, const RF_PORT_RCV_MODE mode, const double dsa_in, const RF_PORT_GAIN gain);
  
      // set receive RF section
      void SetRcvRF(const RF_PORT_GAIN gain1, const RF_PORT_DISCRIMINATOR discriminator, const RF_PORT_GAIN gain2);
  
      // set receive LO section
      void SetRcvLO(const bool lo_terminated, const bool lo_low_frequency);
  
      // set receive IF section
      void SetRcvIF(const RF_PORT_DIPLEXER diplexer, const double dsa, const RF_PORT_FILTER filter);
  
      // programs the IF DSA in dB
      void SetRcvDSAIF(const double dsa);
  
      // ---------- HARDWARE SETUP --------------------------------------------------------------------------------------------------------------------------------------------------------------------
  
      // reset module
      void reset(LTXC::Core::HWContext&, bool full = true);
  
      // reset port or all ports
      void ResetPort(const RF_PORT port = RF_PORT_ALL, const bool reset_common = true);
  
      // program source input DSA
      void SetSrcDSA(const double dsa, const RF_PORT_SRC_MODE mode = RF_PORT_SRC_MODE_ISOLATED);
  
      // set source input mode
      void SetSrcMode(const RF_PORT_SRC_MODE mode);
  
      // select source input gain path
      void SetSrcGain(const RF_PORT_SRC_GAIN gain);
  
      // set source PA code
      void SetSrcPA(const unsigned short code);

      // select source input noise on or off
      void SetSrcNoise(const bool noise);
  
      // set source output port
      void SetSrcPort(const RF_PORT port);
  
      // select receive input port
      void SetRcvPort(const RF_PORT port);
  
      // select receive gain 1 path
      void SetRcvRFGain1(const RF_PORT_GAIN gain);
  
      // select receive discriminator
      void SetRcvRFDiscriminator(const RF_PORT_DISCRIMINATOR discriminator);
  
      // select receive gain 2 path
      void SetRcvRFGain2(const RF_PORT_GAIN gain);
  
      // enable/disable LO input
      void SetRcvLOTerminated(const bool terminated);
  
      // select LO gain path
      void SetRcvLOLowFrequency(const bool low_frequency);
  
      // select receive diplexer
      void SetRcvDiplexer(const RF_PORT_DIPLEXER diplexer);
  
      // select receive filter
      void SetRcvFilter(const RF_PORT_FILTER filter);
  
      // programs the port DSA in dB
      void SetPortDSA(const double dsa, const RF_PORT port = RF_PORT_ALL);
  
      // select receive input mode
      void SetPortMode(const RF_PORT_RCV_MODE mode, const RF_PORT port = RF_PORT_ALL);
  
      // set port vector mode
      void SetPortVector(const RF_PORT_RCV_MODE mode, const RF_PORT port = RF_PORT_ALL);
  
      // select receive input gain path
      void SetPortGain(const RF_PORT_GAIN gain, const RF_PORT port = RF_PORT_ALL);
    
      // set digital potentiometer
      void SetDigitalPotentiometer(const unsigned potentiometer, const unsigned short channel, const unsigned char value);
  

      // ---------- DCV SUPPORT -----------------------------------------------------------------------------------------------------------------------------------------------------------------------
  
      // read detector 
      double ReadMonitor(const RF_PORT_MONITOR monitor, const FloatS& detector_wait = 50e-3);
  
      // flip swicth
      void FlipSwitch(const RF_PORT_SWITCH switch_);
  
      // dump
      void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs="");
  
      // ---------- GDT SUPPORT -----------------------------------------------------------------------------------------------------------------------------------------------------------------------
  

	  RF_PORT			GetSrcPort( void )			{	return SrcPort;    }
	  RF_PORT_SRC_MODE	GetSrcMode( void )			{	return SrcMode;    }
	  RF_PORT_SRC_GAIN	GetSrcGain( void )			{	return SrcGain;    }
	  bool				GetSrcNoise( void )			{	return SrcNoiseOn; }

	  RF_PORT			GetMsrPort( void )			{	return RcvPort; 			}
	  RF_PORT_RCV_MODE	GetMsrMode( int modNum )	{	return PortVector[ modNum ];}
	  RF_PORT_GAIN		GetMsrGain( int modNum )	{	return PortGain[ modNum ]; 	}
	  RF_PORT_GAIN		GetMsrGain1( void )			{	return RcvGain1; 			}
	  RF_PORT_GAIN		GetMsrGain2( void )			{	return RcvGain2; 			}

	  RF_PORT_DISCRIMINATOR	GetMsrDiscriminator( void )	{ return RcvDiscriminator; 	}
	  RF_PORT_DIPLEXER		GetMsrDiplexer     ( void ) { return RcvDiplexer;		}
	  RF_PORT_FILTER		GetMsrIFFilter     ( void ) { return RcvFilter;			}

	  bool				GetLOLowFrequency( void )	{ return RcvLOLowFrequency; }

    private:
  
      // local cache
      RF_PORT_SRC_MODE        SrcMode;
      RF_PORT_SRC_GAIN        SrcGain;
      bool                    SrcNoiseOn;
      RF_PORT                 SrcPort;
      RF_PORT                 RcvPort;
      RF_PORT_GAIN            RcvGain1;
      RF_PORT_DISCRIMINATOR   RcvDiscriminator;
      RF_PORT_GAIN            RcvGain2;
      bool                    RcvLOTerminated;
      bool                    RcvLOLowFrequency;
      RF_PORT_DIPLEXER        RcvDiplexer;
      RF_PORT_FILTER          RcvFilter;
      bool                    PortSource[4];
      RF_PORT_RCV_MODE        PortVector[4];
      RF_PORT_GAIN            PortGain[4];
      unsigned short          Switches[8];
			unsigned short          DigiPot[2][2];
  };
}

#endif
