#pragma once
//**************************************************************
//
//  Revision Information:
//
//  $Revision:  0.1$
//  $Date:  06/28/05 10:15p $
//  $Author:    rtai$
//
//**************************************************************
//
//  $Workfile:   CSCFirmwareRevision.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(C) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       06/28/05
//
//  Author:     Regine Tai
//
//  Description:  This class retrieves firmware revision from all
//                instrument and stores the information in the
//                CSCTHConfigMap class. 
//
//--------------------------------------------------------------
#ifndef INCLUDE_FIRMWARE_REVISION_H
#define INCLUDE_FIRMWARE_REVISION_H

#include "CSCMessageDriverInterface.h"

class CSCFirmwareRevision
{
    public:

        ~CSCFirmwareRevision();

        static CSCFirmwareRevision* getInstance();

        void setFwRevToTHConfig();
        
        // The keywords are
        // BI     : Backplane Interface for DPIN96
        // IC     : Instrument Controller for DPIN96
        // MC0    : Memory Controller for DPIN96
        // MC1    : Memory Controller for DPIN96
        // U80    : FPGA U80 for DPS16
        // U112   : FPGA U112 for DPS16
        // PCI_IF : PCI Interface for VIS16
        // LS     : Level Shift FPGA for VIS16
        // CH     : Channel FPGA for VIS16
        
	  
	std::string getBpmVersion(unsigned int module);

	std::string getThmbVersion();


    private:

        CSCFirmwareRevision();

        void retrieveFwRevFromDPS16(CSCTHConfigMap::SlotConfigMap  &entry); 

        void retrieveFwRevFromVIS16(CSCTHConfigMap::SlotConfigMap  &entry); 

        void retrieveFwRevFromMULTI_WAVE(CSCTHConfigMap::SlotConfigMap  &entry);

        void retrieveFwRevFromDPIN96(CSCTHConfigMap::SlotConfigMap  &entry); 

        void retrieveFwRevFromDIBU(CSCTHConfigMap::SlotConfigMap  &entry); 

        void retrieveFwRevFromHDVI(CSCTHConfigMap::SlotConfigMap  &entry); 
        
        static CSCFirmwareRevision *m_pFirmwareRevision;

        CSCTHConfigMap *m_THConfig;

        CSCMessageDriverInterface *m_DrvIf;

};

#endif /* INCLUDE_DEVICE_CSCTHCONFIGMAP_H_HEADER_INCLUDED_C1049A53 */
