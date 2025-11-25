/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveMuxPerSignalInterface.h
\par        Project:
               Multiwave
\brief      rtom
\author     Marten Wobst
\par        $Date: 2007-11-05 19:05:40 +0100 (Mon, 05 Nov 2007) $
\version    1.0
\par        $Revision: 3013 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MW_MUX_PER_SIGNAL_INTERFACE_H
#define CSC_MW_MUX_PER_SIGNAL_INTERFACE_H

#include "CscDmdApi.h"

/**
\n CSCMultiWaveMuxPerSignalInterface is the abstract class that contains 
the connection commands of the board resources to the DUT connector
*/

class CSCMultiWaveMuxPerSignalInterface
{
	public:	
            virtual ~CSCMultiWaveMuxPerSignalInterface() {}
	
	/**
	\brief
	Connect
	\par Synopsis: cscTester->MultiWave()->Signal()->ConnectionCtrl()->connect(CSC::DMD::CSCLinkPath path,CSC::DMD::CSCMuxPath mode);
	\param[in]  path  
	\arg SIGNAL_PATH_LF	- Low frequency path
	\arg SIGNAL_PATH_HF	- High frequency path
	\arg PMU_PATH 		- PMU path
	\arg GND_SENSE 		- Ground sense path
	\param[in]  mode  
	\arg possible connections for SIGPATH_LF:
	\n \n
	\arg MUX_DIFFERENTIAL connect P and N terminals
	\arg MUX_SINGLE_P connect P terminal, N is grounded
	\arg MUX_SINGLE_N connect N terminal, P is grounded
	\arg MUX_VCM_SENSE_INTERN common mode AWG voltage AGND or GND_S (see GND_SENSE)
	\arg MUX_VCM_SENSE_EXTERN common mode AWG voltage from DUT connector
	\arg MUX_KELVIN_P not verified yet / P and P_Sense in LF AWG mode
	\arg MUX_KELVIN_N not verified yet / N and N_Sense in LF AWG mode
	\arg MUX_KELVIN_DIFF not verified yet / F/S for P and N in LF AWG mode
	\arg MUX_DISCONNECT remove all connections
	\n \n
	\arg possible connections for SIGPATH_HF:
	\n \n
	\arg MUX_DIFFERENTIAL connect P and N terminals
	\arg MUX_SINGLE_P connect P terminal, N is grounded
	\arg MUX_SINGLE_N connect N terminal, P is grounded
	\arg MUX_VCM_SENSE_INTERN common mode AWG voltage AGND or GND_S (see GND_SENSE)
	\arg MUX_VCM_SENSE_EXTERN common mode AWG voltage from DUT connector
	\arg MUX_DISCONNECT remove all connections
	\n \n
	\arg possible connections for PMUPATH:
	\n \n
	\arg MUX_KELVIN_P PMU connected to P terminals with Kelvin F/S connection
	\arg MUX_KELVIN_N PMU connected to N terminals with Kelvin F/S connection
	\arg MUX_SINGLE_P PMU connected to P Force terminal, internal F/S link closed
	\arg MUX_SINGLE_N PMU connected to N Force terminal, internal F/S link closed
	\arg MUX_DISCONNECT remove all connections
	\n \n
	\arg possible connections for GND_SENSE:
	\n \n
	\arg MUX_EXTERN channel ground referenced to Ch_GND_Sense on DUTconnector
	\arg MUX_INTERN channel ground referenced to AGND
	\arg MUX_DISCONNECT remove all connections
	\par Example
	\code
// AWG or ACP (dis)connect HF Path
cscTester->MultiWave()->Signal("SigA")->ConnectionCtrl()->connect(SIGNAL_PATH_HF,MUX_DIFFERENTIAL);

// ...

cscTester->MultiWave()->Signal("SigA")->ConnectionCtrl()->connect(SIGNAL_PATH_HF,MUX_DISCONNECT);

// PMU GND_SENSE MUX_INTERN, PMU_PATH MUX_SINGLE_P
cscTester->MultiWave()->Signal("SigA")->ConnectionCtrl()->connect(GND_SENSE , MUX_INTERN);
cscTester->MultiWave()->Signal("SigA")->ConnectionCtrl()->connect(PMU_PATH , MUX_SINGLE_P);
	\endcode
	\returns void
	\see getConnection 
	*/
#ifndef DOXYGEN_SHOULD_SKIP_THIS
  /* Following are other possible connections available for internal use only
	\arg possible connections for SIGPATH_LF:
	\n \n
	\arg MUX_LOOP_BACK connect P and N local loopbacks
	\arg MUX_LOOP_BACK_P connect P local loopback, N is grounded
	\arg MUX_LOOP_BACK_N connect N local loopback, P is grounded
	\n \n
	\arg possible connections for SIGPATH_LF:
	\n \n
	\arg MUX_LOOP_BACK connect P and N local loopbacks
	\arg MUX_LOOP_BACK_P connect P local loopback, N is grounded
	\arg MUX_LOOP_BACK_N connect N local loopback, P is grounded
	\n \n
	\arg possible connections for PMUPATH:
	\n \n
	\arg MUX_LOOP_BACK_P PMU connected to P local loopback, N is grounded
	\arg MUX_LOOP_BACK_N PMU connected to N local loopback, P is grounded
	\n \n
	\arg possible connections for CAL_BUS:
	\n \n
	\arg MUX_DIFFERENTIAL connect P and N terminals
	\arg MUX_SINGLE_P CalBus connected to P terminal, N is grounded
	\arg MUX_SINGLE_N CalBus connected to N terminal, P is grounded
	\arg MUX_DISCONNECT remove all connections
  */
#endif

	virtual void connect(CSC::DMD::CSCLinkPath path,CSC::DMD::CSCMuxPath mode) = 0;
	
	/**
	\brief 
	return mux connection of selected path
	\par Synopsis: CSC::DMD::CSCMuxPath cscTester->MultiWave()->Signal()->ConnectionCtrl()->getConnection(CSC::DMD::CSCLinkPath path);
	\param[in]  path  
	\arg SIGNAL_PATH_LF	- Low frequency path
	\arg SIGNAL_PATH_HF	- High frequency path
	\arg PMU_PATH 		- PMU path
	\arg GND_SENSE 		- Ground sense path
	\returns CSC::DMD::CSCMuxPath
	\arg possible connections for SIGPATH_LF:
	\n \n
	\arg MUX_DIFFERENTIAL connect P and N terminals
	\arg MUX_SINGLE_P connect P terminal, N is grounded
	\arg MUX_SINGLE_N connect N terminal, P is grounded
	\arg MUX_VCM_SENSE_INTERN common mode AWG voltage AGND or GND_S (see GND_SENSE)
	\arg MUX_VCM_SENSE_EXTERN common mode AWG voltage from DUT connector
	\arg MUX_KELVIN_P not verified yet / P and P_Sense in LF AWG mode
	\arg MUX_KELVIN_N not verified yet / N and N_Sense in LF AWG mode
	\arg MUX_KELVIN_DIFF not verified yet / F/S for P and N in LF AWG mode
	\arg MUX_DISCONNECT remove all connections
	\n \n
	\arg possible connections for SIGPATH_HF:
	\n \n
	\arg MUX_DIFFERENTIAL connect P and N terminals
	\arg MUX_SINGLE_P connect P terminal, N is grounded
	\arg MUX_SINGLE_N connect N terminal, P is grounded
	\arg MUX_VCM_SENSE_INTERN common mode AWG voltage AGND or GND_S (see GND_SENSE)
	\arg MUX_VCM_SENSE_EXTERN common mode AWG voltage from DUT connector
	\arg MUX_DISCONNECT remove all connections
	\n \n
	\arg possible connections for PMUPATH:
	\n \n
	\arg MUX_KELVIN_P PMU connected to P terminals with Kelvin F/S connection
	\arg MUX_KELVIN_N PMU connected to N terminals with Kelvin F/S connection
	\arg MUX_SINGLE_P PMU connected to P Force terminal, internal F/S link closed
	\arg MUX_SINGLE_N PMU connected to N Force terminal, internal F/S link closed
	\arg MUX_DISCONNECT remove all connections
	\n \n
	\arg possible connections for GND_SENSE:
	\n \n
	\arg MUX_EXTERN channel ground referenced to Ch_GND_Sense on DUTconnector
	\arg MUX_INTERN channel ground referenced to AGND
	\arg MUX_DISCONNECT remove all connections
	\see connect
	*/
#ifndef DOXYGEN_SHOULD_SKIP_THIS
  /* Following are other possible connections available for internal use only
	\arg possible connections for SIGPATH_LF:
	\n \n
	\arg MUX_LOOP_BACK connect P and N local loopbacks
	\arg MUX_LOOP_BACK_P connect P local loopback, N is grounded
	\arg MUX_LOOP_BACK_N connect N local loopback, P is grounded
	\n \n
	\arg possible connections for SIGPATH_LF:
	\n \n
	\arg MUX_LOOP_BACK connect P and N local loopbacks
	\arg MUX_LOOP_BACK_P connect P local loopback, N is grounded
	\arg MUX_LOOP_BACK_N connect N local loopback, P is grounded
	\n \n
	\arg possible connections for PMUPATH:
	\n \n
	\arg MUX_LOOP_BACK_P PMU connected to P local loopback, N is grounded
	\arg MUX_LOOP_BACK_N PMU connected to N local loopback, P is grounded
	\n \n
	\arg possible connections for CAL_BUS:
	\n \n
	\arg MUX_DIFFERENTIAL connect P and N terminals
	\arg MUX_SINGLE_P CalBus connected to P terminal, N is grounded
	\arg MUX_SINGLE_N CalBus connected to N terminal, P is grounded
	\arg MUX_DISCONNECT remove all connections
  */
#endif
	
	virtual CSC::DMD::CSCMuxPath getConnection(CSC::DMD::CSCLinkPath path) = 0;
};

#endif 

