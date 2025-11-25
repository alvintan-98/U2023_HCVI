
//*****************************************************************************
//
// Revision Information
//
// $Revision: 3 $
// $Date: 2/28/03 4:27p $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CDP96DiagUtil.h $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2003
//
// Version:       1.0
//
// Date:          May 30, 2003
//
// Author:        KLadwig
//
// Description:   This header contains the declarations for the class
//                CSCDP96DiagUtil.
//
//
//_____________________________________________________________________________
//


#ifndef  CDP96DiagUtil_h
#define  CDP96DiagUtil_h


#include "DPIN96CardImp.h"


class CSCDP96DiagUtil{
   public:

   //##ModelId=4096C8720097
      CSCDP96DiagUtil();

      ////////////////////////////////////////////////////////////////////////////////
      //
      // CSCDiagUtil::setAdcMuxSelect( )
      //
      // Description: This Function will close specified ADC mux input relay closure.
      //
      //
      //
      // Arguments:
      //    INPUT:   int   psIndex - 16 bit data value to specify relay closure
      //          CSCDPIN96CardImp *padr -  pointer to board object
      //
      //
      ///
      //    OUTPUT:
      //
      //
      // Return Value:  void
      //
      // Comments:
      //
      ////////////////////////////////////////////////////////////////////////////////
      //##ModelId=4096C87200AC
   static void dp96SetAdcMuxSelect( csc::UINT32 psIndex, CSCDPIN96CardImp* padr );

      ////////////////////////////////////////////////////////////////////////////////
      //
      // CSCDiagUtil::connectLoadResToCalBus( )
      //
      // Description:   This function will connect or disconnect the load resistors
      //             to the the Cal Bus on the SDC board.
      //
      // Arguments:
      //    INPUT:
      //          whitchConnection - which load resistor relays to close
      //          *padr    - board object pointer
      //
      //    OUTPUT:
      //
      //
      // Return Value;  void
      //
      // Comments:
      //
      ////////////////////////////////////////////////////////////////////////////////
      //##ModelId=4096C87200B7
      static void dp96ConnectLoadResToCalBus( int whichConnection, CSCDPIN96CardImp* padr );



      ////////////////////////////////////////////////////////////////////////////////
      //
      // CSCDiagUtil::setCpuSvRelay( )
      //
      // Description:   This function will open or close the SV relay on the SDC board.
      //
      // Arguments:
      //    INPUT:
      //          status - RELAY_CLOSE or RELAY_OPEN
      //          *padr    - board object pointer
      //
      //    OUTPUT:
      //
      //
      // Return Value;  void
      //
      // Comments:
      //
      ////////////////////////////////////////////////////////////////////////////////

      //##ModelId=4096C87200C2
      static void dp96CloseCpuSvRelay( csc::UINT32 testPin, CSCDPIN96CardImp* padr );


      ////////////////////////////////////////////////////////////////////////////////
      //
      // CSCDiagUtil::cpuCalFToPin( )
      //
      // Description:   This function will close the relays SV-0/1 and En-Ext_Force
      //             0/1 to make a connection from the DUT to the PATE CALF output
      //             of the odd or even pins.
      //
      //
      //
      // Arguments:
      //    INPUT:   testPin  -  which pin (0 - 127)
      //             grpNo -  which pin group number (0 - 128)
      //             *padr    -  board object pointer
      //             path  -  RELAYS_OPEN or RELAYS_CLOSE
      //
      //    OUTPUT:  NA
      //
      //
      // Return Value; void
      //
      // Comments:
      //
      ////////////////////////////////////////////////////////////////////////////////
      //##ModelId=4096C87200DF
      static void cpuCalFToPin(int testPin, csc:: UINT32 grpNo, LTXC::Core::InstrumentInfo const * instInfo, int path );



      ////////////////////////////////////////////////////////////////////////////////
      //
      // CSCDiagUtil::setVref( )
      //
      // Description:   This function will load a voltage value to the desginated DAC(s).
      //
      //
      //
      // Arguments:
      //    INPUT:   vRefNum     - number representation of reference DACS VIL,
      //                         VIH, VTH, VCA, VCB, VCA_PPMU, VCB_PPMU, V-FV,
      //                         V-FI, V-CL-Hi, V-CL-Lo.
      //
      //             testPin     - which pin number (0-127)
      //             rvoltage - reference voltage value
      //             range    - voltage range
      //             *padr       - board object pointer
      //
      //    OUTPUT:  NA
      //
      //
      // Return Value; void
      //
      // Comments:
      //
      ////////////////////////////////////////////////////////////////////////////////
      //##ModelId=4096C87200F2
   static void dp96SetDAC( int vRefNum, csc:: UINT32 testPin, double value, double range, CSCDPIN96CardImp* padr );


      ////////////////////////////////////////////////////////////////////////////////
      //
      // CSCDiagUtil::diagReset( )
      //
      // Description: This Function will reset the PMU relay registers.
      //
      //
      //
      // Arguments:| SDC_LPE_OFFSET
      //    INPUT:   int   type - which reset registers, gemini,drv &
      //             comparator dacs, and analog.
      //             CSCDPIN96CardImp *padr -  pointer to board object
      //
      //
      //    OUTPUT: NA
      //
      //
      // Return Value:  void
      //
      // Comments: failData
      //
      ////////////////////////////////////////////////////////////////////////////////
      //##ModelId=4096C8720107
      static  void dp96DiagReset(  csc::UINT32 type, CSCDPIN96CardImp* padr );



      ////////////////////////////////////////////////////////////////////////////////
      //
      // CSCDcRefDiagController::PPmuSetExtForce( )
      //
      // Description: This Function will set the PMU Ext/Force Sense register
      //
      //
      //
      // Arguments:
      //    INPUT:   int   pinGroup - which pin group(0-128)
      //             int   data  - OR'd 16 bit data configuration value
      //             CSCDPIN96CardImp *padr -  pointer to board object
      //
      //
      //    OUTPUT:  NA
      //
      //
      // Return Value:  void
      //
      // Comments:
      //
      ////////////////////////////////////////////////////////////////////////////////
      //##ModelId=4096C8720119
      static void dp96PPmuSetExtForce( csc::UINT32 testPin, csc::UINT32 data, CSCDPIN96CardImp* padr );


      ////////////////////////////////////////////////////////////////////////////////
      //
      // CSCDiagUtil::setPPmuConfig( )
      //
      // Description: This Function will set the PMU configuration register
      //
      //
      //
      // Arguments:
      //    INPUT:   int   pinGroup - which pin group(0-128)
      //             int   data  - OR'd 16 bit data configuration value
      //             CSCDPIN96CardImp *padr -  pointer to board object
      //
      //
      //    OUTPUT:  NA
      //
      //
      // Return Value:  void
      //
      // Comments:
      //
      ////////////////////////////////////////////////////////////////////////////////
      //##ModelId=4096C8720124
      static void dp96SetPPmuConfig( int testPin, int data, CSCDPIN96CardImp* padr );


      ////////////////////////////////////////////////////////////////////////////////
      //
      // CSCDiagUtil::closePMUGroupRelay( )
      //
      // Description: This Function is used to close PMU relays that contain a group
      //              of 16 channels. it will only close the relay group for which
      //              the specified channel is contained in. Only 1 set of relays
      //              are closed at one time.
      //
      //
      //
      //
      // Arguments:
      //    INPUT:   int testPin  - which test pin in group of 16
      //            CSCDPIN96CardImp - class object of the board
      //
      //    OUTPUT:
      //
      //
      // Return Value:  void
      //
      // Comments:
      //
      ////////////////////////////////////////////////////////////////////////////////
   //##ModelId=4096C8720137
      static void dp96ClosePMUGroupRelay( csc:: UINT32 testPin, CSCDPIN96CardImp* padr ) ;


   ////////////////////////////////////////////////////////////////////////////////
   //
   // CSCDP96DiagUtil::connectDrvToBusCpuMode( )
   //
   // Description: This Function will close all CPU paths from friver to PMU bus
   //
   //
   //
   // Arguments:
   //    INPUT:  csc::UINT32  pin
   //            CSCDPIN96CardImp *padr -  pointer to board object
   //
   //
   ///
   //    OUTPUT:
   //
   //
   // Return Value:  void
   //
   // Comments:
   //
   ////////////////////////////////////////////////////////////////////////////////
   //##ModelId=4096C8720189
   static void connectDrvToBusCpuMode( csc::UINT32 channel, CSCDPIN96CardImp* p_adr );



   ////////////////////////////////////////////////////////////////////////////////
   //
   // CSCDP96DiagUtil::disConnectDrvToBusCpuMode( )
   //
   // Description: This Function will open all CPU paths from friver to PMU bus
   //
   //
   //
   // Arguments:
   //    INPUT:  csc::UINT32  pin
   //            CSCDPIN96CardImp *padr -  pointer to board object
   //
   //
   ///
   //    OUTPUT:
   //
   //
   // Return Value:  void
   //
   // Comments:
   //
   ////////////////////////////////////////////////////////////////////////////////
   //##ModelId=4096C872019B
   static void disConnectDrvToBusCpuMode( csc::UINT32 channel, CSCDPIN96CardImp* p_adr );




   ////////////////////////////////////////////////////////////////////////////////
   //
   // CSCDP96DiagUtil::connectTestNCalToMonitor( )
   //
   // Description: This Function will connect test&Cal to monitor
   //
   //
   //
   // Arguments:
   //    INPUT:  csc::UINT32  pin
   //            CSCDPIN96CardImp *padr -  pointer to board object
   //
   //
   ///
   //    OUTPUT:
   //
   //
   // Return Value:  void
   //
   // Comments:
   //
   ////////////////////////////////////////////////////////////////////////////////
   //##ModelId=4096C87201A6
   static void connectTestNCalToMonitor( csc::UINT32 channel, CSCDPIN96CardImp* p_adr );


   ////////////////////////////////////////////////////////////////////////////////
   //
   // CSCDP96DiagUtil::connectMeasVtoMonitor( )
   //
   // Description: This Function will close all vmeas paths to monitor
   //
   //
   //
   // Arguments:
   //    INPUT:  csc::UINT32 channel
   //            CSCDPIN96CardImp *padr -  pointer to board object
   //
   //
   ///
   //    OUTPUT:
   //
   //
   // Return Value:  void
   //
   // Comments:
   //
   ////////////////////////////////////////////////////////////////////////////////
      //##ModelId=4096C87201C3
   static void connectMeasVtoMonitor( csc::UINT32 channel, CSCDPIN96CardImp* p_adr );

       ////////////////////////////////////////////////////////////////////////////////
      //
      // CSCDP96DiagUtil::disableMonitorAllChan( )
      //
      // Description: This Function will  disable monitor for all channels
      //
      //
      //
      // Arguments:
      //    INPUT:
      //            CSCDPIN96CardImp *padr -  pointer to board object
      //
      //
      ///
      //    OUTPUT:
      //
      //
      // Return Value:  void
      //
      // Comments:
      //
      ////////////////////////////////////////////////////////////////////////////////
    //##ModelId=4096C87201D8
   static void disableMonitorAllChan(  CSCDPIN96CardImp* p_adr );

   //##ModelId=40A8FA1201F5
   static void resetFiFo( CSCDPIN96CardImp* p_adr );




   //##ModelId=40C9C6930125
   static void dp96SetAllDAC( int vRefNum, double value, double range, CSCDPIN96CardImp* padr );

   //##ModelId=4096C87201F6
      ~CSCDP96DiagUtil();

//
// readVenusSensor - Read the temperature on the Venus sensor of the
//                   specified dpin channel. Perform averaging on the result
//                   with the specified numAvgs. The first call on any sensor
//                   of a DPIN will need extra setups.
//
    static void readVenusSensor(CSCDPIN96CardImp *dpin,
                                int channel, int numAvgs,
                                double &temperature,
                                bool setup=true);
//
// readPCBSensors - Read the temperature on the specified PCB dpin sensors.
//                  Perform averaging on the result with the specified
//                  numAvgs. The result will be set to -999.0 if the
//                  temperature is failed to be read.
//
    static void readPCBSensor(CSCDPIN96CardImp *dpin,
                              int sensor, int numAvgs,
                              double &temperature);
};



extern csc::UINT32 regPatternArray[];



#endif   //CDP96DiagUtil_h

