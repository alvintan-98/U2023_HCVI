
#if !defined(_TASKVIS16VER_H_)
#define      _TASKVIS16VER_H_


/*******************************************************************************
 *             Copyright(C) 2005 Credence Systems Corporation                  *
 *******************************************************************************/

/*
 *
 * FILE   taskVis16Ver.h
 *
 *
 *
 * ABSTRACT
 *
 *     This file contains a base class for all VIS16 verification  and calls.
 *     It extends CTaskBase with some VIS16 specific stuff.
 *
 *
 * REVISION HISTORY
 *-------------------------------------------------------------------------------
 *  2/25/08  -  Created
 *-------------------------------------------------------------------------------
 * INCLUDES
 */
 
 #include "CVIS16DiagTools.h"
#include "vector"
#include "string"
#include "CSCDMMInterface.h"
 
class Vis16VRangeVerification:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16VRangeVerification()
   {
   }
   ~Vis16VRangeVerification()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};


class Vis16CMRRIVerification:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16CMRRIVerification()
   {
   }
   ~Vis16CMRRIVerification()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};


class Vis16IRangeVerification:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16IRangeVerification()
   {
   }
   ~Vis16IRangeVerification()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};

class Vis16VDiffRangeVerification:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16VDiffRangeVerification()
   {
   }
   ~Vis16VDiffRangeVerification()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};

class Vis16RLoadVerification:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16RLoadVerification()
   {
   }
   ~Vis16RLoadVerification()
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

class Vi1xMeasureCurrentLeakage:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vi1xMeasureCurrentLeakage()
   {
   }
   ~Vi1xMeasureCurrentLeakage()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};


#endif


