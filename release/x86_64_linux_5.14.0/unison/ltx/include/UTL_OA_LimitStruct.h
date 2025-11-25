////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "UnisonVars.h"
#include "GlobalEnums.h"

// UTL namespace
namespace UTL
{


            
  // ENUM DECLARATIONS *******************************************************
  // LimitStruct Increment settings, only used when datalogging M1D arrays
  enum LimitStructInc {
    NO_INCREMENT,      // The data is datalogged as a single MPR record. The same TestID is used for all values.
    INC_BY_TESTNUMBER, // Each array element is datalogged as a PTR with the TestID incremented for each.
    INC_BY_LIMITSTRUCT // Each array element uses a new row in the LimitTable.
  };
  typedef EnumS<LimitStructInc> LimitStructIncS;

  enum LimitStructFlag {
    ARRAY_END,              /* Array End is only used with "DLOG.ArrayLS()", M1D data, 
                            and #INC_BY_LIMITSTRUCT. It is used as a check that the 
                            "DLOG.ArrayLS()" call does not start using unintended limits
                            when traversing the LimitTable. */
    SKIPPING_ENABLE, // Used to enable or disable test skipping
    SAMPLING_ENABLE  // Used to enable or disable test sampling
  };
  typedef EnumS<LimitStructFlag> LimitStructFlagS;

  // CLASS DECLARATION *******************************************************
  class LimitStruct : public Object
  {
  public:


    LimitStruct();
    LimitStruct(const LimitStruct &);
    LimitStruct(const Object &);
    explicit LimitStruct(const MagicVar &);
    LimitStruct(const StringS &);
    LimitStruct(const char *);
    LimitStruct(int TestNum);
    ~LimitStruct();

    LimitStruct &operator=(const LimitStruct &);
    LimitStruct &operator=(const Object &);
    LimitStruct &operator=(const StringS &);
    LimitStruct &operator=(const char *);
    LimitStruct &operator=(int TestNum);
    OA_INHERIT_ASSIGN(Object);

    // These constructors create local objects not belonged to any limit table

    LimitStruct(const IntS TestNum,
                const FloatM &LowLimit, const FloatM &HighLimit,
                const StringS &Units, const Bin &FailBin);

    LimitStruct(const IntS TestNum,
                const IntM &LowLimit, const IntM &HighLimit,
                const StringS &Units, const Bin &FailBin);

    LimitStruct(const IntS TestNum,
                const UnsignedM &LowLimit, const UnsignedM &HighLimit,
                const StringS &Units, const Bin &FailBin);

    LimitStruct(const IntS TestNum,
                const FloatM1D &LowLimit, const FloatM1D &HighLimit,
                const StringS &Units, const Bin &FailBin);

    LimitStruct(const IntS TestNum,
                const IntM1D &LowLimit, const IntM1D &HighLimit,
                const StringS &Units, const Bin &FailBin);

    LimitStruct(const IntS TestNum,
                const UnsignedM1D &LowLimit, const UnsignedM1D &HighLimit,
                const StringS &Units, const Bin &FailBin);

    LimitStruct(const IntS TestNum,
                const BoolM &LowLimit, const BoolM &HighLimit,
                const StringS &Units, const Bin &FailBin);

    LimitStruct(const IntS TestNum,
                const TMResultM &LowLimit, const TMResultM &HighLimit,
                const StringS &Units, const Bin &FailBin);


    IntS GetTestNumber() const;

    void SetTestNumber(const IntS &);



    int GetNumberOfLimitSets() const;


    void SetBin(int, const Bin &);

    
    Bin GetBin(int) const;



    BasicVar GetLowLimit(int index) const;
    

    void SetLowLimit(int, const BasicVar &);


    BasicVar GetHighLimit(int Index) const;


    void SetHighLimit(int, const BasicVar &);


    // ILQA

    

    void SetQABin(const Bin &);

    
    Bin GetQABin() const;


    BasicVar GetQALowLimit() const;

    void SetQALowLimit(const BasicVar &);


    BasicVar GetQAHighLimit() const;

    void SetQAHighLimit(const BasicVar &);


    StringS GetUnits() const;

    void SetUnits(const StringS &Units);


    StringS GetDlogText() const;

    void SetDlogText(const StringS &Text);


    StringS GetName() const;

    void SetName(const StringS &Name);


    BasicVar GetSimulateValue() const;

    void SetSimulateValue(const BasicVar &);


    bool GetFlag(const LimitStructFlagS &Flag) const;

    void SetFlag(const LimitStructFlagS &Flag, bool State);


    TMResultM GetResult() const;


    LimitStructIncS GetIncrement() const;

    void SetIncrement(const LimitStructIncS &Inc);


    UnsignedS GetSamplingStartAfter() const;


    void SetSamplingStartAfter(const UnsignedS &Val);


    UnsignedS GetSamplingInterval() const;


    void SetSamplingInterval(const UnsignedS &Interval);


    bool Activated() const;

    BasicVar GetLowLimit() const;
    void SetLowLimit(const BasicVar &);

    BasicVar GetHighLimit() const;
    void SetHighLimit(const BasicVar &);

    Bin GetFailBin() const;
    void SetFailBin(const Bin &BinObj);

  private:
  };

} // namespace UTL
//------------------------------------------------------------------------------

