#pragma once
//*******************************************************************
//
// Revision Information:
// $Revision:$
// $Date:$
// $Author: $
//
//*******************************************************************
//
//	$Workfile: DPIN96PlanetATE.h$
//
//-------------------------------------------------------------------
//
// Copyright (C) 2004 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	January 26, 2004
//
// Author: Karen Shi
//
// Description: Class CSCDPIN96PlanetATE declaration.
//              
// 01/26/04 KS  Created
// 08/24/06 EN  Add APIs to compatible with CPlanetATE (CR 82504)
// 
//******************************************************************


//##ModelId=4047E4C5013A
#ifndef __CSCDPIN96PLANETATE_H__
#define __CSCDPIN96PLANETATE_H__

#include <vector>
#include <map>

#include "CPateRegDef.h"
#include "CDPIN96RegDef.h"
#include "CscDmdApi.h"
#include "CBits.h"
#include "ResourceMapUtil.h"


#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"

class CSCSDPIN96Nvm;

const unsigned int DEFAULT_GAIN_COR = 0x7FFF;
const unsigned int DEFAULT_OFFSET_COR = 0x7FFF;

// This class defines all the operations on Planet ATE chip for DPIN96 insruments. 
// When instantiate this class, user must setup Planet ATE base address defined on
// instrument CBFS and valid device driver pointer.

class CSCDPIN96PlanetATE
{
public:
    // Default constructor
	//##ModelId=4047E4CF0151
    CSCDPIN96PlanetATE();
 
    // Constructor to setup device driver and pate base address
    CSCDPIN96PlanetATE(LTXC::Core::InstrumentInfo const * instInfo,
		       csc::UINT32 slot,
		       csc::UINT32 pateBaseAddr, CSCSDPIN96Nvm *pNvm);

   //##ModelId=4047E4CF016F
	CSCDPIN96PlanetATE(const CSCDPIN96PlanetATE &resource);

   //##ModelId=4047E4CF0179
   	~CSCDPIN96PlanetATE();

   void setApplyCalWithRangeChange(bool state, bool setToMidrange = false);
   bool getApplyCalWithRangeChange(void);
   bool applyPMUFVCalPerChannel(csc::UINT32 chan,  csc::UINT32 rngSelect);
   bool applyPMUComparatorCalPerChannel(csc::UINT32 chan,
              csc::UINT32 rngSelect);
   bool applyPMUFVCalPerGroup  (csc::UINT32 grpNo, csc::UINT32 rngSelect);
   bool applyPMUComparatorCalPerGroup(csc::UINT32 grpNo, 
              csc::UINT32 rngSelect);

    // pateInit
    // 
    // Description: 
    // Initialize Planet ATE chip for DPIN96 type instruments.
    // 
    // Function Prototype:
    // bool pateInit()
    //
    // Argument
    //    none  
    //
    // Return Value
    //    true:  pass
    //    false: error occurs. 		
    //
	//##ModelId=4047E4CF0183
    //bool pateInit();

   //##ModelId=4047E4CF018D
   	//bool pateInit(char *fileName);

    // pateBusy
    // 
    // Description: 
    // Polling to check if Planet ATE is ready for next access.
    // 
    // Function Prototype:
    // bool pateBusy()
    //
    // Argument
    //    none  
    //
    // Return Value
    //    true:  pass
    //    false: error occurs. 		
    //
   	//##ModelId=4047E4CF01A1
   unsigned int pateBusy();

	   
    // convertVoltToHex
    // 
    // Description:
    // Converts voltage value to hex code.
    //
    // Functional Prototype
    // 	csc::UINT16 convertVoltToHex(VRangeSelect range, double voltage);
    //		
    // Argument
    // range:   voltage range for conversion
    // voltage: voltage value to convert
    //
    // Return Value
    // voltage hex code
    //
	//##ModelId=4047E4CF01BF
   csc::UINT16 convertVoltToHex(pate::VRangeSelect range, double voltage);

    // convertVHexToValue
    // 
    // Purpose: convert voltage hex code to voltage value
    //
    // Function Prototype:
    // bool convertVHexToValue(pate::VRangeSelect rangeType, csc::UINT16 hexValue, double &value)
    //
    // Argument
    //   Input:
    //      rngType: range type defined in pate namespace.
    //      hexValue: voltage hex code 
    //   Output:
    //      value: return to caller the voltage value.
    //
    // Return Value
    //    true:  pass
    //    false:  error
    //
    //##ModelId=4047E4D10081
   bool convertVHexToValue(pate::VRangeSelect rngType, csc::UINT16 hexValue, double &value);
   
   	// writeVih()
	// 
    // Description:
	// Load vih to PlanetATEs associated to given group ID. 
    //
	// Functional Prototype
	//  bool writeVih(csc::UINT32 grpID, double vih, double range)
	//
	// Argument
	// grpID:  specifies group ID
    // vih:    vih value to load to HW.
    // range:  voltage range to set to HW.
    // 
	// Return Value
	// true:  pass
	// false: error occurs 
	//
    //##ModelId=4047E4CF01D3
   bool writeVih(csc::UINT32 grpNo, double vih, double range);
 
   	// readVih()
	// 
    // Description:
	// Read vih value from PlanetATE associated w/ given channel. 
    //
	// Functional Prototype 
	//  bool readVih( csc::UINT32 pinNum, double &vih)
	//
	// Argument
	// pinNUm: specifies channel number
    // vih:    returned vih value read from HW.
    // 
	// Return Value
	// true: pass
	// false: error 
	//
    //##ModelId=4047E4CF01F2
   bool readVih(csc::UINT32 pinNum, double &vih);

   	// writeVil()
	// 
    // Description:
	// Load vil to PlanetATEs associated w/ given group ID. 
    //
	// Functional Prototype
	//  bool writeVil( csc::UINT32 grpID, double vil, double range )
	//
	// Argument
	// grpID:  specifies group ID
    // vil:    vil value loading to HW.
    // range:  voltage range to set to HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
    //##ModelId=4047E4CF020F
   bool writeVil(csc::UINT32 grpNo, double vil, double range);

   	// readVil()
	// 
    // Description:
	// Read vil value from PlanetATE associated w/ given channel. 
    //
	// Functional Prototype
	//  bool readVih( csc::UINT32 pinNum, double &vil)
	//
	// Argument
	// pinNum: specifies channel number.
    // vil:   returned vil value read from HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
    //##ModelId=4047E4CF022D
   bool readVil(csc::UINT32 pinNum, double &vil);

   	// writeVoh()
	// 
    // Description:
	// Load voh to PlanetATEs associated w/ given group ID. 
    //
	// Functional Prototype 
    //  bool writeVoh(csc::UINT32 grpID, double voh, double range )
	//
	// Argument  
	// grpID:  specifies group ID
    // voh:    voh value loading to HW.
    // range:  voltage range to set to HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
    //##ModelId=4047E4CF0242
   bool writeVoh(csc::UINT32 grpNo, double voh, double range);

   	// readVoh()
	// 
    // Description:
	// Read voh value from PlanetATE associated w/ given channel. 
    //
	// Functional Prototype 
	//  bool readVih(csc::UINT32 pinNum, double &voh)
	//
	// Argument  
	// pinNUm: specifies channel number
    // voh:   returned voh value read from HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
    //##ModelId=4047E4CF0269
   bool readVoh(csc::UINT32 pinNum, double &voh);
   
   	// writeVol()
	// 
    // Description:
	// Load vol to PlanetATEs associated w/ given group ID. 
    //
	// Functional Prototype  
	//  bool writeVol( csc::UINT32 grpID, double vol, double range )
	//
	// Argument  
	// grpID:  specifies group ID
    // vol:    vol vlaue loading to HW.
    // range:  voltage range to set to HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
    //##ModelId=4047E4CF027D
   bool writeVol(csc::UINT32 grpNo, double vol, double range);

  	// readVol()
	// 
    // Description:
	// Read vol value from PlanetATE associated w/ given channel. 
    //
	// Functional Prototype
	//  bool readVih( csc::UINT32 pinNUm, double &vol)
	//
	// Argument
	// pinNum: specifies channel number
    // vol:   returned vol value read from HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
    //##ModelId=4047E4CF02A5
   bool readVol(csc::UINT32 pinNum, double &vol);

   	// writeClampHi()
	// 
    // Description:
	// Load voltage high clamp to PlanetATEs associated w/ given group ID. 
    //
	// Functional Prototype
	//  bool writeClampHi(csc::UINT32 grpID, double voltValue, double range )
	//
	// Argument
	// grpID:     specifies group ID
    // voltValue: voltage to load to HW.
    // range:  voltage range to set to HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
    //##ModelId=4047E4CF02BA
   bool writeClampHi(csc::UINT32 grpNo, double voltValue, double range);

   	// readClampHi()
	// 
    // Description:
	// Read voltage high clmap value from PlanetATE associated w/ given channel. 
    //
	// Functional Prototype
	//  bool readClampHi(csc::UINT32 pinMum, double &clampValue)
	//
	// Argument
	// pinNum:       specifies channel number
    // clampValue:  returned high clamp value read from HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
    //##ModelId=4047E4CF02F5
   bool readClampHi(csc::UINT32 pinNum, double &clampValue);

   	// writeClampLo()
	// 
    // Description:
	// Load low clamp value to PlanetATEs associated w/ given group ID. 
    //
	// Functional Prototype
	//  bool writeClampLo(csc::UINT32 grpID, double voltValue, double range)
	//
	// Argument 
	// grpID:     specifies group ID
    // voltValue: voltage to load to HW.
    // range:     voltage range to set to HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
    //##ModelId=4047E4CF03A0
   bool writeClampLo(csc::UINT32 grpNo, double voltValue, double range);

   	// readClampLo()
	// 
    // Description:
	// Read low clamp value from PlanetATE associated w/ given channel. 
    //
	// Functional Prototype 
	//  bool readClampLo(csc::UINT32 pinNum, double &clampValue)
	//
	// Argument 
	// pinNum: specifies  channel number
    // vih:   returned voltage value read from HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
    //##ModelId=4047E4CF03C8
   bool readClampLo(csc::UINT32 pinNum, double &clampValue);

   	// writeVForce()
	// 
    // Description:
	// Load force voltage value to PlanetATEs associated w/ given group ID. 
    //
	// Functional Prototype 
	//  bool writeVForce(csc::UINT32 grpNo, double voltValue, double range )
	//
	// Argument 
	// grpNo:     specifies group ID
    // voltValue  voltage to load to HW.
    // range:     voltage range to set to HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
    //##ModelId=4047E4CF03DD
   bool writeVForce(csc::UINT32 grpNo, double voltValue, double range);

   	// readVForce()
	// 
    // Description:
	// Read force voltage value from PlanetATE associated w/ given channel. 
    //
	// Functional Prototype
	//  bool readVForce( csc::UINT32 pinNum, double &voltValue)
	//
	// Argument
	// pinNum:    specifies channel number
    // voltValue: returned voltage value read from HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
    //##ModelId=4047E4D00026
   bool readVForce(csc::UINT32 pinNum, double &voltValue);

   	// writeIForce()
	// 
    // Description:
	// Load force current value to PlanetATEs associated w/ given group ID. 
    //
	// Functional Prototype
	//  bool writeIForce( csc::UINT32 grpNo, double currentValue, double range)
	//
	// Argument
	// grpNo:         specifies group ID
    // currentValue:  current value to load to HW.
    // range:  current range to set to HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
    //##ModelId=4047E4D0006C
   bool writeIForce(csc::UINT32 grpNo, double currentValue, double range);

   	// readIForce()
	// 
    // Description:
	// Read force current value from PlanetATE associated w/ given channel. 
    //
	// Functional Prototype
	//  bool readIForce(csc::UINT32 pinNum, double &currentVAlue)
	//
	// Argument
	// pinNum:       specifies group ID
    // currentValue: returned force current value read from HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
	//##ModelId=4047E4D00095
   bool readIForce(csc::UINT32 pinNum, double &currentValue);

    // writeVihh()
	// 
    // Description:
	// Load high vih value to PlanetATEs associated w/ given group ID. 
    //
	// Functional Prototype
	//  bool writeVihh( csc::UINT32 grpNo, double vihh, double range)
	//
	// Argument
	// grpNo: specifies group ID
    // vihh:  voltage value to load to HW.
    // range: range to set to HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
	//##ModelId=4047E4D000B3
   bool writeVihh(csc:: UINT32 grpNo, double vihh, double range);

    // readVihh()
	// 
    // Description:
	// Read high vih value from PlanetATE associated w/ given channel. 
    //
	// Functional Prototype
	//  bool readVihh(csc::UINT32 pinNum, double &vihh)
	//
	// Argument
	// pinNum: specifies group ID
    // vihh:   returned high vih value read from HW.
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
	//##ModelId=4047E4D000D0
   bool readVihh(csc::UINT32 pinNum, double &vihh);

    // setDriveModeVIHH
	// 
    // Description:
	// Set to "Three Level" (high vih where the driver can be selected to high vih
    // level with the driver enable bit) mode on Planet ATE associated to given group
    // number. To setup, set Drive Control register, bit 6(Dr-Mode) to '1'.
	//
	// Functional Prototype:
	// bool setDriveModeVIHH( csc::UINT32 grpNo);
	//		
	// Argument
	// grpNo: group number.
	//
	// Return Value
	//  true:  pass
    //  false: error
    //
	//##ModelId=4047E4D000E5
   bool setDriveModeVIHH(csc::UINT32 grpNo);

    // setDriveModeHiZ
	// 
    // Description:
	// Set to normal HiZ drive mode where "driver enable" turn on/off driver
    // on Planet ATE associated to given group. To setup, set Drive Control 
    // register, bit 6(Dr-Mode) to '0'.
	//
	// Functional Prototype:
	// bool setDriveModeHiZ( csc::UINT32 grpNo);
	//		
	// Argument
	// grpNo: group number.
	//
	// Return Value
	//  true:  pass
    //  false: error
    //
	//##ModelId=4047E4D000F8
   bool setDriveModeHiZ(csc::UINT32 grpNo);

    // getDriveMode
	// 
    // Description:
	// Read back Drive Mode setup from Planet ATE associated to specified channel.
	// Get from Drive Control register, bit 6. If bit = '1', then it means it is on 
	// "high vihh" mode. Otherwise, it is on normal Hi-Z drive mode.
	//
	// Functional Prototype:
	// bool getDriveMode( csc::UINT32 pinNum, CSCDriveMode &drMode);
	//		
	// Argument
	// pinNum: channel number.
    // drMode: return current drive mode setup {VIHH, HIZ}
	//
	// Return Value
	//  true:  pass
    //  false: error
    //
	//##ModelId=4047E4D00102
   bool getDriveMode(csc::UINT32 pinNum, CSC::DMD::CSCDriveMode &drMode);

   	// driverEnable
	//
    // Description:
	// Enable driver channels associated w/ specified group ID.
	//
	// Functional Prototype
	// bool driverEnable( csc::UINT32 grpNo);
	//		
	// Argument
	//   grpNo:	group ID.
	//
	// Return Value
	//  true:  pass
    //  false: error
    //
	//##ModelId=4047E4D00116
   bool driverEnable(csc::UINT32 grpNo);

	// driverDisable
	//
    // Description:
	// Disable driver channels associated w/ specified group ID.
	//
	// Functional Prototype
	// bool driverDisable(csc::UINT32 grpNo);
	//		
	// Argument
	//   grpNo:	group ID.
	//
	// Return Value
	//  true:  pass
    //  false: error
    //
	//##ModelId=4047E4D00121
   bool driverDisable(csc::UINT32 grpNo);

    // forceOverrideDriver
	//
    // Description:
	// Force driver enabled on signals associated w/ specified group ID.
	// Set CPU_En to '1' to enable driver (on CPU mode).
    // 
	// Functional Prototype
	// bool forceOverrideDriver(csc::UINT32 grpNo);
	//		
	// Argument
	//   grpNo:	group ID.
	//
	// Return Value
	//  true:  pass
    //  false: error
    //
	//##ModelId=40E0648D01CC
   bool forceOverrideDriver(csc::UINT32 grpNo);
   

    // getDriverStatus
    // 
    // Description:
    //    Get driver status (driver enabled or disabled) on given pin.
    //    Check Central Reg, if CPU_D = 0 and CPU_En=1, then driver is enabled.
    //    Otherwise, disabled.
    //
    // Functional Prototype
    //          bool getDriverStatus (csc::UINT32 pinNum, CSCDriverStatus &drStatus)
    //
    // Argument
    //   Input:
    //      pinNum:  pin number.
    //   Output:
    //      drStatus: pin driver status: DRIVER_ENABLE, or DRIVER_DISABLE
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
    //##ModelId=4061E4A500C1
   bool getDriverStatus (csc::UINT32 pinNum, CSC::DMD::CSCDriverStatus &drStatus);



    // setFastHiZMode
    // Description:
    // Sets driver enable fast HiZ mode.
    //
    // Functional Prototype
    // bool setDriverFastHiZ( csc:: UINT32 grpNo) 
    //		
    // Argument
    //		grpNo			group number
    //
    // Return Value
    //	true:  pass 
    //  false: error
    //
    //##ModelId=42015DEE03C8
   bool setDriverFastHiZMode(csc::UINT32 grpNo);


   void setAllDriversToSafeMode (double      vihh,
				 double      range);

   void setDriverToSafeMode ( csc::UINT32 grpNo,
			      double      vihh,
			      double      range);

   void forceDriveModeToVtt ( csc::UINT32 grpNo );



    // writeToHW
    // 
    // Description:
    // Writes the data into hardware
    //
    // Functional Prototype
    // bool writeToHW(csc::UINT32 pciAddr, csc::UINT32 data );	
    //		
    // Argument
    //   pciAddr: board address
    //   data:    data to load to chip
    //
    // Return Value
    //   true:  pass
    //   false: error 
    //
	//##ModelId=4047E4D0013E
   bool writeToHW(csc::UINT32 pciAddr, csc::UINT32 data);
    
    // readFromHW
    //
    // Description:
    // Reads the data from hardware
    //
    // Functional Prototype
    // bool readFromHW( csc::UINT32 pciAddr, csc::UINT32 &data);
    //		
    // Argument
    //  pciAddr: board address
    //  data:	 data read back from HW
    //
    // Return Value
    //    true: pass
    //    false: error 
    //
    //##ModelId=4047E4D00152
   bool readFromHW(csc::UINT32 pciAddr, csc::UINT32 &data);

 	// setForceHi()
	// 
    // Description:
    // VIH applied as static drive high during pattern execution, 
    // overriding the pattern data. Also, enable the driver on enable side.
	//
    // Function Prototype:
	//  bool setForceHi( csc::UINT32 grpNo )
	//
	// Argument 
	// grpNo:    specifies signal group ID
    //
	// Return Value
	//   true:  pass 
    //   false: error 
	//
    //##ModelId=4047E4D00166
   bool setForceHi( csc::UINT32 grpNo );

 	// setForceLo()
	// 
    // Description:
    // VIL applied as static drive low during pattern execution, 
    // overriding the pattern data. Also, enable the driver on enable side.
	// 
    // Function Prototype:
	//  bool setForceLo(csc::UINT32 grpNo)
	//
	// Argument
	// grpNo: specified group number
    // 
	// Return Value
	//    true:  pass
	//    false: error 
	//
    //##ModelId=4047E4D00170
   bool setForceLo( csc::UINT32 grpNo );

    // setForceOff()
	// 
    // Description:
    // This API to complement setForceLo/Hi/Pattern.  When in drive mode VIHH (VTT), 
    // this is the only way to statically force VIHH.
	// 
    // Function Prototype:
	// bool setForceOff(csc::UINT32 grpNo)
	//
	// Argument
	// grpNo: specified group number
    // 
	// Return Value
	//    true:  pass
	//    false: error 
	//
   bool setForceOff( csc::UINT32 grpNo );

    // setForcePattern()
	// 
    // Description:
    // No static drive voltage is overridden during pattern execution. 
	// 
    // Function Prototype:
	//  bool setForcePattern( csc::UINT32 grpNo )
	//
	// Argument 
	// grpNo:     specifies group number
    // 
	// Return Value
	//    true:  pass
	//    false: error 
	//
    //##ModelId=4047E4D00184
   bool setForcePattern (csc::UINT32 grpNo);


   bool setForceHold( csc::UINT32 grpNo);


    // getForce()
	// 
    // Description:
	// Get force state setup. One of FORCE_Hi, FORCE_LO, or FORCE_PATTERN 
    //
	// Functional Prototype 
	//  bool getForce( csc::UINT32 pinNUm, CSCVForceMode &state )
	//
	// Argument 
	// pinNum: channel number
	// state:   return force state: {FORCE_HI, FORCE_LO, FORCE_PATTERN}    
    // 
	// Return Value
	//      true:  pass
	//      false: error 
	//
    //##ModelId=4047E4D0018E
   bool getForce (csc::UINT32 pinNum, CSC::DMD::CSCVForceMode& state);
    
    // getVRangeValFromHW
    // 
    // Description:
    // Read back voltage range setting from planet ATE: 'DC Level Range Select'. 
    // Upon range type, will read drive, compare, FV or ppmu voltage range setup.
    //
    // Function Prototype:
    // bool getVRangeValFromHW(csc::UINT32 chanNum,  pate::VRangeType rngType, double &rngValue);
    //		
    // Argument
    //   Input:
    //      chanNum: channel number 
    //      rngType: voltage type 
    //   Output:
    //      rngValue: return to caller voltage range value.
    //
    // Return Value
    // true:  pass
    // false: error
    //
    //##ModelId=4047E4D001AC
   bool getVRangeValFromHW(csc::UINT32 pinNum, pate::VRangeType rngType, double &rngValue);
    
    
    //------------------------------------
	// Opereations for Pin PMU test  
	// 
	//--------------------------------------

    // setForceMode
    // 
    // Description:
    // Sets force mode for Pin Pmu test. There are two modes: 
    // "Force Voltage, Measure Current" or "Force Current, Measure Voltage"
    //
    // Function Prototype:
    // bool setForceMode(csc:: UINT32 grpNo, const CSCForceMode fMode)
    //
    // Argument
    //     grpNo: group number
    //     fMode: force mode, {IFVM, VFIM}
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
    //##ModelId=4047E4D001CA
   bool setForceMode(csc:: UINT32 grpNo, const CSC::DMD::CSCForceMode fMode);

   bool setVFIMode ( csc:: UINT32 grpNo );

   bool setIFVMode ( csc:: UINT32 grpNo );

   bool setIFIMode ( csc:: UINT32 grpNo );

   bool setVFVMode ( csc:: UINT32 grpNo );

   bool setRFIMode ( csc:: UINT32 grpNo );

   bool setRFVMode ( csc:: UINT32 grpNo );

    // getForceMode
    // 
    // Description:
    // Gets currently force mode setting. There are two modes: 
    // "Force Voltage, Measure Current" or "Force Current, Measure Voltage"
    // 
    // Function Prototype:
    // bool getForceMode(csc::UINT32 chanNum, CSCForceMode &fMode)
    //
    // Argument
    //    Input:
    //		pinNum: channele number
    //    Output:
    //      fMode:   force mode setup. {VFIM, IFVM}
    //
    // Return Value
    //		true:  pass
    //      false: error
    //
    //##ModelId=4047E4D001DE
   bool getForceMode(csc::UINT32 pinNum, CSC::DMD::CSCForceMode& fMode);
      

    // setVHighLimitLevel
    // 
    // Description:
    // Sets voltage high limit level on Planet ATEs Associated w/ given group ID.
    //	
    // Function Prototype:
    // bool setVHighLimitLevel(csc:: UINT32 grpNo, const double range, const double level)
    //
    // Argument
    //    Input:
    //      grpNo: signal group number
    //      range: range value (one of 4.0, 8.0 and 16.0)
    //      level: level value
    //
    // Return Value
    // true:  pass
    // false: error
    //
	//##ModelId=4047E4D001F2
   bool setVHighLimitLevel(csc:: UINT32 grpNo, const double range, const double level);
               
    // getVHighLimit
    // 
    // Description:
    // Gets voltage high limit level value.
    //		
    // Function Prototype:
    // bool getVHighLimit (csc::UINT32 chanNum, double &limit)
    // 
    // Argument
    //   Input:
    //      chanNum: given channel number.
    //   Output:
    //      limit: returned limit value
    //
    // Return Value
    //   true:  pass
    //   false: error
    //
    //##ModelId=4047E4D00210
   bool getVHighLimit (csc::UINT32 chanNum, double &limit);
 
    // setVLowLimitLevel
    // 
    // Description:
    // Sets voltage low limit level on Planet ATEs Associated w/ given group ID.
    //		
    // Function Prototype:
    // bool setVLowLimitLevel (csc:: UINT32 grpNo, const double range, const double level)
    // 
    // Argument
    //    Input:
    //      grpNo: signal group number
    //      range: range value (one of 4.0, 8.0 and 16.0)
    //      level: level value
    //
    // Return Value
    //      true:  pass
    //		false: error
    //
	//##ModelId=4047E4D00224
   bool setVLowLimitLevel (csc:: UINT32 grpNo, const double range, const double level);
           
    // getVLowLimit
    // 
    // Description:
    // Gets voltage low limit level value.
    //		
    // Function Prototype:
    // bool getVLowLimit (csc::UINT32 chanNum, double &limit)
    // 
    // Argument
    //   Input:
    //      chanNum: given channel number.
    //   Output:
    //      limit: returned limit value
    //
    // Return Value
    //   true:  pass
    //   false: error
    //
	//##ModelId=4047E4D00242
   bool getVLowLimit (csc::UINT32 chanNum, double &limit);

    // setIHighLimit
    // 
    // Description:
    // Sets current high limit level. 
    //		
    // Function Prototype:
    // bool setIHighLimit (csc:: UINT32 grpNo, const double range, const double limit)
    // 
    // Argument
    //   Input:
    //      grpNo: group number
    //      rnage: valid range value
    //      limit: limit value
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
	//##ModelId=4047E4D00256
   bool setIHighLimit (csc:: UINT32 grpNo, const double range, const double limit, CSCSDPIN96Nvm *nvm);
       
    // getIHighLimit
    // 
    // Description:
    // Gets current high limit level from Planet ATE. 
    //	   
    // Function Prototype:
    // bool getIHighLimit (csc::UINT32 chanNum, double &limit)
    // 
    // Argument
    //   Input:
    //      pinNum: channel number
    //   OUtput:
    //      limit: return limit value read from HW.
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
	//##ModelId=4047E4D00275
   bool getIHighLimit (csc::UINT32 chanNum, double &limit);
       
    // setILowLimit
    // 
    // Description: 
    // Sets current low limit level to Planet ATE. 
    // 
    // Function Prototype:
    // bool setILowLimit (csc:: UINT32 grpNo, const double range, const double limit)
    // 
    // Argument
    //   Input:
    //      grpNo: group number
    //      rnage: valid range value
    //      limit: limit value
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
	//##ModelId=4047E4D00293
   bool setILowLimit (csc:: UINT32 grpNo, const double range, const double limit, CSCSDPIN96Nvm *nvm);
      

    // getILowLimit
    // 
    // Description:
    // Gets current low limit level from Planet ATE. 
    //		
    // Function Prototype:
    // bool getILowLimit (csc::UINT32 chanNum, double &limit)
    // 
    // Argument
    //   Input:
    //      chanNum: channel number
    //   OUtput:
    //      limit: return limit value read from HW.
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
    //##ModelId=4047E4D002B1
   bool getILowLimit (csc::UINT32 chanNum, double &limit);
       

    // enableVClamp
    // 
    // Description:
    //      Enable voltage clamp on Planet ATEs associated w/ give group ID.
    // 
    // Functional Prototype
    //          bool enableVClamp (csc::UINT32 grpNo)
    //
    // Argument
    //   Input:
    //      grpNo: group ID
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
	//##ModelId=4047E4D002C5
   bool enableVClamp (csc:: UINT32 grpNo);	
       

    // disableVClamp
    // 
    // Description:
    //     Disable voltage clamp on Planet ATEs associated w/ give group ID.
    // 
    // Functional Prototype
    //          bool disableVClamp (csc::UINT32 grpNo)
    //
    // Argument
    //   Input:
    //      grpNo: group ID
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
	//##ModelId=4047E4D002CF
   bool disableVClamp (csc:: UINT32 grpNo);
       
    // getVClampStatus
    // 
    // Description:
    //     Get voltage clamp status (clamp enabled or disabled) on given pin.
    //     Read back data on PPMU Configuration reg, bit10, Cl_En. If it is
    //     set, then voltage clamp is enabled. Otherwise, disabled.
    //
    // Functional Prototype
    //          bool getVClampStatus (csc::UINT32 pinNum, CSCVClampStatus &vcStatus)
    //
    // Argument
    //   Input:
    //      pinNum:  pin number.
    //   Output:
    //      vcStatus: pin voltage clamp setup status: VCLAMP_ENABLE, or VCLAMP_DISABLE
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
    //##ModelId=4061E4A500DF
   bool getVClampStatus (csc::UINT32 pinNum, CSC::DMD::CSCVClampStatus &vcStatus);



    // connectPPmu
    // 
    // Description:
    //      Do all necessary setup on Planet ATEs associated w/ given group ID for a Pin PMU test..
    // 
    // Functional Prototype
    //          bool connectPPmu (csc::UINT32 grpNo)
    //
    // Argument
    //   Input:
    //      grpNo:  group ID.
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
	//##ModelId=4047E4D002D9
    bool connectPPmu (csc:: UINT32 grpNo);
      
    // disconnectPPmu
    // 
    // Description:
    //      disconnect Pin PMU after the test associated w/ given group ID.
    // 
    // Functional Prototype
    //          bool disconnectPPmu (csc::UINT32 grpNo)
    //
    // Argument
    //   Input:
    //      grpNo:  group ID.
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
	//##ModelId=4047E4D002ED
    bool disconnectPPmu (csc:: UINT32 grpNo);
       
    // connectPPmu
    // 
    // Description:
    //      Establishes necessary  vector controlled connection to Pin PMU circuitry and DUT.
    //      Coverage of the connect do all the forcing path. Measurment path will be functional path.
    // 
    // Functional Prototype
    //          bool connectPPmu (csc::UINT32 grpNo)
    //
    // Argument
    //   Input:
    //      grpNo:  group ID.
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
	//##ModelId=4047E4D002D9
    bool connectPPmuByPattern (csc:: UINT32 grpNo);
      
 
    // getPPmuConnectStatus
    // 
    // Description:
    //   Get ppmu connect status on given pin.
    //   On Central Register(PE_CPU_FORCE register on bit chart), check
    //   Bit4, CPU_SVx (PE_CPU_SV on bit chart). If set, ppmu is connected,
    //   otherwise, disconnected.
    //
    // Functional Prototype
    //          bool getPPmuConnectStatus (csc::UINT32 pinNum, CSCConnectStatus &conStatus)
    //
    // Argument
    //   Input:
    //      pinNum:  pin number.
    //   Output:
    //      conStatus: pin connect status: CONNECT, or DISCONNECT
    // Return Value
    //    true:  pass
    //    false: error
    //
	//##ModelId=4061E4A500FD
   bool getPPmuConnectStatus (csc::UINT32 pinNum, CSC::DMD::CSCConnectStatus &conStatus);

    // turnon
    // 
    // Description:
    //      enable Pin PMU on PLanet ATEs associated w/ given group ID for the test 
    // 
    // Functional Prototype
    //          bool turnOn (csc::UINT32 grpNo, bool clearTightLoop)
    //
    // Argument
    //   Input:
    //      grpNo:  group ID.
    //
    //      clearTightLoop: Determines whether the PPMU is being turned ON with TightLoop OFF (true) or unchanged (false).
    //                      The PPMU should be turned on with tight Loop OFF (true) for for ForceV and ForceI modes and
    //                      tightLoop unchanged (false) for ForceR modes. Defaulted to false for legacy mode.
    //
    // Return Value
    //    true:  pass
    //    false
    //
	//##ModelId=4047E4D00333
   bool turnOn (csc:: UINT32 grpNo, bool clearTightLoop = false);
        
    // turnoff
    // 
    // Description:
    //      disable Pin PMU on PLanet ATEs associated w/ given group ID for the test 
    // 
    // Functional Prototype
    //          bool turnOff (csc::UINT32 grpNo, bool setTightLoop)
    //
    // Argument
    //   Input:
    //      grpNo:  group ID.
    //
    //      setTightLoop: Determines whether the PPMU is being turned off with TightLoop On (true) or unmodified (false).
    //                    Defaulted to false for legacy mode.
    //
    //
    // Return Value
    //    true:  pass
    //    false
    //
	//##ModelId=4047E4D0033D
    bool turnOff (csc:: UINT32 grpNo, bool setTightLoop = false);
       
    // getPPmuStatus
    // 
    // Description:
    //   Get PPmu on/off status (PPmu is turned to "on" or "off" ) on given pin.
    //   Read back data on PPMU Configuration reg, bit PPMU_En. If it is set,
    //   then PPmu is turned on, otherwise, turned off.
    //
    // Functional Prototype
    //   bool getPPmuStatus (csc::UINT32 pinNum, CSCPinPMUStatus &ppmuStatus)
    //
    // Argument
    //   Input:
    //      pinNum:  pin number.
    //   Output:
    //      ppmuStatus: pin PPmu on/off status: PINPMU_ON, or PINPMU_OFF
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
    //##ModelId=4061E4A50111
   bool getPPmuStatus (csc::UINT32 pinNum, CSC::DMD::CSCPinPMUStatus& ppmuStatus);

	
    // getPPmuFailChanList
    // 
    // Description:
    // Returns list of fail channels on given channel list. 
    // Checks status of each channel on the channel list after Pin PMU test. 
    // Read back status of high/low comparator of each channel. This function checks
    // all the channels on the list.
    // 
    // Functional Prototype
    //   bool getPPmuFailChanList(std::vector<csc::UINT32>* pChanList, std::vector<csc::UINT32>& failChanList)
    //
    // Argument
    // pChanList:  list of channels to check
    // failChanList: returned list of fail channels.
    //
    // Return Value
    //   true:  pass
    //   false: error
    //
    //##ModelId=4047E4D00365
   bool getPPmuFailChanList(std::vector<csc::UINT32>* pChanList, std::vector<csc::UINT32>& failChanList);

    // getPPmuChanListFailStatus
    // 
    // Description:
    // Returns "PASS" or "FAIL" status of given channel list. 
    // Read back status of high/low comparator of each channel. If any channel fails,
    // stop search and returns "FAIL". 
    // 
    // Functional Prototype
    //   bool getPPmuChanListFailStatus(std::vector<csc::UINT32>* pChanList, CSCControlFlags& failChanList)
    //
    // Argument
    // pChanList:  list of channels to check
    // failStatus: returned PASS or FAIL status.
    //
    // Return Value
    //   true:  pass
    //   false: error
    //
    //##ModelId=4047E4D00379
   bool getPPmuChanListFailStatus(std::vector<csc::UINT32>* pChanList, CSC::DMD::CSCControlFlags& failStatus);

   

    // getIRangeValFromHW
    // 
    // Description:
    // Get current range setting from planet ATE HW
    //		
    // Function Prototype:
    // bool getIRangeValFromHW(csc::UINT32 chanNum, double &rngValue)
    // 
    // Argument
    //   Input:
    //      chanNum: channel number 
    //   Output:
    //      rngValue: return to caller current range value.
    //
    // Return Value
    //      true:  pass
    //		false: error
    //
	//##ModelId=4047E4D00397
   bool getIRangeValFromHW(csc::UINT32 pinNum, double &rngValue);

    // connectADC
    // 
    // Description: 
    //    Do all necessary setup on Planet ATE for ADC measurement. 
    //    a) On Planet ATE, Central Registers -- Moniter(Addr 0x70), set bit 2(Sel_Mon) upon the channel number.
    //                                           (chan0 or chan1); 
    //    b) On Planet ATE, Central Registers -- Monitor (addr 0x70), bit 0(Mon_OE) = 1
    //
    // Functional Prototype
    //    bool connectADC (csc::Channels pinNum);
    //
    // Argument
    //    Input:
    //      pinNum: channel number
    //
    // Return Type
    //    true: pass
    //    false: error
    //
   //##ModelId=4047E4D003AB
   bool connectADC(csc::Channel pinNum);
   
    // disconnectADC
    // 
    // Description: 
    //    Do all setup on Planet ATI after an ADC measurement is complete. 
    //    
    // Functional Prototype
    //    bool disconnectADC ( csc::UINT32 pinNum);
    //
    // Argument
    //    Input:
    //      pinNum: pin number
    //
    // Return Type
    //    true:  pass
    //    false: error
    //
    //##ModelId=4047E4D003B6
   bool disconnectADC(csc::UINT32 grpNo);

    // loadPateDataByUserGrp
    //
    // Description:
    // Load data to Planet ATE via Device Driver interface associated to user specified group number.
    // Two steps to do: 
    // First, write group number to IC_CH_REG (addr 0x0001)
    // Second, write data to corresponding Planet ATE register. The PCI
    // address is the PE base address plus Planet ATE offset.
    // 
    // Functional Prototype
    // bool loadPateDataByUserGrp( csc:: UINT32 grpNo, csc::UINT32 pateOffset, csc::UINT32 pateData ); 
    //		
    // Argument
    // grpNo:    user specified group number	 
    // pateOffset: Planet ATE offset  
    // pateData: data to load to planet ATE
    //   
    // Return Value
    //      true:  pass
    //      false: error
    //   
   //##ModelId=4058D1CA0117
   //bool loadPateDataByUserGrp(csc::UINT32 grpNo, csc::UINT32 pateOffset, csc::UINT32 pateData);

    // loadPateDataByPin
    //
    // Description:
    // Load data to Planet ATE via Device Driver interface associated to given pin number.
    // The pin address is pre-loaded to VPM Reserved space (Diagonal Signal Map)
    // on brd init time.
    //
    // Two steps to do: 
    // First, write group number to IC_CH_REG (addr 0x0001)
    // Second, write data to corresponding Planet ATE register. The PCI
    // address is the PE base address plus Planet ATE offset.
    // 
    // Functional Prototype
    // bool loadPateDataByPin( csc:: UINT32 pinNum, csc::UINT32 pateOffset, csc::UINT32 pateData ); 
    //		
    // Argument
    // pinNum:    pin number	 
    // pateOffset: Planet ATE offset  
    // pateData: data to load to planet ATE
    //   
    // Return Value
    //      true:  pass
    //      false: error
    //
    //##ModelId=4058D1CA0129
   bool loadPateDataByPin(csc::UINT32 pinNum, csc::UINT32 pateOffset, csc::UINT32 pateData);

    // loadPateDataByBrdEven
    //
    // Description:
    // Load data to Planet ATE via Device Driver interface. 
    // The group number used here is brd pre-defined, containing
    // all the even channels on particular brd. 
    // using by internal-DMD group. Not for user.
    // 
    // Two steps to do: 
    // First, write group number to IC_CH_REG (addr 0x0001)
    // Second, write data to corresponding Planet ATE register. The PCI
    // address is the PE base address plus Planet ATE offset.
    // 
    // Functional Prototype
    // bool loadPateDataByBrdEven( csc::UINT32 pateOffset, csc::UINT32 pateData ); 
    //		
    // Argument
    // pateOffset: Planet ATE offset  
    // pateData: data to load to planet ATE
    //   
    // Return Value
    //      true:  pass
    //      false: error
    //
    //##ModelId=4058D1CA0146
    bool loadPateDataByBrdEven(csc::UINT32 pateOffset, csc::UINT32 pateData);
    
    // loadPateDataByBrdOdd
    //
    // Description:
    // Load data to Planet ATE via Device Driver interface. 
    // The group number used here is brd pre-defined, containing
    // all odd channels on particular brd. 
    // using by internal-DMD group. Not for user.
    // 
    // Two steps to do: 
    // First, write group number to IC_CH_REG (addr 0x0001)
    // Second, write data to corresponding Planet ATE register. The PCI
    // address is the PE base address plus Planet ATE offset.
    // 
    // Functional Prototype
    // bool loadPateDataByBrdOdd(csc::UINT32 pateOffset, csc::UINT32 pateData ); 
    //		
    // Argument
    // pateOffset: Planet ATE offset  
    // pateData: data to load to planet ATE
    //   
    // Return Value
    //      true:  pass
    //      false: error
    //
    //##ModelId=4064B274017B
   bool loadPateDataByBrdOdd(csc::UINT32 pateOffset, csc::UINT32 pateData);

    // loadPateDataByBrdAll
    //
    // Description:
    // Load data to Planet ATE via Device Driver interface. 
    // The group number used here is brd pre-defined, containing
    // both odd and even channels on particular brd. 
    // using by internal-DMD group. Not for user.
    // 
    // Two steps to do: 
    // First, write group number to IC_CH_REG (addr 0x0001)
    // Second, write data to corresponding Planet ATE register. The PCI
    // address is the PE base address plus Planet ATE offset.
    // 
    // Functional Prototype
    // bool loadPateDataByBrdAll( csc::UINT32 pateOffset, csc::UINT32 pateData ); 
    //		
    // Argument
    // pateOffset: Planet ATE offset  
    // pateData: data to load to planet ATE
    //   
    // Return Value
    //      true:  pass
    //      false: error
    //
    //##ModelId=4064B2740199
   bool loadPateDataByBrdAll(csc::UINT32 pateOffset, csc::UINT32 pateData);

    // getPateDataFromHWByPin
    // 
    // Description:
    // Read back data from Planet ATE via Devices Driver on give pin number. Two steps to do:
    // first, write pin number (using VP ram reserved Diagno segment, grpNo
    // to pin number is one-to-one relation) to IC_CH_REG (addr 0x001),
    // second, read back dta from corresponding planet ATE chip register.
    //
    // Function Prototype:
    // bool getPateDataFromHWByPin(csc::UINT32 pinNum, csc::UINT32 pateOffset, csc::UINT16& hexCode)
    // 
    // Argument
    //   Input:
    //      pinNum:  channel number
    //      pateOffset: Planet ATE offset 
    //   Output:
    //      hexCode: return to caller code read from Planet ATE.
    //
    // Return Value
    //    true:  pass
    //    false: error
    //
	//##ModelId=4047E4D10045
    bool getPateDataFromHWByPin(csc::UINT32 pinNum, csc::UINT32 pateAddr, csc::UINT16 &hexCode);


    // setVPMBrdOffset
    // 
    // Description:
    // Set VPM board offset: diagonal-signal mapping, brdEven, brdOdd, and brdAll
    // This function must be called before other APIs to setup brd offsets.
    // 
    // Function Prototype:
    // bool setVPMBrdOffset(csc::UINT32 diagOffset, csc::UINT32 brdEven, csc::UINT32 brdOdd, csc::UINT32 brdAll)
    // 
    // Argument
    //      diagOffset:  brd diagonal-signal mapping offset
    //      brdEven: brd pre-defined brdEven offset
    //      brdOdd: brd pre-defined brdOdd offset
    //      brdAll: brd pre-defined brdAll offset
    //
    //##ModelId=4064B27401C1
   void setVPMBrdOffset(csc::UINT32 diagOffset, csc::UINT32 brdEven, csc::UINT32 brdOdd, csc::UINT32 brdAll); 

    // setIRangeByPin
    // 
    // Purpose: Set current range bits to specified pin number.
    //		
    // Function Prototype:
    // bool setIRangeByPin(csc::UINT32 pinNum, pate::IRangeSelect range)
    //
    // Argument
    // pinNum: "pinNum" includes pin from 0 to 95, and dpin96::VPM_BrdAllEvens, dpin96::VPM_BrdAllOdds, and dpin96::VPM_BrdAllPins 
    // range: current range bits refer to PlanetATE document. 
    //
    // Return Value
    //     true:  pass
    //     false: error
    //
    //##ModelId=4148DCD30029
   bool setIRangeByPin(csc::UINT32 pinNum, pate::IRangeSelect range);


    // writeIForceGainCor()
	// 
    // Description:
	// Write force current gain correction value to given channel gain DAC. 
    //
	// Functional Prototype
	//  bool writeIForceGainCor(csc::UINT32 pinNum, csc::UINT16 gainCorValue)
	//
	// Argument
	// pinNum:       specifies pin number
    // gainCorValue: gain correction value
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
    //##ModelId=4148DCD300C5
   bool writeIForceGainCor(csc::UINT32 pinNum, csc::UINT16 gainCorValue);

    // writeIForceOffsetCor()
	// 
    // Description:
	// Write force current offset correction value to given channel offset DAC. 
    //
	// Functional Prototype
	//  bool writeIForceOffsetCor(csc::UINT32 pinNum, csc::UINT16 offsetCorValue)
	//
	// Argument
	// pinNum:         specifies pin number
    // offsetCorValue: offset correction value
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
    //##ModelId=4148DCD300F4
   bool writeIForceOffsetCor(csc::UINT32 pinNum, csc::UINT16 offsetCorValue);

    // getADCConnectStatus()
	// 
    // Description:
	// Read back from HW the connect status of Pin PMU to Monitor (for ADC). 
    //
	// Functional Prototype
	//  bool getADCConnectStatus(csc::UINT32 pinNum, CSCConnectStatus &connStatus)
	//
	// Argument
	// pinNum:     specifies pin number
    // connStatus: return connect status, either CONNECT or DISCONNECT
    // 
	// Return Value
	// true:  pass
	// false: error 
	//
    //##ModelId=417037A603D0
   bool getADCConnectStatus(csc::UINT32 pinNum, CSC::DMD::CSCConnectStatus &connStatus);

	// stream operator overloading    
   	//##ModelId=4047E4D003C9
   friend std::ostream& operator <<(std::ostream& os, CSCDPIN96PlanetATE& param_in );
	
   //CR 82504 add APIs to remove CPlanetATE class
	
    // private functions

    // ValidateVRange
    // 
    // Purpose: Check valid voltage range and converts range value from "double" to "enum" 
    //          definition since data type of 'range' passed from RTOM is double.
    //		
    // Argument
    //    Input:
    //		rangeval:   range value
    //    Output:
    //      rngSelect: range type in enum return to caller. One of 	
    //	    pate::VRangeType_VR0,
    //      pate;:VRangeType_VR1,
    //      pate::VRangeType_VR2,
    //	    pate::VRangeType_IR
    //
    // Return Value
    //  true:  pass
    //  false: error
    //
    //##ModelId=4047E4D003DE
   bool validateVRange(double rangeval, pate::VRangeSelect &rngSelect);

    // validateIRange
    // 
    // Purpose: Check valid current range and converts range value from "double" to "enum" 
    //          definition since data type of 'range' passed from RTOM is double.
    //		
    // Argument
    //    Input:
    //        rangeval:   range value
    //    Output:
    //      range: range selection in enum return to caller. One of 	
    //       IRangeType_IR0,  
    //       IRangeType_IR1,
    //       IRangeType_IR2,
    //       IRangeType_IR3,
    //       IRangeType_IR4,
    //       IRangeType_IR5,
    //       IRangeType_IR6,
    //       IRangeType_IR7,
    //
    // Return Value
    //      true:  pass
    //		false: error
    //
    //##ModelId=4047E4D10013
   bool validateIRange(double rangeval, pate::IRangeSelect &range);

    
   unsigned int pinGroupId ( unsigned int pinNum ) { return pinNum + m_iIODiagSigMapOffset; }

private:	
    // getVRangeEnumFromHW
    // 
    // Purpose: Get voltage range setting from Planet ATE. Upon range type, read back
    //          from drive, compare, ppmu, or FV on 'DC Level Select'.
    //	
    // Function Prototype:
    // bool getVRangeEnumFromHW(csc::UINT32 chanNum, pate::VRangeType rngType, pate::VRangeSelect &rang)
    //
    // Argument
    //   Input:
    //      PinNum: pin number 
    //      rngType: range type
    //   Output:
    //      rangeType: return to caller voltage range type defined on pate namespace..
    //
    // Return Value
    //     true:  pass
    //     false: error
    //
    //##ModelId=4047E4D1009F
   bool getVRangeEnumFromHW(csc::UINT32 chanNum, pate::VRangeType rngType, pate::VRangeSelect &range);


    // setVRangeBitField
    // 
    // Purpose: Set voltage range bits to Planet ATEs associated w/ given group ID
    //          upon range type: drive, compare, FV, ppmu
    //		
    // Function Prototype:
    // bool setVRangeBitField(csc:: UINT32 grpNo, pate::VRangeType rngType, pate::VRangeSelect range)
    //
    // Argument
    //   Input:
    //      grpNo: group ID
    //      rngType: range type, dr, cmp, fv, or ppmu
    //      range: voltage range bits refer to PlanetATE document. 
    //
    // Return Value
    //     true:  pass
    //     false: error
    //
    //##ModelId=4047E4D100C7
   bool setVRangeBitField(csc:: UINT32 grpNo,  pate::VRangeType rngType, pate::VRangeSelect range);

    // setIRangeBitField
    // 
    // Purpose: Set current range bits to Planet ATEs associated w/ given group ID
    //		
    // Function Prototype:
    // bool setIRangeBitField(csc::UINT32 grpNo, pate::IRangeSelect range)
    //
    // Argument
    //   Input:
    //      grpNo: group ID 
    //      range: current range bits refer to PlanetATE document. 
    //
    // Return Value
    //     true:  pass
    //     false: error
    //
    //##ModelId=4047E4D100E5
    bool setIRangeBitField(csc::UINT32 grpNo, pate::IRangeSelect range);


    // VectorOfChannels is defined in ResourceMpaUtil.h 
   void  getActiveChannels( VectorOfChannels& vecOfChnls,
			    csc::UINT32       grpID );

   void pinsEnteredRFVMode ( csc:: UINT32 grpNo );

   void pinsEnteredNoneRFVMode ( csc:: UINT32 grpNo );

    // DC Cal API funcs
public: 
    // load data pate register. 
    // Made public by BJW, 2005-11-02.
   bool loadPateData (csc::UINT32 vpmIndex, csc::UINT32 pateOffset, csc::UINT32 pateData);

   //##ModelId=408428EC0027
    bool setCalBusFS(csc::UINT32 grpID, const bool state);	
   //##ModelId=411BF25B0067
    bool setCalBusFS_ex(csc::UINT32 grpID, const pate::ExtFS_state state);	
   //##ModelId=408428EC006D
    bool setCalBusMon(csc::UINT32 grpID, const bool state);	
   //##ModelId=408428EC00BD
    bool doLevelTypeSetup(const pate::Level_Type level_type);


   //##ModelId=408428EC012B
    bool setOffset (csc:: UINT32 grpID, const pate::Level_Type levelType, const csc::UINT16 offset);


   //##ModelId=408428EC01FD
    bool setGain (csc:: UINT32 grpID, const pate::Level_Type levelType, const csc::UINT16 gain);


	//CR 82504
	static const int kePeData_BITS;

	static const int keGroupNo_BITS;

	static const int keAllData_BITS;

	static const int ke_LPE_BaseAddr;

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

public:
   enum EBitState
   {
      Bit_Off,
      Bit_On
   };

   enum EDataBit
   {
      D0,
      D1,
      D2,
      D3,
      D4,
      D5,
      D6,
      D7,
      D8,
      D9,
      D10,
      D11,
      D12,
      D13,
      D14,
      D15
   };

   bool setRegBit(csc::UINT32 pinNum, csc::UINT32 pateAddr, csc::UINT08 uiBit, csc::UINT16 uiValue);
   bool setRegBit(csc::UINT32 pinNum, csc::UINT32 pateAddr, csc::UINT08 uiBit, csc::UINT16 uiValue, csc::UINT08 uiWrEn);
   bool getRegBit(csc::UINT32 pinNum, csc::UINT32 pateAddr, csc::UINT08 uiBit, csc::UINT16& uiValue);


   bool setRegBits(csc::UINT32 pinNum, csc::UINT32 pateAddr, csc::UINT08 uiMsb, csc::UINT08 uiLsb, csc::UINT16 uiValue);
   bool getRegBits(csc::UINT32 pinNum, csc::UINT32 pateAddr, csc::UINT08 uiMsb, csc::UINT08 uiLsb, csc::UINT16& uiValue);

/////////////////////// Driver ///////////////////////////////////////////////////
   
public:
// PE_DRV_DIN_T
   bool setDriverDZ(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverDZ(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverEZ(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverEZ(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverSelDBp(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverSelDBp(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverSelEnBp(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverSelEnBp(csc::UINT32 pinNum, csc::UINT16& uiValue);

public:
// PE_DRV_CFG

   bool setDriverSelD(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverSelD(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverSelEn(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverSelEn(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverSelDOr(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverSelDOr(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverSelSvEn(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverSelSvEn(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverFastHiZEn(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverFastHiZEn(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverHiZOverride(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverHiZOverride(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverSelEnOR(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverSelEnOR(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverDXor(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverDXor(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverCpuXor(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverCpuXor(csc::UINT32 pinNum, csc::UINT16& uiValue);

public:
//   PE_DRV_CNTL

   bool setDriverSelRtD(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverSelRtD(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverSelRtEn(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverSelRtEn(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverSelRtSv(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverSelRtSv(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverDrMode(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverDrMode(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverHoldD(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverHoldD(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverHoldEn(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverHoldEn(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverHoldSv(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverHoldSv(csc::UINT32 pinNum, csc::UINT16& uiValue);

public:
// PE_D_DSK

   bool setDriverDFd(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverDFd(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverSelDFd(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverSelDFd(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverDCd(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverDCd(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverSelDCd(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverSelDCd(csc::UINT32 pinNum, csc::UINT16& uiValue);

public:
// PE_D_FEAD
   bool setDriverDFfea(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverDFfea(csc::UINT32 pinNum, csc::UINT16& uiValue);
   
   bool setDriverSelDFfea(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverSelDFfea(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverDCfea(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverDCfea(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverSelDCfea(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverSelDCfea(csc::UINT32 pinNum, csc::UINT16& uiValue);

public:
// PE_EN_DSK
   bool setDriverEnFd(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverEnFd(csc::UINT32 pinNum, csc::UINT16& uiValue);
   
   bool setDriverSelEnFd(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverSelEnFd(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverEnCd(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverEnCd(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverSelEnCd(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverSelEnCd(csc::UINT32 pinNum, csc::UINT16& uiValue);


public:
// PE_EN_FEAD
   bool setDriverEnFfea(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverEnFfea(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverSelEnFfea(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverSelEnFfea(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverEnCfea(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverEnCfea(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setDriverSelEnCfea(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getDriverSelEnCfea(csc::UINT32 pinNum, csc::UINT16& uiValue);

/////////////////////////// Comparator ///////////////////////////////////////////////////////////////
public:
// PE_COMP_CFG

   bool setComparatorSelMuA(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorSelMuA(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorSelMuB(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorSelMuB(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorSelChMux(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorSelChMux(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorSelCpuC(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorSelCpuC(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorCpuCA(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorCpuCA(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorCpuCB(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorCpuCB(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorSelCBp(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorSelCBp(csc::UINT32 pinNum, csc::UINT16& uiValue);

public:
// PE_COMP_A_DSK
   bool setComparatorCaFd(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorCaFd(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorSelCaFd(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorSelCaFd(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorCaCd(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorCaCd(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorSelCaCd(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorSelCaCd(csc::UINT32 pinNum, csc::UINT16& uiValue);

public:
// PE_COMP_A_FFEA
   bool setComparatorCaFfea(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorCaFfea(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorSelCaFfea(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorSelCaFfea(csc::UINT32 pinNum, csc::UINT16& uiValue);


public:
// PE_COMP_B_DSK
   bool setComparatorCbFd(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorCbFd(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorSelCbFd(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorSelCbFd(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorCbCd(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorCbCd(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorSelCbCd(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorSelCbCd(csc::UINT32 pinNum, csc::UINT16& uiValue);

public:
// PE_COMP_B_FFEA
   bool setComparatorCbFfea(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorCbFfea(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorSelCbFfea(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorSelCbFfea(csc::UINT32 pinNum, csc::UINT16& uiValue);

public:
// PE_COMP_DIAG

   bool setComparatorRingEn(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorRingEn(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorSelCDiag(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorSelCDiag(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorEnSv(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorEnSv(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorEdgePar(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorEdgePar(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorEnDiag(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorEnDiag(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setComparatorDDiag(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getComparatorDDiag(csc::UINT32 pinNum, csc::UINT16& uiValue);
   

   bool setComparatorCpuPulse(csc::UINT32 pinNum, csc::UINT16 uiValue);

   bool getComparatorRtCa(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool getComparatorRtCb(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool getComparatorPpmuCa(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool getComparatorPpmuCb(csc::UINT32 pinNum, csc::UINT16& uiValue);

/////////////////////// PPMU ///////////////////////////////////////////////////
   
public:
//PE_PPMU_CFG

   //PE_PPMU_CFG		D0-D1	/	PE_FI_FV
   bool setPpmuFiFv(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getPpmuFiFv(csc::UINT32 pinNum, csc::UINT16& uiValue);

	//PE_PPMU_CFG		D2-D3	/	PE_MI_MV
   bool setPpmuMiMv(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getPpmuMiMv(csc::UINT32 pinNum, csc::UINT16& uiValue);

   //PE_PPMU_CFG		D4-D5	/	PE_PPMU_LOOP
   bool setPpmuLoop(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getPpmuLoop(csc::UINT32 pinNum, csc::UINT16& uiValue);

   //PE_PPMU_CFG		D6-D7	/	PE_PPMU_SEL_MU
   bool setPpmuSelMu(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getPpmuSelMu(csc::UINT32 pinNum, csc::UINT16& uiValue);

   //PE_PPMU_CFG		D8-D9	/	PE_PPMU_SEL_MV
   bool setPpmuSelMv(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getPpmuSelMv(csc::UINT32 pinNum, csc::UINT16& uiValue);

   //PE_PPMU_CFG		D10-D11	/	PE_CL_EN
   bool setPpmuClEn(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getPpmuClEn(csc::UINT32 pinNum, csc::UINT16& uiValue);

   //PE_PPMU_CFG		D12-D13	/	PE_PPMU_EN
   bool setPpmuPpmuEn(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getPpmuPpmuEn(csc::UINT32 pinNum, csc::UINT16& uiValue);

//PE_PPMU_IR	D0-D8
   bool setPpmuIR(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getPpmuIR(csc::UINT32 pinNum, csc::UINT16& uiValue);

// PE_PPMU_EXT_F_S
   bool setPpmuEnExtForce(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getPpmuEnExtForce(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setPpmuEnExtSense(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getPpmuEnExtSense(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setPpmuSelExtSense(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getPpmuSelExtSense(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setPpmuSelExtDac(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getPpmuSelExtDac(csc::UINT32 pinNum, csc::UINT16& uiValue);

//PE_PPMU_DIAG		D0-D3,D4	/	MU_DIAG
   bool setPpmuMuDiag(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getPpmuMuDiag(csc::UINT32 pinNum, csc::UINT16& uiValue);

//PE_PPMU_DIAG		D6-D7	/	SEL_MU_DIAG
   bool setPpmuSelMuDiag(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getPpmuSelMuDiag(csc::UINT32 pinNum, csc::UINT16& uiValue);


/////////////////////// Central ///////////////////////////////////////////////////
public:
   //PE_CENT_MNTR		D0-D1	/	PE_MON_OE
   bool setCentralMonOE(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getCentralMonOE(csc::UINT32 pinNum, csc::UINT16& uiValue);

   //PE_CENT_MNTR		D2-D3	/	PE_SEL_MON
   bool setCentralSelMon(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getCentralSelMon(csc::UINT32 pinNum, csc::UINT16& uiValue);

// PE_CPU_FORCE
   bool setCentralCpuD(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getCentralCpuD(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setCentralCpuEn(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getCentralCpuEn(csc::UINT32 pinNum, csc::UINT16& uiValue);

   bool setCentralCpuSv(csc::UINT32 pinNum, csc::UINT16 uiValue);
   bool getCentralCpuSv(csc::UINT32 pinNum, csc::UINT16& uiValue);

   void setPePpmuVrCache(csc::UINT32 uiData);
   csc::UINT32 getPePpmuVrCache(){return m_uiPePpmuVrCache;};

   bool setPPmuImeas(csc::UINT32 pinNum, pate::IRangeSelect Irange, CSCSDPIN96Nvm *nvm);

   bool setPPmuImeasGrp(csc::UINT32 grpID, pate::IRangeSelect Irange, CSCSDPIN96Nvm *nvm);


//////////////////////////////////////////////////////////////////////////

private:  // private data member

   CSCSDPIN96Nvm *m_nvm;
   bool m_applyCalWithRange;
   csc::UINT32 m_previousFVrange[dpin96::IC_VPM_IO_CHAN_NUM];
   csc::UINT32 m_previousDriverRange[dpin96::IC_VPM_IO_CHAN_NUM];
   csc::UINT32 m_previousComparatorRange[dpin96::IC_VPM_IO_CHAN_NUM];
   csc::UINT32 m_previousPMUComparatorRange[dpin96::IC_VPM_IO_CHAN_NUM];
   pate::IRangeSelect m_previousIrange[dpin96::IC_VPM_IO_CHAN_NUM]; // CR118639

   std::map<csc::Channel, pate::IRangeSelect> m_pinsInRfvmMode;

   LTXC::Core::InstrumentInfo const *m_pInstInfo;
   LTXC::Core::RegisterBus & m_dmdBus;
      
   //##ModelId=4048B811030B
    csc::UINT32 m_iPateBaseAddr;   // Planet ATE base address on board.

   //##ModelId=4064B274000A
    csc::UINT32 m_iIODiagSigMapOffset; // holds brd Diagonal Signal Map offset.
                                       // It is one to one signal to IO channel mapping. 

    //##ModelId=4064B2740032
   csc::UINT32 m_iVPMBrdEvenOffset; // holds brd predefined Even Channels offset 

   //##ModelId=4064B274005A
    csc::UINT32 m_iVPMBrdOddOffset;  // holds brd pre-defined Odd Channels offset

   //##ModelId=4064B274008C
    csc::UINT32 m_iVPMBrdAllOffset;  // holds brd pre-defined ALL channels offset

   //##ModelId=40E0648D0173
    csc::UINT32 m_uiBIFifoDepth;     // Bi Fifo Depth 

   //CR 82504 add to remove CPlanetATE
    CSCBits *m_pbPeData;  // 15:0   PE Data, 
    
    CSCBits *m_pbGrpNo;   // 27:16  Group Num
    
    CSCBits *m_pbAllData; // 32:0   All Data
    
    // CSC00083079
    csc::UINT32 m_uiPePpmuVrCache;    // PE_PPMU_VR register local cache for offline mode

    csc::UINT32 m_slot;

    csc::UINT32 m_resID;
};


#endif // __CSCDPIN96PLANETATE_H__



