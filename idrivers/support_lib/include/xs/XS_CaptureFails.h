#ifndef XS_CAPTURE_FAILS_H
#define XS_CAPTURE_FAILS_H

//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_CaptureFails.h
// Created: Dec 20, 2010
// Description:
//

#ifndef UTL_DIGITAL_SUPPORT_H
#include <dev/UTLDigitalSupport.h>
#endif

#include "VirtArray.h"

// Declared in /vobs/idrivers/support_lib/include/xs/XS_PatternExec.h
class XS_FX_PatternBurstStruct;
class XS_RegCaptureFails;

// ---------------------------------------------------------------------------

//ASH UDIGX CaptureFails ---------------------------------
class XS_CaptureFails {
public:
    XS_CaptureFails (UTL_CaptureFailsStruct &setupData);
    ~XS_CaptureFails ();
    
    static int Indent;          /* Static member to identify current indentation */
    
    bool Execute(UTL_DTCaptureFailsStruct& Data);
    
private:
    typedef unsigned _sliceSite;
    typedef unsigned _cycle;
    typedef unsigned _pin;
    
    typedef std::vector<_pin> _pins;
    typedef std::vector<_pin>::iterator _pinsIter;
    typedef std::vector<_pin>& _pinsRef;
    
    typedef std::map<_cycle, _pins> _cycles;
    typedef _cycles::iterator _cyclesIter;
    typedef _cycles& _cyclesRef;
    
    typedef std::map<_sliceSite, _cycles> _sliceSiteCycle;
    typedef std::map<_sliceSite, _cycles>::iterator _sliceSiteCycleIter;
    
    _sliceSiteCycle errSliceSiteCycle;
    
    // Private enums of the class
    enum CaptureFailType {
        Cycles,
        Fails
    };
    enum CFailStatus {
        NoErrors    = 0x0000,
        HasError    = 0x0001,
        ExecThread  = 0x0200,    // VLSI
        ExecPattern = 0x0400     // MSDI
    };
    
    /* Local Internal variables for operation of CaptureFail class, don't make these too big! */
    CaptureFailType FType;
    int Pgid;
    int NumCycles;
    int ActExecs;
    CFailStatus Stat;
    int NumPins;
    
    // Private members of the class
    UTL_CaptureFailsStruct &SetupData;      // Contains  Inputs: Task, Pins, Burst, Pat, Label, MaxExec, MaxFails, StartCycle, PackMode
    XS_FX_PatternBurstStruct *MExecObjPtr;
    
    // Private methods of the class
    void EntrySetup ();
    void ExitSetup ();
    bool CollectFails (UTL_DTCaptureFailsResStruct &res, int num_slices);
    int ReportData (int slice, int site, VIntArray &fails, int nfails, UTL_DTCaptureFailsResStruct &res);
    void AddFail(int slice, int site, int cycle, int pin);
    void SetCurrentFails(UTL_DTCaptureFailsResStruct &res);
    void RemoveFails();
};

// The XS_ScanDatalogFails class is used to collect scan datalog fails using the same hardware resources as the
// XS_CaptureFails uses. This is a separate class because the scan datalog does not start the pattern execution
// and the fails go to a different cache system. To keeps simple this was implemented separately.
class XS_ScanDatalogFails {
public:
    XS_ScanDatalogFails();
    ~XS_ScanDatalogFails();

    bool Setup();
    bool Execute();
private:
    unsigned int BurstId;
    UTL::PinML Pins;
    unsigned int NumCycleFails;
    XS_RegCaptureFails *RC;
    std::vector<UTLDigitalSlice> Slices;
    bool UseRL;

    bool ExecuteRL();		// execute with response log
    bool ExecuteRC();		// execute with reg_cap
};

// The XS_RegCaptureFails class is used to capture fails using the REG_CAP HW FLMY fail capture memory. This interface
// can collect a significant number of fails in a single execution but it can only collect fail cycle and failing pins.
// This hardware is also limited to SVM operating mode. DVM will have to use the log memories.
class XS_RegCaptureFails {
public:
    XS_RegCaptureFails();
    ~XS_RegCaptureFails();

    void SetInput(const utl_IPinML &pins, unsigned int ncycles);
    void Setup(unsigned int ignore_fails = 0);
private:
    utl_IPinML IPins;
    unsigned int NFails;
};

//--------------------------------------------------------
#endif // of #ifndef XS_CAPTURE_FAILS_H
