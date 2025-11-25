////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "UTL_OA_SubFlow.h"
#include "UTL_OA_Bin.h"
#include "UTL_OA_LimitStruct.h"

// UTL namespace
namespace UTL
{


  // ENUM DECLARATIONS *****************************************************
  

  enum BinPriority {
    SOFT_BIN_PRIORITY,       // Lower SW Bin cannot overwrite higher SW Bin
    EXECUTION_ORDER_PRIORITY // Last pass Bin wins
  };
  typedef EnumS<BinPriority> BinPriorityS;

  // STRUCT DECLARATIONS *****************************************************
  struct LimitHeaderInfo {
    StringS Name;
    StringS FileType;
    StringS Revision;
    StringS Date;
    StringS Comment;
  };


  struct FlowControlInfo {
    BoolS     QAEnable;    // Enable or disable Inline QA
    SubFlow   QASubFlow;   // The subflow to run when Inline QA executes. The OnStart subflow is assumed if no QA subflow is specified.
    Bin       QADefaultBin;// This fail bin is used if a test fails QA limits and no other QA bin is specified for the test.
    Bin       QASampleBin; // Only sites in this production pass bin are used for Inline QA.
    UnsignedS QAStartAfter;// Begin the QA flow execution only after this many passing devices have been run in the lot.
    UnsignedS QAInterval;  // Run the Inline QA for each interval, where the interval is expressed in the number of passing devices tested.
    UnsignedS QAStopAfter; // QA sample size, stop running Inline QA after this many QA devices have been tested.
    UnsignedS QARetestCount;           // QA subflow retest count when it fails
    BoolS     QAKeepProductionPassBin; // Used to keep the production pass bin in inline QA
    BinPriorityS Priority;       // Set global pass Bin priority option
    BoolS        SamplingEnable; // Enable or disable test sampling
    BoolS        SkippingEnable; // Enable or disable test skipping
  };
  // CLASS DECLARATION *******************************************************
  class LimitTable : public Object
  {
  public:


    LimitTable();

    LimitTable(const Object &);
    LimitTable(const LimitTable &);
    explicit LimitTable(const MagicVar &);
    LimitTable(const StringS &);
    LimitTable(const char *);
    ~LimitTable();

    LimitTable &operator=(const Object &);
    LimitTable &operator=(const LimitTable &);
    OA_INHERIT_ASSIGN(Object);


    const StringS GetFileName() const;

    bool SetFileName(const StringS &FileName);

    bool LoadLimitFile();


    LimitStruct FindLimit(const IntS &TestNum) const;

    LimitStruct FindLimit(const StringS &Name) const;

    int GetNumberOfLimits() const;

    LimitStruct GetLimit(int Index) const;


    LimitStruct GetDefaultLimit() const;

    void SetDefaultLimit(const LimitStruct &Limit);


    int AddLimitGroup(const StringS &Group);

    int AddLimit(const LimitStruct &Limit);

    int AddLimit(const LimitStruct &Limit, const StringS &Group, int GroupNum);


    LimitHeaderInfo GetHeaderInfo() const;

    void SetHeaderInfo(const LimitHeaderInfo &Header);


    FlowControlInfo GetFlowControlInfo() const;

    void SetFlowControlInfo(const FlowControlInfo &Info);


    bool GetQASampleAllSites() const;


    void SetQASampleAllSites(bool Enable);


    bool GetImprovedUnitScaling() const;


     unsigned int GetTransactionCount() const; 


    static LimitTable Find(const StringS &); // finds an object by name

    static LimitTable Find(const char *);    // finds an object by name


    static LimitTable Create(); // create an anonymous object

    static LimitTable Create(const StringS &); // create a named object

    static LimitTable Create(const char *);    // create a named object
  private:
  };

} // namespace UTL
//------------------------------------------------------------------------------

