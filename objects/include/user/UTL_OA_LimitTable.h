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
    /** @file
    @brief Defines @ref LimitTableAPIs "LimitTable" object APIs */
	/**
    @defgroup LimitTableAPIs LimitTable
    @{
    @ingroup  ObjectAccess
    @par LimitTable Unison Syntax
            
    The LimitTable object is both an object reference and a support
    object. If a LimitTable is stored in the test program ASCII (.una
    or .uno file) the LimitTable object access will act as a reference
    to that object. Usually the LimitTable is a read-only object programmed by the Unison 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_TestTool">Test Tool</a>
    LimitTable Editor.
            
    In support of dynamically created LimitTable objects, a LimitTable can
    be created and populated. The created object can be named but will
    be created in a way that the object does not save as part of the
    test program ASCII.

    */
  // ENUM DECLARATIONS *****************************************************
  
  /** @brief Binning control for pass Bins, see
  <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Datalog_and_Binning&topic=subsection_BinningRule">
            Binning Rule </a> */
  enum BinPriority {
    SOFT_BIN_PRIORITY,       ///< Lower SW Bin cannot overwrite higher SW Bin
    EXECUTION_ORDER_PRIORITY ///< Last pass Bin wins
  };
  typedef EnumS<BinPriority> BinPriorityS;

  // STRUCT DECLARATIONS *****************************************************
  /** @brief Limit File header info */
  struct LimitHeaderInfo {
    StringS Name;
    StringS FileType;
    StringS Revision;
    StringS Date;
    StringS Comment;
  };

  /** @brief Inline QA Flow control info 
  @details These controls are used for setting up Inline QA, the Downgrade Binning pass Bin treatment,
  and the enables for Test Sampling and Test Skipping. For more details see
  <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_ILQA">
            Inline QA</a>, 
  <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_LimitStructDowngrade">
            Downgrade Binning</a>, 
  <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_TestSampling">
            Test Sampling</a>, and
  <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_TestSkipping">
            Test Skipping</a>.
  */
  struct FlowControlInfo {
    BoolS     QAEnable;    ///< Enable or disable Inline QA
    SubFlow   QASubFlow;   ///< The subflow to run when Inline QA executes. The OnStart subflow is assumed if no QA subflow is specified.
    Bin       QADefaultBin;///< This fail bin is used if a test fails QA limits and no other QA bin is specified for the test.
    Bin       QASampleBin; ///< Only sites in this production pass bin are used for Inline QA.
    UnsignedS QAStartAfter;///< Begin the QA flow execution only after this many passing devices have been run in the lot.
    UnsignedS QAInterval;  ///< Run the Inline QA for each interval, where the interval is expressed in the number of passing devices tested.
    UnsignedS QAStopAfter; ///< QA sample size, stop running Inline QA after this many QA devices have been tested.
    UnsignedS QARetestCount;           ///< QA subflow retest count when it fails
    BoolS     QAKeepProductionPassBin; ///< Used to keep the production pass bin in inline QA
    BinPriorityS Priority;       ///< Set global pass Bin priority option
    BoolS        SamplingEnable; ///< Enable or disable test sampling
    BoolS        SkippingEnable; ///< Enable or disable test skipping
  };
  /** @} */
  // CLASS DECLARATION *******************************************************
  /** @brief %Object used for support of Limit Tables */
  class LimitTable : public Object
  {
  public:
	/**
    @addtogroup LimitTableAPIs
    @{
    @ingroup  ObjectAccess
    */
    /**
    @par Synopsis
    
    - LimitTable myLimitTable(Name);
    - LimitTable myLimitTable = Name;
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Structured variable of type StringS that the compiler will create from a string as needed. }
      @endrow
    @endtable
    
    @par Description
    
    The string initialization constructor and operator equal string
    method are supplied as a convenient way to lookup an Unison
    object by name. These services are functionally the same as
    the global GetObject function. If the Unison object is not found
    they will fault, forcing the developer to fix the situation.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ Name of Unison object to look up in the form of a StringS structured variable. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0013 - Object not found.
    
    - ERR0014 - Object does not match type.
    
    @par Examples
    
    @code
LimitTable limits1 = "ProdLimits";
limits1 = "QALimits";
    @endcode
    
    @par See Also
    
    -  Object: GetType - Use of object type enumeration.
    -  GetObject function - Find object with faults enabled.
    */
    LimitTable();

    /** See @ref LimitTable() */
    LimitTable(const Object &);
    /** See @ref LimitTable() */
    LimitTable(const LimitTable &);
    /** See @ref LimitTable() */
    explicit LimitTable(const MagicVar &);
    /** See @ref LimitTable() */
    LimitTable(const StringS &);
    /** See @ref LimitTable() */
    LimitTable(const char *);
    ~LimitTable();

    /** See @ref LimitTable() */
    LimitTable &operator=(const Object &);
    /** See @ref LimitTable() */
    LimitTable &operator=(const LimitTable &);
    /** @cond OMIT */
    OA_INHERIT_ASSIGN(Object);
    /** @endcond */

    /**
    @par Synopsis
    
    - StringS myFile = myLimitTable.GetFileName ();
    
    @par Description
    
    The GetFileName method will return a string variable containing
    the CSV file name that was assigned to the LimitTable. If there
    is not a file assignment the returned value will be an empty string.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ StringS containing the assigned Limit (CSV) file name. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
StringS LimitFile = limits1.GetFileName();
    @endcode
    
    @par See Also
            
    - SetFilename() - set the name of the limits file
    - LoadLimitFile() - load the limits from the file
    */
    const StringS GetFileName() const;
    /**
    @par Synopsis
    
    - bool myFileOK = myLimitTable.SetFileName (FileName);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS FileName }
         @cell{ I }
         @cell{ Valid string variable. }
      @endrow
    @endtable
    
    @par Description
    
    The SetFileName method is used to update the path and file name
    for the Limit (CSV) file associated to this LimitTable. If the
    FileName variable is invalid the method will clear the file name field.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ A true will be returned if the specified file name
                points to a valid file with read permission. Otherwise a false status will be returned. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0002 - Invalid parameter.
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
if (limits1.SetFileName("./limits/QALimits.csv")) {
}
limits1.SetFileName(UTL_VOID); // reset the file name
    @endcode
    
    @par See Also
            
    - GetFilename() - Get the name of the limits file
    - LoadLimitFile() - load the limits from the file
    */
    bool SetFileName(const StringS &FileName);
    /**
    @par Synopsis
    
    - bool success = myLimitTable.LoadLimitFile ();
    
    @par Description
    
    The LoadLimitFile method will cause the LimitTable object to
    reload the defined Limit file and process the new file in the
    same manner as will be done at the end of program load.
    The file will be loaded to the object and the data will be validated.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ The method will return true if there was no issues
                in loading or validation. Otherwise the method will return false. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
if (limits1.LoadLimitFile()) {
}
    @endcode
    
    @par See Also
    
    - GetFilename() - Get the name of the limits file
    - SetFilename() - Set the name of the limits file
    */
    bool LoadLimitFile();

    /**
    @par Synopsis
    
    - LimitStruct myLimit = myLimitTable.FindLimit (TestNum);
    - LimitStruct myLimit = myLimitTable.FindLimit (Name);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ IntS TestNum; }
         @cell{ I }
         @cell{ Valid positive integer. }
      @endrow
      @startrow
         @cell{ StringS Name; }
         @cell{ I }
         @cell{ Valid string. }
      @endrow
    @endtable
    
    @par Description
    
    The FindLimit method will find a LimitStruct within the LimitTable
    based on a specified test number or a specified LimitStruct
    name. The method will return a valid LimitStruct if it is found.
    Otherwise the returned object will not be valid. Because this
    is a find type method, there will not be a fault if the LimitStruct
    is not found so the user must test the result.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ TestNum }
         @cell{ The exact number that is entered into the LimitStruct. }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ The exact string that is entered into the LimitStruct name field. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ An object reference to the specified LimitStruct or an invalid LimitStruct. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
LimitStruct lim1 = limits1.FindLimit(201);
if (lim1.Valid()) {
}
if ((lim1 = limts1.FindLimit("t2304")).Valid()) {
}
    @endcode
    
    @par See Also
    
    - GetLimit() - get a LimitStruct in the LimitTable by its index
    - AddLimit() - add a LimitStruct to the LimitTable 
    - AddLimitGroup() - add a LimitStruct group to the LimitTable 
    */
    LimitStruct FindLimit(const IntS &TestNum) const;

    /** See @ref FindLimit() */
    LimitStruct FindLimit(const StringS &Name) const;
    /**
    @par Synopsis
    
    - int myLimitCount = myLimitTable.GetNumberOfLimits ();
    
    @par Description
    
    The GetNumberOfLimits method will return the total number of
    LimitStruct objects defined in the LimitTable. If the LimitTable
    is empty, the method will return zero.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Positive integer number or zero if empty. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
for (int ii = 0; ii < limits1.GetNumberOfLimits(); ii++) {
 LimitStruct l1 = limits1.GetLimit(ii);
}
    @endcode
    
    @par See Also
    
    - FindLimit() - Find a LimitStruct in the LimitTable by test number or name
    - GetLimit() - Find a LimitStruct in the LimitTable by index
    */
    int GetNumberOfLimits() const;
    /**
    @par Synopsis
    
    - LimitStruct myLimit = myLimitTable.GetLimit (Index);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ int Index }
         @cell{ I }
         @cell{ Greater to or equal to zero and less than the value returned from the GetNumberOfLimits method. }
      @endrow
    @endtable
    
    @par Description
    
    The GetLimit method will return the LimitStruct at the specified index within the LimitTable.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ LimitStruct object reference. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0002 - Invalid parameter.
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
for (int ii = 0; ii < limits1.GetNumberOfLimits(); ii++) {
 LimitStruct l1 = limits1.GetLimit(ii);
}
    @endcode
    
    @par See Also
    
    - FindLimit() - Find a LimitStruct in the LimitTable by test number or name
    */
    LimitStruct GetLimit(int Index) const;

    /**
    @par Synopsis
    
    - LimitStruct myDefaultLimit = myLimitTable.GetDefaultLimit ();
    
    @par Description
    
    The GetDefaultLimit method is used to read the default LimitStruct
    within the LimitTable object. The default LimitStruct is provided
    so the user can control the default setting for unspecified
    parameters of any LimitStruct that is added to the LimitTable.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Valid LimitStruct object. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
LimitStruct def = limits1.GetDefaultLimit();
def.SetFlag(DisableLimitFile, false);
def.SetFlag(DisableExternal, true);
    @endcode
    
    @par See Also
            
    - SetDefaultLimit() - set the limit defaults
    */
    LimitStruct GetDefaultLimit() const;
    /**
    @par Synopsis
    
    - myLimitTable.SetDefaultLimit (Limit);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ const LimitStruct Limit }
         @cell{ I }
         @cell{ Valid LimitStruct object reference or LimitStruct object. }
      @endrow
    @endtable
    
    @par Description
    
    The SetDefaultLimit method is used to update the default LimitStruct
    for the LimitTable. The default LimitStruct is provided so the
    user can control the default setting for unspecified parameters
    of any LimitStruct that is added to the LimitTable.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Limit }
         @cell{ LimitStruct to be used as the default. If this is
                not a valid LimitStruct object or object reference the method will fault. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0002 - Invalid parameter.
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
LimitStruct def_ll;
l1.SetFlag(EnableDlogText, false);
limits1.SetDefaultLimit(ll);
    @endcode
    
    @par See Also
    
    - GetDefaultLimit() - get the limit defaults
    */
    void SetDefaultLimit(const LimitStruct &Limit);

    /**
    @par Synopsis
    
    - int myGroupCount = myLimitTable.AddLimitGroup (Group);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ const StringS Group; }
         @cell{ I }
         @cell{ Valid string variable. }
      @endrow
    @endtable
    
    @par Description
    
    The AddLimitGroup method will add a LimitGroup name to the end of the LimitTable. 
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Group }
         @cell{ Any ensuing LimitStruct objects that are added after
                this group and before another group will be part
                of this LimitGroup. The user can use the LimitGroup
                to collect limits together in a named group. The
                LimitGroup will be output into the CSV file as documentation
                to the CSV file user. It is permitted to use the
                same LimitGroup name multiple times within the LimitTable. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ The instance of the Group name within the object
                will be returned. If the Group names are unique\,
                this number will be zero. If the Group name is used
                multiple times\, this number will represent the GroupNum instance. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0002 - Invalid parameter.
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
limits1.AddLimitGroup("DC Tests");
    @endcode
    
    @par See Also
            
    - AddLimit() - add a LimitStruct to the LimitTable 
    */
    int AddLimitGroup(const StringS &Group);
    /**
    @par Synopsis
    
    - int myGroupID = myLimitTable.AddLimit (Limit);
    - int myGroupID = myLimitTable.AddLimit (Limit, Group, GroupNum);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ const LimitStruct Limit }
         @cell{ I }
         @cell{ Valid LimitStruct object reference or LimitStruct object. }
      @endrow
      @startrow
         @cell{ const StringS Group }
         @cell{ I }
         @cell{ Valid Group name. }
      @endrow
      @startrow
         @cell{ int GroupNum }
         @cell{ I }
         @cell{ Valid Group instance or -1 to add a new group instance. }
      @endrow
    @endtable
    
    @par Description
    
    The AddLimit method is used to add a LimitStruct to the LimitTable.
    This method is used to dynamically build up a LimitTable as
    part of program configuration. Typically the LimitTable will
    be created and maintained through the CSV file.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Limit }
         @cell{ LimitStruct to be added to the LimitTable. If this
                is not a valid LimitStruct object or object reference the method will fault. }
      @endrow
      @startrow
         @cell{ Group }
         @cell{ Valid string identifying the Group name. If the GroupNum
                variable is set to negative one (-1) then the method
                will create a new Group at the end of the LimitTable
                and insert the specified LimitStruct at that location. }
      @endrow
      @startrow
         @cell{ GroupNum }
         @cell{ Instance of the Group name to add the LimitStruct
                to. If the GroupName is already defined in the LimitTable
                and the GroupNum is greater than or equal to zero
                and less than the total number of Groups defined
                by this name\, the LimitStruct will be inserted
                at the end of the range of limits that are within
                that Group name. If the GroupNum is negative one
                (-1) the group will be added to the end of the LimitTable. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ LimitStruct index to where the LimitStruct was added
                or inserted. If the LimitStruct was inserted then
                the index of all limits defined afterward will be
                incremented. The value returned from GetNumberOfLimits
                will be incremented to represent the additional limit. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0002 - Invalid parameter.
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
LimitStruct l1 = limits1.FindLimit(x01001);
limits2.AddLimit(l1, "MyGroup", 0);
limits2.AddLimit(LimitStruct(0x1005, -3.0, 5.0, "nA", DCFail));
    @endcode
    
    @par See Also

    - AddLimitGroup() - add a LimitStruct group to the LimitTable 
    */
    int AddLimit(const LimitStruct &Limit);

    /** See @ref AddLimit() */
    int AddLimit(const LimitStruct &Limit, const StringS &Group, int GroupNum);

    /**
    @par Synopsis
    
    - LimitHeaderInfo myHeadInfo = myLimitTable.GetHeaderInfo ();
    
    @par Description
    
    The GetHeaderInfo method will return a C struct containing
    all the header information from the CSV file. The header is
    provided to give the user the ability to revision and document
    his information. The header information is both read and written
    to the CSV file and can also exist internal to the LimitTable
    object when not using the CSV file interface.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ LimitHeaderInfo struct: 
                - StringS Name; 
                - StringS FileType; 
                - StringS Revision; 
                - StringS Date; 
                - StringS Comment; }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
LimitHeaderInfo header = limit1.GetHeaderInfo();
    @endcode
    
    @par See Also
            
    - SetHeaderInfo() - set the limit file header info
    */
    LimitHeaderInfo GetHeaderInfo() const;
    /**
    @par Synopsis
    
    - myLimitTable.SetHeaderInfo (Header);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ LimitHeaderInfo Header }
         @cell{ I }
         @cell{ Valid LimitHeaderInfo struct }
      @endrow
    @endtable
    
    @par Description
    
    The SetHeaderInfo method is provided for dynamically generating
    a LimitTable as part of test program configuration. Setting
    any field to UTL_VOID or an empty string will stop that field
    from being saved to CSV file.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Header }
         @cell{ LimitHeaderInfo struct: 
                - StringS Name; 
                - StringS FileType; 
                - StringS Revision; 
                - StringS Date; 
                - StringS Comment; }
      @endrow
    @endtable
    
    @par Errors
    
    - ERR0002 - Invalid parameter.
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
LimitHeaderInfo info;
info.Name = "MyDUT Limit File";
info.FileType = "QA";
info.Revision = "R1.3";
info.Date = "10-May-2010";
info.Comment = "This file contains the limits for the....";
limits1.SetHeaderInof(info);
    @endcode
    
    @par See Also
    
    - GetHeaderInfo() - get the limit file header info
    */
    void SetHeaderInfo(const LimitHeaderInfo &Header);

    /**
    @par Synopsis
    
    - FlowControlInfo myFlowInfo = myLimitTable.GetFlowControlInfo ();
    
    @par Description
    
    The GetFlowControlInfo method will return a C struct containing
    all the Inline QA flow control information. The information is
    provided to give the user the ability to control the QA flow.
    The flow control information is read from
    the CSV file or the internal LimitTable
    object when not using the CSV file interface.
            
    These fields are normally set using the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_LimitTableEditor">
    Test Tool LimitTable Editor</a>.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ FlowControlInfo struct: 
                - BoolS QAEnable - Enable or disable Inline QA
                - Flow QASubFlow - The subflow to run when Inline QA executes. The OnStart subflow is assumed if no QA subflow is specified.
                - Bin QADefaultBin - This fail bin is used if a test fails QA limits and no other QA bin is specified for the test.
                - Bin QASampleBin - Only sites in this production pass bin are used for Inline QA. If not specified, sites in any pass bin are used.
                - UnsignedS QAStartAfter - Begin the QA flow execution only after this many passing devices have been run in the lot.
                - UnsignedS QAInterval - Run the Inline QA for each interval, where the interval is expressed in the number of passing devices tested.
                - UnsignedS QAStopAfter - QA sample size, stop running Inline QA after this many QA devices have been tested.
                - UnsignedS QARetestCount - QA subflow retest count when it fails
                - BoolS QAKeepProductionPassBin - Used to keep the production pass bin in inline QA
                - BinPriorityS Priority - Set global pass Bin priority option
                - BoolS SamplingEnable - Enable or disable test sampling
                - BoolS SkippingEnable - Enable or disable test skipping
                }
      @endrow
    @endtable
    
    @par Errors
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
FlowControlInfo header = limit1.GetFlowControlInfo();
    @endcode
    
    @par See Also
            
    - SetFlowControlInfo() - set the QA flow control info
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_ILQA">
            Inline QA</a>.
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_LimitStructDowngrade">
            Downgrade Binning</a>.
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_TestSkipping">
            Test Skipping</a>.
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_TestSampling">
            Test Sampling</a>.
    */
    FlowControlInfo GetFlowControlInfo() const;
    /**
    @par Synopsis
    
    - myLimitTable.SetFlowControlInfo (Info);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ FlowControlInfo Info }
         @cell{ I }
         @cell{ Valid FlowControlInfo struct }
      @endrow
    @endtable
    
    @par Description
    
    The SetFlowControlInfo method is provided for dynamically generating
    a LimitTable as part of test program configuration. These fields
    control the setup of Inline QA, the priority choice for
    binning, and the enables for Test Sampling and Test Skipping.
    Setting any field to UTL_VOID or an empty string will stop that
    field from being saved to CSV file.

    These fields are normally set using the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_LimitTableEditor">
    Test Tool LimitTable Editor</a>.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Header }
         @cell{ FlowControlInfo struct: 
                - BoolS QAEnable - Enable or disable Inline QA
                - Flow QASubFlow - The subflow to run when Inline QA executes. The OnStart subflow is assumed if no QA subflow is specified.
                - Bin QADefaultBin - This fail bin is used if a test fails QA limits and no other QA bin is specified for the test.
                - Bin QASampleBin - Only sites in this production pass bin are used for Inline QA. If not specified, sites in any pass bin are used.
                - UnsignedS QAStartAfter - Begin the QA flow execution only after this many passing devices have been run in the lot.
                - UnsignedS QAInterval - Run the Inline QA for each interval, where the interval is expressed in the number of passing devices tested.
                - UnsignedS QAStopAfter - QA sample size, stop running Inline QA after this many QA devices have been tested.
                - UnsignedS QARetestCount - QA subflow retest count when it fails
                - BoolS QAKeepProductionPassBin - Used to keep the production pass bin in inline QA
                - BinPriorityS Priority - Set global pass Bin priority option
                - BoolS SamplingEnable - Enable or disable test sampling
                - BoolS SkippingEnable - Enable or disable test skipping
                }
      @endrow
    @endtable
    
    @par Errors
    
    - ERR0002 - Invalid parameter.
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
FlowControlInfo info;
info.QAEnable = true;
info.QASubFlow = QASubFlow1;
info.QADefaultBin = QABin1;
info.QASampleBin = Grade1Bin;
info.QAStartAfter = 100;
info.QAInterval = 1000;
info.QAStopAfter = 100;
info.QARetestCount = 10;
info.QAKeepProductionPassBin = true;
info.Priority = SOFT_BIN_PRIORITY;
info.SamplingEnable = true;
info.SkippingEnable = true;
limits1.SetFlowControlInfo(info);
    @endcode
    
    @par See Also
    
    - GetFlowControlInfo() - get the flow control info
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_ILQA">
            Inline QA</a>.
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_LimitStructDowngrade">
            Downgrade Binning</a>.
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_TestSkipping">
            Test Skipping</a>.
    - Reference information on <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=subsection_TestSampling">
            Test Sampling</a>.
    */
    void SetFlowControlInfo(const FlowControlInfo &Info);

    /**
    @par Synopsis
    
    - bool GetQASampleAllSites ();
    
    @par Description
    
    The GetQASampleAllSites method will return a boolean variable of
    the QA SampleAllSites flag assigned to the LimitTable header information.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ bool true if enabled and false if disabled }
      @endrow
    @endtable
    
    @par Errors
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
bool enabled = limits1.GetQASampleAllSites();
    @endcode
    
    @par See Also
            
    - SetQASampleAllSites() - enable/disable QA Sample All sites
    */
    bool GetQASampleAllSites() const;

    /**
    @par Synopsis
    
    - void SetQASampleAllSites (Enable);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ bool Enable }
         @cell{ I }
         @cell{ Valid true to enable and false to disable. }
      @endrow
    @endtable
    
    @par Description
    
    The SetQASampleAllSites method is used to update the QA SampleAllSites flag
    of the LimitTable header information.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Enable }
         @cell{ Boolean to enable or disable. }
      @endrow
    @endtable
    
    @par Errors
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
limits1.SetQASampleAllSites(true);
    @endcode
    
    @par See Also
    
    - GetQASampleAllSites()
    */
    void SetQASampleAllSites(bool Enable);

    /**
    @par Synopsis
    
    - bool GetImprovedUnitScaling ();
    
    @par Description
    
    The GetImprovedUnitScaling method returns the state of the Improved Unit
    Scaling flag from the LimitTable. This flag is used to enable improvements
    made to the way the LimitStruct unit scaling works, specifically to fix
    a set of bugs that affect ratio type units such as percentage and parts
    per million (ppm). Previously limits entered into the LimitStruct for the
    ratio types would not scale to be equal to the values of these units. For
    example a value for 12 percent will be 0.12 where 12 with a unit of 
    percent in the LimitStruct will be equal to 12.0. 

    Another issue resolved when this flag is set to true is the handling of user 
    specified units that are undefined. Previously these units when undefined 
    would show in the ASCII datalog output with an "=" prefix when found in a 
    LimitStruct. When the flag is set to true these undefined units will cause
    a fault in the datalog subsystem, prompting the user to resolve the issue.

    These improvements were put under an intentional flag that saves into the
    test program (either .una or the limit .csv file depending upon usage) because
    the changes may require some updates to the test program to resolve the changes.
    The idea is to allow these changes to be done during engineering and to otherwise
    leave a production program running the same.

    The updated behavior tracks the setting of the Active LimitTable object.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ bool true if enabled and false if disabled }
      @endrow
    @endtable
    
    @par Errors
    
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
bool using_improved_unit_scale = limits1.GetImprovedUnitScaling();
    @endcode
    
    */
    bool GetImprovedUnitScaling() const;

    /**
    @par Synopsis
    
    - unsigned int GetTransactionCount ();
    
    @par Description
    
    The transaction counter is updated every time the content of the limit table
    object is changed. By checking the transaction counter, it's possible to detect
    changes to the limit table and refresh the current values as needed.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ unsigned int containing the current transaction count value }
      @endrow
    @endtable
    
    @par Examples
    
    @code
        unsigned int saved_tc;
        if (saved_tc != limits1.GetTransactionCount())
        {
            // Transaction counter has changed, update values
            // .. read changed limit table values here
            saved_tc = limits1.GetTransactionCount(); // store new transaction count
        }
    @endcode
    
    */
     unsigned int GetTransactionCount() const; 

    /**
    @par Synopsis
    
    - LimitTable myLimitTable = LimitTable::Find(Name);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Structured variable of type StringS that the compiler will create from a string as needed. }
      @endrow
    @endtable
    
    @par Description
    
    The Find static method is used to look up an Unison LimitTable based on a specified name.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ Name of Unison LimitTable to look up in the form of a StringS structured variable. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Variable of type LimitTable which will be either
                invalid or a valid reference to the requested LimitTable.
                If the Name parameter matches an object
                of a different type than LimitTable\, an invalid object reference will be returned. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
LimitTable limits1 = LimitTable::Find("ProdLimits");
    @endcode
    
    @par See Also
    
    -  FindObject function - Look up of an existing object by name.
    */
    static LimitTable Find(const StringS &); // finds an object by name

    /** See @ref Find() */
    static LimitTable Find(const char *);    // finds an object by name

    /**
    @par Synopsis 
    
    - LimitTable myLimitTable = LimitTable::Create ();
    - LimitTable myLimitTable = LimitTable::Create (Name); 
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS Name }
         @cell{ I }
         @cell{ Structured variable of type StringS that the compiler will create from a string as needed. }
      @endrow
    @endtable
    
    @par Description
    
    The Create method is used to create a LimitTable in the role
    of support object, optionally based on a specified name. Any
    Unison object created as a result of this function will not
    be saved in the program ASCII source.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ Optional name of LimitTable to create in the form
                of a StringS structured variable. If the Name parameter
                is not supplied the Unison version of the object
                will be created as a temporary and automatically
                deleted once the LimitTable variable goes out of
                scope. If the name is supplied\, the Unison LimitTable
                object will not be automatically deleted so it can be found later. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Variable of type LimitTable which will be either
                invalid or a valid reference to the requested LimitTable.
                If any error occurs in the creation due to the input
                parameters\, an invalid object reference will be returned. }
      @endrow
    @endtable
    
    @par Errors
    
    
    - ERR0012 - Name already in use.
    
    @par Examples
    
    @code
LimitTable my_limits = LimitTable::Create();
my_limits = LimitTable.Create("MyLimits");
    @endcode
    
    @par See Also
    
    -  Find method - Look up of an existing Axis by name.
    -  DeleteObject function - Delete a support object.
    */
    static LimitTable Create(); // create an anonymous object

    /** See @ref Create() */
    static LimitTable Create(const StringS &); // create a named object

    /** See @ref Create() */
    static LimitTable Create(const char *);    // create a named object
    /** @} */
  private:
  };

} // namespace UTL
//------------------------------------------------------------------------------

