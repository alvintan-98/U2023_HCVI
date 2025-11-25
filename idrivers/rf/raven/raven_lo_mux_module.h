//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_lo_mux_module.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once
#include "raven_module.h"
#include "rf/diag/RFDiag.h"

namespace RAVEN
{
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// class RAVEN_LO_MUX_MODULE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class RAVEN_LO_MUX_MODULE : public RAVEN_MODULE // RFSystem area allows python debug dump access interactively
	{
		public:

			// constructor
            RAVEN_LO_MUX_MODULE(LTXC::Xseries::RF_BrickModule&, UTL::RF_BRICK brick, UTL::RF_MODULE module);

            RAVEN_MODULE_TYPE GetType() { return RAVEN_MODULE_LOMUX; }

			// ---------- MODULE SETUP ------------------------------------------------------------------------------------------------------------------------------------------------------------------------

			// initialize the entire module
            void reset(LTXC::Core::HWContext&, bool full = true);

			// setups both the input and output paths
            void Set(UTL::RF_MUX_MODE mode, double dsa_in, UTL::RF_PORT port, double dsa_out, bool gain, bool split = true);

			// setups the input path (input mode and dsas)
            void SetInput(UTL::RF_MUX_MODE mode, double dsa = 31.75);

			// sets the input dsas
            void SetInputDSA(UTL::RF_MUX_MODE mode, double dsa);

			// setups the output path of one or all ports (output dsa, gain stage and port termination)
			void SetOutput(double dsa, bool gain, UTL::RF_PORT port = UTL::RF_PORT_ALL, bool split = true);

			// setups the output path of individual ports (output dsa, gain stage and port termination)
			void SetOutput(double dsa, bool gain, const bool ports[]);

			// sets the output dsa of one or all ports to a single code
			void SetOutputDSA(double dsa, UTL::RF_PORT port = UTL::RF_PORT_ALL);

			// sets the output dsa of individual ports to a single code
			void SetOutputDSA(double dsa, const bool ports[]);

			// sets the output dsa of individual ports to distinct codes
			void SetOutputDSA(const double dsas[]);

			// setups the output gain stage of one or all ports
			void SetOutputGain(bool gain, UTL::RF_PORT port = UTL::RF_PORT_ALL);

			// terminates one or all ports
			void ResetPort(UTL::RF_PORT port = UTL::RF_PORT_ALL);


			// ---------- HARDWARE SETUP ----------------------------------------------------------------------------------------------------------------------------------------------------------------------

			// selects the input mode
			void SetInputMode(UTL::RF_MUX_MODE mode);

			// turns on or off the output gain stage of one or more ports
			void SetOutputGain(bool gain, const bool ports[]);

			// terminates one or more ports
			void ResetPort(const bool ports[]);


			// ---------- CAL SUPPORT -------------------------------------------------------------------------------------------------------------------------------------------------------------------------

			// reads dsa cal factors from flash
			bool ReadDSACalFactors();

			// reads dsa calfactor from memory
			double GetOutputDSACalFactor(UTL::RF_PORT port, bool gain, double frequency);


			// ---------- DCV SUPPORT -------------------------------------------------------------------------------------------------------------------------------------------------------------------------

			// flips an individual swicth
            void FlipSwitch(UTL::RF_MUX_SWITCH switch_);

			// returns the reading (in volts, amps or celcius) of one the monitors
            double ReadMonitor(UTL::RF_MUX_MONITOR monitor);

			// dump
            void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs="");


		private:

			// local cache
            UTL::RF_MUX_MODE Mode;
			bool Gain[4];
			bool Terminated[4];

			// DSA cal factors
			double DSACalFactor[2][4][160];
	};

}
