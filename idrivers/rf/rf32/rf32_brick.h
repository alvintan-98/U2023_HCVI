//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_brick.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-10-29 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RF32_BRICK_H
#define RF32_BRICK_H

#include "rf32_mux_module.h"
#include "rf32_port_module.h"
#include "rf32_config.h"

namespace UTL
{
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// CONSTANTS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// register logic
	static const unsigned short RF32_MODULE_ADDRESS_BASE      = 0x00E0;
	static const unsigned short RF32_MODULE_ADDRESS_INCREMENT = 0x0020;

	// module registers
	inline unsigned short RF32_REG_MOD(const unsigned short module, const unsigned short address) { return(RF32_MODULE_ADDRESS_BASE + RF32_MODULE_ADDRESS_INCREMENT * module + address);}


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// class RF32_BRICK
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class RF32_BRICK : public LTXC::RFSystem::MsbBrick
	{
		public:
	
			// constructor
            RF32_BRICK(LTXC::Xseries::RF_ModuleSupportBoard&, RF_BRICK);
	
			// destructor
			~RF32_BRICK();
	
			// initialize brick
			void reset(LTXC::Core::HWContext&, bool full=false);
			void Reset(bool full = true);
	
			// probe modules
			bool ProbeModules();
	
            // get number of detected modules
            int GetNumModules() { return _numModules; }
			// connects a port module to a digitizer
			void ConnectDIG(const RF_PORT port, const unsigned short dig, const bool gain);
	
			// programs IF input switch based on input module # (RF_MODULE_1..RF_MODULE4) and output module # (RF_MODULE_1..RF_MODULE_4)
			void SetIFMatrixInput(const RF_MODULE input, const RF_MODULE output);
	
			// programs IF output switch based on output module # (RF_MODULE_1..RF_MODULE_4) and input module # (RF_MODULE_1..RF_MODULE_4)
			void SetIFMatrixOutput(const RF_MODULE output, const RF_MODULE input);
	
			// programs IF matrix output gain based on output module # (RF_MODULE_1..RF_MODULE_4) and gain option
			void SetIFMatrixOutputGain(const RF_MODULE output, bool gain);
	
			// connects IF matrix output based on output module # (RF_MODULE_1..RF_MODULE_4) and port # (1..2)
			void ConnectIFMatrixOutput(const RF_MODULE output, unsigned short port);
	
			// disconnects IF matrix output based on output module # (RF_MODULE_1..RF_MODULE_4)
			void DisconnectIFMatrixOutput(const RF_MODULE output);
	
			// sets paths to IF Output and connects IF Output relay
			void ConnectIFOutput (const RF_PORT port);
	
			// restore paths and disconnect IF Output relay
			void DisconnectIFOutput (const RF_PORT port);
	
			// read monitor 
			double ReadMonitor(const RF_BRICK_MONITOR monitor);
	
			// writes to a register
			void WriteReg16(const unsigned short address, const unsigned short value);
	
			// reads from a register
			unsigned short ReadReg16(const unsigned short address, const unsigned short sim_value);
	
			//Relay counts	
			void IncrementRelayCounts(const unsigned short address, const unsigned short value);
			void LoadEEpromRelayCountData();
			void WriteEEpromRelayCountData();
			void GetRelayCountData(UnsignedS1D& outputSwitchCountData);
			void SetRelayCountData(UnsignedS1D& inputSwitchCountData);


			// dumps the status of all modules
			void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs="");
			void Dump();
	
			// returns the matrix output module # (RF_MODULE_1..RF_MODULE_4) based on input module # (RF_MODULE_1..RF_MODULE_4)
			RF_MODULE GetIFMatrixOutput(const RF_MODULE input) 																																		
            { return MatrixInput[input - RF_MODULE_1]; }
	
			// returns the matrix ouput gain based on input module # (RF_MODULE_1..RF_MODULE_4)
			bool GetIFMatrixOutputGain(const RF_MODULE input) 																																		
            { return MatrixGain[GetIFMatrixOutput(input) - RF_MODULE_1]; }
	
			// returns FPGA revision
			unsigned short GetRevision() 																																													
            { return Revision; }
	
			// returns a pointer to the module object by module # (RF_MODULE_1..RF_MODULE_8)
			RF32_MODULE* GetModule(const RF_MODULE module) { return static_cast<RF32_MODULE*>(getModule(module)); }
	
			// returns a pointer to the mux module object by module # (RF_MODULE_1..RF_MODULE_3)
			RF32_MUX_MODULE* GetMuxModule(const RF_MODULE module) 																																
            { return static_cast<RF32_MUX_MODULE*>(GetModule(MuxModule[module-RF_MODULE_1])); }
	
			// returns a pointer to the port module object by module # (RF_MODULE_1..RF_MODULE_4)
			RF32_PORT_MODULE* GetPortModule(const RF_MODULE module) 																															
            { return static_cast<RF32_PORT_MODULE*>(GetModule(PortModule[module-RF_MODULE_1])); }

	  private:
			// FPGA revision (1..255)
			unsigned short Revision;
	
			// number of modules detected when probing brick
			int _numModules;
	
			// list of pointers to mux module objects
			RF_MODULE MuxModule[RF32_MUX_MODULES];
	
			// list of pointers to port module objects
			RF_MODULE PortModule[RF32_PORT_MODULES];
	
			// cache for matrix
			RF_MODULE MatrixInput[RF32_PORT_MODULES];
			RF_MODULE MatrixOutput[RF32_PORT_MODULES];
			RF_MODULE TempMatrixInput;		 // used for ConnectIFOutput() and DisconnectIFOutput()
			RF_MODULE TempMatrixOutput;		 // used for ConnectIFOutput() and DisconnectIFOutput()
			bool AnalogMonitorConnected;
			bool MatrixGain[RF32_PORT_MODULES];
			bool MatrixPort[RF32_PORT_MODULES][2];
			
			std::vector<unsigned> _relayCount;
			unsigned _msbDigGainRegCache;
			unsigned _msbDigRegCache;
			unsigned _regWriteCount;

		
	};
}

#endif
