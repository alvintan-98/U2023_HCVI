#pragma once

#include "LoadBoardSupport.h"

/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

enum TDS7154B_TRIG_EDGES
{
    TRIG_EDGE_RISE,
    TRIG_EDGE_FALL,
    TRIG_EDGE_BOTH
};

class TDS7154B_control
{
public:
    TDS7154B_control();
    virtual ~TDS7154B_control();
    void armTrigger();
    void capture_screenshot( std::ostringstream& fileName, std::ostringstream& folder );
    void setup_scoop( );
    StringS retrieveMeasurementValue( int measurement = 1);
    void connectBypass( const UTL::PinML&  pins, bool connect );
    void connectCbit( const UTL::PinML&  pins, bool connect );
    void generateFolderStructureIclampRecovery( std::string folderName, int channel, std::vector<VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD> &TRrange );
    void generateGenericFolderStructure( std::string date, std::string serialNumber );
    std::string retrieveTimeStamp( );
private:
    void waitForReady();
};

//}
