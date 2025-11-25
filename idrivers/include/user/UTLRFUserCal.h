////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Katie Levis (kgraham)
// Module:      UTLRFUserCal.h
// Created:     May 2, 2011
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              05/2/11   KL  Initial implementation kgraham_UOXRF_134126

//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/idrivers/include/user/UTLRFUserCal.h
//
////////////////////////////////////////////////////////////////////////////////
#pragma once
#include <string>
#include <list>
#include <set>
#include <map>
#include <vector>
#include "PinVars.h"
#include "UnsignedVars.h"
#define UTL_RF_MAX_NUM_PORTS 32

namespace UTL
{

typedef double FACTOR_TYPE;

typedef std::vector<FACTOR_TYPE> sParameterData;

typedef std::map<double,sParameterData> s2pData;

typedef s2pData::iterator  s2pMapIter; 




 

/** @file
@brief Defines RF User S-Parameter driver API calls */

/** @addtogroup RF_ENUMS
    @{
	@brief Defines @ref RF_ENUMS "RF API Enums"
    */
enum RF_SPARAMETER
{
  RF_S11,
  RF_S21,
  RF_S12,
  RF_S22,
};


enum RF_USER_CAL_FORMAT
{
  RF_MA,  ///< linear magnitude angle polar
  RF_RI,  ///< cartesian real, imaginary
  RF_DB,  ///< log magnitude angle polar
};

enum RF_USER_DATA_FORMAT
{
	RF_REAL,  ///< cartesian real
	RF_IMAG,  ///< cartesian imaginary
	RF_MAG,   ///< linear magnitude
	RF_ANG,   ///< linear angle
	RF_MA_PAIR, ///< linear magnitude angle polar pair
	RF_RI_PAIR  ///< cartesian real, imaginary pair
};
/** @} */

  struct s2pInfo
  {
    std::string freqUnits;
    RF_USER_CAL_FORMAT format;
    double referenceResistance;
  };



class RFUserCal{


/** @addtogroup RF_S2P_USER_CAL
    @{
    
   These APIs allow the user to load and write S2P user calibration
   factors for vector measurements from a file path. The format
   (mag/angle vs. real/img) is detected automatically at read time and
   specified by the user at write time.

   The calibration object is loaded into the driver by passing it to
   @ref UTL_RF::SetUserCal() "RF.SetUserCal(myRFUserCalObject)".
           
  @sa

  - <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=DragonRF&topic=section_RFSParamCalSetup">RF S-Parameter Calibration</a>
 
  @note Refer to the Touchstone File Format Specification Version 1.0 for information about the supported syntax for Write() and Load().
    
    */
     // Hyper link replaced by text in note <a href="http://vhdl.org/ibis/connector/touchstone_spec11.pdf">TouchStone File Format Specification</a> used for files to Write() and Load().
     
public:

  // Construct the object for a given number of frequencies:
	/** 
      @par Synopsis

      - RFUserCal myRFUserCal(PinML pins, const UnsignedS mux_lines = 1, const BoolS& facing_rf_port = true);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
        @endrow
        @startrow
           @cell{ PinML pins }
           @cell{ I }
           @cell{ DragonRF pins }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ UnsignedS mux_lines }
           @cell{ I }
           @cell{ Unsigned integer }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

     Construct a new RFUserCal Object.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
          @cell{ PinML pins }
          @cell{ Pins to be used in the RFUserCal object. }
        @endrow
        @startrow
          @cell{ UnsignedS mux_lines }
          @cell{ The maximum number of mux lines.  This allows for independent storage and management of cal factors for each line of a fanout/fanin on the loadboard. This parameter is optional.  The default value is 1, indicating that the mux is not in use. }
        @endrow
	@startrow
          @cell{ BoolS& facing_rf_port }
          @cell{ The direction of the S parameters in the user network. This parameter is optional. The default value is true, which expects the S11 of the user network to be facing the RF port. }
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
RFUserCal calObj (msr_pins);
RFUserCal calObj2 (msr_pins, 4);
      @endcode

      @par See Also
              
      - ~RFUserCal() - destructor
      - SelectMuxLine() - select the data for a given mux line
*/
  RFUserCal (const PinML& pins, const UnsignedS mux_lines = 1, const BoolS& facing_rf_port = true);
  RFUserCal (const PinML& pins, const UnsignedS mux_lines, const BoolS1D& facing_rf_port);

  // Construct the object for reading from file:
  // Destruct the object:
      
      /**
      @par Synopsis

      - ~RFUserCal();

      @starttable
        @startrow
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
        @endrow
        @startrow
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

     Destructor for the RFUserCal Object.

     @par See Also
              
      - RFUserCal() - constructor
     */
  ~RFUserCal();

  // Load and write from a file path. The format (mag/angle vs. 
  // real/img) is detected automatically at read time and specified
  // by the user at write time.
  // 
  /** 
      @par Synopsis

      - myRFUserCal.Load(file_path);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
        @endrow
        @startrow
           @cell{ char* File Path }
           @cell{ I }
           @cell{ Directory of .s2p files }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

     Load all .s2p User Cal objects from the given file path into the
	 RFUserCal object. Files loaded will have the format "RF_#.s2p", where #
	 is the RF port number. If mux_lines is greater than 1, the file name will
	 have the format "RF_#_#.s2p", where the first # is the RF port number and
	 the second # is the currently selected mux line.

     Data format is determined when reading the file in the option line.
	 Files follow the Touchstone File Format Specification Version 1. Formats supported are:
	 - DB for decibel-angle (Decibel = 20 x log<sub>10</sub> magnitude)
	 - MA for magnitude-angle
	 - RI for real-imaginary 
	
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
          @cell{ File Path }
          @cell{ Path to the folder containing all the .s2p files to be used. }
        @endrow
      @endtable

      @par Errors

      The errorTool will pop up if there is any trouble reading from the
      specified directory.

      @par Examples

      @code
RFUserCal calObj (msr_pins);
calObj.Load("/u/jake/myS2Pfiles/");
      @endcode

      @par See Also
              
      - Write() - write the calfactors to the file.
*/
  void Load (const char* file_path);

      /**
      @par Synopsis

      - myRFUserCal.Write (file_path, format, preservePinDirection);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
        @endrow
        @startrow
           @cell{ File Path }
           @cell{ I }
           @cell{ Directory of .s2p files }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ #RF_USER_CAL_FORMAT format }
           @cell{ I }
           @cell{ #RF_MA, #RF_RI, or #RF_DB }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
	@startrow
           @cell{ BoolS preservePinDirection }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

	  Write data from the RFUserCal object into .S2P files at the designated
	  file path. Creates a file for each channel containing data, ranging from
	  RF_1.s2p to RF_32.s2p. 

      If mux_lines is greater than 1, the file name will have the format
 	  "RF_#_#.s2p", where the first # is the RF port number and the second #
 	  is the currently selected mux line, for example RF_1_1.s2p or
 	  RF_32_4.s2p.

      The data is written in the specified format.  

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
          @cell{ File Path }
          @cell{ Path to the destination folder. }
        @endrow
        @startrow
          @cell{ format}
          @cell{ Format of data to be written: #RF_RI\, #RF_MA or #RF_DB}
        @endrow
	@startrow
          @cell{ preservePinDirection }
          @cell{ If any pins were specified to be inverted in the constructor (facing_rf_port = false), determines whether to write back the S parameters in the direction of the file loaded or in the direction used internally (facing RF
	  port). Default is true, which will return S parameters in the same direction they were loaded. }
        @endrow
      @endtable

      @par Errors

      The errorTool will pop up if there is any trouble writing to the
      specified directory.

      @par Examples

      @code
RFUserCal calObj (msr_pins);
calObj.Load("/u/jake/myS2Pfiles/"); //we have loaded here RF_1.s2p and RF_32.s2p
calObj.SetReal(...); //using SetReal, we change a value in the datamap for channel 1
//the call bellow will write RF_1.s2p and RF_32.s2p into the path, including the change made with the SetReal call above in RF_1
calObj.Write("/u/jake/outputS2PFiles", RF_RI);
      @endcode

      @par See Also
              
      - Load() - read the file contents into the calibration object.
*/
  void Write (const char * file_path, RF_USER_CAL_FORMAT format, const BoolS& preservePinDirection = true);

  // Access the cal factors for given site, pin index, test and 
  // filter frequencies:
  // 
   /** 
      @par Synopsis

      - myRFUserCal.SetMagnitude(site, pin_index, test_freq, parameter, mag);
      - myRFUserCal.SetAngle    (site, pin_index, test_freq, parameter, angle);
      - myRFUserCal.SetReal     (site, pin_index, test_freq, parameter, real);
      - myRFUserCal.SetImaginary(site, pin_index, test_freq, parameter, img);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
        @endrow
        @startrow
           @cell{ SITE site }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ UnsignedS pin index}
           @cell{ I }
           @cell{ Index into the pin list, < Pins.GetNumPins() }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS Frequency }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ #RF_SPARAMETER parameter }
           @cell{ I }
           @cell{ #RF_S11, #RF_S21, #RF_S12, or #RF_S22 }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS value }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

      Sets a particular User Cal factor in the RFUserCal object data map.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
          @cell{ site }
          @cell{ Site of the pin being used }
        @endrow
        @startrow
          @cell{ pin index }
          @cell{ Pin index involved in this Cal assignment }
        @endrow
        @startrow
          @cell{ Frequency  }
          @cell{ Frequency the cal factor is used with }
        @endrow
        @startrow
          @cell{ parameter }
          @cell{ RF parameter to use the cal factor with, #RF_S11, #RF_S21, #RF_S12, or #RF_S22}
        @endrow
        @startrow
          @cell{ value }
          @cell{ The value being set in the cal data map }
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
RFUserCal calObj (msr_pins);
calObj.Load("/u/jake/myS2Pfiles/");      
calObj.SetAngle(SITE_1, 0, 5e7, RF_S11, 0.23);
      @endcode

      @par See Also
              
      - SetMagnitude() - sets the polar magnitude value
      - SetAngle() - sets the polar angle value
      - SetReal() - sets the real value
      - SetImaginary() - sets the imaginary value
      - GetMagnitude() - gets the polar magnitude value
      - GetAngle() - gets the polar angle value
      - GetReal() - gets the real value
      - GetImaginary() - gets the imaginary value
*/

/**
  
  @par Implementation Example of UserCal
  
  @code
  TMResultM ReturnLoss (PinML RFPins, FloatS InputPower, FloatS Freq, FloatS RBW, IntS Average, FloatS Delay, BoolS debugMode)
{
       BoolS              enableTiming("TestTimeProfile");
       StringS            CalFactorPath(SYS.GetProgramPath() + "../CalFactor");
       StringS            rfSetup((StringS) __func__);
       static BoolS       firstRun(true);
       PinM               RFSRC(RFPins[0]);
       PinM               RFMEA(RFPins[1]);
       FloatM1D           Spara;
       FloatM1D           SparawCal;
       FloatM1D           s11RL_sim(99,99);
       FloatM1D           s11RLwCal_sim(99,99);
       RFUserCal          UsrCal(RFPins);         // Assign RFUserCal to Measure Port
       TMResultM          result(TM_NOTEST);
       static FloatS      tt1(0), tt2(0);
        
       Sites savedSites = ActiveSites;
 
       if (firstRun)
       {
          // Load S2P file into Driver
          UsrCal.Load(CalFactorPath);                       // Assign S2P file location
          RF.SetUserCal(UsrCal);                            // Load S2P file into Unison
          for (SiteIter c = ActiveSites.Begin(); !c.End(); ++c)     
                                                // Create RF Setup for Vector measurement
          {
              RunTime.SetActiveSites(*c);
              RF.DefineSetup(rfSetup, RFSRC, RFMEA, RF_MEASURE_VECTOR); //RF_MEASURE_VECTOR
              RF.ResolveSetup (rfSetup);
          }
          RunTime.SetActiveSites(savedSites);
          firstRun = false;
       }

       UsrCal.turnOn();                                           // Enable User Cal
       for (SiteIter c = ActiveSites.Begin(); !c.End(); ++c)
       {
          RunTime.SetActiveSites(*c);

          RF.SelectSetup  (rfSetup);                     // Take 2 port Vector Measurement
          RF.SetMeasure2PortVector    (RFSRC, RFMEA, InputPower, Freq, RBW, Average);
          RF.Prepare();
          TIME.Wait                   (Delay);
          RF.StartMeasure             (RFSRC);
          RF.Read2PortVector          (RFSRC, RFMEA, RF_VECTOR_LOG_POLAR, RF_DATA_CALIBRATED, SparawCal, s11RL_sim);
          // RF.Read2PortVector          (RFSRC, RFMEA, RF_VECTOR_LOG_POLAR, RF_DATA_RAW, SparawCal, UTL_VOID);
          // Using RF_DATA_RAW will ignore any calibrated data including user's
       }
       RunTime.SetActiveSites(savedSites);


       DLOG.Text(" With De-Embedded Factor");                   // Report Results
       DLOG.Value(RFMEA, SparawCal[0], -50, 0, "dB", "S11", UTL_VOID, UTL_VOID, UTL_VOID, ER_DONT_CARE, true);
       DLOG.Value(RFMEA, SparawCal[1], -180, 180, "degree", "S11 Phase", UTL_VOID, UTL_VOID, UTL_VOID, ER_DONT_CARE, true);
       DLOG.Value(RFMEA, SparawCal[2], -5, 0, "dB", "S12", UTL_VOID, UTL_VOID, UTL_VOID, ER_DONT_CARE, true);
       DLOG.Value(RFMEA, SparawCal[3], -180, 180, "degree", "S12 Phase", UTL_VOID, UTL_VOID, UTL_VOID, ER_DONT_CARE, true);
       DLOG.Value(RFMEA, SparawCal[4], -5, 0, "dB", "S21", UTL_VOID, UTL_VOID, UTL_VOID, ER_DONT_CARE, true);
       DLOG.Value(RFMEA, SparawCal[5], -180, 180, "degree", "S21 Phase", UTL_VOID, UTL_VOID, UTL_VOID, ER_DONT_CARE, true);
       DLOG.Value(RFMEA, SparawCal[6], -50, 0, "dB", "S22", UTL_VOID, UTL_VOID, UTL_VOID, ER_DONT_CARE, true);
       DLOG.Value(RFMEA, SparawCal[7], -180, 180, "degree", "S22 Phase", UTL_VOID, UTL_VOID, UTL_VOID, ER_DONT_CARE, true);

       return result;
      
}
@endcode
  
  */
  void SetMagnitude 	(SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS mag);
  

  /** See @ref SetMagnitude(). The angle setting is in degrees. */
void SetAngle 		(SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS angle);

/** See @ref SetMagnitude() */
  void SetReal 			(SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS real);

/** See @ref SetMagnitude() */
  void SetImaginary 	(SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS img);


      /**
      @par Synopsis

        - FloatS myValue = myRFUserCal.GetMagnitude(site, pin_index, test_freq, parameter);
        - FloatS myValue = myRFUserCal.GetAngle(site, pin_index, test_freq, parameter);
        - FloatS myValue = myRFUserCal.GetReal(site, pin_index, test_freq, parameter);
        - FloatS myValue = myRFUserCal.GetImaginary(site, pin_index, test_freq, parameter);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
        @endrow
        @startrow
           @cell{ SITE site }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ UnsignedS pin index}
           @cell{ I }
           @cell{ Index into the pin list, < Pins.GetNumPins() }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS Frequency }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ #RF_SPARAMETER parameter }
           @cell{ I }
           @cell{ #RF_S11, #RF_S21, #RF_S12, or #RF_S22 }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ O }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

Gets a particular User Cal factor from the RFUserCal object data map.
      
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
          @cell{ site }
          @cell{ Site of the pin being used }
        @endrow
        @startrow
          @cell{ pin index }
          @cell{ Pin index involved in this Cal assignment }
        @endrow
        @startrow
          @cell{ Frequency  }
          @cell{ Frequency the cal factor is used with }
        @endrow
        @startrow
          @cell{ parameter }
          @cell{ RF parameter to use the cal factor with, one of #RF_SPARAMETER}
        @endrow
        @startrow
          @cell{ Return }
          @cell{ The value being gotten from the cal data map }
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
RFUserCal calObj (msr_pins);
calObj.Load("/u/jake/myS2Pfiles/");      
FloatS realVal = calObj.GetReal(SITE_1, 0, 6e7, RF_S21);
      @endcode

      @par See Also
              
      - SetMagnitude() - sets the polar magnitude value
      - SetAngle() - sets the polar angle value
      - SetReal() - sets the real value
      - SetImaginary() - sets the imaginary value
      - GetMagnitude() - gets the polar magnitude value
      - GetAngle() - gets the polar angle value
      - GetReal() - gets the real value
      - GetImaginary() - gets the imaginary value
*/
  FloatS GetMagnitude(SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter);

  /** See @ref GetMagnitude(). The angle setting is in degrees. */
  FloatS GetAngle 	(SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter);

  /** See @ref GetMagnitude() */
  FloatS GetReal 	(SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter);

  /** See @ref GetMagnitude() */
  FloatS GetImaginary(SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter);

       /**
      @par Synopsis

      - myRFUserCal.SetMAPair (site, pin_index, test_freq, parameter, mag, ang);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
        @endrow
        @startrow
           @cell{ SITE site }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ UnsignedS pin index}
           @cell{ I }
           @cell{ Index into the pin list, < Pins.GetNumPins() }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS Frequency }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ #RF_SPARAMETER parameter }
           @cell{ I }
           @cell{ #RF_S11, #RF_S21, #RF_S12, or #RF_S22 }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS mag }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS ang }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

Sets a particular User Cal complex factor to the RFUserCal object data map. If the map is in a different format, converts the pair       *
before.
      
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
          @cell{ site }
          @cell{ Site of the pin being used }
        @endrow
        @startrow
          @cell{ pin index }
          @cell{ Pin index involved in this Cal assignment }
        @endrow
        @startrow
          @cell{ Frequency  }
          @cell{ Frequency the cal factor is used with }
        @endrow
        @startrow
          @cell{ parameter }
          @cell{ RF parameter to use the cal factor with, one of #RF_SPARAMETER}
        @endrow
        @startrow
          @cell{ mag }
          @cell{ The Magnitude value being set. }
        @endrow
        @startrow
          @cell{ ang }
          @cell{ The Angle value being set, in degrees. }
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
RFUserCal calObj (msr_pins);
calObj.Load("/u/jake/myS2Pfiles/");      
FloatS1D riPair = calObj.GetRIPair(SITE_1, 0, 6e7, RF_S21);
printf("RI PAIR- real: %f, imaginary: %f ", riPair[0], riPair[1]);
      @endcode

      @par See Also

      - SetRIPair() - sets the real-imaginary pair values
      - GetMAPair() - gets the magnitude-angle pair values
      - GetRIPair() - gets the real-imaginary pair values
*/
  void SetMAPair (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS mag, FloatS ang);

  /** See @ref SetMAPair() */
       /**
      @par Synopsis

      - myRFUserCal.SetRIPair (site, pin_index, test_freq, parameter, real, imag);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
        @endrow
        @startrow
           @cell{ SITE site }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ UnsignedS pin index}
           @cell{ I }
           @cell{ Index into the pin list, < Pins.GetNumPins() }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS Frequency }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ #RF_SPARAMETER parameter }
           @cell{ I }
           @cell{ #RF_S11, #RF_S21, #RF_S12, or #RF_S22 }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS real }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS imag }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

Sets a particular User Cal complex factor to the RFUserCal object data map. If the map is in a different format, converts the pair       *
before.
      
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
          @cell{ site }
          @cell{ Site of the pin being used }
        @endrow
        @startrow
          @cell{ pin index }
          @cell{ Pin index involved in this Cal assignment }
        @endrow
        @startrow
          @cell{ Frequency  }
          @cell{ Frequency the cal factor is used with }
        @endrow
        @startrow
          @cell{ parameter }
          @cell{ RF parameter to use the cal factor with, one of #RF_SPARAMETER}
        @endrow
        @startrow
          @cell{ real }
          @cell{ The Real value being set }
        @endrow
        @startrow
          @cell{ imag }
          @cell{ The Imaginary value being set }
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
RFUserCal calObj (msr_pins);
calObj.Load("/u/jake/myS2Pfiles/");      
FloatS1D riPair = calObj.GetRIPair(SITE_1, 0, 6e7, RF_S21);
printf("RI PAIR- real: %f, imaginary: %f ", riPair[0], riPair[1]);
      @endcode

      @par See Also

      - SetMAPair() - sets the magnitude-angle pair values
      - GetMAPair() - gets the magnitude-angle pair values
      - GetRIPair() - gets the real-imaginary pair values
*/
  void SetRIPair (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS real, FloatS imag);

      /**
      @par Synopsis

      - FloatS1D myPair = myRFUserCal.GetRIPair (site, pin_index, test_freq, parameter);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
        @endrow
        @startrow
           @cell{ SITE site }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ UnsignedS pin index}
           @cell{ I }
           @cell{ Index into the pin list, < Pins.GetNumPins() }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS Frequency }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ #RF_SPARAMETER parameter }
           @cell{ I }
           @cell{ #RF_S11, #RF_S21, #RF_S12, or #RF_S22 }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

Gets a particular User Cal complex factor from the RFUserCal object data map. 
      
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
          @cell{ SITE site }
          @cell{ Site of the pin being used }
        @endrow
        @startrow
          @cell{ UnsignedS pin index }
          @cell{ Pin index involved in this Cal assignment }
        @endrow
        @startrow
          @cell{ FloatS Frequency  }
          @cell{ Frequency the cal factor is used with }
        @endrow
        @startrow
          @cell{ parameter }
          @cell{ RF parameter to use the cal factor with, one of #RF_SPARAMETER}
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
RFUserCal calObj (msr_pins);
calObj.Load("/u/jake/myS2Pfiles/");      
FloatS1D riPair = calObj.GetRIPair(SITE_1, 0, 6e7, RF_S21);
printf("RI PAIR- real: %f, imaginary: %f ", riPair[0], riPair[1]);
      @endcode

      @par See Also

      - SetMAPair() - sets the magnitude-angle pair values
      - SetRIPair() - sets the real-imaginary pair values
      - GetMAPair() - gets the magnitude-angle pair values
*/
  FloatS1D GetRIPair (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter);

      /**
      @par Synopsis

      - FloatS1D myPair = myRFUserCal.GetMAPair (site, pin_index, test_freq, parameter);

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
        @endrow
        @startrow
           @cell{ SITE site }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ UnsignedS pin index}
           @cell{ I }
           @cell{ Index into the pin list, < Pins.GetNumPins() }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ FloatS Frequency }
           @cell{ I }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ #RF_SPARAMETER parameter }
           @cell{ I }
           @cell{ #RF_S11, #RF_S21, #RF_S12, or #RF_S22 }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

      @par Description

Gets a particular User Cal complex factor from the RFUserCal object data map. 
      
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
          @cell{ site }
          @cell{ Site of the pin being used }
        @endrow
        @startrow
          @cell{ pin index }
          @cell{ Pin index involved in this Cal assignment }
        @endrow
        @startrow
          @cell{ Frequency  }
          @cell{ Frequency the cal factor is used with }
        @endrow
        @startrow
          @cell{ parameter }
          @cell{ RF parameter to use the cal factor with, #RF_S11, #RF_S21, #RF_S12, or #RF_S22}
        @endrow
      @endtable

      @par Errors

      None.

      @par Examples

      @code
RFUserCal calObj (msr_pins);
calObj.Load("/u/jake/myS2Pfiles/");      
FloatS1D maPair = calObj.GetMAPair(SITE_1, 0, 6e7, RF_S21);
printf("MA PAIR- magnitude: %f, angle: %f degrees", maPair[0], maPair[1]);
      @endcode

      @par See Also

      - SetMAPair() - sets the magnitude-angle pair values
      - SetRIPair() - sets the real-imaginary pair values
      - GetRIPair() - gets the real-imaginary pair values
*/
  FloatS1D GetMAPair (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter);


  /**
      @par Synopsis
      
      - FloatS1D Freqs = myRFUserCal.GetFrequencyList(site, pin_index)

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
        @endrow
        @startrow
           @cell{ SITE site }
           @cell{ I }
           @cell{ Which site }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
        @startrow
           @cell{ UnsignedS pin_index}
           @cell{ I }
           @cell{ Index into the pin list, < Pins.GetNumPins() }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable
   
     @par Description

     Gets the list of calibration frequencies being used.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
          @cell{ site }
          @cell{ Site of the pin being used }
        @endrow
        @startrow
          @cell{ pin_index }
          @cell{ Pin index involved in this Cal assignment }
        @endrow
      @endtable

      @par Errors

      None.
                   
      @par Examples

      @code
RFUserCal calObj (msr_pins);
calObj.Load("/u/jake/myS2Pfiles/");      
FloatS1D freqList = calObj.GetFrequencyList(SITE_1, 0);
      @endcode
                   
  */
FloatS1D GetFrequencyList(SITE site, UnsignedS pin_index);


  /**
      @par Synopsis
      
      - myRFUserCal.turnOff()
   
      @starttable
        @startrow
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
        @endrow
        @startrow
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable

     @par Description

  Turns off this RFUserCal object, leading to no S2P user calibration.

  @par Examples

      @code
RFUserCal calObj (msr_pins);
calObj.turnOff()  // disable use of calfactors  
      @endcode

      @par See Also

      - turnOn() - enable use of calfactors
      - isOn() - queries calfactors enabled or disabled
                   
  */
  void turnOff();

  /**
      @par Synopsis
      
      - myRFUserCal.turnOn()

      @starttable
        @startrow
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
        @endrow
        @startrow
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable
   
     @par Description

  Turns on this RFUserCal object, allowing for S2P user calibration. The default is <i>on</i>.
                   
  @par Examples

      @code
RFUserCal calObj (msr_pins);
calObj.turnOn()  // enable use of calfactors  
      @endcode

      @par See Also

      - turnOff() - disable use of calfactors
      - isOn() - queries calfactors enabled or disabled
                   
  */
  void turnOn();


 /**
      @par Synopsis
      
      - bool myCalInUse = myRFUserCal.isOn() 

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
        @endrow
        @startrow
           @cell{ Return }
           @cell{ O }
           @cell{  }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable
     
     @par Description

  Checks the status of this RFUserCal object. The object is <i>on</i> by the default. 
                   
      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Return }
           @cell{ Returns true if the calibration object is on. }
        @endrow
      @endtable

      @par Examples

      @code
RFUserCal calObj (msr_pins);
bool Enabled = calObj.isOn()  // query use of calfactors  
      @endcode

      @par See Also

      - turnOff() - disable use of calfactors
      - turnOn() - enable use of calfactors
     
  */
  bool isOn();


  /**
      @par Synopsis
      
      - myRFUserCal.SelectMuxLine(line)   

      @starttable
        @startrow
           @header{ Argument }
           @header{ In/Out }
           @header{ Acceptable Values }
           @stackheaderDragonRF
           @stackheaderRF16
           @stackheaderRFNH
           @stackheaderRaven
           @stackheaderRedDragon
        @endrow
        @startrow
           @cell{ UnsignedS line }
           @cell{ I }
           @cell{ Mux line selection }
           @cell{ X }
           @emptycell
           @emptycell
           @cell{ X }
           @cell{ X }
        @endrow
      @endtable
   
     @par Description

  Selects the data set for the given mux line, or fanin/fanout.  All of the Set and Get functions will make use of this setting, allowing data to be managed independently for each line.  The default is 1.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ UnsignedS line }
           @cell{ The mux line of interest }
        @endrow
      @endtable

      @par Errors

      The errorTool will pop up if the argument is greater than the number of mux lines specified in the constructor.
                   
      @par Examples

      @code
RFUserCal calObj (msr_pins, 4);  // initialize to 4 mux lines
calObj.SelectMuxLine(3);   // select the 3rd of 4 mux lines
FloatS realVal3 = calObj.GetReal(SITE_1, 0, 6e7, RF_S21);  // returns data for 3rd mux line
calObj.SelectMuxLine(2);   // select the 2nd of 4 mux lines
FloatS realVal2 = calObj.GetReal(SITE_1, 0, 6e7, RF_S21);  // returns data for 2nd mux line
      @endcode

      @par See Also

      - RFUserCal() - constructor
                   
  */
  
  void SelectMuxLine(const UnsignedS line);
/** @} */

  FloatS1D GetRIPair (int chan, FloatS test_freq, RF_SPARAMETER parameter);

private:


  void initialize (const PinML& pins, const UnsignedS mux_lines, const BoolS1D& facing_rf_port);
  std::string getFormatStr(RF_USER_CAL_FORMAT format);
  RF_USER_CAL_FORMAT getFormatFromStr(std::string format);
  bool loadS2PDir(const char *s2pDir);
  bool parseFileName(std::string fileName, unsigned int &port, unsigned int &line);
  bool loadS2PFiles(const char *s2pDir);
  bool parseS2P(const char *fileName, unsigned int port, unsigned int mux_line);
  FloatS GetValue (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, RF_USER_DATA_FORMAT valueType);
  void SetValue (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS val, FloatS val2, RF_USER_DATA_FORMAT valueType);
  void convertS2PDataMap(RF_USER_CAL_FORMAT fromFormat, RF_USER_CAL_FORMAT toFormat);

  const PinML s2pPins;
  bool S2PPortList[UTL_RF_MAX_NUM_PORTS + 1];
  bool S2PPortIsFacingRF[UTL_RF_MAX_NUM_PORTS + 1];
  std::vector<s2pInfo> RFUserCalS2P;
  std::vector<std::vector<s2pData> > s2pDataMap;

  bool on;
  bool mux_mode;
  unsigned int mux_line;

  FloatS GetPowerOffset (SITE site, UnsignedS pin_index, FloatS test_freq);

  const PinML& getPins()
  {
	  return s2pPins;
  }

};


}
