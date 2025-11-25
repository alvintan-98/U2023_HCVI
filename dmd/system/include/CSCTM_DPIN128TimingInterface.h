//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 3/06/03 9:21p $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: CSCTM_DPIN128TimingInterface.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2001
//
//   Version:       1.0
//
//   Date:          July, 07, 2003
//
//   Author:        Hanna Cai
//
//   Description:   CSCDPIN128TimingInterface is an abstract class that exposes
//                  the timing fucntions of the DPIN128 to the client
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//	 07/07/2003		1.0		Hanna Cai		Created
//
//=============================================================================

#ifndef __CSCTM_DPIN128TIMINGINTERFACE_H__
#define __CSCTM_DPIN128TIMINGINTERFACE_H__

#include "CscDmdApi.h"
#include "CSCGenericException.h"
class CSCDPIN128TimingInterface{
public:
    virtual ~CSCDPIN128TimingInterface() {}

   //  Setting the per-pin format on the specified signal. 
   //  This function sends a format down to the hardware. In the DPIN128
   // implementation, the format is set per signal/channel in the FPGA design,
   // not the native Gemini format selection 
   //  Dependencies - This function requires that the signals specified by the
   // signal name must be valid 
   // Enum:
   virtual void setFormat(
      // Description: An enum value representing which format to send to the
      // hardware
      // Direction: Pass-In
      // Unit: N/A
      // Value: RZ
      // Description: The waveform always return to low no matter what the data
      // state is, 2 transitions
      // Value: RO
      // Description: The waveform always return to high no matter what the
      // data state is, 2 transitions
      // Value: NR
      // Description: The waveform goes to data and does not return to any
      // specified state, 1 transition
      // Value: UNKNOWN_FORMAT
      // Description: Never do this! Do not set a format to unknown state!
      const CSC::DMD::CSCDPIN128TimingFormat format) throw(CSCErrorHardwareFailureException, std::exception) = 0;

   //  Setting the per-pin format on the specified signal. 
   //  This function sends a format down to the hardware. In the DPIN128
   // implementation, the format is set per signal/channel in the FPGA design,
   // not the native Gemini format selection 
   //  Dependencies - None 
   virtual CSC::DMD::CSCDPIN128TimingFormat getFormat() throw(CSCErrorHardwareFailureException, std::exception) = 0;
   

   //  Set the edge placement for the drive edge of signal specified. 
   //  This function sends a drive edge timing down to the hardware. In the
   // DPIN128 implementation, the edges are listed in the sequential order. The
   // first one is not necessaily drive high edge, it's the first occuring edge
   // whether high or low 
   //  Dependencies - None 
   virtual void setDriveTime(
      // Description: A zero based number representing all the drive edgesin
      // time sequential order, not necessarily drive high, low or enable. Ie,
      // the first occurring time edge placement has eventNum of 0, the second
      // 1, so on so forth
      // Direction: Pass-In
      // Unit: N/A
      unsigned int eventNum, 
      // Description: The edge placement value to be assigned to the edge
      // Direction: Pass-In
      // Unit: Seconds
      const double time) 
        throw(CSCErrorOutOfRangeException,CSCErrorHardwareFailureException, std::exception) = 0;

   //  Get the drive edge placement from the hardware for specified signal.
   // This function gets a drive edge timing from the hardware. In the DPIN128
   // implementation, the edges are listed in the sequential order. The first
   // one is not necessaily drive high edge, it's the first occuring edge
   // whether high or low 
   //  Dependencies - None 
   virtual double getDriveTime(
      // Description: A zero based number representing all the drive edgesin
      // time sequential order, not necessarily drive high, low or enable. Ie,
      // the first occurring time edge placement has eventNum of 0, the second
      // 1, so on so forth
      // Direction: Pass-In
      // Unit: N/A
      const unsigned int eventNum) 
        throw(CSCErrorOutOfRangeException,CSCErrorHardwareFailureException, std::exception) = 0;

   //  Setting the edge placement value for the compare time edge for specified
   // signal 
   //  This function sends a compare edge timing down to the hardware. In the
   // DPIN128 implementation, There is only one edge for the compare timing, so
   // there is no edge selection field 
   //  Dependencies - None 
    virtual void setCompareTime(
      // Description: The edge placement value for the compare edge
      // Direction: Pass-In
      // Unit: Seconds
      const double time) throw(CSCErrorHardwareFailureException, std::exception) = 0;

   //  Get from hardware the edge placement value for the compare timing edge
   // for the specified signal 
   //  This function gets a compare edge timing from the hardware. In the
   // DPIN128 implementation, There is only one edge for the compare timing, so
   // there is no edge selection field 
   //  Dependencies - None 
   virtual double getCompareTime() throw(CSCErrorHardwareFailureException, std::exception) = 0;
};

#endif

