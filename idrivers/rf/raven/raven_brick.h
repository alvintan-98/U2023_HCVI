//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_brick.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once
#include "raven_mux_module.h"
#include "raven_port_module.h"
#include "raven_lo_mux_module.h"
#include "raven_config.h" // For RAVEN_PORT_MODULES (4) value.

namespace RAVEN
{
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// class RAVEN_BRICK
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class RAVEN_BRICK : public LTXC::RFSystem::MsbBrick
	{
		public:

			// constructor
            RAVEN_BRICK(LTXC::Xseries::RF_ModuleSupportBoard&, UTL::RF_BRICK);

			// destructor
			~RAVEN_BRICK();

			// initialize brick
			void reset(LTXC::Core::HWContext&, bool full=false);
			void Reset(bool full = true);

			// probe modules
			bool ProbeModules();

            UTL::RF_BRICK GetBrick() { return (UTL::RF_BRICK)getBrickId(); }

			// programs IF input switch based on input module # (RF_MODULE_1..RF_MODULE4) and output module # (RF_MODULE_1..RF_MODULE_4)
			void SetIFMatrixInput(const UTL::RF_MODULE input, const UTL::RF_MODULE output);

			// programs IF output switch based on output module # (RF_MODULE_1..RF_MODULE_4) and input module # (RF_MODULE_1..RF_MODULE_4)
			void SetIFMatrixOutput(const UTL::RF_MODULE output, const UTL::RF_MODULE input);
            UTL::RF_MODULE GetIFMatrixOutput(const UTL::RF_MODULE input) { return _matrixInput[input - UTL::RF_MODULE_1]; }

			// programs IF matrix output gain based on output module # (RF_MODULE_1..RF_MODULE_4) and gain option
			void SetIFMatrixOutputGain(const UTL::RF_MODULE output, bool gain);
            bool GetIFMatrixOutputGain(const UTL::RF_MODULE input) { return _matrixGain[GetIFMatrixOutput(input) - UTL::RF_MODULE_1]; }

			// connects IF matrix output based on output module # (RF_MODULE_1..RF_MODULE_4) and port # (1..2)
			void ConnectIFMatrixOutput(const UTL::RF_MODULE output, unsigned short port, const bool adjacent = false);

			// disconnects IF matrix output based on output module # (RF_MODULE_1..RF_MODULE_4)
			void DisconnectIFMatrixOutput(const UTL::RF_MODULE output);
	
            void ConnectDIG(const UTL::RF_PORT port, const unsigned short dig, const bool gain, const bool adjacent);

			// sets paths to IF Output and connects IF Output relay
			void ConnectIFOutput(const UTL::RF_MODULE input);

			// restore paths and disconnect IF Output relay
			void DisconnectIFOutput(const UTL::RF_MODULE input);

			// returns a pointer to the mux module object by module # (RF_MODULE_1..RF_MODULE_3)
            RAVEN_MODULE* GetModule(UTL::RF_MODULE module) { return static_cast<RAVEN_MODULE*>(getModule(module)); }

            RAVEN_MUX_MODULE* GetMuxModule()      { return static_cast<RAVEN_MUX_MODULE*>(getModule(_muxModule)); }
            RAVEN_LO_MUX_MODULE* GetLOMuxModule() { return static_cast<RAVEN_LO_MUX_MODULE*>(getModule(_loMuxModule)); }

			// returns a pointer to the port module object
            RAVEN_PORT_MODULE* GetPortModule(UTL::RF_MODULE module) { return static_cast<RAVEN_PORT_MODULE*>(getModule(_portModule[module - UTL::RF_MODULE_1])); }

            // returns FPGA revision
            unsigned short GetRevision() { return _revision; }

			// read monitor
			double ReadMonitor(const UTL::RF_BRICK_MONITOR monitor);

			// writes/read a register
			void WriteReg16(const unsigned short address, const unsigned short value);
			unsigned short ReadReg16(const unsigned short address, const unsigned short sim_value=0);

			// get number of modules
			int GetNumModules() { return _numModules; }

			// dumps the status of all modules
			void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs="");
			void Dump();

		private:
            unsigned short _revision; 
            UTL::RF_MODULE _muxModule;
            UTL::RF_MODULE _loMuxModule;
            UTL::RF_MODULE _portModule[RAVEN_PORT_MODULES];
            UTL::RF_MODULE _matrixInput[RAVEN_PORT_MODULES];
            UTL::RF_MODULE _matrixOutput[RAVEN_PORT_MODULES];
            UTL::RF_MODULE _tmpMatrixInput;		 // used for ConnectIFOutput() and DisconnectIFOutput()
            UTL::RF_MODULE _tmpMatrixOutput;		 // used for ConnectIFOutput() and DisconnectIFOutput()
			bool _analogMonitorConnected;
			bool _matrixGain[RAVEN_PORT_MODULES];
			bool _matrixPort[RAVEN_PORT_MODULES][2];
			
			// number of modules detected in brick
			int _numModules;
	};
}
