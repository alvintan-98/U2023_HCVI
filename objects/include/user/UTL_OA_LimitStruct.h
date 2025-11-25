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
    /** @file
    @brief Defines @ref LimitStructAPIs "LimitStruct" object APIs */
	/**
    @defgroup LimitStructAPIs LimitStruct
    @{
    @ingroup  ObjectAccess
    @par LimitStruct Unison Syntax
            
    The Unison object access includes an object called LimitStruct
    to contain the fields of a single limit definition in a LimitTable.
    Usually the LimitTable is a read-only object programmed by the Unison 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_TestTool">Test Tool</a>
    LimitTable Editor. A LimitStruct object contains the following fields:
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Type }
         @header{ Description }
      @endrow
      @startrow
         @cell{ TestNumber }
         @cell{ IntS }
         @cell{ Unique test number }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ StringS }
         @cell{ Name for this LimitStruct }
      @endrow
      @startrow
         @cell{ SamplingStartAfter }
         @cell{ UnsignedS }
         @cell{ Sets how many program runs to wait before starting
                 <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_TestSampling">
                 Test Sampling</a>.  }
      @endrow
      @startrow
         @cell{ SamplingInterval }
         @cell{ UnsignedS }
         @cell{ Sets how many program runs occur for each test sample. }
      @endrow
      @startrow
         @cell{ LowLimit }
         @cell{ BasicVar }
         @cell{ Test low limit }
      @endrow
      @startrow
         @cell{ HighLimit }
         @cell{ BasicVar }
         @cell{ Test high limit }
      @endrow
      @startrow
         @cell{ %Bin }
         @cell{ Bin }
         @cell{ Bin object executed on limits processing, see @ref LimitStructBin "LimitStruct Binning".
               If <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_LimitStructDowngrade">
            LimitTable Downgrade Binning</a> is enabled in the LimitTable header, multiple sets of limits and Bins, labeled A, B, C, ..., can be defined.  }
      @endrow
      @startrow
         @cell{ QALowLimit }
         @cell{ BasicVar }
         @cell{ Test low limit, used for Inline QA }
      @endrow
      @startrow
         @cell{ QAHighLimit }
         @cell{ BasicVar }
         @cell{ QATest high limit, used for Inline QA }
      @endrow
      @startrow
         @cell{ QABin }
         @cell{ Bin }
         @cell{ QA Bin object, used for Inline QA }
      @endrow
      @startrow
         @cell{ Units }
         @cell{ StringS }
         @cell{ Limit units (V\, mA\, ns\, etc.) }
      @endrow
      @startrow
         @cell{ DlogText }
         @cell{ StringS }
         @cell{ Datalog description text }
      @endrow
      @startrow
         @cell{ SimulateValue }
         @cell{ BasicVar }
         @cell{ Value used as the result when run in simulation }
      @endrow
      @startrow
         @cell{ Increment }
         @cell{ #LimitStructInc }
         @cell{ Datalog option - only used when datalogging arrays }
      @endrow
      @startrow
         @cell{ Flags }
         @cell{ #LimitStructFlag }
         @cell{ #SKIPPING_ENABLE, #SAMPLING_ENABLE, Datalog #ARRAY_END flag }
      @endrow
      @startrow
         @cell{ Result }
         @cell{ TMResultM }
         @cell{ Read-only result after DLOG.ValueLS() or DLOG.FunctionalLS() }
      @endrow
    @endtable

    @note
    The %Bin in the LimitStruct indicates the Bin to be executed (if any) by the limits processing. It's not required by default. 
    However, a fault will be produced if %Bin does not resolve to a valid Bin if the
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Datalog_and_Binning&topic=subsection_VerifyBin">Verify Bin</a>
    feature is enabled. When Verify %Bin is enabled, the NullBin can be used to avoid the fault.
    */
            
  // ENUM DECLARATIONS *******************************************************
  /// @details LimitStruct Increment settings, only used when datalogging M1D arrays
  enum LimitStructInc {
    NO_INCREMENT,      ///< The data is datalogged as a single MPR record. The same TestID is used for all values.
    INC_BY_TESTNUMBER, ///< Each array element is datalogged as a PTR with the TestID incremented for each.
    INC_BY_LIMITSTRUCT ///< Each array element uses a new row in the LimitTable.
  };
  typedef EnumS<LimitStructInc> LimitStructIncS;

  enum LimitStructFlag {
    ARRAY_END,              /**< Array End is only used with @ref DLOGArrayLS "DLOG.ArrayLS()", M1D data, 
                            and #INC_BY_LIMITSTRUCT. It is used as a check that the 
                            @ref DLOGArrayLS "DLOG.ArrayLS()" call does not start using unintended limits
                            when traversing the LimitTable. */
    SKIPPING_ENABLE, ///< Used to enable or disable test skipping
    SAMPLING_ENABLE  ///< Used to enable or disable test sampling
  };
  typedef EnumS<LimitStructFlag> LimitStructFlagS;

   /** @}  */
  // CLASS DECLARATION *******************************************************
  class LimitStruct : public Object
  {
  public:
	/**
    @addtogroup LimitStructAPIs
    @{
    @ingroup  ObjectAccess */
    /**
    @par Synopsis
    
    - LimitStruct myLimitStruct(TestNum);
    - LimitStruct myLimitStruct(Name);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ int TestNum }
         @cell{ I }
         @cell{ Positive integer number which matches the TestNumber field of a LimitStruct in the active LimitTable. }
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Valid string which matches the name of a LimitStruct in the active LimitTable. }
      @endrow
    @endtable
    
    @par Description
    
    These initialization constructors for the LimitStruct class are
    used to create an object reference to limits in the active LimitTable
    based on the test number or LimitStruct name.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ TestNum }
         @cell{ TestNumber of a LimitStruct in the active LimitTable.
                If a LimitStruct with the same number is not found
                in the active LimitTable this constructor will fault. }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ Name of a LimitStruct in the active LimitTable. If
                the string is invalid or if a LimitStruct with the
                same name is not found in the active LimitTable this constructor will fault. }
      @endrow
    @endtable
    @par Synopsis
    
    - LimitStruct myLimitStruct(TestNum, LowLimit, HighLimit, Units, FailBin);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @emptycell
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ IntS TestNum }
         @cell{ I }
         @cell{ Positive integer value. }
      @endrow
      @startrow
         @cell{ FloatM\, IntM\, UnsignedM\, FloatM1D\, IntM1D\,
                UnsignedM1D\, BoolM\, TMResultM  LowLimit }
         @cell{ I }
         @cell{ Valid variable or UTL_VOID to omit. }
      @endrow
      @startrow
         @cell{ FloatM\, IntM\, UnsignedM\, FloatM1D\, IntM1D\,
                UnsignedM1D\, BoolM\, TMResultM  HighLimit }
         @cell{ I }
         @cell{ Valid variable or UTL_VOID to omit. }
      @endrow
      @startrow
         @cell{ StringS Units }
         @cell{ I }
         @cell{ Valid string or UTL_VOID to omit. }
      @endrow
      @startrow
         @cell{ Bin FailBin }
         @cell{ I }
         @cell{ Bin object. }
      @endrow
    @endtable
    
    @par Description
    
    This initialization constructor is used to compose a local LimitStruct.
    This is provided as a convenience to save time in programming.
    The same task can be accomplished with all the access methods defined below.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ TestNum }
         @cell{ The Test Number to set the TestNumber field to. }
      @endrow
      @startrow
         @cell{ LowLimit }
         @cell{ The lower limit to set the LowLimit field to. If
                UTL_VOID is specified this field will be cleared within the LimitStruct. }
      @endrow
      @startrow
         @cell{ HighLimit }
         @cell{ The upper limit to set the HighLimit field to. If
                UTL_VOID is specified this field will be cleared within the LimitStruct. }
      @endrow
      @startrow
         @cell{ Units }
         @cell{ The unit string to set the Units field to. If UTL_VOID
                or an empty string is specified this field will be cleared within the LimitStruct. }
      @endrow
      @startrow
         @cell{ FailBin }
         @cell{ The Bin object reference to set the FailBin field
                to. If invalid Bin is specified this field will be cleared within the LimitStruct. }
      @endrow
    @endtable
    @par Synopsis
    
    - LimitStruct myLimitStruct(Other);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ LimitStruct Other }
         @cell{ I }
         @cell{ Any LimitStruct object. }
      @endrow
    @endtable
    
    @par Description
    
    This initialization constructor is used to copy a local LimitStruct or an object reference to limits in LimitTable.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Other }
         @cell{ Any LimitStruct. If Other is a local copy\, this
                will make the new local LimitStruct equal in content
                to the Other LimitStruct but they will share no
                internal variables. If Other is an object reference\,
                this will create an object reference to the same limit. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0002 - Invalid parameter.
    
    @par Examples
    
    @code
LimitStruct l1(0x1001); // Get a reference to limit
LimitStruct l2("t0023"); // Get a reference of named limit
LimitStruct l4(0x23, -3, 5, "uS", Fail1Bin);
LimitStruct l3(l1); // Get a reference to limit
LimitStruct l5(l4); // Create and copy
    @endcode
    
    @par See Also
    
    */
    LimitStruct();
    /** See @ref LimitStruct() */
    LimitStruct(const LimitStruct &);
    /** See @ref LimitStruct() */
    LimitStruct(const Object &);
    /** See @ref LimitStruct() */
    explicit LimitStruct(const MagicVar &);
    /** See @ref LimitStruct() */
    LimitStruct(const StringS &);
    /** See @ref LimitStruct() */
    LimitStruct(const char *);
    /** See @ref LimitStruct() */
    LimitStruct(int TestNum);
    ~LimitStruct();

    /** See @ref LimitStruct() */
    LimitStruct &operator=(const LimitStruct &);
    /** See @ref LimitStruct() */
    LimitStruct &operator=(const Object &);
    /** See @ref LimitStruct() */
    LimitStruct &operator=(const StringS &);
    /** See @ref LimitStruct() */
    LimitStruct &operator=(const char *);
    /** See @ref LimitStruct() */
    LimitStruct &operator=(int TestNum);
    /** @cond OMIT */
    OA_INHERIT_ASSIGN(Object);
    /** @endcond */

    // These constructors create local objects not belonged to any limit table

    /** See @ref LimitStruct() */
    LimitStruct(const IntS TestNum,
                const FloatM &LowLimit, const FloatM &HighLimit,
                const StringS &Units, const Bin &FailBin);

    /** See @ref LimitStruct() */
    LimitStruct(const IntS TestNum,
                const IntM &LowLimit, const IntM &HighLimit,
                const StringS &Units, const Bin &FailBin);

    /** See @ref LimitStruct() */
    LimitStruct(const IntS TestNum,
                const UnsignedM &LowLimit, const UnsignedM &HighLimit,
                const StringS &Units, const Bin &FailBin);

    /** See @ref LimitStruct() */
    LimitStruct(const IntS TestNum,
                const FloatM1D &LowLimit, const FloatM1D &HighLimit,
                const StringS &Units, const Bin &FailBin);

    /** See @ref LimitStruct() */
    LimitStruct(const IntS TestNum,
                const IntM1D &LowLimit, const IntM1D &HighLimit,
                const StringS &Units, const Bin &FailBin);

    /** See @ref LimitStruct() */
    LimitStruct(const IntS TestNum,
                const UnsignedM1D &LowLimit, const UnsignedM1D &HighLimit,
                const StringS &Units, const Bin &FailBin);

    /** See @ref LimitStruct() */
    LimitStruct(const IntS TestNum,
                const BoolM &LowLimit, const BoolM &HighLimit,
                const StringS &Units, const Bin &FailBin);

    /** See @ref LimitStruct() */
    LimitStruct(const IntS TestNum,
                const TMResultM &LowLimit, const TMResultM &HighLimit,
                const StringS &Units, const Bin &FailBin);

    /**
    @par Synopsis
    
    - IntS myTestNum = myLimitStruct.GetTestNumber ();
    
    @par Description
    
    The GetTestNumber method returns the value of the TestNumber field in the LimitStruct.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Valid IntS or UTL_VOID if the field has not been programmed yet. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
IntS tnum = l1.GetTestNumber();
    @endcode
    
    @par See Also
            
    - SetTestNumber() - set the test number
    */
    IntS GetTestNumber() const;
    /**
    @par Synopsis
    
    - myLimitStruct.SetTestNumber (TestNum);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ IntS TestNum }
         @cell{ I }
         @cell{ Positive integer value }
      @endrow
    @endtable
    
    @par Description
    
    The SetTestNumber method is used to update the value of the TestNumber field within the LimitStruct.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ TestNum }
         @cell{ The Test Number to set the TestNumber field to. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
l1.SetTestNumber(0x1001);
    @endcode
    
    @par See Also
    
    - GetTestNumber() - get the test number
    */
    void SetTestNumber(const IntS &);

    /**
    @par Synopsis
    
    - int mylimitCount = myLimitStruct.GetNumberOfLimitSets ();
    
    @par Description
    
    This method returns the count of limit sets defined in the LimitStruct,
    for use with GetLowLimit(), GetHighLimit(), and GetBin(). If 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_LimitStructDowngrade">
    LimitTable Downgrade Binning</a> is enabled, a LimitStruct can define
    multiple sets of limits, with a Low Limit, High Limit, and %Bin for each.
    Otherwise a LimitStruct can only define one set of limits, and this API
    returns a 1.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ the count }
      @endrow
    @endtable
    
    @par Examples
    
    @code
for(int it = 0; it < TestLimit.GetNumberOfLimitSets(); ++it)
{
    FloatS HighLimit = TestLimit.GetHighLimit(it).GetFloatM().GetScalarValue();
    FloatS LowLimit = TestLimit.GetLowLimit(it).GetFloatM().GetScalarValue();
}
    @endcode
    
    @par See Also
            
    - GetHighLimit() - get the HighLimit
    - SetHighLimit() - set the HighLimit
    - GetLowLimit() - get the LowLimit
    - SetLowLimit() - set the LowLimit
    - Reference help on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_LimitStructDowngrade">
    LimitTable Downgrade Binning</a>
    */

    int GetNumberOfLimitSets() const;

    /**
    @par Synopsis
    
    - myLimitStruct.SetBin (Index, Bin);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ int Index }
         @cell{ I }
         @cell{ Test limit index, must be less than the value returned by GetNumberOfLimitSets(). }
      @endrow
      @startrow
         @cell{ Bin %Bin }
         @cell{ I }
         @cell{ Bin for the selected test limit set. }
      @endrow
    @endtable
              
    @par Description
    
    Sets the Bin for the selected test limit set.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Index }
         @cell{ the index }
      @endrow
      @startrow
         @cell{ Bin }
         @cell{ the Bin to set for the selected test limit set. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
for(int it = 0; it < TestLimit.GetNumberOfLimitSets(); ++it)
{
    TestLimit.SetBin(it, MyFailBin);
}
    @endcode
    
    @par See Also
            
    - GetBin() - get the bin at an index
    - GetNumberOfLimitSets() - get the number of limit sets
    */
    void SetBin(int, const Bin &);

    /**
    @par Synopsis
    
    - Bin myLimitBin = myLimitStruct.GetBin (Index);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Index }
         @cell{ I }
         @cell{ Test limit index, must be less than the value returned by GetNumberOfLimitSets(). }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ Bin %Bin for the selected test limit set. }
      @endrow
    @endtable
    
    @par Description
    
    Gets the Bin for the selected test limit set.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Index }
         @cell{ the index }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ the bin at that index }
      @endrow
    @endtable
    
    @par Examples
    
    @code
for(int it = 0; it < TestLimit.GetNumberOfLimitSets(); ++it)
{
    Bin bin = TestLimit.GetBin(it);
}
    @endcode
    
    @par See Also
            
    - SetBin() - set the bin at an index
    - GetNumberOfLimitSets() - get the number of limits
    */    
    Bin GetBin(int) const;

    /**
    @par Synopsis
    
    - BasicVar myLowLimit = myLimitStruct.GetLowLimit (Index);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Index }
         @cell{ I }
         @cell{ Test limit index, must be less than the value returned by GetNumberOfLimitSets(). }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ BasicVar Limit }
      @endrow
    @endtable
    
    @par Description
    
    The GetLowLimit method returns the assigned value of the LowLimit
    field in the LimitStruct, for the selected test limit set. The methods for figuring out the type
    and configuration of the variable are defined within the BasicVar
    object. If the LimitStruct defines the scalable Units, the scaled
    value is returned. For example, if the LowLimit value is 1.0
    and the Units is mV then 0.001 is returned.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Index }
         @cell{ Test limit index. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ BasicVar representing a FloatM\, FloatM1D\, IntM\,
                IntM1D\, UnsignedM\, UnsignedM1D\, BoolM\, TMResultM\, or UTL_VOID. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
LimitTable AllLimits = TestProg.GetActiveLimitTable();
LimitStruct TestLimit = AllLimits.FindLimit(TestName);
FloatS HighLimit, LowLimit;
if (TestLimit.Valid()){
    HighLimit = TestLimit.GetHighLimit().GetFloatM().GetScalarValue();
    LowLimit = TestLimit.GetLowLimit().GetFloatM().GetScalarValue();
}
    @endcode
    
    @par See Also
            
    - GetHighLimit() - get the HighLimit
    - SetHighLimit() - set the HighLimit
    - SetLowLimit() - set the LowLimit
    - GetNumberOfLimitSets() - get the number of limit sets
    */

    BasicVar GetLowLimit(int index) const;
    
    /**
    @par Synopsis
    
    - myLimitStruct.SetLowLimit (Index, LowLimit);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Index }
         @cell{ I }
         @cell{ Test limit index, must be less than the value returned by GetNumberOfLimitSets(). }
      @endrow
      @startrow
         @cell{ BasicVar LowLimit }
         @cell{ I }
         @cell{ FloatM\, FloatM1D\, IntM\, IntM1D\, UnsignedM\, UnsignedM1D\, BoolM\, TMResultM variable or UTL_VOID. }
      @endrow
    @endtable
    
    @par Description
    
    The SetLowLimit method is used to update the value of the LowLimit field within the LimitStruct,
    for the selected test limit set.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Index }
         @cell{ Test limit index. }
      @endrow
      @startrow
         @cell{ LowLimit }
         @cell{ The value to set the LowLimit field to. If UTL_VOID
                is specified this field will be cleared within the LimitStruct. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0002 - Invalid parameter.
    
    @par Examples
    
    @code
l1.SetLowLimit(FloatM1D(Pins.GetNumPins(), -1V));
    @endcode
    
    @par See Also
    
    - GetHighLimit() - get the HighLimit
    - SetHighLimit() - set the HighLimit
    - GetLowLimit() - get the LowLimit
    - GetNumberOfLimitSets() - get the number of limit sets
    */
    void SetLowLimit(int, const BasicVar &);

    /**
    @par Synopsis
    
    - BasicVar myHighLimit = myLimitStruct.GetHighLimit (Index);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Index }
         @cell{ I }
         @cell{ Test limit index, must be less than the value returned by GetNumberOfLimitSets(). }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ BasicVar Limit }
      @endrow
    @endtable
    
    @par Description
    
    The GetHighLimit method returns the assigned value of the HighLimit
    field in the LimitStruct, for the select test limit set. The methods for figuring out the type
    and configuration of the variable are defined within the BasicVar
    object. If the LimitStruct defines the scalable Units, the scaled
    value is returned. For example, if the HighLimit value is 1.0
    and the Units is mV then 0.001 is returned
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Index }
         @cell{ Test limit index. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ BasicVar representing a FloatM\, FloatM1D\, IntM\,
                IntM1D\, UnsignedM\, UnsignedM1D\, BoolM\, TMResultM\, or UTL_VOID. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
LimitTable AllLimits = TestProg.GetActiveLimitTable();
LimitStruct TestLimit = AllLimits.FindLimit(TestName);
FloatS HighLimit, LowLimit;
if (TestLimit.Valid()){
    HighLimit = TestLimit.GetHighLimit().GetFloatM().GetScalarValue();
    LowLimit = TestLimit.GetLowLimit().GetFloatM().GetScalarValue();
}
    @endcode
    
    @par See Also
    
    - SetHighLimit() - set the HighLimit
    - GetLowLimit() - get the LowLimit
    - SetLowLimit() - set the LowLimit
    - GetNumberOfLimitSets() - get the number of limit sets
    */
    BasicVar GetHighLimit(int Index) const;

    /**
    @par Synopsis
    
    - myLimitStruct.SetHighLimit (Index, HighLimit);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Index }
         @cell{ I }
         @cell{ Test limit index, must be less than the value returned by GetNumberOfLimitSets(). }
      @endrow
      @startrow
         @cell{ BasicVar HighLimit }
         @cell{ I }
         @cell{ FloatM\, FloatM1D\, IntM\, IntM1D\, UnsignedM\, UnsignedM1D\, BoolM\, TMResultM variable or UTL_VOID. }
      @endrow
    @endtable
    
    @par Description
    
    The SetHighLimit method is used to update the value of the HighLimit field within the LimitStruct,
    for the selected test limit set.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Index }
         @cell{ Bin index. }
      @endrow
      @startrow
         @cell{ HighLimit }
         @cell{ The value to set the HighLimit field to. If UTL_VOID
                is specified this field will be cleared within the LimitStruct. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0002 - Invalid parameter.
    
    @par Examples
    
    @code
l1.SetHighLimit(FloatM(4.2V));
    @endcode
    
    @par See Also
    
    - GetHighLimit() - get the HighLimit
    - GetLowLimit() - get the LowLimit
    - SetLowLimit() - set the LowLimit
    - GetNumberOfLimitSets() - get the number of limit sets
    */
    void SetHighLimit(int, const BasicVar &);


    // ILQA

    
    /**
    @par Synopsis
    
    - myLimitStruct.SetQABin (Bin);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Bin }
         @cell{ I }
         @cell{ the Bin to set as the QABin }
      @endrow
    @endtable
    
    @par Description
    
    Sets the QABin. This Bin is only used during Inline QA.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Bin }
         @cell{ the Bin to set as the QABin }
      @endrow
    @endtable
    
    @par Examples
    
    @code
TestLimit.SetQABin(MyFailBin);
    @endcode
    
    @par See Also
            
    - GetQABin() - get the QA bin
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_ILQA">
            Inline QA</a>.
    */
    void SetQABin(const Bin &);

    /**
    @par Synopsis
    
    - Bin myQABin = myLimitStruct.GetQABin ();
    
    @par Description
    
    Gets the QA bin. This Bin is only used during Inline QA.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ the QA Bin }
      @endrow
    @endtable
    
    @par Examples
    
    @code
Bin bin = TestLimit.GetQABin(it);
    @endcode
    
    @par See Also
            
    - SetQABin() - set the QA bin
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_ILQA">
            Inline QA</a>.
    */    
    Bin GetQABin() const;

    /**
    @par Synopsis
    
    - BasicVar myLowLimit = myLimitStruct.GetQALowLimit ();
    
    @par Description
    
    The GetQALowLimit method returns the assigned value of the QALowLimit
    field in the LimitStruct. The field is only used during Inline QA. The methods for figuring out the type
    and configuration of the variable are defined within the BasicVar
    object. If the LimitStruct defines the scalable Units, the scaled
    value is returned. For example, if the QALowLimit value is 1.0
    and the Units is mV then 0.001 is returned.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ BasicVar representing a FloatM\, FloatM1D\, IntM\,
                IntM1D\, UnsignedM\, UnsignedM1D\, BoolM\, TMResultM\, or UTL_VOID. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
LimitTable AllLimits = TestProg.GetActiveLimitTable();
LimitStruct TestLimit = AllLimits.FindLimit(TestName);
FloatS HighLimit, LowLimit;
if (TestLimit.Valid()){
    HighLimit = TestLimit.GetQAHighLimit().GetFloatM().GetScalarValue();
    LowLimit = TestLimit.GetQALowLimit().GetFloatM().GetScalarValue();
}
    @endcode
    
    @par See Also
            
    - GetQAHighLimit() - get the QAHighLimit
    - SetQAHighLimit() - set the QAHighLimit
    - SetQALowLimit() - set the QALowLimit
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_ILQA">
            Inline QA</a>.
    */
    BasicVar GetQALowLimit() const;
    /**
    @par Synopsis
    
    - myLimitStruct.SetQALowLimit (LowLimit);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ BasicVar QALowLimit }
         @cell{ I }
         @cell{ FloatM\, FloatM1D\, IntM\, IntM1D\, UnsignedM\, UnsignedM1D\, BoolM\, TMResultM variable or UTL_VOID. }
      @endrow
    @endtable
    
    @par Description
    
    The SetQALowLimit method is used to update the value of the QALowLimit field within the LimitStruct.
    The field is only used during Inline QA.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ QALowLimit }
         @cell{ The value to set the QALowLimit field to. If UTL_VOID
                is specified this field will be cleared within the LimitStruct. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0002 - Invalid parameter.
    
    @par Examples
    
    @code
l1.SetQALowLimit(FloatM1D(Pins.GetNumPins(), -1V));
    @endcode
    
    @par See Also
    
    - GetQAHighLimit() - get the QAHighLimit
    - SetQAHighLimit() - set the QAHighLimit
    - GetQALowLimit() - get the QALowLimit
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_ILQA">
            Inline QA</a>.
    */
    void SetQALowLimit(const BasicVar &);

    /**
    @par Synopsis
    
    - BasicVar myQAHighLimit = myLimitStruct.GetQAHighLimit ();
    
    @par Description
    
    The GetQAHighLimit method returns the assigned value of the QAHighLimit
    field in the LimitStruct. The field is only used for Inline QA. The methods for figuring out the type
    and configuration of the variable are defined within the BasicVar
    object. If the LimitStruct defines the scalable Units, the scaled
    value is returned. For example, if the QAHighLimit value is 1.0
    and the Units is mV then 0.001 is returned
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ BasicVar representing a FloatM\, FloatM1D\, IntM\,
                IntM1D\, UnsignedM\, UnsignedM1D\, BoolM\, TMResultM\, or UTL_VOID. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
LimitTable AllLimits = TestProg.GetActiveLimitTable();
LimitStruct TestLimit = AllLimits.FindLimit(TestName);
FloatS HighLimit, LowLimit;
if (TestLimit.Valid()){
    HighLimit = TestLimit.GetQAHighLimit().GetFloatM().GetScalarValue();
    LowLimit = TestLimit.GetQALowLimit().GetFloatM().GetScalarValue();
}
    @endcode
    
    @par See Also
    
    - SetQAHighLimit() - set the QAHighLimit
    - GetQALowLimit() - get the QALowLimit
    - SetQALowLimit() - set the QALowLimit
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_ILQA">
            Inline QA</a>.
    */
    BasicVar GetQAHighLimit() const;
    /**
    @par Synopsis
    
    - myLimitStruct.SetQAHighLimit (QAHighLimit);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ BasicVar QAHighLimit }
         @cell{ I }
         @cell{ FloatM\, FloatM1D\, IntM\, IntM1D\, UnsignedM\, UnsignedM1D\, BoolM\, TMResultM variable or UTL_VOID. }
      @endrow
    @endtable
    
    @par Description
    
    The SetQAHighLimit method is used to update the value of the QAHighLimit field within the LimitStruct.
    The field is only used in the case of Inline QA.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ QAHighLimit }
         @cell{ The value to set the QAHighLimit field to. If UTL_VOID
                is specified this field will be cleared within the LimitStruct. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0002 - Invalid parameter.
    
    @par Examples
    
    @code
l1.SetQAHighLimit(FloatM(4.2V));
    @endcode
    
    @par See Also
    
    - GetQAHighLimit() - get the QAHighLimit
    - GetQALowLimit() - get the QALowLimit
    - SetQALowLimit() - set the QALowLimit
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_ILQA">
            Inline QA</a>.

    */
    void SetQAHighLimit(const BasicVar &);

    /**
    @par Synopsis
    
    - StringS myUnits = myLimitStruct.GetUnits ();
    
    @par Description
    
    The GetUnits method returns the assigned value of the Units field in the LimitStruct.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ StringS variable representing Units field or UTL_VOID if the field is not defined. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
if (l1.GetUnits().Valid() && l1.GetUnits() == "mV") {
}
    @endcode
    
    @par See Also
            
    - SetUnits() - set the Units field
    */
    StringS GetUnits() const;
    /**
    @par Synopsis
    
    - myLimitStruct.SetUnits (Units);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS Units }
         @cell{ I }
         @cell{ Valid string or UTL_VOID to clear the field. }
      @endrow
    @endtable
    
    @par Description
    
    The SetUnits method is used to modify the Units field in the LimitStruct.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Units }
         @cell{ The unit string to set the Units field to. If UTL_VOID
                or an empty string is specified this field will be cleared within the LimitStruct. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
l1.SetUnits("dB/mV");
    @endcode
    
    @par See Also
    
    - GetUnits() - get the Units field
    */
    void SetUnits(const StringS &Units);

    /**
    @par Synopsis
    
    - StringS myComment = myLimitStruct.GetDlogText ();
    
    @par Description
    
    The GetDlogText method returns the assigned value of the DlogText field in the LimitStruct.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ StringS variable representing DlogText field or UTL_VOID if the field is not defined. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
StringS test_text = l1.GetDlogText();
    @endcode
    
    @par See Also
            
    - SetDlogText() - set the DlogText
    */
    StringS GetDlogText() const;
    /**
    @par Synopsis
    
    - myLimitStruct.SetDlogText (Text);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS Text }
         @cell{ I }
         @cell{ Valid string or UTL_VOID to clear the field. }
      @endrow
    @endtable
    
    @par Description
    
    The SetDlogText method is used to modify the DlogText field in the LimitStruct.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Text }
         @cell{ The string to set the DlogText field to. If UTL_VOID
                or an empty string is specified this field will be cleared within the LimitStruct. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
l1.SetDlogText("DCLowLeakage for Abus");
    @endcode
    
    @par See Also
    
    - GetDlogText() - get the DlogText
    */
    void SetDlogText(const StringS &Text);

    /**
    @par Synopsis
    
    - StringS myLimitName = myLimitStruct.GetName ();
    
    @par Description
    
    The GetName method returns the assigned value of the Name field in the LimitStruct.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ StringS variable representing the Name field or UTL_VOID if the field is not defined. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
cout << "Limit: " << l1.GetTestNum() << "-" << l1.GetName() << endl;
    @endcode
    
    @par See Also
            
    - SetName() - set the LimitStruct Name
    */
    StringS GetName() const;
    /**
    @par Synopsis
    
    - myLimitStruct.SetName (Name);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Valid string or UTL_VOID to clear the field. }
      @endrow
    @endtable
    
    @par Description
    
    The SetName method is used to modify the Name field in the LimitStruct.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ The string to set the Name field to. If UTL_VOID
                or an empty string is specified this field will be cleared within the LimitStruct. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
l1.SetName("t033");
    @endcode
    
    @par See Also
    
    - GetName() - get the LimitStruct Name
    */
    void SetName(const StringS &Name);

    /**
    @par Synopsis
    
    - BasicVar mySimValue = myLimitStruct.GetSimulateValue ();
    
    @par Description
    
    The GetSimulateValue method returns the assigned value of the
    SimulateValue field in the LimitStruct. The methods for figuring
    out the type and configuration of the variable are defined within
    the BasicVar object. If the LimitStruct defines the scalable
    Units, the scaled value is returned. For example, if the SimulateValue
    is 1.0 and the Units is mV then 0.001 is returned.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ BasicVar representing a FloatM\, FloatM1D\, IntM\,
                IntM1D\, UnsignedM\, UnsignedM1D\, BoolM\, TMResultM\, or UTL_VOID. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
if (l1.GetSimulateValue() != UTL_VOID) {
}
    @endcode
    
    @par See Also
            
    - SetSimulateValue() - set the LimitStruct SimulateValue
    */
    BasicVar GetSimulateValue() const;
    /**
    @par Synopsis
    
    - myLimitStruct.SetSimulateValue (SimValue);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ BasicVar SimValue }
         @cell{ I }
         @cell{ FloatM\, FloatM1D\, IntM\, IntM1D\, UnsignedM\, UnsignedM1D\, BoolM\, TMResultM variable or UTL_VOID. }
      @endrow
    @endtable
    
    @par Description
    
    The SetSimulateValue method is used to update the value of the
    SimulateValue field within the LimitStruct. The SimulateValue
    field is used when testing in simulate (offline) mode.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ LowLimit }
         @cell{ The value to set the SimulateValue field to. If UTL_VOID
                is specified this field will be cleared within the LimitStruct. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0002 - Invalid parameter.
    
    @par Examples
    
    @code
l1.SetSimulateValue(FloatM(1V));
    @endcode
    
    @par See Also
    
    - GetSimulateValue() - get the LimitStruct SimulateValue
    */
    void SetSimulateValue(const BasicVar &);

    /**
    @par Synopsis
    
    - bool myLimitFlag = myLimitStruct.GetFlag (Flag);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ #LimitStructFlagS Flag; }
         @cell{ I }
         @cell{ Valid LimitStructFlag enum. }
      @endrow
    @endtable
    
    @par Description
    
    The GetFlag method returns the state of the specified flag in the LimitStruct.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Flag }
         @cell{ LimitStructFlag enum - one of:
                - #ARRAY_END - Only used for @ref DLOGArrayLS "DLOG.ArrayLS()" with M1D 
                 data and increment set to #INC_BY_LIMITSTRUCT.
                - #SKIPPING_ENABLE - Used to enable or disable skipping
                - #SAMPLING_ENABLE - Used to enable or disable sampling }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Will return the state of the flag\, true or false. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
if (l1.GetFlag(ARRAY_END)) {
}
    @endcode
    
    @par See Also
            
    - SetFlag() - set the LimitStruct Flag
    */
    bool GetFlag(const LimitStructFlagS &Flag) const;
    /**
    @par Synopsis
    
    - myLimitStruct.SetFlag (Flag, State);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ #LimitStructFlagS Flag }
         @cell{ I }
         @cell{ Valid LimitStructFlag enum. }
      @endrow
      @startrow
         @cell{ bool State }
         @cell{ I }
         @cell{ true of false. }
      @endrow
    @endtable
    
    @par Description
    
    The SetFlag method is used to modify a flag on the LimitStruct.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Flag }
         @cell{ LimitStructFlag enum - one of: 
                - #ARRAY_END - Only used for @ref DLOGArrayLS "DLOG.ArrayLS()" with M1D 
                 data and increment set to #INC_BY_LIMITSTRUCT.
                - #SKIPPING_ENABLE - Used to enable or disable skipping
                - #SAMPLING_ENABLE - Used to enable or disable sampling }
      @endrow
      @startrow
         @cell{ State }
         @cell{ The state of the flag\, true or false. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0002 - Invalid parameter.
    
    @par Examples
    
    @code
l1.SetFlag(ARRAY_END, false);
    @endcode
    
    @par See Also
    
    - GetFlag() - get the LimitStruct Flag setting
    */
    void SetFlag(const LimitStructFlagS &Flag, bool State);

    /**
    @par Synopsis
    
    - TMResultM myResult = myLimitStruct.GetResult ();
    
    @par Description
    
    The GetResult method will return the present value of the Result
    field of the LimitStruct. This field on any LimitStruct within
    the active LimitTable is initialized to TM_NOTEST upon the start
    of test. The result is then accumulated (based off ActiveSites)
    as the tests execute the DLOG.ValueLS() and DLOG.FunctionalLS()
    methods. This field is provided mainly for the external interface
    features but can also be used for making complex Bin decisions.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Multisite test result of the LimitStruct. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
if (l1.GetResult().AnyEqual(TM_FAIL)) {
}
    @endcode
    
    @par See Also
    
    */
    TMResultM GetResult() const;

    /**
    @par Synopsis
    
    - LimitStructIncS myInc = myLimitStruct.GetIncrement()
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Return }
         @emptycell
         @emptycell
      @endrow
      @startrow
         @cell{ #LimitStructIncS }
         @cell{ O }
         @cell{ Setting of the #LimitStructInc enum. }
      @endrow
    @endtable
    
    @par Description
    
    The GetIncrement method returns the state of the Increment setting in the LimitStruct.
    This setting has meaning only when datalogging M1D arrays of data values.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #LimitStructInc enum - one of:
                - #NO_INCREMENT - The data is datalogged as a single STDF MPR record.
                  The same TestID is used for all values.
                - #INC_BY_TESTNUMBER - each array element is datalogged
                  as a STDF PTR with the TestID incremented for each.
                - #INC_BY_LIMITSTRUCT - Only used for @ref DLOGArrayLS "DLOG.ArrayLS()" with M1D 
                 data. Each array element uses a new row in the limit table.
                 Each array element is datalogged as a STDF PTR using the 
                 TestID from the LimitStruct for that LimitTable row. }
      @endrow
    @endtable
   
    @par Examples
    
    @code
LimitStruct MyLimits;
if (MyLimits.GetIncrement() == INC_BY_LIMITSTRUCT) {
}
    @endcode
    
    @par See Also
            
    - SetIncrement() - set the LimitStruct Increment
    */
    LimitStructIncS GetIncrement() const;
    /**
    @par Synopsis
    
    - myLimitStruct.SetIncrement (Inc);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ #LimitStructIncS Inc }
         @cell{ I }
         @cell{ Valid #LimitStructInc enum. }
      @endrow
    @endtable
    
    @par Description
    
    The SetIncrement method is used to modify the increment setting on the LimitStruct.
    This setting has meaning only when datalogging M1D arrays of data values.
              
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Flag }
         @cell{ #LimitStructInc enum - one of:
                - #NO_INCREMENT - The data is datalogged as a single STDF MPR record.
                  The same TestID is used for all values.
                - #INC_BY_TESTNUMBER - each array element is datalogged
                  as a STDF PTR with the TestID incremented for each.
                - #INC_BY_LIMITSTRUCT - Only used for @ref DLOGArrayLS "DLOG.ArrayLS()" with M1D 
                 data. Each array element uses a new row in the limit table.
                 Each array element is datalogged as a STDF PTR using the 
                 TestID from the LimitStruct for that LimitTable row. }
      @endrow
    @endtable
    
    @par Errors
    
    - ERR0002 - Invalid parameter.
    
    @par Examples
    
    @code
LimitStruct MyLimits;
MyLimits.SetIncrement(INC_BY_TESTNUMBER);
    @endcode
    
    @par See Also
    
    - GetIncrement() - get the LimitStruct Increment setting
    */
    void SetIncrement(const LimitStructIncS &Inc);

    /**
    @par Synopsis
    
    - UnsignedS mySampleStart = myLimitStruct.GetSamplingStartAfter ();
    
    @par Description
    
    The GetSamplingStartAfter method returns the value of the 
    SamplingStartAfter field in the LimitStruct, used for Test Sampling.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Valid UnsignedS or UTL_VOID if the field has not been programmed yet. 
                 The value is the number of device runs executed before Test Sampling begins.}
      @endrow
    @endtable
    
    @par Examples
    
    @code
UnsignedS startAfter = l1.GetSamplingStartAfter();
    @endcode
    
    @par See Also
            
    - SetSamplingStartAfter() - set sampling start after
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_TestSampling">
            Test Sampling</a>.
    */
    UnsignedS GetSamplingStartAfter() const;

    /**
    @par Synopsis
    
    - myLimitStruct.SetSamplingStartAfter (Val);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ IntS Val }
         @cell{ I }
         @cell{ Positive integer value }
      @endrow
    @endtable
    
    @par Description
    
    The SetSamplingStartAfter method is used to update the value of the SamplingStartAfter field within the LimitStruct.
    The value is the number of device runs executed before Test Sampling begins.
              
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Val }
         @cell{ The value to set the SamplingStartAfter field to. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
l1.SetSamplingStartAfter(100);
    @endcode
    
    @par See Also
    
    - GetSamplingStartAfter() - get the sampling start after value
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_TestSampling">
            Test Sampling</a>.
    */
    void SetSamplingStartAfter(const UnsignedS &Val);

    /**
    @par Synopsis
    
    - UnsignedS mySampleInterval = myLimitStruct.GetSamplingInterval ();
    
    @par Description
    
    The GetSamplingInterval method returns the value of the 
    SamplingInterval field in the LimitStruct, used for Test Sampling.
    When sampling, the sampled test is run once per interval program runs.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Valid UnsignedS SamplingInterval or UTL_VOID if the field has not been programmed yet.}
      @endrow
    @endtable
    
    @par Examples
    
    @code
UnsignedS interval = l1.GetSamplingInterval();
    @endcode
    
    @par See Also
            
    - SetSamplingInterval() - set sampling interval
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_TestSampling">
            Test Sampling</a>.
    */
    UnsignedS GetSamplingInterval() const;

    /**
    @par Synopsis
    
    - myLimitStruct.SetSamplingInterval (Interval);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ IntS Interval }
         @cell{ I }
         @cell{ Positive integer value }
      @endrow
    @endtable
    
    @par Description
    
    The SetSamplingInterval method is used to update the value of the
    SamplingInterval field within the LimitStruct, used for Test
    Sampling. When sampling, the sampled test is run once per interval
    program runs.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Val }
         @cell{ The value to set the SamplingInterval field to. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
l1.SetSamplingInterval(100);
    @endcode
    
    @par See Also
    
    - GetSamplingInterval() - get the sampling interval
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_TestSampling">
            Test Sampling</a>.
    */
    void SetSamplingInterval(const UnsignedS &Interval);

    /**
    @par Synopsis
    
    - bool myTestActive = myLimitStruct.Activated ();
    
    @par Description
    
    The Activated method returns true if the test associated with the
    LimitStruct must be executed. This API is used with test sampling
    and test skipping. The API returns true if a test is meant be
    executed, or false if the test is meant to be skipped. It is used
    when a test block has a mix of tests in which only some are meant to
    be skipped, so that user code can omit the tests meant to be
    skipped.    

    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Will return the activated state\, true or false. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
bool activated = l1.Activated();
if (activated) {
    // perform test associated with LimitStruct l1
    ...
}
    @endcode
            
    @sa
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_TestSkipping">
            Test Skipping</a>.
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_TestSampling">
            Test Sampling</a>.
    - RunTimeCache::LimitStructActive() - find whether LimitStruct is active
    - TestGroup::RegisterLimitStruct() - map the LimitStruct to the TestGroup block.
    */
    bool Activated() const;

    /** @deprecated Use LimitStruct::GetLowLimit() instead */
    BasicVar GetLowLimit() const;
    /** @deprecated Use LimitStruct::SetLowLimit(int, const BasicVar &) instead */
    void SetLowLimit(const BasicVar &);

    /** @deprecated Use LimitStruct::GetHighLimit() instead */
    BasicVar GetHighLimit() const;
    /** @deprecated Use LimitStruct::SetHighLimit(int, const BasicVar &) instead */
    void SetHighLimit(const BasicVar &);

    /** @deprecated Use LimitStruct::GetBin() instead */
    Bin GetFailBin() const;
    /** @deprecated Use LimitStruct::SetBin(int, const Bin &) instead */
    void SetFailBin(const Bin &BinObj);
    /** @} */

  private:
  };

} // namespace UTL
//------------------------------------------------------------------------------

