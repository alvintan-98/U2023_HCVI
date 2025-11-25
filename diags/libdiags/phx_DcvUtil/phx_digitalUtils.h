#pragma once
//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2012 by LTXC,
//*                         Milpitas, California.                 
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
//*                         All Rights Reserved.                                 
//*                                                                              
//*    LTXC reserves all rights, title and interest with respect to copying,      
//*    modification or the distribution of such software programs and associated 
//*    documentation.                                                            
//*                                                                              
//*************************************************************************************
//*
//* Module:  
//*
//* Purpose:
//*
//* History:
//*          12/21/2012  -Adel-  Created.
//*
//* NOTES:
//*
//*************************************************************************************


#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument

class Phx_digitalUtils {
public:

static void PhxWriteReg(LTXC::XDB::REG_ADDR_TYPE regAddr,
      unsigned int slot,
      unsigned int segment,
      unsigned int data);

static signed int PhxReadReg(LTXC::XDB::REG_ADDR_TYPE regAddr,
      unsigned int slot,
      unsigned int segment);



static void msLoadboardPower(unsigned int module, bool onOff);
enum {eventa_ref = 20, clk50_ref, high_ref};
  // If isClkRef50 bool is true then connect to it otherwise connect to the slot.
static void connectMSReference(unsigned int slot, bool isClkRef50=false);
static void connectMSRelayTree(unsigned int slot, double cmpLvl);
static LTXC::Core::Instrument *getMainStreet (int module);
static int getMSSduSlot (LTXC::Core::Instrument &lbrd);
static bool rightFingerBoard (LTXC::Core::Instrument *mainStreet, int slot, std::string fbName);
static bool isPhaseDetectHi (int slot);
static void resetCbits (unsigned int slot); // open all the Cbits on the SDU
static void pwrDownLoadBoard (unsigned int slot); // turn off all the powers on the SDU


private:
static void MsSduWriteReg
    (LTXC::XDB::REG_ADDR_TYPE regAddr, unsigned int module,unsigned int data); 
static int fingerDashNum;
};
