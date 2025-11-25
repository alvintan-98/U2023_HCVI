//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_mux_module.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once
#include "raven_module.h"

namespace RAVEN
{
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// class RAVEN_MUX_MODULE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class RAVEN_MUX_MODULE : public RAVEN_MODULE
	{
		public:

			// constructor
            RAVEN_MUX_MODULE(LTXC::Xseries::RF_BrickModule&, UTL::RF_BRICK brick, UTL::RF_MODULE module);

            RAVEN_MODULE_TYPE GetType() { return RAVEN_MODULE_SRCMUX; }

			// ---------- MODULE SETUP ------------------------------------------------------------------------------------------------------------------------------------------------------------------------

			// initialize the entire module
            void reset(LTXC::Core::HWContext&, bool full = true);

			// setups both the input and output paths
			void Set(const UTL::RF_MUX_MODE mode, const bool ports[], double inputDsa = 0);
			
			void Set(const UTL::RF_MUX_MODE mode, const UTL::RF_PORT port, double inputDsa = 0);

			// ---------- HARDWARE SETUP ----------------------------------------------------------------------------------------------------------------------------------------------------------------------

			// setups the input path
			void SetInput(const UTL::RF_MUX_MODE mode, double inputDSA = 0);

            // turns noise source on/off
            void SetSrcNoise(const bool noise);
      
            void SetOutput (const UTL::BoolS1D& ports);

			// setups the output path from 1 to all 4 ports
			void SetOutput(const bool ports[]);
			
			void SetOutput(const UTL::RF_PORT port);
			
			void SetInputDSA(const double dsa);


			// ---------- DCV SUPPORT -------------------------------------------------------------------------------------------------------------------------------------------------------------------------

			// flips an individual swicth
			void FlipSwitch(const UTL::RF_MUX_SWITCH switch_);

			// returns the reading (in volts, amps or celcius) of one the monitors
			double ReadMonitor(const UTL::RF_MUX_MONITOR monitor);

			// dump
            void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs="");


		private:

			// input mode
			UTL::RF_MUX_MODE _input;
			
			// noise on/off
			bool _noise;
			
			// selected port
			UTL::RF_PORT _port;
	};
}
