//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCHDVIPerSignalInterface.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2007 Salland Engineering
//
// Version: 1.0
// 
// Date: January 15, 2007 
//
// Author: $N. Colijn 
//
//-------------------------------------------------------------------
#ifndef INCLUDE_RTOM_HDVIPERSIGNALINTERFACE_H_HEADER_INCLUDED_BF3ECA24
#define INCLUDE_RTOM_HDVIPERSIGNALINTERFACE_H_HEADER_INCLUDED_BF3ECA24 

#include <map>
#include <vector>
#include <string>

#include "CSCHDVIVISPerSignalInterface.h"
#include "CSCHDVIPASPerSignalInterface.h"

using namespace CSC::DMD;

/**
 Description:  
 \n The HDVI interface class defines the interfaces allowing users to access the HDVI per signal API's. 
 It is a pure abstract interface class which gets exposed and included in the end
 user's test program to enable access to the HDVI API's.
 \n
*/
class CSCHDVIPerSignalInterface
{
public:
    virtual ~CSCHDVIPerSignalInterface() {}

    /**
    Acquires all measured date from all the active channels
    \n
    \n All samples are removed from the hardware after they have been aqcuired from the hardware
    \n An exception is thrown when:
    \n  - No samples are taken
    \n  - More then 1024 samples have been taken (overflow)
    \par Synopsis cscTester->HDVI()->acquire()
    \return void
    \par Example
    \code
        int measIndex;
        unsigned long nrOfMeasurements;
        vector<double> measData;
        
        for(measIndex = 0; measIndex < 1024; ++measIndex)
            cscTester->HDVI()->Signal("SIG00")->measure();
        
        nrOfMeasurements = cscTester->HDVI()->Signal("SIG00")->getCapturedSampleCount();
        if(nrOfMeasurements > 0)
        {
            cscTester->HDVI()->acquire();
            cscTester->HDVI()->Signal("SIG00")->getCapturedDataBySite(0, measData);
            
            for(measIndex = 0; measIndex < nrOfMeasurements; ++measIndex)
                cout << "Measured at point " << measIndex << " : " << measData[measIndex] << endl;
        }
            
    \endcode
    */
    virtual void acquire() = 0;
    
    /**
    Select the operation mode of the signal
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->select(CSCHDVIMode mode)
    \param [in] mode The operation mode  
    \arg HDVI_VIS - Select the VIS mode, VIS() API branch is available
    \arg HDVI_PAS - Select the PAS mode, PAS() API branch is available
    \return void
    \pre Default Condition: mode = HDVI_VIS
    \pre The signal needs to be turned off before switching modes. If it is still turned on, an exception will be thrown.
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->select(HDVI_VIS);
    \endcode
    */
    virtual void select(const CSCHDVIMode mode) = 0;
    
    /**
    Get the selected operation mode of the signal
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->getSelectedStatus()
    \return CSCHDVIMode - The selected operation mode
    \arg HDVI_VIS - VIS mode is selected, VIS() API branch is available
    \arg HDVI_PAS - PAS mode is selected, PAS() API branch is available
    \par Example
    \code
        CSCHDVIMode signalSelectionmode = cscTester->HDVI()->Signal("SIG00")->getSelectedStatus();
    \endcode
    */
    virtual CSCHDVIMode getSelectedStatus() = 0;

    /**
    Close connections in the connection matrix
    \par Synopsis cscTester->HDVI()->close(CSCHDVIVISConns connection)
    \return void
    \param [in] connection The connection that needs to be closed  
    \arg VIS_SENSE - Close the sense relays to the loadboard
    \arg VIS_FORCE_LOOP - Close the force loop relay connecting the loop ouput to the loadboard with the high force output
    \return void
    \par Example
    \code
    cscTester->HDVI()->Signal("SIG00")->close(VIS_SENSE);
    CSCHDVIVISConns connstatus = cscTester->HDVI()->Signal("SIG00")->getConnectedStatus(VIS_SENSE);
    \endcode
    */
    virtual void close(const CSCHDVIVISConns connection) = 0;
    
    /**
    Open connections in the connection matrix
    \par Synopsis cscTester->HDVI()->open(CSCHDVIVISConns connection)
    \return void
    \param [in] connection The connection that needs to be opened  
    \arg VIS_SENSE - Open the sense relays to the loadboard
    \arg VIS_FORCE_LOOP - Open the force loop relay disconnecting the loop ouput to the loadboard form the high force output
    \return void
    \par Example
    \code
    cscTester->HDVI()->Signal("SIG00")->open(VIS_SENSE);
    CSCHDVIVISConns connstatus = cscTester->HDVI()->Signal("SIG00")->getConnectedStatus(VIS_SENSE);
    \endcode
    */
    virtual void open(const CSCHDVIVISConns connection) = 0;

    /**
    Get the connection status of the connection matrix
    \par Synopsis cscTester->HDVI()->getConnectStatus(CSCHDVIVISConns connection)
    \param [in] connection The connection that needs to be opened  
    \arg VIS_SENSE - The sense relays to the loadboard
    \arg VIS_FORCE_LOOP - The force loop relay connecting the loop ouput to the loadboard with the high force output
    \return CSCHDVIVISConns
    \arg CONNECT - the selected connection is connected
    \arg DISCONNECT - The selected connection is disconnected
    \par Example
    \code
    cscTester->HDVI()->Signal("SIG00")->open(VIS_SENSE);
    CSCConnectStatus connstatus = cscTester->HDVI()->Signal("SIG00")->getConnectStatus(VIS_SENSE);
    \endcode
    */
    virtual CSC::DMD::CSCConnectStatus getConnectStatus(const CSCHDVIVISConns connection) = 0;

    /**
    Turns the selected signal on. The high force output of the signal is connected to the loadboard.
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->->turnOn()
    \return void
    \par Example
    \pre Default Condition: turned off
    \code
    cscTester->HDVI()->Signal("SIG00")->turnOn();
    if ( cscTester->HDVI()->Signal("SIG00")->getOnOffStatus() == HDVI_ON)
    {
       std::cout << "Signal is turned ON" << std::endl;
    }
    else
    {
       std::cout << "Signal is turned OFF" << std::endl;
    }
    \endcode
    Output: 
        <BR>Signal is turned ON
    */
    virtual void turnOn() = 0;
	
    /**
    Turns the selected signal off. The high force output of the signal is disconnected to the loadboard.
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->turnOff()
    \return void
    \pre Default Condition: turned off
    \par Example
    \code
    cscTester->HDVI()->Signal("SIG00")->turnOff();
    if ( cscTester->HDVI()->Signal("SIG00")->getOnOffStatus() == HDVI_ON)
    {
       std::cout << "Signal is turned ON" << std::endl;
    }
    else
    {
       std::cout << "Signal is turned OFF" << std::endl;
    }
    \endcode
    Output: 
        <BR>Signal is turned OFF
    */
    virtual void turnOff() = 0;
	
    /**
    Gets the on/off status of the selected signal.
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getOnOffStatus()
    \return CSCHDVIOnOffStatus
    \par Example
    \code
    cscTester->HDVI()->Signal("SIG00")->turnOn();
    if ( cscTester->HDVI()->Signal("SIG00")->getOnOffStatus() == HDVI_ON)
    {
       std::cout << "Signal is turned ON" << std::endl;
    }
    else
    {
       std::cout << "Signal is turned OFF" << std::endl;
    }
    \endcode
    Output: 
        <BR>Signal is turned ON
    */
    virtual CSC::DMD::CSCHDVIOnOffStatus getOnOffStatus() = 0;   
 
    /**
    Interface to the VIS API
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()
    \return  CSCHDVIVISPerSignalInterface* - Interface to the VIS API functions
    \pre The signal mode must be selected to HDVI_VIS in order to use the VIS API's.
    \par Example
    \code
    CSCHDVIVISPerSignalInterface* m_pVIS = cscTester->HDVI()->Signal("SIG00")->VIS();
    \endcode
    */
    virtual CSCHDVIVISPerSignalInterface* VIS() = 0;
    
    /**
    Interface to the PAS API
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()
    \return  CSCHDVIPASPerSignalInterface* - Interface to the PAS API functions
    \pre The signal mode must be selected to HDVI_PAS in order to use the PAS API's.
    \par Example
    \code
    CSCHDVIPASPerSignalInterface* m_pPAS = cscTester->HDVI()->Signal("SIG00")->PAS();
    \endcode
    */
    virtual CSCHDVIPASPerSignalInterface* PAS() = 0; 
};

#endif 
