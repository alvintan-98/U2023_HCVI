//******************************************************************************
//
//  Module : FXTMU_Calibration.hxx
//  Purpose: Header file for FXTMU_Calibration
//
//******************************************************************************

#if !defined(_FXTMU_CALIBRATION_HXX_)
#define _FXTMU_CALIBRATION_HXX_

// IMPORT LIBRARIES ************************************************************

#include <stddef.h>

//#include <tm_globals.h>

#include "ExprEnums.0"
#include "mtplib/mtp_boolean.h"
#include "mtplib/evx_typedefs.hxx"

// CONSTANT DECLARATION ********************************************************

class EV_Pgid;

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

#if defined(FXTMU_TEST_METHOD)
class FXTMP_Calibration
#else
class FXTMU_Calibration
#endif
{
   public:

      tm_rslt                 Execute( const EV_Pgid *pins = NULL );

#if defined(FXTMU_TEST_METHOD)
      FXTMP_Calibration( int32 th, boolean verify_mode );
      ~FXTMP_Calibration( void );
#else
      FXTMU_Calibration( int32 th, boolean verify_mode );
      ~FXTMU_Calibration( void );
#endif

      // The following functions are initially coded by the MethodTool in the cxx file.

   private:
      // Here are the 'parameters' to the pseudo-TestMethod.
      boolean                             ShmooOnFail;
      boolean                             VerifyMode;
      boolean                             GenerateCSV;
      int                                 m_testHeadNum;
      arg_switch                          Characterization_Args;
      arg_switch                          DeviceAnalysis_Args;
}; // class FXTMU_Calibration */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~


#endif // _FXTMU_CALIBRATION_HXX_
