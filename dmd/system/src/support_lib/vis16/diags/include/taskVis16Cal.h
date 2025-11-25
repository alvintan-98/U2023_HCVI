
#if !defined(_TASKVIS16CAL_H_)
#define      _TASKVIS16CAL_H_


/*******************************************************************************
 *             Copyright(C) 2005 Credence Systems Corporation                  *
 *******************************************************************************/

/*
 *
 * FILE   CVIS16Calibration.h
 *
 *
 *
 * ABSTRACT
 *
 *     This file contains a base class for all VIS16 diags and calls.
 *     It extends CTaskBase with some VIS16 specific stuff.
 *
 *
 * REVISION HISTORY
 *-------------------------------------------------------------------------------
 * Aug 16, 2005 Raimund Baltin       -  Created
 *-------------------------------------------------------------------------------
 * INCLUDES
 */
 
 #include "CVIS16DiagTools.h"
#include "vector"
#include "string"
#include "CSCDMMInterface.h"
 
class Vis16ResetEeprom:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16ResetEeprom()
   {
   }
   ~Vis16ResetEeprom()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};  

class Vis16CalTestVersionRegister:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16CalTestVersionRegister()
   {
   }
   ~Vis16CalTestVersionRegister()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
}; 
 

class Vis16VRangeCalibration:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16VRangeCalibration()
   {
   }
   ~Vis16VRangeCalibration()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};

class Vis16VoltageChk:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16VoltageChk()
   {
   }
   ~Vis16VoltageChk()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};


class Vis16CMRRICalibration:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16CMRRICalibration()
   {
   }
   ~Vis16CMRRICalibration()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};


class Vis16IRangeCalibration:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16IRangeCalibration()
   {
   }
   ~Vis16IRangeCalibration()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};


class Vis16IRangeCalibrationInt:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16IRangeCalibrationInt()
   {
   }
   ~Vis16IRangeCalibrationInt()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};


class Vis16VDiffRangeCalibration:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16VDiffRangeCalibration()
   {
   }
   ~Vis16VDiffRangeCalibration()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};

class Vis16RLoadCalibration:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16RLoadCalibration()
   {
   }
   ~Vis16RLoadCalibration()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};

class Vis16CheckTemperature:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16CheckTemperature()
   {
   }
   ~Vis16CheckTemperature()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};


class Vis16EEPRomStoreWrapper:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16EEPRomStoreWrapper()
   {
   }
   ~Vis16EEPRomStoreWrapper()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};
class Vis16EEPRomRestoreWrapper:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16EEPRomRestoreWrapper()
   {
   }
   ~Vis16EEPRomRestoreWrapper()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};


#endif


