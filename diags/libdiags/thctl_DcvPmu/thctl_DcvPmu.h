////////////////////////////////////////////////////////////////////////////////
// File:        thctl_DcvPmu.h
//
// Detailed comments on DcvPmu functions appear in the base class
// (DcvPmu.cpp).  The comments in this file are mainly limited to pointing out
// implementation details, and differences from the generic behavior.
//
////////////////////////////////////////////////////////////////////////////////
//
#ifndef INC_THCTL_DCVPMU
#define INC_THCTL_DCVPMU

#ifndef   WIN32
#define THCTL_DCVPMU_API        /*nothing*/
#define THCTL_DCVPMU_DATA       extern
#define THCTL_DCVPMU_CLASS      /*nothing*/
#else  /* WIN32 */
#ifdef THCTL_DCVPMU_DLL
#define THCTL_DCVPMU_API        __declspec(dllexport)
#define THCTL_DCVPMU_DATA       extern __declspec(dllexport)
#define THCTL_DCVPMU_CLASS      __declspec(dllexport)
#else
#define THCTL_DCVPMU_API        __declspec(dllimport)
#define THCTL_DCVPMU_DATA       extern __declspec(dllimport)
#define THCTL_DCVPMU_CLASS      __declspec(dllimport)
#endif
#endif /* WIN32 */

#include "../thc_DcvPmu/thc_DcvPmu.h"
//#include "DcvPmu.h"
//#include "dev/ThctlBoardCalData.h"

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
class THCTL_DCVPMU_CLASS thctl_dcvpmu : public thc_dcvpmu
{

protected:
  // writeReg to write specific registers. This is used internally in the function for Thcbp and Thctl objects.
  // This is pure virtual and has to be implemented by the derived class.
  virtual void  writeReg_S0CSR( unsigned  int slot, unsigned int data);
  virtual void  writeReg_S1CSR( unsigned  int slot, unsigned int data);
  virtual void  writeReg_S2CSR( unsigned  int slot, unsigned int data);
  virtual void  writeReg_S3CSR( unsigned  int slot, unsigned int data);
  virtual void  writeReg_VSRC( unsigned  int slot, unsigned int data);

};

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

#endif /* INC_THCTL_DCVPMU */
