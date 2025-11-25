/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWavePerSignalInterface.h
\par        Project:
               Multiwave
\brief      rtom
\author     Marten Wobst
\par        $Date: 2007-06-29 11:41:14 +0200 (Fri, 29 Jun 2007) $
\version    1.0
\par        $Revision: 2224 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MW_PER_SIGNAL_INTERFACE_H
#define CSC_MW_PER_SIGNAL_INTERFACE_H

// diamond


// std

#include <string>

// multiwave

class CSCMultiWavePmuPerSignalInterface;
class CSCMultiWaveMuxPerSignalInterface;
class CSCMultiWaveDDSPerSignalInterface;
class CSCMultiWaveMemoryPerSignalInterface;
class CSCMultiWaveClockPerSignalInterface;
class CSCMultiWaveArmCtrlPerSignalInterface;
class CSCMultiWaveInputCtrlPerSignalInterface;
class CSCMultiWaveOutputCtrlPerSignalInterface;                                           

/**
\n CSCMultiWavePerSignalInterface is the abstract class that contains interfaces to sublclasses
*/

class CSCMultiWavePerSignalInterface
{
	public:		
	
#ifndef DOXYGEN_SHOULD_SKIP_THIS	
	
	CSCMultiWavePerSignalInterface(const std::string &name) {};
	virtual ~CSCMultiWavePerSignalInterface() {};
	
#endif /* DOXYGEN_SHOULD_SKIP_THIS */	
			
	/**
	\brief
	Return Multiwave PMU Interface
	\par Synopsis: CSCMultiWavePmuPerSignalInterface* cscTester->MultiWave()->Signal()->PMU()
	\returns CSCMultiWavePmuPerSignalInterface
	\arg Multiwave PMU Interface
	*/
	
	virtual CSCMultiWavePmuPerSignalInterface 			*PMU() = 0;
	
	/**
	\brief
	Return Multiwave Memory Interface
	\par Synopsis: CSCMultiWaveMemoryPerSignalInterface* cscTester->MultiWave()->Signal()->Memory()
	\returns CSCMultiWaveMemoryPerSignalInterface
	\arg Multiwave Memory Interface
	*/
	
	virtual CSCMultiWaveMemoryPerSignalInterface 		*Memory() = 0;
	
	/**
	\brief
	Return Multiwave Clock Interface
	\par Synopsis: CSCMultiWaveClockPerSignalInterface* cscTester->MultiWave()->Signal()->Clock()
	\returns CSCMultiWaveClockPerSignalInterface
	\arg Multiwave Clock Interface
	*/
	
	virtual CSCMultiWaveClockPerSignalInterface 		*Clock() = 0;

	/**
	\brief
	Return Multiwave Armcontrol Interface
	\par Synopsis: CSCMultiWaveArmCtrlPerSignalInterface* cscTester->MultiWave()->Signal()->ArmCtrl()
	\returns CSCMultiWaveArmCtrlPerSignalInterface
	\arg Multiwave Armcontrol Interface
	*/
	
	virtual CSCMultiWaveArmCtrlPerSignalInterface		*ArmCtrl() = 0;
	
	/**
	\brief
	Return Multiwave Inputcontrol Interface (Digitizer)
	\par Synopsis: CSCMultiWaveInputCtrlPerSignalInterface* cscTester->MultiWave()->Signal()->InputCtrl()
	\returns CSCMultiWaveInputCtrlPerSignalInterface
	\arg Multiwave Inputcontrol Interface
	*/

	virtual CSCMultiWaveInputCtrlPerSignalInterface		*InputCtrl() = 0;
	
	/**
	\brief
	Return Multiwave Outputcontrol Interface (Generator)
	\par Synopsis: CSCMultiWaveOutputCtrlPerSignalInterface* cscTester->MultiWave()->Signal()->OutputCtrl()
	\returns CSCMultiWaveOutputCtrlPerSignalInterface
	\arg Multiwave Outputcontrol Interface
	*/	
	
	virtual CSCMultiWaveOutputCtrlPerSignalInterface 	*OutputCtrl() = 0;
	
	/**
	\brief
	Return Multiwave Connectioncontrol Interface (MUX)
	\par Synopsis: CSCMultiWaveMuxPerSignalInterface* cscTester->MultiWave()->Signal()->ConnectionCtrl()
	\returns CSCMultiWaveMuxPerSignalInterface
	\arg Multiwave Connectioncontrol Interface
	*/
	
	virtual CSCMultiWaveMuxPerSignalInterface 			*ConnectionCtrl() = 0;
	
	/**
	\brief
	Return Multiwave DDS-Control Interface
	\par Synopsis: CSCMultiWaveDDSPerSignalInterface* cscTester->MultiWave()->Signal()->DDSCtrl()
	\returns CSCMultiWaveDDSPerSignalInterface
	\arg Multiwave DDS-Control Interface
	*/
	
	virtual CSCMultiWaveDDSPerSignalInterface 			*DDSCtrl() = 0;
			
#ifndef DOXYGEN_SHOULD_SKIP_THIS	
			
	virtual void call(const char*,...) = 0;
	
	protected:	
	
	CSCMultiWavePerSignalInterface(){};
	
#endif /* DOXYGEN_SHOULD_SKIP_THIS */	
	
};

#endif 

