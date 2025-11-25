#if !defined(_TASK_DPIN96_CAL_H_)
#define      _TASK_DPIN96_CAL_H_

/*******************************************************************************
 *             Copyright(C) 2005 Credence Systems Corporation                  *
 *******************************************************************************/

/*
 *
 * FILE   taskDpin96Cal.h
 *
 *
 *
 * ABSTRACT
 *
 *     This file contains wrapper class declarations for the Diamond diags.
 *
 *
 * REVISION HISTORY
 *-------------------------------------------------------------------------------
 * Jun 27, 2005 B. White       -  Created
 *-------------------------------------------------------------------------------
 * INCLUDES
 */

#include "dcTaskBase.h"
#include "CDCPpmuCalMI_ls.h"    // MIP_TEST_ENABLE


class CSCPipeCalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};
class CSCPipeVerWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCInitCalFilesWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCExtDcCalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCExtDcVerifyWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcGndLevelCalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcComparatorCalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcComparatorVerifyWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcDriverCalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcDriverVerifyWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcFV16CalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcFV16VerifyWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcClampCalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcClampVerifyWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcMVCalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcMVVerifyWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcFICalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcFIVerifyWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcMICalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcMIVerifyWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

#if (MIP_TEST_ENABLE)

#if (CHARACTERIZATION_TOOL_ENABLE)
class CSCDcVenusResistorVerifyWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcPpmuVForceVerifyWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};
#endif  // CHARACTERIZATION_TOOL_ENABLE

class CSCDcMIPerformWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};
#endif // MIP_TEST_ENABLE

class CSCDcCompMICalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcCompMIVerifyWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcResetEEPROMWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCFactoryDeskewCalToMainDeskewCal: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};
class CSCDcFileToEEPROMWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcEEPROMToFileWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcDmmLevelCharWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

//***********************************

class CSCSysCalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCAcVerifyWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCAcMultiBoardCalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDpin96TMS_Wrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCPathResistanceCalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

#endif   //   _TASK_DPIN96_CAL_H_
