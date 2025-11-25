////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX CORPORATION 2001
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jonathan H Jones (jhj)
// Module:      EVO_ETest.hxx
// Created:     2 09, 2001
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/09/01       Initial implementation by jhj
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/ETest/EVO_ETest.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(EVO_ETEST_HXX)
#define EVO_ETEST_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <NewFlow.hxx>
#include <TestArgMidParam.hxx>

// CONSTANT DECLARATION ********************************************************

#define EVET_MAX_LOOPS_EXPR    "MaxLoops"
#define EVET_MAX_LOOPS_DEFAULT 1

#define EVET_LOOP_EXPR    "Loop"
#define EVET_LOOP_DEFAULT TRUE

#define EVET_ENABLE_EXPR    "Enable"
#define EVET_ENABLE_DEFAULT TRUE

#define EVET_SIM_VALUE_EXPR "SimValue"
#define EVET_SIM_VALUE_DEFAULT ""
#define EVET_SIM_VALUE_TM_DEFAULT "tm_rslt:FLOW_SIM_OFF"

#define EVET_VALUE_EXPR "Value"
#define EVET_VALUE_DEFAULT "#"
#define EVET_RESULT_MID_DEFAULT_VALUE "..Value"

#define EVET_CONTINUE_EXPR    "ContinueOnFail"
#define EVET_CONTINUE_DEFAULT "NOT TestProgData.evFastBinning"

#define EVET_ENTRY_EXPR "EntryExpr"
#define EVET_EXIT_EXPR "ExitExpr"

#define EVET_APPEND_TO_END 0x1fffffff

#define EVET_HAS_ARG_ERRORS 0x1
#define EVET_NEEDS_MID_RESYNC 0x2

#define EVET_EXEC_ALL_BLOCKS EVT_EXEC_ALL_BLOCKS

#define EVET_MINOR_ID_INC       1
#define EVET_MINOR_ID_BLOCK_INC 10000

// CLASS DECLARATION ***********************************************************

//
// Two dimensional array of SharedStrings
//
// Had problems using the Shm2D template class because SharedStrings are already
// shmptrs, so Shm2D<SharedString> was creating a 2 dimensional array of shmptrs
// to shmptrs.  Had problems working with this, which forced me into the class
// below.
//

class EVET_SharedString2dArray : public Shmptr2dArray
{
  public:

    EVET_SharedString2dArray (const ev_ShmDebugInfo& debugInfo)
      : Shmptr2dArray(debugInfo) {}

    SharedStringArray& operator[] (int index)
        { return (SharedStringArray&)Shmptr2dArray::operator[](index); }

    const SharedStringArray& operator[] (int index) const
        { return (SharedStringArray&)Shmptr2dArray::operator[](index); }
};

class EVET_Chrptr2dArray : public Shmptr2dArray
{
  public:

    EVET_Chrptr2dArray (const ev_ShmDebugInfo& debugInfo)
      : Shmptr2dArray(debugInfo) {}

    Chrptr1dArray& operator[] (int index)
        { return (Chrptr1dArray&)Shmptr2dArray::operator[](index); }

    const Chrptr1dArray& operator[] (int index) const
        { return (Chrptr1dArray&)Shmptr2dArray::operator[](index); }
};


class EVO_ETest;

//
// Enhanced Test Object - test blocks
//

class EVET_Block : public BaseSharedObject
{
    friend class EVO_ETest;

  public:

    //
    // Methods for accessing block information
    //

    EVO_ETest* GetParent() const;
    // Returns a pointer to parent test object of this test block.


    void ClearTitle() { SetTitle(); }
    void SetTitle (const char *title = NULL);
    // Sets the title for the block to the specified string, clearing the title
    // if no title is specified.

    const char* GetFullTitle() const;
    // Returns the title for the block, returning the default title if there
    // is no title.

    const char* GetTitle() const;
    // Returns the title for the block, returning "" if there is no title.


    const Expr* GetIndexExpr() const { return &Index; }
    // Returns the Index expression for this block.

    int GetBlockNum() const { return GetIndex(); }
    int GetIndex() const { return Index.GetIntValue(); }
    // Returns the actual block index for this block.  This is effectively the
    // index for the block in the test object test block array.

    // Sets the Enable expression to the specified string, reverting it to the
    // default value if no string is specified.

    Expr* GetEnableExpr() const { return (Expr *)&Enable; }
    // Returns the Enable expression.

    static const char* GetEnableName() { return EVET_ENABLE_EXPR; }
    // Returns the argument name to display for the Enable expression.

    const char* GetEnableStr (ev_ExprDisplayMode dm = Expr::GetDisplayMode()) const
        { return Enable.DisplayCell(dm); }
    // Returns the display string for the Enable expression based upon the
    // specified tool display mode (which defaults to the current mode if none
    // is specified).

    ev_SiteInfo GetEnable (const ev_SiteInfo& active_sites) const;
    // Returns the list of sites enabled for the block based upon the Enable
    // expression plus the specified input (active) sites.

    boolean GetEnable (ev_SiteNumber site = Expr::GetDisplaySite()) const
        { return Enable.GetIntValue(site) ? TRUE : FALSE; } // handles TR_NO_INT
    // Returns whether or not the specified site is enabled for the block based
    // upon the Enable expression.


    boolean PutCharObj (BaseSymbol *obj);
    // Puts the specified object (which must be a MARGIN object) as the
    // characterization object.
    // Returns success (TRUE) or failure (FALSE).

    void DeleteCharObj();
    // Deletes the characterization object.

    const char* GetCharObjName() const;
    // Returns the name of the characterization object, returning "" if no
    // object is defined or the object is anonymous.

    ev_type GetCharObjType() const { return EV_MARGIN; }
    // Returns the type of the characterization object.

    BaseSymbol* GetCharObj() const { return Char.dref(); }
    // Returns the characterization object, returning NULL if no object is
    // defined.


    // Puts the specified object name as a block entry object (creating the
    // object with the specified type if name does not already exist) at
    // position index (appending to the end if index is not specified).  If
    // name is an empty string (""), an anonymous object of the specified type
    // is created.  If name is NULL, the current object at position index is
    // deleted.
    // Returns success (TRUE) or failure (FALSE).

    boolean PutEntryObj (BaseSymbol *obj, int index = EVET_APPEND_TO_END)
        { return PutSetupObj (Entry, obj, index); }
    // Puts the specified object (which must be a LEVELS or MICROFLOW object)
    // as a block entry object at position index (appending to the end if index
    // is not specified).
    // Returns success (TRUE) or failure (FALSE).

    void DeleteEntryObj (int index)
        { DeleteSetupObj (Entry, index); }
    // Deletes the block entry object from position index.

    const char* GetEntryObjName (int index) const
        { return GetSetupObjName (Entry, index); }
    // Returns the name of the block entry object at position index, returning
    // "" if no object is defined or the object is anonymous.
    // Returns the type of the block entry object at position index, returning
    // EV_NOTHING if no object is defined.

    BaseSymbol* GetEntryObj (int index) const
        { return GetSetupObj (Entry, index); }
    // Returns the block entry object at position index, returning NULL if no
    // object is defined.

    int GetNumEntryObjs() const
        { return GetNumSetupObjs (Entry); }
    // Returns the number of block entry objects.


    // Puts the specified object name as a block exit object (creating the
    // object with the specified type if name does not already exist) at
    // position index (appending to the end if index is not specified).  If
    // name is an empty string (""), an anonymous object of the specified type
    // is created.  If name is NULL, the current object at position index is
    // deleted.
    // Returns success (TRUE) or failure (FALSE).

    boolean PutExitObj (BaseSymbol *obj, int index = EVET_APPEND_TO_END)
        { return PutSetupObj (Exit, obj, index); }
    // Puts the specified object (which must be a LEVELS or MICROFLOW object)
    // as a block exit object at position index (appending to the end if index
    // is not specified).
    // Returns success (TRUE) or failure (FALSE).

    void DeleteExitObj (int index)
        { DeleteSetupObj (Exit, index); }
    // Deletes the block exit object from position index.

    const char* GetExitObjName (int index) const
        { return GetSetupObjName (Exit, index); }
    // Returns the name of the block exit object at position index, returning
    // "" if no object is defined or the object is anonymous.
    // Returns the type of the block exit object at position index, returning
    // EV_NOTHING if no object is defined.

    BaseSymbol* GetExitObj (int index) const
        { return GetSetupObj (Exit, index); }
    // Returns the block exit object at position index, returning NULL if no
    // object is defined.

    int GetNumExitObjs() const
        { return GetNumSetupObjs (Exit); }
    // Returns the number of block exit objects.

    // Sets the Entry expression at the specified index to the specified string,
    // deleting the expression if no string is specified.

    Expr* GetEntryExpr (int index, boolean alloc = FALSE)
        { return GetSetupExpr (EntryExpr, index, alloc); }
    // Returns the Entry expression at the specified index, returning NULL if
    // there is no expression (unless alloc is TRUE, in which case the
    // expression is allocated and returned).

    // Returns the display string for the Entry expression at the specified
    // index, based upon the specified tool display mode (which defaults to
    // the current mode if none is specified).

    int GetNumEntryExprs() const
        { return GetNumSetupExprs (EntryExpr); }
    // Returns the number of block entry expressions.


    // Sets the Exit expression at the specified index to the specified string,
    // deleting the expression if no string is specified.

    Expr* GetExitExpr (int index, boolean alloc = FALSE)
        { return GetSetupExpr (ExitExpr, index, alloc); }
    // Returns the Exit expression at the specified index, returning NULL if
    // there is no expression (unless alloc is TRUE, in which case the
    // expression is allocated and returned).
    // Returns the display string for the Exit expression at the specified
    // index, based upon the specified tool display mode (which defaults to
    // the current mode if none is specified).

    int GetNumExitExprs() const
        { return GetNumSetupExprs (ExitExpr); }
    // Returns the number of block exit expressions.


    void ClearResultExpr() { SetResultExpr(); }
    void SetResultExpr (const char *str = NULL);
    // Sets the Result expression to the specified string, reverting it to the
    // default value if no string is specified.

    Expr* GetResultExpr() const { return (Expr *)&Result; }
    // Returns the Result expression.

    static const char* GetResultName() { return EVT_RESULT_EXPR; }
    // Returns the argument name to display for the Result expression.

    const char* GetResultStr (ev_ExprDisplayMode dm = Expr::GetDisplayMode()) const
        { return Result.DisplayCell(dm); }
    // Returns the display string for the Result expression based upon the
    // specified tool display mode (which defaults to the current mode if none
    // is specified).

    int GetResult (ev_SiteNumber site = 1) const { return Result.GetIntValue(site); }
    // Returns the integer value of the Result expression for the specified
    // site.

    // Sets the ContinueOnFail expression to the specified string, reverting it
    // to the default value if no string is specified.

    Expr* GetContinueOnFailExpr() const { return (Expr *)&ContinueOnFail; }
    // Returns the ContinueOnFail expression.

    static const char* GetContinueOnFailName() { return EVET_CONTINUE_EXPR; }
    // Returns the argument name to display for the ContinueOnFail expression.

    const char* GetContinueOnFailStr (ev_ExprDisplayMode dm = Expr::GetDisplayMode()) const
        { return ContinueOnFail.DisplayCell(dm); }
    // Returns the display string for the ContinueOnFail expression based upon
    // the specified tool display mode (which defaults to the current mode if
    // none is specified).

    boolean GetContinueOnFail (ev_SiteNumber site = 1) const
        { return (boolean)ContinueOnFail.GetIntValue(site); }
    // Returns the boolean value of the ContinueOnFail expression for the
    // specified site.
    // Sets the MaxLoops expression to the specified string, reverting it to
    // the default value if no string is specified.

    Expr* GetMaxLoopsExpr() const { return (Expr *)&MaxLoops; }
    // Returns the MaxLoops expression.

    static const char* GetMaxLoopsName() { return EVET_MAX_LOOPS_EXPR; }
    // Returns the argument name to display for the MaxLoops expression.

    const char* GetMaxLoopsStr (ev_ExprDisplayMode dm = Expr::GetDisplayMode()) const
        { return MaxLoops.DisplayCell(dm); }
    // Returns the display string for the MaxLoops expression based upon the
    // specified tool display mode (which defaults to the current mode if none
    // is specified).
    // Sets the Loop expression to the specified string, reverting it to the
    // default value if no string is specified.

    Expr* GetLoopExpr() const { return (Expr *)&Loop; }
    // Returns the Loop expression.

    static const char* GetLoopName() { return EVET_LOOP_EXPR; }
    // Returns the argument name to display for the Loop expression.

    const char* GetLoopStr (ev_ExprDisplayMode dm = Expr::GetDisplayMode()) const
        { return Loop.DisplayCell(dm); }
    // Returns the display string for the Loop expression based upon the
    // specified tool display mode (which defaults to the current mode if none
    // is specified).


    Expr* GetLastExecTimeExpr() { return BlockTimers.GetLastExecTimeExpr(); }
    Expr* GetCumulativeTimeExpr() { return BlockTimers.GetCumulativeTimeExpr(); }
    // Returns the timer expressions.

    const char* GetLastExecTimeStr (ev_ExprDisplayMode dm = Expr::GetDisplayMode())
        { return GetLastExecTimeExpr()->DisplayCell(dm); }
    const char* GetCumulativeTimeStr (ev_ExprDisplayMode dm = Expr::GetDisplayMode())
        { return GetCumulativeTimeExpr()->DisplayCell(dm); }
    // Returns the display string for the timer expressions based upon the
    // specified tool display mode (which defaults to the current mode if none
    // is specified).


    int GetBlockCount() const { return Count; }
    // Returns the number of times this test block has been executed during
    // this session.

    unsigned32 GetInternal() const { return Internal; }
    // Returns the internal integer.


    //
    // Methods for accessing the test method
    //

    boolean PutMid (const char *name = NULL);
    // Puts the specified mid name as the method for the test block (sending a
    // command to create the Cadence mid interface if it noes not already
    // exist).  If name is an empty string ("") or NULL, the current mid is
    // deleted.
    // Returns success (TRUE) or failure (FALSE).

    boolean PutMid (BaseSymbol *mid);
    // Puts the specified mid (which must be type EV_MID_TEST_METHOD) as the
    // method for the test block.
    // Returns success (TRUE) or failure (FALSE).

    void DeleteMid (boolean notify = TRUE);
    // Removes the current mid and its associated arguments from the test block.
    // If notify is TRUE, it also generates an EV_CHANGE notification.

    const char* GetMidName (boolean full_name = FALSE) const;
    // Returns the name of the method or routine for the block, returning ""
    // if no mid is defined or the mid is anonymous.
    // For Cadence methods, it returns the method file name with the
    // directory removed (CADENCE_FILE_NAME.tmod).
    // For Cadence routines, it returns the Cadence module name with the
    // directory removed, followed by a dot (.), followed by the Cadence
    // routine name (CADENCE_FILE_NAME.ext.ROUTINE_NAME).
    // For C++ methods, it returns the C++ method name.

    ev_type GetMidType() const { return EV_MID_TEST_METHOD; }
    // Returns the type of the mid object.

    EVO_TMMid* GetMid() const;
    // Returns the mid object for the block, returning NULL if no method is
    // defined.


    //
    // Methods for accessing the test method arguments (all argument numbers
    // and indices are zero relative)
    //

    void ClearSimValueExpr() { SetSimValueExpr(); }
    void SetSimValueExpr (const char *str = NULL);
    // Sets the SimValue expression to the specified string, reverting it to
    // the default value if no string is specified.

    Expr* GetSimValueExpr() const { return SimValue.dref(); }
    // Returns the SimValue expression, returning NULL if there is no sim value
    // expression (i.e. there is no method or the method returns nothing).

    static const char* GetSimValueName() { return EVET_SIM_VALUE_EXPR; }
    // Returns the argument name to display for the SimValue expression.

    const char* GetSimValueStr (ev_ExprDisplayMode dm = Expr::GetDisplayMode()) const;
    // Returns the display string for the SimValue expression based upon the
    // specified tool display mode (which defaults to the current mode if none
    // is specified), returning "" if there is no sim value expression.


    void ClearValueExpr() { SetValueExpr(); }
    void SetValueExpr (const char *str = NULL);
    // Sets the Value expression to the specified string, reverting it to
    // the default value if no string is specified.

    Expr* GetValueExpr() const { return Value.dref(); }
    // Returns the Value expression, returning NULL if there is no value
    // expression (i.e. there is no method or the method returns nothing).

    static const char* GetValueName() { return EVET_VALUE_EXPR; }
    // Returns the argument name to display for the Value expression.

    const char* GetValueStr (ev_ExprDisplayMode dm = Expr::GetDisplayMode()) const;
    // Returns the display string for the Value expression based upon the
    // specified tool display mode (which defaults to the current mode if none
    // is specified), returning "" if there is no value expression.


    int GetNumArgs() const;
    // Returns the number of method arguments, returning 0 if there is no method.


    const char* GetArgName (int arg) const;
    // Returns the argument name for the specified method argument, returning
    // NULL if the argument is out of range.

    const char* GetArgError (int arg, int index = -1) const;
    // Returns the cached error string associated with the specified argument,
    // (and index if the argument is an array) returning NULL if there is no
    // error string.


    boolean IsArg (int arg, unsigned32 status) const;
    // Returns if any of the specified status bits are set for the specified
    // argument, returning FALSE if the argument is out of range or there is no
    // method.


    boolean IsExprArg (int arg) const { return IsArg(arg, EVM_IS_EXPR); }
    // Returns if the specified argument is an expression or an array of
    // expressions, returning FALSE if the argument is out of range or there
    // is no method.

    boolean IsStructArg (int arg) const { return IsArg(arg, EVM_IS_STRUCT); }
    // Returns if the specified argument is a structure (parametric or
    // functional test) or an array of structures, returning FALSE if the
    // argument is out of range or there is no method.

    boolean IsObjArg (int arg) const { return !IsExprArg(arg) && !IsStructArg(arg); }
    // Returns if the specified argument is an object or an array of objects,
    // returning FALSE if the argument is out of range or there is no method.

    boolean IsArrayArg (int arg) const { return IsArg(arg, EVM_IS_ARRAY); }
    // Returns if the specified argument is an array of any type, returning
    // FALSE if the argument is out of range or there is no method.

    boolean IsSimpleArg (int arg) const
        { return !IsArrayArg(arg) && !IsStructArg(arg); }
    // Returns if the specified argument is a "simple" argument (a single
    // expression or object), returning FALSE if the argument is out of range
    // or there is no method.

    boolean IsSimpleArrayArg (int arg) const
        { return IsArrayArg(arg) && !IsStructArg(arg); }
    // Returns if the specified argument is a "simple" array argument (an array
    // of expressions or objects), returning FALSE if the argument is out of
    // range or there is no method.

    boolean IsInputArg (int arg) const
        { return IsArg(arg, EVM_IS_INPUT|EVM_IS_ACTION); }
    // Returns if the specified argument is an input argument or array of input
    // arguments, returning FALSE if the argument is out of range or there is
    // no method.

    boolean IsOutputArg (int arg) const { return !IsInputArg(arg); }
    // Returns if the specified argument is an output argument or array of
    // output arguments, returning FALSE if the argument is out of range or
    // there is no method.


    void ClearArgExpr (int arg) { SetArgExpr(arg); }
    void SetArgExpr (int arg, const char *str = NULL);
    // Sets the specified argument expression to the specified string,
    // reverting it to the default value if no string is specified.
    
    Expr* GetArgExpr (int arg) const;
    // Returns the specified argument expression, returning NULL if the argument 
    // is out of range or is not an expression.

    const char* GetArgExprStr (int arg,
                               ev_ExprDisplayMode dm = Expr::GetDisplayMode()) const;
    // Returns the display string for the specified argument expression based
    // upon the specified tool display mode (which defaults to the current mode
    // if none is specified), returning NULL if the argument is out of range or
    // is not an expression.


    EV_TAMidParam* GetArgStruct (int arg) const;
    // Returns the specified test argument structure, returning NULL if the
    // argument is out of range or is not a structure.


    boolean PutArgObj (int arg, BaseSymbol *obj);
    // Puts the specified object (which must be the argument's object type)
    // as the specified argument object.
    // Returns success (TRUE) or failure (FALSE).

    void DeleteArgObj (int arg);
    // Deletes the object from the specified argument object.

    const char* GetArgObjName (int arg) const;
    // Returns the name of the specified argument object, returning "" if no
    // object is defined or the object is anonymous.  It returns NULL if the
    // argument is out of range or is not an object.

    ev_type GetArgObjType (int arg) const;
    // Returns the type of the specified argument object, returning EV_NOTHING
    // if the argument is out of range or is not an object.

    BaseSymbol* GetArgObj (int arg) const;
    // Returns the specified argument object, returning NULL if the argument is
    // out of range, if the argument is not an object, or if no object is
    // defined.


    int GetArrayArgLen (int arg) const;
    // Returns the number of elements in the specified argument array, returning 
    // -1 if the argument is not an array.

    void InsertArrayArgElem (int arg, int index);
    // Moves the elements of the specified argument array starting at index to
    // index+1, and inserts a new array element (with default values)
    // corresponding to the argument type at position index.

    // Copies the element of the specified argument array from from_index to
    // to_index (regardless of the argument type).

    void DeleteArrayArgElem (int arg, int index, boolean notify = TRUE);
    // Deletes the element of the specified argument array at index, if it
    // exists.  Moves the elements starting at index+1 to index.  If notify is
    // TRUE, it also generates an EV_CHANGE notification.

    void ClearArrayArgTag (int arg, int index) { SetArrayArgTag(arg, index); }
    void SetArrayArgTag (int arg, int index, const char *tag = NULL);
    // Sets the tag for the specified array index of the specified argument
    // array to the specified string, clearing the tag if no tag is specified.

    const char* GetArrayArgFullTag (int arg, int index) const;
    // Returns the tag for the specified array index of the specified argument
    // array, returning the default tag if there is no tag.  Returns NULL if
    // the argument is out of range or is not an array.

    const char* GetArrayArgTag (int arg, int index) const;
    // Returns the tag for the specified array index of the specified argument
    // array, returning "" if there is no tag.  Returns NULL if the argument is
    // out of range or is not an array.

    int GetArrayArgIndex (int arg, const char *tag) const;
    // Returns the index for the specified array tag of the specified argument
    // array, returning -1 if there is no match or for any other reason.


    void ClearArrayArgExpr (int arg, int index) { SetArrayArgExpr(arg, index); }
    void SetArrayArgExpr (int arg, int index, const char *str = NULL);
    // Sets the specified array argument expression at position index to the
    // specified string, reverting it to the default value if no string is
    // specified.

    Expr* GetArrayArgExpr (int arg, int index) const;
    // Returns the specified array argument expression at position index,
    // returning NULL if the argument is out of range or is not an array of
    // expressions.

    const char* GetArrayArgExprStr (int arg, int index,
                                    ev_ExprDisplayMode dm = Expr::GetDisplayMode()) const;
    // Returns the display string for the specified array argument expression at
    // position index based upon the specified tool display mode (which defaults
    // to the current mode if none is specified), returning NULL if the argument
    // is out of range or is not an array of expressions.


    EV_TAMidParam* GetArrayArgStruct (int arg, int index) const;
    // Returns the specified array argument test argument structure at position
    // index, returning NULL if the argument is out of range or is not an array
    // of structures.


    boolean PutArrayArgObj (int arg, int index, BaseSymbol *obj);
    // Puts the specified object (which must be the argument's object type)
    // as the specified array argument object at position index.
    // Returns success (TRUE) or failure (FALSE).

    void DeleteArrayArgObj (int arg, int index);
    // Deletes the object from the specified array argument object at position
    // index.

    const char* GetArrayArgObjName (int arg, int index) const;
    // Returns the name of the specified array argument object at position
    // index, returning "" if no object is defined or the object is anonymous.
    // It returns NULL if the argument is out of range or is not an array of
    // objects.

    ev_type GetArrayArgObjType (int arg, int index) const;
    // Returns the type of the specified array argument object at position
    // index, returning EV_NOTHING if the argument is out of range or is not an
    // array of objects.

    BaseSymbol* GetArrayArgObj (int arg, int index) const;
    // Returns the specified array argument object at position index, returning
    // NULL if the argument is out of range, if the argument is not an array of
    // objects, or if no object is defined.


    int GetMaxSimpleArrayArgLen() const;
    // Returns the number of elements in the largest simple array argument (an
    // array of expressions or objects).  Returns 0 if there are no simple array
    // arguments.

    void InsertSimpleArrayElems (int index);
    // For all simple array arguments (an array of expressions or objects),
    // moves the elements of the array starting at index to index+1 and inserts
    // a new array element (with default values) corresponding to the argument
    // type at position index.

    void ClearSimpleArrayTags (int index) { SetSimpleArrayTags(index); }
    void SetSimpleArrayTags (int index, const char *tag = NULL);
    // For all simple array arguments (an array of expressions or objects),
    // sets the tag of the array at position index, clearing the tag if no tag
    // is specified.


    //
    // Special methods for saving/execution from tools
    //

    void NeedsParamCheck();
    // Indicates that the block needs to be param checked before being
    // executed again.

    boolean HasArgErrors() const
        { return ((BlockStatus & EVET_HAS_ARG_ERRORS) != 0); }
    // Returns whether or not any of the method arguments have parameter errors.

    void Save (FILE* the_file, int the_indent = 0) const;
    // Saves the block data in the specified EVA file.

  protected:

    //
    // Constructors
    //

    EVET_Block (EVO_ETest *parent);
    EVET_Block (const EVET_Block &block, EVO_ETest *parent);

    //
    // Destructor
    //

    ~EVET_Block();

  private:

    //
    // Methods
    //

    static boolean IsRegExpr (const char *str, const char *name = NULL);
    void ValidateArg (int arg, const char *file, int line) const;
    void ValidateArg (int arg, int index, const char *file, int line) const;

    void CheckDefaults();

    const SharedString* GetSharedTitle() { Title.Init(); return &Title; }
    void SetIndex (int index);

    boolean PutSetupObj (BasePtrArray &array, BaseSymbol *obj, int index);
    void DeleteSetupObj (BasePtrArray &array, int index);
    const char* GetSetupObjName (const BasePtrArray &array, int index) const;
    BaseSymbol* GetSetupObj (const BasePtrArray &array, int index) const;
    int GetNumSetupObjs (const BasePtrArray &array) const
        { return (array.LargestDefined() + 1); }

    Expr* GetSetupExpr (ev_ArrayOfExpr &array, int index, boolean alloc);
    Expr* GetSetupExpr (const ev_ArrayOfExpr &array, int index) const;
    int GetNumSetupExprs (const ev_ArrayOfExpr &array) const
        { return (array.LargestDefined() + 1); }

    void PutValueExpr();
    void DeleteValueExpr();

    const SharedString* GetArgSharedName (int arg)
        { ArgNames[arg].Init(); return &ArgNames[arg]; }

    ev_ArrayOfExpr* GetArgExprArray (int arg) const;
    ev_ArrayOfTAMidParam* GetArgStructArray (int arg) const;
    ev_ArrayOfSymbols* GetArgObjArray (int arg) const;


    SharedString* GetArrayArgSharedTag (int arg, int index);
    void RecalcArrayArgTags (int arg, int start_index = 0);
    void AllocArrayArgElem (int arg, int index);
    void AllocSimpleArrayElems (int index);

    Expr* AllocArgExpr (int arg, int index = -1);
    static void MarkBlockExpr (Expr *expr, int block_index)
        { if (expr) expr->SetParentLookupId(block_index+1); }
    EV_TAMidParam* AllocArgStruct (int arg, int index = -1);
    void CopyArgStruct (EV_TAMidParam *from_ta, int arg, int index = -1);
    static void MarkBlockStruct (EV_TAMidParam *ta, int block_index);
    int GetArgStructListSize();
    EV_TAMidParam** GetArgStructList (EV_TAMidParam** list);

    void CheckArgDefault (int arg, Expr *expr);
    const char* CheckArrayArgTag (int arg, int index, const char *tag) const;
    void ClearArgError (int arg, int index = 0);
    void ClearArgErrors();

    void DebugDump (FILE *file = stderr, int indent = 0) const;

    boolean FindAndReplace (const BaseStatusObj*, const BaseStatusObj*);
    void NeedsResync (BaseSymbol *old_mid);
    boolean ResyncToMid (BaseSymbol *new_mid, boolean &report_errors);
    void SyncFlowNodeToMid();

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS

    static boolean ExprVariant (Expr *expr)
        { return (expr && expr->IsRunTimeVariant(TRUE)); }
    boolean StructVariant (EV_TAMidParam *ta) const;
    boolean InputVariant (int arg) const;
    evm_BaseTestMethod* FlowNodeGetMethod (EVO_FlowNode* fn, int index);
    boolean LoadFields (EVO_FlowNode* fn, evm_BaseTestMethod* fn_method, ev_SiteInfo& active_sites);
    boolean UnLoadFields (evm_BaseTestMethod* fn_method);
    void Execute (EVO_FlowNode* fn, ev_SiteInfo& active_sites, ev_multi_int32& obj_result);
    void Execute (EVO_FlowNode *fn, const ev_SiteInfo& active_sites, ev_multi_int32& cumulative_block_result, ev_BlockExecInfo &exec_info);
    boolean Execute (evm_BaseTestMethod* fn_method);
    void ExecInitialize (EVO_FlowNode* fn, const ev_SiteInfo& active_sites);
    boolean ExecInitialize (evm_BaseTestMethod* fn_method, ev_SiteInfo& active_sites);
    void ExecParamCheck (EVO_FlowNode*, ev_SiteInfo& active_sites);
    boolean ExecParamCheck (evm_BaseTestMethod* fn_method, boolean force = FALSE);
    void ParamCheckError (EVO_FlowNode*, Severity);
    void LogParamError (const char *error_str, const char *arg_name, int index);
    void LogParamError();
    void ExecSetupObjects (BasePtrArray &array);
    void ExecSetupExprs (ev_ArrayOfExpr &array, ev_SiteInfo &active_sites);
    int NumPhases();
    static int OrderedResult (int val);

#endif

      void SaveSetupObjects( const BasePtrArray &the_array,
                             int the_keyword,
                             FILE* the_file,
                             int the_indent = 0 ) const;
      void SaveSetupExprs( const ev_ArrayOfExpr &the_array,
                           int the_keyword,
                           FILE* the_file,
                           int the_indent = 0 ) const;
      void SaveMethodArgs( FILE* the_file, int the_indent = 0 ) const;
      void SaveEachMethodArgs( int the_index, FILE* the_file,
			       int the_indent = 0 ) const;
      void SaveEachMethodArgs( int         the_index,
			       FILE*       the_file,
			       const Expr* the_expr,
			       int         the_ary_index = -1,
			       int         the_indent = 0 ) const;
      void SaveEachMethodArgs( int                  the_index,
			       FILE*                the_file,
			       const EV_TAMidParam* the_struct,
			       int                  the_ary_index = -1,
			       int                  the_indent = 0 ) const;
      void SaveEachMethodArgs( int               the_index,
			       FILE*             the_file,
			       const BaseSymbol* the_obj,
			       int               the_ary_index = -1,
			       int               the_indent = 0 ) const;

    //
    // Data
    //

    EVO_ETestPtr Parent;
    // Pointer to parent Enhanced Test Object
    // - not saved in EVA

    SharedString Title;
    // Block identifier
    // - input identifier (default = empty string)
    // - saved in EVA

    Expr Index;
    // Index expression for the entire block
    // - output integer expression
    // - NOT saved in EVA

    Expr Enable;
    // Block enable
    // - input boolean expression (default = TRUE)
    // - saved in EVA

    BaseSymbolPtr Char;
    // Block characterization object
    // - input margin object
    // - saved in EVA

    BasePtrArray Entry;
    // Block entry object array
    // - input levels and microflow objects
    // - saved in EVA

    BasePtrArray Exit;
    // Block exit object array
    // - input levels and microflow objects
    // - saved in EVA

    ev_ArrayOfExpr EntryExpr;
    // Array of expressions to execute before the method executes
    // - input expressions
    // - saved in EVA

    ev_ArrayOfExpr ExitExpr;
    // Array of expressions to execute after the method returns
    // - input expressions
    // - saved in EVA

    EVO_TMMidPtr Method;
    // Block method
    // - input C++ Method, Cadence Method, Cadence Procedure, or nothing
    // - saved in EVA

    SharedStringArray ArgNames;
    // Method argument names for comparison if method changes
    // - output identifiers
    // - saved in EVA

    IntArray ArgStatus;
    // Method argument status bits (describing argument) for comparison if
    // method changes
    // - integers
    // - used for saving argument data in EVA

    ev_ArrayOfExpr ArgVisible;
    // Expressions storing whether or not each method argument is visible to
    // the tool
    // - boolean expressions
    // - not saved in EVA

    BaseSharedObjectArray Args;
    // Argument data for the test method
    // - saved in EVA

    EVET_SharedString2dArray ArgTags;
    // Tags used to access indices of a particular argument array
    // - input identifiers
    // - saved in EVA

    EVET_Chrptr2dArray ArgErrors;
    // Cached argument errors for the last execution of the test object
    // - strings
    // - NOT saved in EVA

    ExprPtr SimValue;
    // Used to simulate the method return value when running on a simulator.
    // Does not change whether or how the method itself is called.
    // - input expression of the method return type
    // - saved in EVA

    ExprPtr Value;
    // Method return value
    // - output expression of the method return type
    // - saved in EVA

    Expr Result;
    // Converts method return value to a guaranteed tm_rslt
    // - input tm_rslt expression (default = tm_rslt::NO_TEST)
    // - saved in EVA

    Expr ContinueOnFail;
    // Continue to the next block on failure (block result is not PASS or
    // NO_TEST)
    // - input boolean expression (default = TRUE)
    // - saved in EVA

    Expr MaxLoops;
    // Maximum number of times to loop the test block
    // - input integer expression (default = 0)
    // - saved in EVA

    Expr Loop;
    // Continue expression when the loop count is not zero
    // - input boolean expression (default = TRUE)
    // - saved in EVA

    ev_FlowTimers BlockTimers;
    // Used to time block execution.
    // - NOT saved in EVA

    int Count;
    // Number of times this test block has been executed since the beginning
    // of this session (default = 0)
    // - NOT saved in EVA

    unsigned32 BlockStatus;
    // Internal block status information
    // - NOT saved in EVA

    unsigned32 Internal;
    // Internal bits to be used as needed by the caller (default = 0)
    // - NOT saved in EVA
};



///////////////////////////////////////////////////////////////////////////////
//
// Enhanced Test Object Context Execution Class, EVET_Context,
// was moved to Test.hxx and renamed to EVO_TestContext 
// in the UTL project on 8/19/2008.
//
///////////////////////////////////////////////////////////////////////////////



///////////////////////////////////////////////////////////////////////////////
//
// Enhanced Test Object
//
///////////////////////////////////////////////////////////////////////////////

class EVO_ETest : public EVO_Test
{
    friend class EVET_Block;

  public:

    //
    // Constructors
    //

    EVO_ETest();
    EVO_ETest (const char *name);
    EVO_ETest (const EVO_ETest &test);

    //
    // Destructor
    //

    ~EVO_ETest();

    //
    // Global methods
    //

    static boolean AllowCxxMethods (EVO_TMMid *mid = NULL);
    // Backdoor for allowing C++ methods in ETest objects.

    //
    // Methods for accessing the test blocks (all indices are zero relative)
    //

    EVET_Block* AppendBlock (int index = EVET_APPEND_TO_END, EVET_Block *block = NULL);
    // Moves the test blocks starting at index+1 to index+2.  If a test block is
    // specified, that block is copied to position index+1.  Otherwise, an empty
    // test block with default values is inserted at position index+1.  If no
    // index is specified, the test block is added to the end.
    // Returns pointer to the allocated block, with NULL indicating failure.

    EVET_Block* AddOrGetBlock (int index, EVET_Block *block = NULL);
    // Allocates a test block at position index.  If a test block is specified,
    // that block is copied to position index.  Otherwise, an empty test block
    // with default values is inserted at position index.
    // Returns pointer to the allocated block, with NULL indicating failure.
    // If a block already exists at index, that block is returned unmodified.

    void DeleteBlock (int index, boolean notify = TRUE);
    // Deletes the current test block at index, if it exists.  Moves the test
    // blocks starting at index+1 to index.  If notify is TRUE, it also
    // generates an EV_CHANGE notification.

    EVET_Block* GetBlock (int index) const;
    // Returns the current test block at index.  If no block exists at index,
    // NULL is returned.

    EVET_Block* GetBlock (const char *title) const;
    // Returns the test block with the specified title.  If no block exists
    // with the specified title, NULL is returned.

    int GetLastBlock() const;
    // Returns the index of the last defined test block.

    int GetNumBlocks() const { return GetLastBlock()+1; }
    // Returns the number of test blocks defined.

    void ClearExecBlockIndex() { SetExecBlockIndex(EVET_EXEC_ALL_BLOCKS); }
    void SetExecBlockIndex (int index);
    // Sets the index of the test block to be executed.

    int GetExecBlockIndex() const;
    // Returns the index of the test block to be executed.

    // Sets the MaxLoops expression to the specified string, reverting it to
    // the default value if no string is specified.

    Expr* GetMaxLoopsExpr() const;
    // Returns the MaxLoops expression.

    static const char* GetMaxLoopsName() { return EVET_MAX_LOOPS_EXPR; }
    // Returns the argument name to display for the MaxLoops expression.

    // Sets the Loop expression to the specified string, reverting it to the
    // default value if no string is specified.

    Expr* GetLoopExpr() const;
    // Returns the Loop expression.

    static const char* GetLoopName() { return EVET_LOOP_EXPR; }
    // Returns the argument name to display for the Loop expression.



    void NeedsResync (BaseSymbol *old_mid);
    // Marks all test blocks that reference the specified mid as needing
    // resyncing.  This is necessary to prevent the same mid in the same test
    // block from being synced more than once, since a single test object can
    // reference the same mid multiple times through different test blocks.

    void NeedsParamCheck();
    // Indicates that the test object needs to be param checked before being
    // executed again.


    //
    // Methods for accessing the ports
    //

    void ResetPortExpr (int port);
    // Clears the port expression, resetting it to it's default value,
    // if one exists.


  
  private:

    //
    // Constructors
    //

    EVO_ETest (boolean);

    //
    // Methods
    //

    virtual void DebugDump__vtl (FILE*        file     = stderr,
                                 unsigned int indent   = 0,
                                 const char*  selector = NULL) const;
    virtual void SetExprChange__vtl (const EVO_Status&, const Expr*);
    // Virtual interface defined in BaseStatusObj

    virtual EVO_Test* Clone__vtl();
    virtual boolean FindAndReplace__vtl (const BaseStatusObj *, const BaseStatusObj *);
    virtual boolean ResyncToMid__vtl (BaseSymbol *new_mid, boolean &report_errors);
    virtual const char* GetTitle__vtl (int which) const;

    virtual boolean ValidForSessionType__vtl(EVX_SESSION_TYPE sessionType);

    // Virtual interface defined in EVO_Test

    void Init();

    static void CheckDefault (Expr &expr, int jam_value);
    static void CheckDefault (Expr &expr, const char *value, boolean jam = TRUE);
    void CheckDefaults();

    EVET_Block* AllocBlock (int index, boolean move, EVET_Block *block = NULL);
    void RenumberBlocks (int start_index = 0);
    void ObjectChanged (boolean notify = TRUE);


    //
    // Virtual methods that support Concurrent Test
    //

    virtual int NumBlocks__vtl() const { return GetNumBlocks(); }

    virtual int NumPhases__vtl(int whichBlock) const;
    // this returns the number of phases from the test method for the given block
  
    virtual const char* GetBlockResultStr__vtl(int which, ev_ExprDisplayMode dm = 
                                                            Expr::GetDisplayMode());
    // returns the value of the given block's test result expr
  
    virtual bool IsBlockEnabled__vtl(int which);
    // returns true if the given block is enabled for any site

    virtual bool UsesGlobalResult__vtl() const { return true; }

    virtual boolean Execute__vtl();
    // Virtual interface defined in BaseStatusObj

  
    // Virtual interface defined in EVO_Test
    virtual void ExecParamCheck__vtl();
    virtual void Margin__vtl()
        { Characterizing = TRUE; (void)Execute__vtl(); Characterizing = FALSE; }
    virtual void Plot__vtl (evm_MethodPtrRecArray &methods)
        { AltMethods = &methods; Margin__vtl(); AltMethods = NULL; }
    virtual void LogParamError__vtl (const char *error_str,
                                     const char *arg_name,
                                     int index);
    virtual void ExecuteBlock__vtl(ev_BlockExecInfo &exec_info, const ev_SiteInfo& active_sites, ev_multi_int32 &cumulative_block_result);
    virtual void InitResults__vtl();
    

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS

    EVO_FlowNode* GetFlowNode();
    static void SetActiveSites (ev_SiteInfo& sites);

#endif

    //
    // Data
    //

    EVET_BlockArray Blocks;
    // Test block array (default = 1 empty block)

    boolean Looping;
    // Indicates whether or not looping controls are enabled.
    // - boolean (default = FALSE)
    // - not saved in EVA

    Expr MaxLoops;
    // Maximum number of times to loop the test object
    // - input integer expression (default = 0)
    // - saved in EVA

    Expr Loop;
    // Continue expression when the loop count is not zero
    // - input boolean expression (default = TRUE)
    // - saved in EVA

    boolean Timing;
    // Indicates whether or not timing parameters are enabled.
    // - boolean (default = FALSE)
    // - not saved in EVA

    int ExecBlockIndex;
    // Index of the single block in the test object to execute
    // - NOT saved in EVA

    EVO_FlowNodePtr CurFlowNode;
    // Pointer to the last flow node to execute this test object
    // - NOT saved in EVA

    TransCounter64 TransactionCount;
    // Transaction count of "major" changes to the object.
    // - NOT saved in EVA.

    boolean Characterizing;
    // Boolean for indicating if some sort of characterization is taking place
    // (default = FALSE)
    // - NOT saved in EVA

    evm_MethodPtrRecArray *AltMethods;
    // Pointer to alternate set of method pointers to execute
    // (default = NULL)
    // - NOT saved in EVA

    unsigned32 Internal;
    // Internal bits to be used as needed by the caller (default = 0)
    // - NOT saved in EVA

}; // EVO_ETest */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // EVO_ETEST_HXX
