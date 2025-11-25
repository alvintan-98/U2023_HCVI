//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_port_module.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once
#include "raven_module.h"

namespace RAVEN
{
	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// CONSTANTS
	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// # of filters
	const unsigned short RAVEN_FILTERS = 2;

	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// class RAVEN_PORT_MODULE
	//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class RAVEN_PORT_MODULE : public RAVEN_MODULE
	{
		public:

			// constructor
            RAVEN_PORT_MODULE(LTXC::Xseries::RF_BrickModule&, UTL::RF_BRICK brick, UTL::RF_MODULE module);

            RAVEN_MODULE_TYPE GetType() { return RAVEN_MODULE_PORT; }

			// ---------- MODULE SETUP ----------------------------------------------------------------------------------------------------------------------------------------------------------------------

			// set source input path
			void SetSrcIn(const UTL::RF_PORT_SRC_MODE mode, const double srcDSA);

			// set source output path
			void SetSrcOut(UTL::RF_PORT port, const double dsaOut);

			// set receive input section
			void SetRcvIn(const UTL::RF_PORT_RCV_MODE mode, UTL::RF_PORT port, const double dutDSA, const double vectorDSA, UTL::RF_PORT_GAIN portGain = UTL::RF_PORT_GAIN_ON);

			// set receive IF section
			void SetRcvIF(const double dsa, const UTL::RF_PORT_FILTER filter);
			
			//control receive rf section (SW38, Rcv Gain Block)
			void SetRcvRF(UTL::RF_PORT_GAIN gain);

			// programs the IF DSA in dB
			void SetRcvDSAIF(const double dsa);


			// ---------- HARDWARE SETUP --------------------------------------------------------------------------------------------------------------------------------------------------------------------

			// reset module
            void reset(LTXC::Core::HWContext&, bool full = true);

			// reset port or all ports
			void ResetPort(UTL::RF_PORT port = UTL::RF_PORT_ALL);

			// set source input mode
			void SetSrcMode(const UTL::RF_PORT_SRC_MODE mode);

            // set source noise on/off
            void SetSrcNoise(const bool noise);
      
			// select receive filter
			void SetRcvFilter(const UTL::RF_PORT_FILTER filter);

			// select receive input mode
			void SetPortMode(const UTL::RF_PORT_RCV_MODE mode, UTL::RF_PORT port, const double dutDSA = 0.0, UTL::RF_PORT_GAIN scalarGain = UTL::RF_PORT_GAIN_ON);
			
			//select gain of scalar gain block
			void SetPortGain (UTL::RF_PORT port, UTL::RF_PORT_GAIN gain);
			
			//select gain of receive gain block (on the way to the mixer, sw26->sw28
			void SetRcvRFGain (UTL::RF_PORT_GAIN gain);

			// set port vector mode
			void SetPortVector(const UTL::RF_PORT_RCV_MODE mode, UTL::RF_PORT port, const double dsa = 0);
			
			//
			void SetPortInputDSA (const double dsa);
			
			void SetPortVectorDSA(UTL::RF_PORT port, const double dsa);
			
			void SetPortOutputDSA(UTL::RF_PORT port, const double dsa);

			// ---------- DCV SUPPORT -----------------------------------------------------------------------------------------------------------------------------------------------------------------------

			// read detector
			double ReadMonitor(const UTL::RF_PORT_MONITOR monitor);

			// flip swicth
			void FlipSwitch(const UTL::RF_PORT_SWITCH switch_);

			// dump
            void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs="");

			// ---------- GDT SUPPORT -----------------------------------------------------------------------------------------------------------------------------------------------------------------------
			UTL::RF_PORT_SRC_MODE GetSrcMode() {return SrcMode; }
			UTL::RF_PORT_RCV_MODE GetMsrMode() {return RcvMode; }
			UTL::RF_PORT_FILTER GetMsrIFFilter() {return RcvFilter; }

		private:

			// local cache
			UTL::RF_PORT_SRC_MODE SrcMode;
			bool SrcNoiseOn;
			UTL::RF_PORT_RCV_MODE RcvMode;
			UTL::RF_PORT_FILTER RcvFilter;
			unsigned short Switches[8];
	};
}
