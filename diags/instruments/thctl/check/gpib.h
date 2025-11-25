//*************************************************************************************
//*
//*          Confidential and Proprietary.  Copyright 2018 by LTXC,
//*                         Milpitas, California
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
//*                         All Rights Reserved.
//*
//*    LTXC reserves all rights, title and interest with respect to copying,
//*    modification or the distribution of such software programs and associated
//*    documentation
//*
//*************************************************************************************
//*
//*************************************************************************************

#include "DCVBase.h"


class Gpib48VPowerCycle : public DCVBase
{
  public:
    virtual void InitParams();
    virtual void TaskSetup() {}
    virtual void DCVTaskExecute();
    virtual void TaskCleanup(bool is_reset) {}
    virtual void UpdateCharParams() {}
};

class GpibLoadboardDown : public DCVBase
{
  public:
    virtual void InitParams();
    virtual void TaskSetup() {}
    virtual void DCVTaskExecute();
    virtual void TaskCleanup(bool is_reset) {}
    virtual void UpdateCharParams() {}
};

class GpibLoadboardUp : public DCVBase
{
  public:
    virtual void InitParams();
    virtual void TaskSetup() {}
    virtual void DCVTaskExecute();
    virtual void TaskCleanup(bool is_reset) {}
    virtual void UpdateCharParams() {}
};

