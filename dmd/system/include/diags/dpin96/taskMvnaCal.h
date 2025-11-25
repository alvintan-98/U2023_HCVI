#if !defined(_TASK_MVNA_CAL_H_)
#define      _TASK_MVNA_CAL_H_

/*******************************************************************************
 *             Copyright(C) 2006 Credence Systems Corporation                  *
 *******************************************************************************/

/*
 *
 * FILE   taskMvnaCal.h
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
 * 
 *-------------------------------------------------------------------------------
 * INCLUDES
 */

#include "dcTaskBase.h"

class CSCDpin96RFMultiCalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

#endif   //   _TASK_MVNA_CAL_H_
