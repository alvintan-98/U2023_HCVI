/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     TDS7154B_control.cpp
/// \brief    TDS7154B_control provides api-calls for controlling the TDS7154B
//            oscilloscope by GPIB
///
/////////////////////////////////////////////////////////////////////////////////////

#include <time.h>
#include <iostream>
#include <fstream>
#include <stdio.h>
#include "TDS7154B_control.h"

const int  GPIB_ADDRESS     = 7;

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::Cosmos;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::PHX_VIS72::SEG1;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace VIS72::VI;
using namespace VIS72::VI::AD5560;
using namespace VIS72::VI::PCL;

/**
 * Constructor
 */
TDS7154B_control::TDS7154B_control()
{

}

/**
 * Destructor
 */
TDS7154B_control::~TDS7154B_control()
{

}



/**
 * Arms the trigger of the scoop and waits for the trigger
 * until the trigger happened and the acquiring of data is ready
 */
void TDS7154B_control::armTrigger( )
{
    //first wait for any pending action, before arming trigger
   waitForReady();
   StringS readString; 
   GPIB.Talk( GPIB_ADDRESS, "ACQuire:STOPAfter SEQ");
   GPIB.Talk( GPIB_ADDRESS, "ACQuire:STATE RUN");

   do{
       GPIB.Talk( GPIB_ADDRESS, "TRIGGER:STATE?");
       readString = GPIB.Listen( GPIB_ADDRESS );
       std::cout << "trigState: " << readString << std::endl;
       TIME.Wait( 100e-3 ); //give TDS7154B time to react on this call
        GPIB.Talk( GPIB_ADDRESS, "ACQuire:STOPAfter SEQ");
        GPIB.Talk( GPIB_ADDRESS, "ACQuire:STATE RUN");
   } while( readString == ":TRIGGER:STATE SAVE\n" );
}

void TDS7154B_control::capture_screenshot( std::ostringstream& fileName, std::ostringstream& folder )
{
    /*first wait for acuiring_ready */
    StringS readString; 

    std::cout << "fileName: "  << fileName.str() << std::endl;
    std::cout << "folderName: "  << folder.str() << std::endl;
    int counter = 0;
    do{
       counter++;
       if( counter > 50 )
       {
           //force a kind of timeout, after 50 polls, 
           //the do-while will quit
           GPIB.Talk( GPIB_ADDRESS, "TRIGger FORCe" );
           std::cout << "force trigger " << std::endl;
       }
       GPIB.Talk( GPIB_ADDRESS, "ACQuire:STATE?");
       readString = GPIB.Listen( GPIB_ADDRESS );
       std::cout << "acqState: "  << readString << std::endl;
       TIME.Wait( 100e-3 ); //give TDS7154B time to react on the calls
    } while( readString != ":ACQUIRE:STATE 0\n");
    GPIB.Talk( GPIB_ADDRESS , "ACQUIRE:STATE OFF" );

    /*make the screenshot */
    std::ostringstream fileNameFinal;
    std::ostringstream labelNameFinal1;
    std::ostringstream labelNameFinal2;

    fileNameFinal << "EXPORT:FILENAME \"F:/" << folder.str() << "/" << fileName.str() << ".png\"";
    
    /************************************************************************************/
    /*         make the 2 labels which shows the picture information                    */
    /************************************************************************************/
    
    volatile size_t pos = 0;
    std::string label1;
    std::string label2;

    pos = fileName.str().find("_c");
    std::cout << "pos " << pos << std::endl;

    if( pos != std::string::npos )
    {

        label1 = fileName.str().substr( 0, pos );
        label2 = fileName.str().substr( pos + 1, fileName.str().length() );
    }
    else
    {
        label1 = fileName.str();
        label2 = "";
    }
            
    labelNameFinal1 << "DIS:SCREENTE:LABEL1:NAME \"" << label1 << "\"";
    labelNameFinal2 << "DIS:SCREENTE:LABEL2:NAME \"" << label2 << "\"";

    std::cout << "labelNameFinal1 " << labelNameFinal1.str() << std::endl;
    std::cout << "labelNameFinal2 " << labelNameFinal2.str() << std::endl;
    //first wait for any pending action
    waitForReady();
    TIME.Wait( 500e-3 ); //give TDS7154B time to react
    GPIB.Talk( GPIB_ADDRESS, fileNameFinal.str().c_str());
    TIME.Wait( 500e-3 );
    waitForReady();
    GPIB.Talk( GPIB_ADDRESS, labelNameFinal1.str().c_str());
    TIME.Wait( 100e-3 ); //give TDS7154B time to react
    GPIB.Talk( GPIB_ADDRESS, labelNameFinal2.str().c_str());
    TIME.Wait( 100e-3 ); //give TDS7154B time to react
    GPIB.Talk( GPIB_ADDRESS, "EXPort:PALEtte BLACKANDWhite" );
    TIME.Wait( 100e-3 ); //give TDS7154B time to react
    GPIB.Talk( GPIB_ADDRESS, "EXPORT:IMAGE INKSaver");

    TIME.Wait( 100e-3 ); //give TDS7154B time to react

    GPIB.Talk( GPIB_ADDRESS, "EXPORT START" );
    //wait 7 seconds, it was tested, that 7 seconds is sufficient for storing a picture.
    TIME.Wait( 7 ); 
    waitForReady();
}
StringS TDS7154B_control::retrieveMeasurementValue( int measurement )
{
    switch( measurement )
    {
        case 1:
        {
            GPIB.Talk( GPIB_ADDRESS, "MEASUrement:MEAS1:Value?");
            break;
        }
        case 2:
        {
            GPIB.Talk( GPIB_ADDRESS, "MEASUrement:MEAS2:Value?");
            break;
        }
        default:
        {
            GPIB.Talk( GPIB_ADDRESS, "MEASUrement:MEAS1:Value?");
            break;   
        }
    }

    StringS Sline = GPIB.Listen( GPIB_ADDRESS );
    
    std::cout << "Sline " << Sline << std::endl;
    
    StringS sValue = "hoi" ;

    IntS pos1 = Sline.Find("E ");
    IntS pos2 = Sline.Find("\n");
    
    std::cout << "pos1 " << pos1 << std::endl;
    std::cout << "pos2 " << pos2 << std::endl;

    if((( pos1) != -1 )  &&  ( pos2 != -1 ))
    {
        sValue = Sline.Substring( pos1 + 2, ( pos2 - ( pos1 + 2 )));
    }

    return sValue;
}


void TDS7154B_control::waitForReady()
{
    StringS readString; 

    do{
        GPIB.Talk( GPIB_ADDRESS, "BUSY?");
        readString = GPIB.Listen( GPIB_ADDRESS );
        std::cout << "busyState: " << readString << std::endl;
        TIME.Wait( 100e-3 ); //give TDS7154B time to react
    } while( readString != ":BUSY 0\n" );
}

void TDS7154B_control::setup_scoop()
{ 
    GPIB.Detect( GPIB_ADDRESS);
    GPIB.Initialize( GPIB_ADDRESS, GPIB_EOS_DEFAULT, '\n' );
    GPIB.Talk( GPIB_ADDRESS, "*RST" );
    TIME.Wait( 500e-3 ); //give TDS7154B time to react
    GPIB.Talk( GPIB_ADDRESS, "Recall:SETUp \"C:/Documents and Settings/Administrator/Desktop/StandardSettings2.SET\"" );
    TIME.Wait( 4 ); //wait for 4 seconds to let TDS7154B react
    GPIB.Talk( GPIB_ADDRESS, "HORizontal:SCAle 20E-6" );

    GPIB.Talk( GPIB_ADDRESS, "HDR ON");
 
    GPIB.DeviceClear( GPIB_ADDRESS );
    waitForReady( );
}
void TDS7154B_control::generateFolderStructureIclampRecovery( std::string folderName, int channel, std::vector<VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD> &TRrange )
{
    std::ostringstream fileName;

    fileName.str("");
    fileName << "FILESystem:MKDir \"F:" << folderName << "\"";
    GPIB.Talk( GPIB_ADDRESS, fileName.str().c_str());
            
    for( std::vector<VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD>::iterator it = TRrange.begin(); it != TRrange.end(); ++it )
    {
        for( std::vector<VIS72_TRANSIENT_RANGES_WITH_GANG_LOAD>::iterator it2 = it + 1; it2 != TRrange.end(); ++it2 )
        {
            fileName.str("");
            fileName << "FILESystem:MKDir \"F:" << folderName << "/" << channel << "\"";
            GPIB.Talk( GPIB_ADDRESS, fileName.str().c_str());
            
            fileName.str("");
            fileName << "FILESystem:MKDir \"F:" << folderName << "/" << channel << "/" << (*it).name << "no_clamp_to_clamp" << "\"" ;
            GPIB.Talk( GPIB_ADDRESS, fileName.str().c_str());
            
            fileName.str("");
            fileName << "FILESystem:MKDir \"F:" << folderName << "/" << channel << "/" << (*it).name << "clamp_to_no_clamp" << "\"" ;
            GPIB.Talk( GPIB_ADDRESS, fileName.str().c_str());
        }
    } 
}
void TDS7154B_control::generateGenericFolderStructure( std::string date, std::string serialNumber )
{
    std::ostringstream fileName;

    fileName.str("");
    fileName << "FILESystem:MKDir \"F:" << serialNumber << "\"";
    GPIB.Talk( GPIB_ADDRESS, fileName.str().c_str());
            
    fileName.str("");
    fileName << "FILESystem:MKDir \"F:" << serialNumber << "/" << date << "\"";
    GPIB.Talk( GPIB_ADDRESS, fileName.str().c_str());
}

std::string TDS7154B_control::retrieveTimeStamp( )
{
    time_t t = time(0);   // get time now
    struct tm  now;
    localtime_r( & t, &now );
    std::ostringstream timeStream;
    timeStream << (now.tm_year + 1900) << '_' << (now.tm_mon + 1) << '_'<<  now.tm_mday << "__"<<  now.tm_hour << '_'<<  now.tm_min; 
    std::string timeStamp = timeStream.str();
    
    std::cout << timeStamp << std::endl;
    return timeStamp;
}
    
