////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  UTL_OA_Shmoo.h
// Created: April 29, 2014
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************

#include <UnisonVars.h>
#include <GlobalEnums.h>
#include <memory>

// UTL namespace
namespace UTL
{
/** @file
@brief Defines @ref ShmooAPIs "Shmoo", ShmooFormatter, ShmooAlgorithm, ShmooData, and SetupContext object APIs */

/** @defgroup ShmooAPIs Shmoo
@{
@ingroup ObjectAccess
@par Description
        
The Shmoo object provides access to the parameters of the Shmoo object
for read and modification.

@par Instantiation

The Shmoo object is both an object reference and a support object
and can be created and deleted by the user.
If a Shmoo is stored in the test program ASCII (.una or .uno file)
the Shmoo object access will act as a reference to that object.

In support of dynamically created Shmoo objects, a Shmoo can be
created and populated but does not save as part of the test program ASCII.

Also see
<a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Characterization&topic=section_Characterization">Characterization and Search</a>.

@par Example

This example can only be run when a CallbackFunction is defined. 

@code
CallbackFunction callback(Callback); 

Shmoo MyShmoo = Shmoo::Create ("MyShmoo");

MyShmoo.SetTitle ("My first Shmoo");
MyShmoo.SetAxis(0, "MyClockAxis");      // X axis
MyShmoo.SetAxis(1, "MyVddAxis");        // Y axis

TestGroup MyTestGroup("MyTestGroup"); 
MyTestGroup.RegisterCharacterizationResult ("Idd1", true);   
MyTestGroup.RegisterCharacterizationResult ("Idd2", false);   

MyShmoo.SetAlgorithm ("SCAN"); 		 
MyShmoo.SetFormatter ("ASCII_STDOUT"); 
MyShmoo.Execute(); // The formatter will produce output

// In case the user wants to look at the raw data:
const ShmooData& Data = MyShmoo.GetData(); 
int maxx = Data.GetMaxAxisCoordinate(0);
int maxy = Data.GetMaxAxisCoordinate(1);
int resultnum = Data.GetResultCount();

for (int x = 0; x <= maxx; ++x)
	for (int y = 0; y <= maxy; ++y)
		for (int result = 0; result < resultnum; ++result)
		{
			BasicVar val = Data.GetValue(result, x, y);
			val.Print();
		}

// Delete the per-point data:
MyShmoo.Cleanup();
@endcode
*/

// CLASS DECLARATION *******************************************************

/** @brief Shmoo exec type */
enum SHMOO_EXEC_TYPE
{
    SHMOO_TESTGROUP, ///< TestGroup point executive
    SHMOO_CALLBACK   ///< Test Method callback point executive
};
typedef EnumS<SHMOO_EXEC_TYPE> ShmooExecTypeS;

class ShmooData;

/** @brief Shmoo %Object used in search and characterization */
class Shmoo : public Object
{
public:
    /**
    @par Synopsis
    
    - Shmoo myShmoo(Name);
    - Shmoo myShmoo = Name;
    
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
Shmoo shmoo1 = "Shmoo1";
shmoo1 = "MyShmoo";
    @endcode
    
    @par See Also
    -  GetType() - Use of object type enumeration.
    -  GetObject() function - Find object with faults enabled.
    */
    Shmoo();

    /** See @ref Shmoo() */
    Shmoo(const Object &);
    /** See @ref Shmoo() */
    Shmoo(const Shmoo &);
    /** See @ref Shmoo() */
    explicit Shmoo(const MagicVar &);
    /** See @ref Shmoo() */
    Shmoo(const StringS &);
    /** See @ref Shmoo() */
    Shmoo(const char *);
    ~Shmoo();

    /** See @ref Shmoo() */
    Shmoo & operator=(const Object &);
    /** See @ref Shmoo() */
    Shmoo & operator=(const Shmoo &);
    /** @cond OMIT */
    OA_INHERIT_ASSIGN(Object);
    /** @endcond */

    /**
    @par Synopsis
    
    - myShmoo.SetTitle (Title);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS Title }
         @cell{ I }
         @cell{ Valid string variable. }
      @endrow
    @endtable
    
    @par Description
    
    The SetTitle method is used to update the title of the Shmoo.
    If the Title variable is invalid the method clear the title field.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Title }
         @cell{ The title of the Shmoo. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
shmoo1.SetTitle("Shmoo Title");
shmoo1.SetTitle(UTL_VOID); // reset the title
    @endcode
    
    @par See Also
    - GetTitle() - Get the title of the shmoo
    */
    void SetTitle (const StringS & Title);

    /**
    @par Synopsis
    
    - StringS myTitle = myShmoo.GetTitle();
    
    @par Description
    
    The GetTitle method will return a string variable containing the Shmoo title.
    If there is no title the returned value will be an empty string.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ StringS containing the Shmoo title. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
StringS title = shmoo1.GetTitle();
    @endcode
    
    @par See Also
    - SetTitle() - set the Shmoo title
    */
    StringS GetTitle () const;

    /**
    @par Synopsis
    
    - myShmoo.SetComment (Comment);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS Comment }
         @cell{ I }
         @cell{ Valid string variable. }
      @endrow
    @endtable
    
    @par Description
    
    The SetComment method is used to update the comment of the Shmoo.
    If the Comment variable is invalid the method will clear the comment field.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Comment }
         @cell{ The comment of the Shmoo. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
shmoo1.SetComment("Shmoo1 comment");
shmoo1.SetComment(UTL_VOID); // reset the comment
    @endcode
    
    @par See Also
    - GetComment() - Get the comment of the shmoo
    */
    void SetComment (const StringS & Comment);

    /**
    @par Synopsis
    
    - StringS myComment = myShmoo.GetComment ();
    
    @par Description
    
    The GetComment method will return a string variable containing the Shmoo comment.
    If there is no comment the returned value will be an empty string.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ StringS containing the Shmoo comment. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
StringS comment = shmoo1.GetComment();
    @endcode
    
    @par See Also
    - SetComment() - set the Shmoo comment
    */
    StringS GetComment () const;

    /**
    @par Synopsis
    
    - myShmoo.SetAxis (Index, Axis);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ int Index }
         @cell{ I }
         @cell{ 0, 1, or 2 }
      @endrow
      @startrow
         @cell{ Axis AxisObj }
         @cell{ I }
         @cell{ Valid Axis object reference }
      @endrow
    @endtable
    
    @par Description
    
    The SetAxis method is used to set the Axis of the Index in the Shmoo.
    The Index 0 is the X axis, 1 is Y, and 2 is Z.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Index }
         @cell{ Index of the Axis in the Shmoo. }
      @endrow
      @startrow
         @cell{ AxisObj }
         @cell{ Axis object to set in the Shmoo. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0002 - Invalid parameter.
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
Axis axis("Axis1");
shmoo1.SetAxis(0, axis);
    @endcode
    
    @par See Also
    - GetAxis() - Get an Axis from the Shmoo by index
    */
    void SetAxis (unsigned Index, const Axis &AxisObj);

    /**
    @par Synopsis
    
    - Axis myAxis = myShmoo.GetAxis (Index);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ int Index }
         @cell{ I }
         @cell{ Greater to or equal to zero and less than the value returned from the GetNumberOfAxes method. }
      @endrow
    @endtable
    
    @par Description
    
    The GetAxis method will return the Axis at the specified index within the Shmoo.
    Return an invalid object if not set.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Axis object reference. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0002 - Invalid parameter.
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
for (int idx = 0; idx < shmoo1.GetNumberOfAxes(); ++idx) {
    Axis axis = shmoo1.GetAxis(idx);
}
    @endcode
    
    @par See Also
    - SetAxis() - Set an Axis in the Shmoo by index
    */
    Axis GetAxis (unsigned Index) const;

    /**
    @par Synopsis
    
    - int axisCount = myShmoo.GetNumberOfAxes ();
    
    @par Description
    
    The GetNumberOfAxes method will return the total number of Axis objects
    defined in the Shmoo. If the Shmoo is empty, the method will return zero.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ 1, 2, 3 or zero if empty. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
for (int idx = 0; idx < shmoo1.GetNumberOfAxes(); ++idx) {
    Axis axis = shmoo1.GetAxis(idx);
}
    @endcode
    
    @par See Also
    - GetAxis() - Get an Axis from the Shmoo by index
    */
    unsigned GetNumberOfAxes () const;

    /**
    @par Synopsis
    
    - myShmoo.SetExecType (Mode);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ #ShmooExecTypeS Mode }
         @cell{ I }
         @cell{ Valid #SHMOO_EXEC_TYPE enum. }
      @endrow
    @endtable
    
    @par Description
    
    The SetExecType method is used to modify the point executive type on the Shmoo
    and the #SHMOO_CALLBACK is the default. If the CallbackFunction is not
    defined for the #SHMOO_CALLBACK and there is an active TestGroup Block,
    it's used as the default callback. The #SHMOO_TESTGROUP is supported only when
    the the Shmoo is executed via the Execute method. TestGroup mode is not 
    supported from the GUI tool.

    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Mode }
         @cell{ #SHMOO_EXEC_TYPE enum - one of:
                - #SHMOO_TESTGROUP - Executes a TestGroup for each point.
                - #SHMOO_CALLBACK - Executes a CallbackFunction for each point. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0010 - Invalid object
    - ERR0002 - Invalid parameter.
    
    @par Examples
    
    @code
Shmoo shmoo1;
shmoo1.SetExecType(SHMOO_TESTGROUP);
    @endcode
    
    @par See Also
    - GetExecType() - get the Shmoo ExecType setting
    */
    void SetExecType (const ShmooExecTypeS &Mode);

    /**
    @par Synopsis
    
    - ShmooExecTypeS myShmooType = myShmoo.GetExecType();
    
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
         @cell{ #ShmooExecTypeS }
         @cell{ O }
         @cell{ Setting of the #SHMOO_EXEC_TYPE enum. }
      @endrow
    @endtable
    
    @par Description
    
    The GetExecType method returns the state of the ExecType setting in the Shmoo.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ #SHMOO_EXEC_TYPE enum - one of:
                - #SHMOO_TESTGROUP - executes a TestGroup or TestGroup Block for each point.
                - #SHMOO_CALLBACK - executes a CallbackFunction for each point. }
      @endrow
    @endtable
   
    @par Examples
    
    @code
Shmoo shmoo1;
if (shmoo1.GetExecType() == SHMOO_CALLBACK) {
}
    @endcode
    
    @par See Also
    - SetExecType() - set the Shmoo ExecType
    */
    ShmooExecTypeS GetExecType () const;

    /**
    @par Synopsis
    
    - myShmoo.SetTestGroup (TestGroup);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS TestGroup }
         @cell{ I }
         @cell{ Valid string variable. }
      @endrow
    @endtable
    
    @par Description
    
    The SetTestGroup method is used to update the TestGroup used if the Shmoo
    is in the #SHMOO_TESTGROUP mode.
    If the TestGroup variable is invalid the method will clear the field.
    If the TestGroup method is not set, the Shmoo will run in the current TestGroup
    context. TestGroup mode shmoos can only be run in a valid TestGroup context.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ TestGroup }
         @cell{ The TestGroup or Block name. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
shmoo1.SetTestGroup("TestGroup1");
shmoo1.SetTestGroup(UTL_VOID); // reset the TestGroup
    @endcode
    
    @par See Also
    - GetTestGroup() - Get the TestGroup name of the shmoo
    */
    void SetTestGroup (const StringS &GroupName);

    /**
    @par Synopsis
    
    - StringS myTestGroup = myShmoo.GetTestGroup ();
    
    @par Description
    
    The GetTestGroup method will return a string variable containing the TestGroup or
    TestGroup Block name. If there is no TestGroup the returned value will be an empty string.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ StringS containing the TestGroup name. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
StringS testGrp = shmoo1.GetTestGroup();
    @endcode
    
    @par See Also
    - SetTestGroup() - set the shmoo TestGroup
    */
    StringS GetTestGroup () const;

    /**
    @par Synopsis
    
    - myShmoo.SetShmooByPin (ByPin);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ bool ByPin }
         @cell{ I }
         @cell{ False for pin group shmoo\, true for per pin with pin group shmoo. }
      @endrow
    @endtable
    
    @par Description
    
    The SetShmooByPin method is used to set the ByPin mode of the Shmoo.
    The ByPin mode is valid if pins are specfied for the first Axis.
    It will execute once for each pin and again for the whole pin group if true.
    If the Shmoo uses a scan Algorithm, the ByPin is supported only for 1D.
    For a search Alrogithm, it is supported for 2D and 3D
    only if 2nd and 3rd Axes have no pins.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ ByPin }
         @cell{ The ByPin mode of the Shmoo. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
shmoo1.SetShmooByPin(true);
    @endcode
    
    @par See Also
    - GetShmooByPin() - Get the ByPin mode of the shmoo
    */
    void SetShmooByPin (bool ByPin);

    /**
    @par Synopsis
    
    - bool myShmooByPin = myShmoo.GetShmooByPin ();
    
    @par Description
    
    The GetShmooByPin method will return true if the ByPin mode is enabled and
    the first Axis has one variance and the variance has pins defined and
    other Axes has no pins. The default is false.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ True if valid ByPin mode, false otherwise. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
bool ByPin = shmoo1.GetShmooByPin();
    @endcode
    
    @par See Also
    - SetShmooByPin() - set the Shmoo ByPin mode
    */
    bool GetShmooByPin () const;

    /**
    @par Synopsis
    
    - myShmoo.SetAlgorithm (Algorithm);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS Algorithm }
         @cell{ I }
         @cell{ Valid string variable. }
      @endrow
    @endtable
    
    @par Description
    
    The SetAlgorithm method is used to update the algorithm of the Shmoo.
    Built-in algorithms are "SCAN", "LINEAR_SEARCH", "BINARY_SEARCH",
    "BINLIN_SEARCH", "LINLIN_SEARCH",
    "SERIAL_LINEAR_SEARCH", "SERIAL_BINARY_SEARCH",
    "SERIAL_BINLIN_SEARCH", and "SERIAL_LINLIN_SEARCH".
    If the Algorithm variable is invalid the method will clear the field.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Algorithm }
         @cell{ The algorithm name. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
shmoo1.SetAlgorithm("LINEAR_SEARCH");
shmoo1.SetAlgorithm(UTL_VOID); // reset the algorithm
    @endcode
    
    @par See Also
    - GetAlgorithm() - Get the algorithm of the shmoo
    */
    void SetAlgorithm (const StringS & Algorithm);

    /**
    @par Synopsis
    
    - StringS myAlgorithm = myShmoo.GetAlgorithm ();
    
    @par Description
    
    The GetAlgorithm method will return a string variable containing the Shmoo algorithm.
    If no algorithm is defined, the default "SCAN" will be returned.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ StringS containing the Shmoo algorithm. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
StringS algorithm = shmoo1.GetAlgorithm();
    @endcode
    
    @par See Also
    - SetAlgorithm() - set the Shmoo algorithm
    */
    StringS GetAlgorithm () const;

    /**
    @par Synopsis
    
    - StringS1D Algorithms = Shmoo::GetAvailableAlgorithms ();
    
    @par Description
    
    The GetAvailableAlgorithms static method will return all available Shmoo algorithm names.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ StringS1D containing all Shmoo algorithms. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
StringS1D algorithms = Shmoo::GetAvailableAlgorithms();
    @endcode
    
    @par See Also
    - SetAlgorithm() - set the Shmoo algorithm
    - GetAlgorithm() - get the Shmoo algorithm
    */
    static StringS1D GetAvailableAlgorithms ();

    /**
    @par Synopsis
    
    - myShmoo.SetFormatter (Formatter);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS Formatter }
         @cell{ I }
         @cell{ Valid string variable. }
      @endrow
    @endtable
    
    @par Description
    
    The SetFormatter method is used to update the formatter of the Shmoo.
    Built-in formatters are "ASCII_STDOUT" and "ASCII_FILE".
    If the Formatter variable is invalid the method will clear the field.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Formatter }
         @cell{ The formatter name. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
shmoo1.SetFormatter("ASCII_FILE");
shmoo1.SetFormatter(UTL_VOID); // reset the formatter
    @endcode
    
    @par See Also
    - GetFormatter() - Get the formatter of the shmoo
    */
    void SetFormatter (const StringS &Formatter);

    /**
    @par Synopsis
    
    - StringS myFormatter = myShmoo.GetFormatter ();
    
    @par Description
    
    The GetFormatter method will return a string variable containing the Shmoo formatter.
    If no formatter is defined, the default "ASCII_STDOUT" will be returned.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ StringS containing the Shmoo formatter. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
StringS formatter = shmoo1.GetFormatter();
    @endcode
    
    @par See Also
    - SetFormatter() - set the Shmoo formatter
    */
    StringS GetFormatter () const;

    /**
    @par Synopsis
    
    - StringS1D Formatters = Shmoo::GetAvailableFormatters ();
    
    @par Description
    
    The GetAvailableFormatters static method will return all available Shmoo formatter names.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ StringS1D containing all Shmoo formatters. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
StringS1D formatters = Shmoo::GetAvailableFormatters();
    @endcode
    
    @par See Also
    - SetFormatter() - set the Shmoo formatter
    - GetFormatter() - get the Shmoo formatter
    */
    static StringS1D GetAvailableFormatters ();

    /**
    @par Synopsis
    
    - bool myShmooOK = myShmoo.Execute ();
    
    @par Description
    
    The Execute method will execute the Shmoo. Frees the data gathered during
    a previous execution if not cleaned up properly.
    False will be returned if the execution has been aborted from the
    GUI or the system reset event has been detected.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ False if failed to execute, true otherwise. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
bool status = shmoo1.Execute();
    @endcode
    
    @par See Also
    - Execute(unsigned, unsigned, unsigned) - Re-execute a point.
    */
    bool Execute ();

    /**
    @par Synopsis
    
    - myShmoo.Execute (Xcoordinate, Ycoordinate, Zcoordinate);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ unsigned Xcoordinate }
         @cell{ I }
         @cell{ Valid X coordinate value. }
      @endrow
      @startrow
         @cell{ unsigned Ycoordinate }
         @cell{ I }
         @cell{ Valid Y coordinate value. }
      @endrow
      @startrow
         @cell{ unsigned Zcoordinate }
         @cell{ I }
         @cell{ Valid Z coordinate value. }
      @endrow
    @endtable
    
    @par Description
    
    The Execute method re-executes a point. The Shmoo must have been previously
    executed as a whole and the Cleanup method must have not been called.
    The Y and Z coordinates will be ignored if not applicable.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Xcoordinate }
         @cell{ The Xcoordinate is greater than or equal to zero and
                less than or equal to the max X coordinate value. }
      @endrow
      @startrow
         @cell{ Ycoordinate }
         @cell{ The Ycoordinate is greater than or equal to zero and
                less than or equal to the max Y coordinate value. }
      @endrow
      @startrow
         @cell{ Zcoordinate }
         @cell{ The Zcoordinate is greater than or equal to zero and
                less than or equal to the max Z coordinate value. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
shmoo1.Execute(5);
shmoo1.Execute(2, 1);
shmoo1.Execute(4, 3, 1);
    @endcode
    
    @par See Also
    - Execute() - Execute whole shmoo
    */
    void Execute (unsigned Xcoordinate,
                  unsigned Ycoordinate = 0,
                  unsigned Zcoordinate = 0);

    /**
    @par Synopsis
    
    - myShmoo.Restore ();
    
    @par Description
    
    The Restore method will restore the Axis variance expressions to
    their original values in case a point has been re-executed.
    
    @par Errors
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
shmoo1.Restore();
    @endcode
    
    @par See Also
    - Execute(unsigned, unsigned, unsigned) - Re-execute a point.
    */
    void Restore ();

    /**
    @par Synopsis
    
    - ShmooData myShmooData = myShmoo.GetData ();
    
    @par Description
    
    The GetData method will return the reference to the ShmooData.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ An object reference to the ShmooData. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
const ShmooData &data = shmoo1.GetData();
    @endcode
    
    @par See Also
    - GetTransitionValue() - get a transition value
    */
    const ShmooData & GetData () const;

    /**
    @par Synopsis
    
    - FloatM myXtionValue = myShmoo.GetTransitionValue (Transition, VarIndex, Ycoordinate, Zcoordinate);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ unsigned Transition }
         @cell{ I }
         @cell{ Greater than or equal to zero and less than the value returned from the GetNumberOfTransitions method. }
      @endrow
      @startrow
         @cell{ unsigned VarIndex }
         @cell{ I }
         @cell{ Greater than or equal to zero and less than the number of variances of the X axis. }
      @endrow
      @startrow
         @cell{ unsigned Ycoordinate }
         @cell{ I }
         @cell{ Greater than or equal to zero and less than or equal to the max Y coordinate. }
      @endrow
      @startrow
         @cell{ unsigned Zcoordinate }
         @cell{ I }
         @cell{ Greater than or equal to zero and less than or equal to the max Z coordinate. }
      @endrow
    @endtable
    
    @par Description
    
    The GetTransitionValue method will return a transition value of the X axis
    for search algorithms and a given transition (0, 1, etc.), Y and Z coordinates.
    The Y and Z coordinates will be ignored if not applicable.
    In case the ByPin mode is on, the returned data is for the whole pin group.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ FloatM containing the X transition value. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0002 - Invalid parameter.
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
FloatM xvalue0 = shmoo1.GetTransitionValue();
FloatM xvalue1 = shmoo1.GetTransitionValue(1, 1);
    @endcode
    
    @par See Also
    - GetTransitionCoordinate() - Get X Axis transition coordinate
    */
    FloatM GetTransitionValue (unsigned Transition = 0,
                               unsigned VarIndex = 0,
                               unsigned Ycoordinate = 0,
                               unsigned Zcoordinate = 0) const;

    /**
    @par Synopsis
    
    - UnsignedM myXtionCoord = myShmoo.GetTransitionCoordinate (Transition, Ycoordinate, Zcoordinate);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ unsigned Transition }
         @cell{ I }
         @cell{ Greater than or equal to zero and less than the value returned from the GetNumberOfTransitions method. }
      @endrow
      @startrow
         @cell{ unsigned Ycoordinate }
         @cell{ I }
         @cell{ Greater than or equal to zero and less than or equal to the max Y coordinate. }
      @endrow
      @startrow
         @cell{ unsigned Zcoordinate }
         @cell{ I }
         @cell{ Greater than or equal to zero and less than or equal to the max Z coordinate. }
      @endrow
    @endtable
    
    @par Description
    
    The GetTransitionCoordinate method will return a transition coordinate of
    the X axis for search algorithms and a given transition (0, 1, etc.),
    Y and Z coordinates. The Y and Z coordinates will be ignored if not applicable.
    In case the ByPin mode is on, the returned data is for the whole pin group.
    Per-pin data is available through the ShmooData object.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ UnsignedM containing the X transition coordinate. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0002 - Invalid parameter.
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
UnsignedM xcoord0 = shmoo1.GetTransitionCoordinate();
UnsignedM xcoord1 = shmoo1.GetTransitionCoordinate(1, 1, 1);
    @endcode
    
    @par See Also
    - GetTransitionValue() - Get X Axis transition value
    */
    UnsignedM GetTransitionCoordinate (unsigned Transition = 0,
                                       unsigned Ycoordinate = 0,
                                       unsigned Zcoordinate = 0) const;

    /**
    @par Synopsis
    
    - UnsignedM myXtionCount = myShmoo.GetNumberOfTransitions (Ycoordinate, Zcoordinate);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ unsigned Ycoordinate }
         @cell{ I }
         @cell{ Greater than or equal to zero and less than the max Y coordinate. }
      @endrow
      @startrow
         @cell{ unsigned Zcoordinate }
         @cell{ I }
         @cell{ Greater than or equal to zero and less than the max Z coordinate. }
      @endrow
    @endtable
    
    @par Description
    
    The GetNumberOfTransitions method will return the number of transitions
    found for the X axis. This is valid for search algorithms only.
    The Y and Z coordinates will be ignored if not applicable.
    In case the ByPin mode is on, the returned data is for the whole pin group.
    Per-pin data is available through the ShmooData object.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ UnsignedM containing the number of transitions of X axis. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0002 - Invalid parameter.
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
UnsignedM num = shmoo1.GetNumberOfTransitions();
    @endcode
    
    @par See Also
    - GetTransitionValue() - Get X Axis transition value
    - GetTransitionCoordinate() - Get X Axis transition coordinate
    */
    UnsignedM GetNumberOfTransitions (unsigned Ycoordinate = 0,
                                      unsigned Zcoordinate = 0) const;

    /**
    @par Synopsis
    
    - myShmoo.Cleanup ();
    
    @par Description
    
    The Cleanup method will free the ShmooData gathered during the last execution.
    
    @par Errors
    - ERR0010 - Invalid object
    
    @par Examples
    
    @code
shmoo1.Cleanup();
    @endcode
    
    @par See Also
    - Restore() - restore after running one point
    */
    void Cleanup ();

    /**
    @par Synopsis 
    
    - Shmoo myShmoo = Shmoo::Create (Name);
    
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
    
    The Create method is used to create a Shmoo in the role of support object
    based on a specified name. Any Unison object created as a result of
    this function will not be saved in the program ASCII source.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ Name of Shmoo to create in the form of a StringS structured variable. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Variable of type Shmoo which will be either
                invalid or a valid reference to the requested Shmoo.
                If any error occurs in the creation due to the input
                parameters\, an invalid object reference will be returned. }
      @endrow
    @endtable
    
    @par Errors
    - ERR0012 - Name already in use.
    
    @par Examples
    
    @code
Shmoo myShmoo = Shmoo.Create("MyShmoo");
    @endcode
    
    @par See Also
    -  Find() method - Look up of an existing Shmoo by name.
    -  DeleteObject() function - Delete a support object.
    */
    static Shmoo Create(const StringS &);
    /** See @ref Create() */
    static Shmoo Create(const char *);

    /**
    @par Synopsis
    
    - Shmoo myShmoo = Shmoo::Find (Name);
    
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
    
    The Find static method is used to look up an Unison Shmoo based on a specified name.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ Name of Unison Shmoo to look up in the form of a StringS structured variable. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Variable of type Shmoo which will be either
                invalid or a valid reference to the requested Shmoo.
                If the Name parameter matches an enVision object
                of a different type than Shmoo\, an invalid object reference will be returned. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
Shmoo shmoo1 = Shmoo::Find("Shmoo1");
    @endcode
    
    @par See Also
    
    -  FindObject() function - Look up of an existing object by name.
    */
    static Shmoo Find(const StringS &);
    /** See @ref Find() */
    static Shmoo Find(const char *);
};


/** @brief ShmooData object for storing Shmoo result data 
@details
The ShmooData object is the container for the characterization data
collected when executing the Shmoo for which it is @ref ShmooAlgorithm::Setup() "Setup()". By default
the TMResultM data is always collected. Users can add other data to be 
collected, by adding a named result to store it in.
*/
class ShmooData
{
public:

    /** @brief ShmooData result value types */
    enum VALUE_TYPE
    {
        VALUE_TMResultM,
        VALUE_TMResultM1D,
        VALUE_IntM,
        VALUE_IntM1D,
        VALUE_UnsignedM,
        VALUE_UnsignedM1D,
        VALUE_FloatM,
        VALUE_FloatM1D,
        VALUE_INVALID
    };

    /**
    Constructor
    @par Synopsis
    - ShmooData myShmooData;
    
    @par Description

    The constructor allows creation of an empty ShmooData object.
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    No errors apply.
    @par Examples
    @code
    ShmooData data;
    @endcode
    @par See also
    - ShmooData(const ShmooData & Other) - copy constructor
    */
    ShmooData ();
    /**
    Copy constructor
    @par Synopsis
    
    - ShmooData myShmooData(OtherShmooData);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS OtherShmooData }
         @cell{ I }
         @cell{ Another ShmooData object }
      @endrow
    @endtable
    @par Description

    Copy constructor. It will copy an object including any execution
    per-point data there might be. This will allow an existing ShmooData
    to be saved and the original ShmooData object to be used for another
    execution.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ OtherShmooData }
         @cell{ ShmooData object to copy from. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    No errors apply.
    @par Examples
    @code
    ShmooData dataCopy(shmoo.GetData());
    @endcode
    @par See also
    - ShmooData() - constructor
    */
    ShmooData (const ShmooData & Other);
    /// Destructor.
    ~ShmooData ();

    /** See @ref ShmooData() */
    ShmooData & operator = (const ShmooData & Other);

    /** @cond OMIT */
    /**
    @par Synopsis
    
    - unsigned myResultID = myShmooData.AddResult (Name, Type);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ const char* Name }
         @cell{ I }
         @cell{ Result name. }
      @endrow
      @startrow
         @cell{ VALUE_TYPE Type }
         @cell{ I }
         @cell{ Result type. }
      @endrow
    @endtable
    @par Description

    Add a test result type. It will return the result index (ID).
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ String containing the name of the result. }
      @endrow
      @startrow
         @cell{ Type }
         @cell{ VALUE_TYPE defining the type of the result. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Returns the result index. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - ERR0002 - Invalid parameter.
    @par Examples
    @code
    unsigned DataIndex = shmooData.AddResult("MyResult",ShmooData::VALUE_IntM1D);
    @endcode
    @par See also
    - GetResultIndex() method - get index of result by name.
    - GetResultName() method - get name of a result by index.
    - GetResultType() method - get type of result by index.
    - GetResultCount() method - get number of results.
    */
    unsigned AddResult (const char * Name, VALUE_TYPE Type);
    /** @endcond */

    /**
    @par Synopsis
    
    - unsigned myResultCount = myShmooData.GetResultCount ();
    
    @par Description

    Get the number of result types.
            
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Returns the number of results }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    No errors apply.
    @par Examples
    @code
    for(unsigned it = 0; it < shmooData.GetResultCount(); ++it) { ... }
    @endcode
    @par See also
    @cond OMIT
    - AddResult() method - add a new result.
    @endcond
    - GetResultIndex() method - get index of result by name.
    - GetResultName() method - get name of a result by index.
    - GetResultType() method - get type of result by index.
    */
    unsigned GetResultCount () const;

    /**
    @par Synopsis
    
    - char * myResultName = myShmooData.GetResultName (ResultIndex);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ unsigned ResultIndex }
         @cell{ I }
         @cell{ Result index. }
      @endrow
    @endtable
    @par Description

    Get the name of a result. The valid index is from 0 up.
    The result at index 0 is called "Test Result" and is created
    upon the Setup().
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ ResultIndex }
         @cell{ Index of result. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Returns the result name. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - ERR0002 - Invalid parameter.
    @par Examples
    @code
    const char * name = shmooData.GetResultName(0);
    @endcode
    @par See also
    @cond OMIT
    - AddResult() method - add a new result.
    @endcond
    - GetResultIndex() method - get index of result by name.
    - GetResultType() method - get type of result by index.
    - GetResultCount() method - get number of results.
    */
    const char* GetResultName (unsigned ResultIndex) const;

    /**
    @par Synopsis
    
    - VALUE_TYPE myResultType = myShmooData.GetResultType (ResultIndex);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ unsigned ResultIndex }
         @cell{ I }
         @cell{ Result index. }
      @endrow
    @endtable
    @par Description

    Get the type of a result. The valid index is from 0 up.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ ResultIndex }
         @cell{ Index of result. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Returns the result type. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - ERR0002 - Invalid parameter.
    @par Examples
    @code
    ShmooData::VALUE_TYPE type = shmooData.GetResultType(0);
    @endcode
    @par See also
    @cond OMIT
    - AddResult() method - add a new result.
    @endcond
    - GetResultIndex() method - get index of result by name.
    - GetResultName() method - get name of result by index.
    - GetResultCount() method - get number of results.
    */
    VALUE_TYPE GetResultType (unsigned ResultIndex) const;

    /**
    @par Synopsis
    
    - unsigned myResultIndex = myShmooData.GetResultIndex (Name);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ const char* Name }
         @cell{ I }
         @cell{ Result name. }
      @endrow
    @endtable
    @par Description

    Get the index of a result by name.
    std::numeric_limits<unsigned>::max() will be returned if this result name doesn't exist.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ Name of result. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Returns the result index. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    No errors apply.
    @par Examples
    @code
    unsigned index = shmooData.GetResultIndex("MyResult");
    @endcode
    @par See also
    @cond OMIT
    - AddResult() method - add a new result.
    @endcond
    - GetResultName() method - get name of result by index.
    - GetResultType() method - get type of result by index.
    - GetResultCount() method - get number of results.
    */
    unsigned GetResultIndex (const char * Name) const;

    /** @cond OMIT */
    /**
    @par Synopsis
    
    - myShmooData.SetResultUnits (ResultIndex, Units);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ unsigned ResultIndex }
         @cell{ I }
         @cell{ Result index. }
      @endrow
      @startrow
         @cell{ const char* Units }
         @cell{ I }
         @cell{ Units string. }
      @endrow
    @endtable
    @par Description

    Set the units for a floating-point structured variable result.
    Will report an error if an attempt is made to
    set the units for other types of results.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ ResultIndex }
         @cell{ Index of result. }
      @endrow
      @startrow
         @cell{ Units }
         @cell{ Units string. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - ERR0002 - Invalid parameter.
    @par Examples
    @code
    shmooData.SetResultUnits(0,"V");
    @endcode
    @par See also
    - GetResultUnits() method - get result units.
    */
    void SetResultUnits (unsigned ResultIndex, const char* Units);
    /** @endcond */

    /**
    @par Synopsis
    
    - char* myUnits = myShmooData.GetResultUnits (ResultIndex);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ unsigned ResultIndex }
         @cell{ I }
         @cell{ Result Index. }
      @endrow
    @endtable
    @par Description

    Get the units for a floating-point result.
    Will return an empty string for non-floating point types.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ ResultIndex }
         @cell{ Index of result. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Returns the result units. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - ERR0002 - Invalid parameter.
    @par Examples
    @code
    const char* units = shmooData.GetResultUnits(1);
    @endcode
    @par See also
    @cond OMIT
    - AddResult() method - add a new result.
    @endcond
    - GetResultName() method - get name of result by index.
    - GetResultType() method - get type of result by index.
    - GetResultCount() method - get number of results.
    */
    const char* GetResultUnits (unsigned ResultIndex) const;

    /** @cond OMIT */
    /**
    @par Synopsis
    
    - myShmooData.Setup (Shmoo);

    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Shmoo Shmoo }
         @cell{ I }
         @cell{ Shmoo object. }
      @endrow
    @endtable
    @par Description

    Set up the Shmoodata object for a given Shmoo. This method will size
    the data for the number of Axes in the given Shmoo object and also
    account for per-pin data. The number of results will not be known
    before the first point is executed.@newline
    If the algorithm is of a search type, it will also allocate space
    to store the transition coordinates. There can be multiple
    transitions for each set of Y, Z, and per-pin variation up to
    the value returned by ShmooAlgorithm::GetMaxSearchTransition().@newline
    Any data from a previous execution will be deleted (a Cleanup()
    call), the result names/types included.
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Shmoo }
         @cell{ Shmoo object to setup from }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    No errors apply.
    @par Examples
    @code
    shmooData.setup(shmoo);
    @endcode
    @par See also
    - Cleanup() method - clears existing data
    */
    void Setup (const Shmoo & shmoo);

    /** @cond OMIT */
    /**
    @par Synopsis
    
    - myShmooData.Cleanup ();

    @par Description

    Clean up. The per-point, transition, error message, pin, and 
    result type/units data will be deleted.
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    No errors apply.
    @par Examples
    @code
    shmooData.Cleanup();
    @endcode
    @par See also
    - Setup() method - sets the ShmooData to match the settings of the given Shmoo.
    */
    void Cleanup ();
    /** @endcond */

    /**
    @par Synopsis
    
    - UTL::Sites mySites = myShmooData.GetSitesList ();
    
    @par Description

    Gets the sites the ShmooData was setup with.
            
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Returns site list }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    No errors apply.
    @par Examples
    @code
    UTL::Sites sites = shmooData.GetSitesList();
    @endcode
    @par See also
    - ShmooAlgorithm::Setup() method - stores the sites on call
    - GetPins() - gets the pin list.
    */
    UTL::Sites GetSitesList () const;

    /** @endcond */
    
    /** @cond OMIT */
    /**
    @par Synopsis
    
    - myShmooData.SetPinIndex (PinIndex);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ int PinIndex }
         @cell{ I }
         @cell{ Pin index. }
      @endrow
    @endtable
    @par Description

    Set the pin index. -1 is for the all-pins group, 0 for the
    first pin and so on. Values other than -1 will issue an error if
    the Shmoo has more than one Axis, the Axis has no pins, or the
    per-pin mode in the Margin context is not enabled.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ PinIndex }
         @cell{ Pin index. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - ERR0002 - Invalid parameter.
    @par Examples
    @code
    shmooData.SetPinIndex(-1);
    @endcode
    @par See also
    - GetPinIndex() method - get pin index.
    - GetMaxPinIndex() method - get maximum pin index.
    */
    void SetPinIndex (int PinIndex);
    /** @endcond */

    /**
    @par Synopsis
    
    - int mypinIndex = myShmooData.GetPinIndex ();
    
    @par Description

    Get the current pin index. Return -1 by default.
            
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Returns the current pin index }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    No errors apply.
    @par Examples
    @code
    int index = shmooData.GetPinIndex();
    @endcode
    @par See also
    @cond OMIT
    - SetPinIndex() method - sets the pin index.
    @endcond
    - GetMaxPinIndex() method - get maximum pin index.
    */
    int GetPinIndex () const;

    /**
    @par Synopsis
    
    - int myMaxPin = myShmooData.GetMaxPinIndex ();
    
    @par Description

    Get the max value for the pin index.
    Return -1 if pin mode is not enabled.
            
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Returns the max pin index }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    No errors apply.
    @par Examples
    @code
    int index = shmooData.GetMaxPinIndex();
    @endcode
    @par See also
    @cond OMIT
    - SetPinIndex() method - sets the pin index.
    @endcond
    - GetPinIndex() - get current pin index.
    */
    int GetMaxPinIndex () const;

    /**
    @par Synopsis
    
    - unsigned myAxisCount = myShmooData.GetNumberOfAxes ();
    
    @par Description

    Get the number of axes (1, 2, or 3).
            
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Returns number of axes }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    No errors apply.
    @par Examples
    @code
    unsigned count = shmooData.GetNumberOfAxes();
    @endcode
    @par See also
    @cond OMIT
    - SetAxisCoordinate() method - sets axis coordinate.
    @endcond
    - GetMaxAxisCoordinate() method - gets max axis coordinate.
    */
    unsigned GetNumberOfAxes() const;

    /** @cond OMIT */
    /**
    @par Synopsis
    
    - myShmooData.SetAxisCoordinate (AxisIndex, Coordinate);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ unsigned AxisIndex }
         @cell{ I }
         @cell{ Axis index. }
      @endrow
      @startrow
         @cell{ UnsignedM Coordinate }
         @cell{ I }
         @cell{ Axis coordinate. }
      @endrow
    @endtable
    @par Description

    Set the coordinate for the given Axis (0 - X, 1 - Y, 2 - Z).
    Will issue an error if the setup does not have the Axis or
    the value is out of range.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ AxisIndex }
         @cell{ Axis index. }
      @endrow
      @startrow
         @cell{ Coordinate }
         @cell{ Set the Axis as X, Y, or Z coordinate. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - ERR0002 - Invalid parameter.
    @par Examples
    @code
    shmooData.SetAxisCoordinate(0, 0);
    @endcode
    @par See also
    - GetAxisCoordinate() method - get axis coordinates.
    - GetMaxAxisCoordinate() method - get max axis coordinates.
    */
    void SetAxisCoordinate (unsigned AxisIndex, const UnsignedM & Coordinate);
    /** @endcond */

    /**
    @par Synopsis
    
    - UnsignedM myAxisCoord = myShmooData.GetAxisCoordinate (AxisIndex);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ unsigned AxisIndex }
         @cell{ I }
         @cell{ Axis index. }
      @endrow
    @endtable
    @par Description

    Get the current coordinate for the given Axis (0 - X, 1 - Y, 2 -
    Z). Return 0 by default, and for a non-existent Axis.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ AxisIndex }
         @cell{ Axis index. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Axis coordinates. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    No errors apply.
    @par Examples
    @code
    UnsignedM coords = shmooData.GetAxisCoordinate(0);
    @endcode
    @par See also
    @cond OMIT
    - SetAxisCoordinate() method - set axis coordinates.
    @endcond
    - GetMaxAxisCoordinate() method - get max axis coordinates.
    */
    UnsignedM GetAxisCoordinate (unsigned AxisIndex) const;

    /**
    @par Synopsis
    
    - unsigned myMaxAxisCoord = myShmooData.GetMaxAxisCoordinate (AxisIndex);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ unsigned AxisIndex }
         @cell{ I }
         @cell{ Axis index. }
      @endrow
    @endtable
    @par Description

    Get the max value for the coordinates of a given Axis (0..2).
    Return 0 for an invalid Axis.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ AxisIndex }
         @cell{ Axis index. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Maxmimum axis coordinate. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    No errors apply.
    @par Examples
    @code
    unsigned coord = shmooData.GetMaxAxisCoordinate(0);
    @endcode
    @par See also
    @cond OMIT
    - SetAxisCoordinate() method - set axis coordinates.
    @endcond
    - GetAxisCoordinate() method - get axis coordinates.
    */
    unsigned GetMaxAxisCoordinate (unsigned AxisIndex) const;

    /** @cond OMIT */
    /**
    @par Synopsis
    
    - myShmooData.SetValue (ResultIndex, Value);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ unsigned ResultIndex }
         @cell{ I }
         @cell{ Result index. }
      @endrow
      @startrow
         @cell{ BasicVar Value }
         @cell{ I }
         @cell{ Result value. }
      @endrow
    @endtable
    @par Description

    Set the value of a test result for the current coordinates. The
    valid result index is from 0 up. The result at index 0 is of type
    TMResultM and is created upon Setup(). An error is reported if the
    value type doesn't match the result type. The result units are set
    from the structured variable if it is of a floating-point type and
    they have not been set already.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ ResultIndex }
         @cell{ Result index. }
      @endrow
      @startrow
         @cell{ Value }
         @cell{ Value to set for result. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - ERR0002 - Invalid parameter.
    @par Examples
    @code
    shmooData.SetValue(0, IntM(5));
    @endcode
    @par See also
    - GetValue() method - get value for result.
    - IsValueValid() method - check if a result has a value.
    */
    void SetValue (unsigned ResultIndex, const BasicVar & Value);

    /**
    @par Synopsis
    
    - myShmooData.SetPins (ResultIndex, Pins);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ unsigned ResultIndex }
         @cell{ I }
         @cell{ Result index. }
      @endrow
      @startrow
         @cell{ PinML Pins }
         @cell{ I }
         @cell{ Result value. }
      @endrow
    @endtable
    @par Description

    Set the pins for a given result type if available.
    If an attempt is made to set the pins multiple times, only
    the first time will matter.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ ResultIndex }
         @cell{ Result index. }
      @endrow
      @startrow
         @cell{ Pins }
         @cell{ Pins to set for result. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - ERR0002 - Invalid parameter.
    @par Examples
    @code
    shmooData.SetPins(0, myPinML);
    @endcode
    @par See also
    - GetPins() method - get pins for result.
    */
    void SetPins (unsigned ResultIndex, const PinML& Pins);
    /** @endcond */

    /**
    @par Synopsis
    
    - bool isValid = myShmooData.IsValueValid (ResultIndex, X, Y, Z, PinIndex);
    - bool isValid = myShmooData.IsValueValid (ResultIndex, Site, X, Y, Z, PinIndex);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ unsigned ResultIndex }
         @cell{ I }
         @cell{ Result index. }
      @endrow
      @startrow
         @cell{ SITE Site }
         @cell{ I }
         @cell{ Site to test. }
      @endrow
      @startrow
         @cell{ unsigned X }
         @cell{ I }
         @cell{ X axis coordinate. }
      @endrow
      @startrow
         @cell{ unsigned Y }
         @cell{ I }
         @cell{ Optional Y axis coordinate. }
      @endrow
      @startrow
         @cell{ unsigned Z }
         @cell{ I }
         @cell{ Optional Z axis coordinate. }
      @endrow
      @startrow
         @cell{ int PinIndex }
         @cell{ I }
         @cell{ Optional pin index. }
      @endrow
    @endtable
    @par Description

    Determine if a value has been posted for the given site,
    coordinate, and indices. The site-less method will report true
    if there is a valid value for at least one site. That's useful
    for scan algorithms where all sites go together.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ ResultIndex }
         @cell{ Result index. }
      @endrow
      @startrow
         @cell{ Site }
         @cell{ Site to test. }
      @endrow
      @startrow
         @cell{ X }
         @cell{ X coordinate. }
      @endrow
      @startrow
         @cell{ Y }
         @cell{ Optional Y coordinate. }
      @endrow
      @startrow
         @cell{ Z }
         @cell{ Optional Z coordinate. }
      @endrow
      @startrow
         @cell{ PinIndex }
         @cell{ Optional pin index. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ True if the value was valid. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - ERR0002 - Invalid parameter.
    @par Examples
    @code
    if (shmooData.IsValueValid(0, 0)) { ... }
    if (shmooData.IsValueValid(0, SITE_1, 0)) { ... }
    @endcode
    @par See also
    - GetValue() method - get value for result.
    @cond OMIT
    - SetValue() method - set value for result.
    @endcond
    */
    bool IsValueValid (unsigned ResultIndex,
                       unsigned X,
                       unsigned Y = 0,
                       unsigned Z = 0,
                       int PinIndex = -1) const;
    /** See @ref IsValueValid() */
    bool IsValueValid (unsigned ResultIndex, SITE Site,
                       unsigned X,
                       unsigned Y = 0,
                       unsigned Z = 0,
                       int PinIndex = -1) const;

    /**
    @par Synopsis
    
    - BasicVar myValue = myShmooData.GetValue (ResultIndex, X, Y, Z, PinIndex);

    - TM_RESULT myValue = myShmooData.GetTestResultValue (ResultIndex, Site, X, Y, Z, PinIndex);
    - int myValue = myShmooData.GetIntValue (ResultIndex, Site, X, Y, Z, PinIndex);
    - unsigned myValue = myShmooData.GetUnsignedValue (ResultIndex, Site, X, Y, Z, PinIndex);
    - double myValue = myShmooData.GetFloatValue (ResultIndex, Site, X, Y, Z, PinIndex);

    - myShmooData.GetIntArrayValue (Start, Stop, ResultIndex, Site, X, Y, Z, PinIndex);
    - myShmooData.GetUnsignedArrayValue (Start, Stop, ResultIndex, Site, X, Y, Z, PinIndex);
    - myShmooData.GetFloatArrayValue (Start, Stop, ResultIndex, Site, X, Y, Z, PinIndex);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ const type* Start }
         @cell{ O }
         @cell{ Pointer to start of 1D array data. type will be int, unsigned, or double. }
      @endrow
      @startrow
         @cell{ const type* Stop }
         @cell{ O }
         @cell{ Pointer to one past the end of 1D array data. type will be int, unsigned, or double. }
      @endrow
      @startrow
         @cell{ unsigned ResultIndex }
         @cell{ I }
         @cell{ Result index. }
      @endrow
      @startrow
         @cell{ SITE Site }
         @cell{ I }
         @cell{ Site index. }
      @endrow
      @startrow
         @cell{ unsigned X }
         @cell{ I }
         @cell{ X axis coordinate. }
      @endrow
      @startrow
         @cell{ unsigned Y }
         @cell{ I }
         @cell{ Optional Y axis coordinate. }
      @endrow
      @startrow
         @cell{ unsigned Z }
         @cell{ I }
         @cell{ Optional Z axis coordinate. }
      @endrow
      @startrow
         @cell{ int PinIndex }
         @cell{ I }
         @cell{ Optional pin index. }
      @endrow
    @endtable
    @par Description

    Get the value of a result for the given coordinates.
    Fundamental type methods are provided for performance
    in algorithms and formatters. A structured variable-based method is 
    provided for convenience.@newline
    An error will be reported if the site, coordinates or indices are
    not valid.@newline
    For the fundamental type methods, an error will be reported if
    the method signature does not match the result type.@newline
    Enumerations will be returned as ints.@newline
    The fundamental type methods will report an error if an attempt is
    made to get a Void value, i.e. a value that has never been posted
    for the given location. The structured variable-based method will 
    return #UTL_VOID in that case, which may be per site. The 
    IsValueValid() methods can be used to determine that up-front.
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Start }
         @cell{ Start pointer to beginning of data for 1D array. }
      @endrow
      @startrow
         @cell{ Stop }
         @cell{ Stop pointer to one past the end of data for 1D array. }
      @endrow
      @startrow
         @cell{ ResultIndex }
         @cell{ Result index. }
      @endrow
      @startrow
         @cell{ Site }
         @cell{ Site index. }
      @endrow
      @startrow
         @cell{ X }
         @cell{ X coordinate. }
      @endrow
      @startrow
         @cell{ Y }
         @cell{ Optional Y coordinate. }
      @endrow
      @startrow
         @cell{ Z }
         @cell{ Optional Z coordinate. }
      @endrow
      @startrow
         @cell{ PinIndex }
         @cell{ Optional pin index. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ True if the value was valid. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - ERR0002 - Invalid parameter.
    @par Examples
    @code
    
    BasicVar data = GetValue(result, x, y, z, pin);
    int idata = GetIntValue(result, SITE_1, x, y, z, pin);
    const unsigned* start = NULL, * stop = NULL;
    
    GetUnsignedArrayValue(start, stop, result, SITE_1, x, y, z, pin);
    if (start)
    {
        for(; start != stop; ++start) { ... }
    }

    @endcode
    @par See also
    - IsValueValid() method - get value validity.
    @cond OMIT
    - SetValue() method - set value for result.
    @endcond
    */
    BasicVar GetValue (unsigned ResultIndex,
                       unsigned X = 0,
                       unsigned Y = 0,
                       unsigned Z = 0,
                       int PinIndex = -1) const;

    /** See @ref GetValue() */
    TM_RESULT GetTestResultValue (unsigned ResultIndex, SITE Site,
                                  unsigned X,
                                  unsigned Y = 0,
                                  unsigned Z = 0,
                                  int PinIndex = -1) const;

    /** See @ref GetValue() */
    void GetTestResultArrayValue (const TM_RESULT*& Start, const TM_RESULT*& Stop,
                                  unsigned ResultIndex, SITE Site,
                                  unsigned X,
                                  unsigned Y = 0,
                                  unsigned Z = 0,
                                  int PinIndex = -1) const;

    /** See @ref GetValue() */
    int GetIntValue (unsigned ResultIndex, SITE Site,
                     unsigned X,
                     unsigned Y = 0,
                     unsigned Z = 0,
                     int PinIndex = -1) const;

    /** See @ref GetValue() */
    void GetIntArrayValue (const int*& Start, const int*& Stop,
                           unsigned ResultIndex, SITE Site,
                           unsigned X,
                           unsigned Y = 0,
                           unsigned Z = 0,
                           int PinIndex = -1) const;

    /** See @ref GetValue() */
    unsigned GetUnsignedValue (unsigned ResultIndex, SITE Site,
                               unsigned X,
                               unsigned Y = 0,
                               unsigned Z = 0,
                               int PinIndex = -1) const;

    /** See @ref GetValue() */
    void GetUnsignedArrayValue (const unsigned*& Start,
                                const unsigned*& Stop,
                                unsigned ResultIndex,
                                SITE Site,
                                unsigned X,
                                unsigned Y = 0,
                                unsigned Z = 0,
                                int PinIndex = -1) const;

    /** See @ref GetValue() */
    double GetFloatValue (unsigned ResultIndex, SITE Site,
                          unsigned X,
                          unsigned Y = 0,
                          unsigned Z = 0,
                          int PinIndex = -1) const;

    /** See @ref GetValue() */
    void GetFloatArrayValue (const double*& Start, const double*& Stop,
                             unsigned ResultIndex,
                             SITE Site,
                             unsigned X,
                             unsigned Y = 0,
                             unsigned Z = 0,
                             int PinIndex = -1) const;

    /**
    @par Synopsis
    
    - PinML myPins = myShmooData.GetPins (ResultIndex);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ unsigned ResultIndex }
         @cell{ I }
         @cell{ Result index. }
      @endrow
    @endtable
    @par Description

    Get the pins associated with a result type.
    The pins are common for all sites and coordinates.
    #UTL_VOID will be returned if pins have not been set.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ ResultIndex }
         @cell{ Result index. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Pins for result. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - ERR0002 - Invalid parameter.
    @par Examples
    @code
    PinML pins = shmooData.GetPins(0);
    @endcode
    @par See also
    @cond OMIT
    - SetPins() method - set pins for result.
    @endcond
    - GetSitesList() - get the list of sites.
    - GetValue() - get the value for given coordinates.
    */
    PinML GetPins (unsigned ResultIndex) const;

    /** @cond OMIT */
    /**
    @par Synopsis
    
    - myShmooData.AddTransition (Site, X, Y, Z, PinIndex);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ SITE Site }
         @cell{ I }
         @cell{ Site index. }
      @endrow
      @startrow
         @cell{ unsigned X }
         @cell{ I }
         @cell{ X axis coordinate. }
      @endrow
      @startrow
         @cell{ unsigned Y }
         @cell{ I }
         @cell{ Optional Y axis coordinate. }
      @endrow
      @startrow
         @cell{ unsigned Z }
         @cell{ I }
         @cell{ Optional Z axis coordinate. }
      @endrow
      @startrow
         @cell{ int PinIndex }
         @cell{ I }
         @cell{ Optional pin index. }
      @endrow
    @endtable
    @par Description

    Add a transition point. Called by a search algorithm to
    report a transition. The type of the transition can be determined
    from the result of this point and the one at the previous X
    coordinate.@newline
    The Y and Z coordinates will be ignored if not applicable.
    Transitions are reported per site as there may be a different
    number of transitions for each site and the algorithm may
    encounter them at different points during the execution.
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Site }
         @cell{ Site index. }
      @endrow
      @startrow
         @cell{ X }
         @cell{ X coordinate. }
      @endrow
      @startrow
         @cell{ Y }
         @cell{ Optional Y coordinate. }
      @endrow
      @startrow
         @cell{ Z }
         @cell{ Optional Z coordinate. }
      @endrow
      @startrow
         @cell{ PinIndex }
         @cell{ Optional pin index. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - ERR0002 - Invalid parameter.
    @par Examples
    @code
    shmooData.AddTransition(SITE_1, 0, 1, 1);
    @endcode
    @par See also
    - GetTransitionCoordinate() method - get coordinate for transition.
    - GetNumberOfTransitions() method - get count for transitions.
    */
    void AddTransition (SITE Site, unsigned X,
                        unsigned Y = 0,
                        unsigned Z = 0,
                        int PinIndex = -1) const;
    /** @endcond */

    /**
    @par Synopsis
    
    - unsigned myXtionCoord = myShmooData.GetTransitionCoordinate (Transition, Site, Y, Z, PinIndex);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ unsigned Transition }
         @cell{ I }
         @cell{ Transition index. }
      @endrow
      @startrow
         @cell{ SITE Site }
         @cell{ I }
         @cell{ Site index. }
      @endrow
      @startrow
         @cell{ unsigned Y }
         @cell{ I }
         @cell{ Optional Y axis coordinate. }
      @endrow
      @startrow
         @cell{ unsigned Z }
         @cell{ I }
         @cell{ Optional Z axis coordinate. }
      @endrow
      @startrow
         @cell{ int PinIndex }
         @cell{ I }
         @cell{ Optional pin index. }
      @endrow
    @endtable
    @par Description

    Get a transition coordinate of the X axis for a search algorithm,
    where 0 is the first transition and so on.
    The Y and Z coordinates will be ignored if not applicable.
    An error will be reported if an attempt is made to get a
    transition that has never been posted.
    The GetNumberOfTransitions method must be used to determine the
    number of posted transitions.
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Transition }
         @cell{ Transition index. }
      @endrow
      @startrow
         @cell{ Site }
         @cell{ Site index. }
      @endrow
      @startrow
         @cell{ Y }
         @cell{ Optional Y coordinate. }
      @endrow
      @startrow
         @cell{ Z }
         @cell{ Optional Z coordinate. }
      @endrow
      @startrow
         @cell{ PinIndex }
         @cell{ Optional pin index. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ X coordinate of transition. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - ERR0002 - Invalid parameter.
    @par Examples
    @code
    unsigned transition = shmooData.GetTransitionCoordinate(1, SITE_1, 0);
    @endcode
    @par See also
    @cond OMIT
    - AddTransition() method - add a transition.
    @endcond
    - GetNumberOfTransitions() method - get count for transitions.
    */
    unsigned GetTransitionCoordinate (unsigned Transition,
                                      UTL::SITE Site,
                                      unsigned Y = 0,
                                      unsigned Z = 0,
                                      int PinIndex = -1) const;

    /**
    @par Synopsis
    
    - unsigned myXtionCount = myShmooData.GetNumberOfTransitions (Site, Y, Z, PinIndex);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ SITE Site }
         @cell{ I }
         @cell{ Site index. }
      @endrow
      @startrow
         @cell{ unsigned Y }
         @cell{ I }
         @cell{ Optional Y axis coordinate. }
      @endrow
      @startrow
         @cell{ unsigned Z }
         @cell{ I }
         @cell{ Optional Z axis coordinate. }
      @endrow
      @startrow
         @cell{ int PinIndex }
         @cell{ I }
         @cell{ Optional pin index. }
      @endrow
    @endtable
    @par Description

    Get the number of transitions found for the X axis by a search
    algorithm.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Site }
         @cell{ Site index. }
      @endrow
      @startrow
         @cell{ Y }
         @cell{ Optional Y coordinate. }
      @endrow
      @startrow
         @cell{ Z }
         @cell{ Optional Z coordinate. }
      @endrow
      @startrow
         @cell{ PinIndex }
         @cell{ Optional pin index. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Count of transitions. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - ERR0002 - Invalid parameter.
    @par Examples
    @code
    unsigned count = shmooData.GetNumberOfTransitions(SITE_1, 0, 1, 2);
    @endcode
    @par See also
    @cond OMIT
    - AddTransition() method - add a transition.
    @endcond
    - GetTransitionCoordinate() method - get coordinate for transition.
    */
    unsigned GetNumberOfTransitions (UTL::SITE Site,
                                     unsigned Y = 0,
                                     unsigned Z = 0,
                                     int PinIndex = -1) const;

    /** @cond OMIT */
    /**
    @par Synopsis
    
    - myShmooData.SetErrorMessage (Message);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ const char* Message }
         @cell{ I }
         @cell{ Error message. }
      @endrow
    @endtable
    @par Description

    Sets an error message. The Shmoo object intercepts the errors and
    posts them into the object with this method. Points which provoke
    errors will have TM_PARAM_FAIL for the pass/fail result in all
    sites. 
    @cond OMIT
               Will use the coordinates set by SetAxisCoordinates.
    @endcond 

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Message }
         @cell{ Error message. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - ERR0002 - Invalid parameter.
    @par Examples
    @code
    shmooData.SetErrorMessage("Failure");
    @endcode
    @par See also
    - GetErrorMessage() method - get error message.
    */
    void SetErrorMessage (const char * Message);
    /** @endcond */

    /**
    @par Synopsis
    
    - char* myErr = myShmooData.GetErrorMessage (Site, X, Y, Z, PinIndex);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ SITE Site }
         @cell{ I }
         @cell{ Site index. }
      @endrow
      @startrow
         @cell{ unsigned X }
         @cell{ I }
         @cell{ X axis coordinate. }
      @endrow
      @startrow
         @cell{ unsigned Y }
         @cell{ I }
         @cell{ Optional Y axis coordinate. }
      @endrow
      @startrow
         @cell{ unsigned Z }
         @cell{ I }
         @cell{ Optional Z axis coordinate. }
      @endrow
      @startrow
         @cell{ int PinIndex }
         @cell{ I }
         @cell{ Optional pin index. }
      @endrow
    @endtable
    @par Description

    Get an error message posted during Shmoo data collection. The Y and
    Z coordinates will be ignored if not applicable. An error will be
    reported by this API if an error has never been posted for the
    requested location. The pass/fail result is used to determine if an
    error has occurred. Shmoo points which provoked errors will have
    #TM_PARAM_FAIL for the pass/fail result in all sites.

    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Site }
         @cell{ Site index. }
      @endrow
      @startrow
         @cell{ Y }
         @cell{ Optional Y coordinate. }
      @endrow
      @startrow
         @cell{ X }
         @cell{ X coordinate. }
      @endrow
      @startrow
         @cell{ Z }
         @cell{ Optional Z coordinate. }
      @endrow
      @startrow
         @cell{ PinIndex }
         @cell{ Optional pin index. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Error message. }
      @endrow
    @endtable
    @par Context
    Not context dependent.
    @par Restrictions
    No restrictions apply.
    @par Errors
    - ERR0002 - Invalid parameter.
    @par Examples
    @code
    const char * msg = shmooData.GetErrorMessage(SITE_1, 1, 0, 0, 2);
    @endcode
    @par See also
    - SetErrorMessage() method - set error message.
    */
    const char* GetErrorMessage (UTL::SITE Site,
                                 unsigned X,
                                 unsigned Y = 0,
                                 unsigned Z = 0,
                                 int PinIndex = -1) const;
    /** @cond OMIT */
public:
    class ShmooDataImpl;
private:
    std::shared_ptr<ShmooDataImpl> impl;
    friend class ShmooDataImpl;
    /** @endcond */
};


/** @brief ShmooAlgorithm object to provide axis coordinates for the Shmoo
@details
The ShmooAlgorithm object is the base class all algorithm objects inherit from.
The algorithm provides the axis coordinates for each step of the Shmoo execution.
There are two types of algorithms, scan and search.
The scan algorithms go through all points in the plot.
The search algorithms search for transitions (typically one or two)
on the X axis for every coordinate of the other axes. It has to make run time
data dependent decisions and post transition coordinates to the ShmooData.
The user can obtain the names of the available algorithms
using the Shmoo object API Shmoo::GetAvailableAlgorithms().

@par Example of a 2D Scan Algorithm

@code
class ShmooAlgorithm2DScan: public ShmooAlgorithm
{
	UnsignedM 	X, Y;
	BoolM 		EndCondition; // Allocate once for performance
	int  		MaxX, MaxY; // Non-SVs where possible for performance

public:
	ShmooAlgorithm2DScan (): ShmooAlgorithm("SCAN_2D")
	{}

	unsigned GetMaxSearchTransition() const 
	{return 0;}

	unsigned GetNumberOfSupportedAxes() const 
	{return 2;}

	void Setup (const Shmoo& shmoo, ShmooData& shmoo_data) 
	{
	 	MaxX = shmoo.GetAxis(0).GetNumberOfSteps();
	 	MaxY = shmoo.GetAxis(1).GetNumberOfSteps();
	}

	void Begin ()
	{X = Y = 0; EndCondition = (Y > MaxY);}

	void Next ()
	{
		if (X < MaxX) ++X;
		else if (Y < MaxY)
		{	
			++Y;
			X = 0;
		}
		else 
			EndCondition = true;
	}

	UnsignedM GetCoordinate (unsigned axis_index) const
	{return (axis_index ? Y : X);}

	BoolM End () const
	{return EndCondition;}
};

// Register the algorithm with the manager:
ShmooAlgorithm2DScan MyShmooAlgorithm2DScan;
@endcode

@par Built-in Algorithms

Built-in alogirhtms are "SCAN", "LINEAR_SEARCH", "BINARY_SEARCH", "BINLIN_SEARCH",
"LINLIN_SEARCH", "SERIAL_LINEAR_SEARCH", "SERIAL_BINARY_SEARCH",
"SERIAL_BINLIN_SEARCH", and "SERIAL_LINLIN_SEARCH".
The serial search algorithms serialize execution for instruments
which do not support hardware multi-site.
The search algorithms search for one transition and store it to the ShmooData.
In case of binary search algorithms, if the pass/fail results of two end points
are same the search is aborted and no transition information is available.
*/
class ShmooAlgorithm
{
    /// Algorthm name:
    StringS Name;

public:
    /**
    @par Synopsis
    
    - ShmooAlgorithm myShmooAlgorithm(Name);
    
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
    
    The constructor creates a new ShmooAlgorithm using the Name and
    registers it to the algorithm manager. If the same name algorithm exists,
    it will be overridden.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ Name of ShmooAlgorithm object to create in the form of a StringS structured variable. }
      @endrow
    @endtable
    
    @par See Also
    - Find() - find an object by name
    */
    ShmooAlgorithm (const StringS& name);
    /// Destructor - unregisters the algorithm with the manager.
    virtual ~ShmooAlgorithm ();

    /**
    @par Synopsis
    
    - StringS myName = myShmooAlgorithm.GetName ();
    
    @par Description
    
    The GetName method will return a string variable containing the ShmooAlgorithm name.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ StringS containing the ShmooAlgorithm name. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
StringS name = algorithm.GetName();
    @endcode
    
    @par See Also
    - GetNumberOfSupportedAxes() - get the axis count.
    */
    StringS GetName () const;
    
    /**
    @par Synopsis
    
    - unsigned myMaxXtion = myShmooAlgorithm.GetMaxSearchTransition ();
    
    @par Description
    
    The virtual unsigned method will return the maximum number of transitions
    a search algorithm will look for. 0 for scan algorithms and 1 or above for
    search algorithms. Used to determine whether the algorithm is scan or search.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Max number of transitions }
      @endrow
    @endtable
    
    @par Errors
    
    @par Examples
    
    @code
unsigned max = algorithm.GetMaxSearchTransition();
    @endcode
    
    @par See Also
    - GetNumberOfSupportedAxes() - number of axes supported
    */
    virtual unsigned GetMaxSearchTransition() const;

    /**
    @par Synopsis
    
    - unsigned myAxisCount = myShmooAlgorithm.GetNumberOfSupportedAxes ();
    
    @par Description
    
    The GetNumberOfSupportedAxes is a pure virtual method that inherited classes
    should implement to return the number of axes the algorithm supports.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Number of supported Axes }
      @endrow
    @endtable
    
    @par Errors
    
    @par Examples
    
    @code
unsigned num = algorithm.GetNumberOfSupportedAxes();
    @endcode
    
    @par See Also
    - GetMaxSearchTransition() - number of transitions to look for
    */
    virtual unsigned GetNumberOfSupportedAxes() const = 0;

    /**
    @par Synopsis
    
    - myShmooAlgorithm.Setup (shmoo, shmooData)
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Shmoo shmoo }
         @cell{ I }
         @cell{ Valid Shmoo object reference }
      @endrow
      @startrow
         @cell{ ShmooData shmooData }
         @cell{ I }
         @cell{ Valid ShmooData reference }
      @endrow
    @endtable
    
    @par Description
    
    The Setup is a pure virtual method that inherited classes should implement
    to set up the algorithm for a given Shmoo object. The ShmooData is passed in
    independently of the Shmoo to grant the Algorithm write access to it.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ shmoo }
         @cell{ Shmoo object to execute }
      @endrow
      @startrow
         @cell{ shmoo_data }
         @cell{ ShmooData to post transitions }
      @endrow
    @endtable
    
    @par Errors
    - ERR0002 - Invalid parameter.
    
    @par Examples
    
    @code
algorithm.Setup(shmoo, shmooData);
    @endcode
    
    @par See Also
    - Cleanup() - Clean up the setup data
    */
    virtual void Setup (const Shmoo& shmoo, ShmooData& shmooData) = 0;

    /**
    @par Synopsis
    
    - myShmooAlgorithm.Begin ();
    
    @par Description
    
    The Begin is a pure virtual method that inherited classes should implement
    to start the sweep and determine the coordinates of the first point.
    
    @par Errors
    
    @par Examples
    
    @code
for (algorithm.Begin(); algorithm.End() != true; algorithm.Next()) {
    UnsignedM x = algorithm.GetCoordinate(0);
    UnsignedM y = algorithm.GetCoordinate(1);
    UnsignedM z = algorithm.GetCoordinate(2);
}
    @endcode
    
    @par See Also
    - Next() - Determine the next point
    - End() - Determine the end of loop
    */
    virtual void Begin () = 0;

    /**
    @par Synopsis
    
    - myShmooAlgorithm.Next ();
    
    @par Description
    
    The Next is a pure virtual method that inherited classes should implement
    to determine the coordinates of the next point.
    It can access ShmooData to examine the data collected prior to this point.
    
    @par Errors
    
    @par Examples
    
    @code
for (algorithm.Begin(); algorithm.End() != true; algorithm.Next()) {
    UnsignedM x = algorithm.GetCoordinate(0);
    UnsignedM y = algorithm.GetCoordinate(1);
    UnsignedM z = algorithm.GetCoordinate(2);
}
    @endcode
    
    @par See Also
    - Begin() - Start the loop
    - End() - Determine the end of loop
    */
    virtual void Next () = 0;

    /**
    @par Synopsis
    
    - UnsignedM myCoord = myShmooAlgorithm.GetCoordinate (AxisIndex);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ int AxisIndex }
         @cell{ I }
         @cell{ Greater to or equal to zero and less than the value returned from the GetNumberOfSupportedAxes() method. }
      @endrow
    @endtable
    
    @par Description
    
    The GetCoordinate is a pure virtual method that inherited classes should implement
    to return the coordinate of the current point for a given axis (0 - X, 1 - Y, 2 - Z).
    The coordinate will be greater or equal to zero.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ UnsignedM containing the coordinate of an axis }
      @endrow
    @endtable
    
    @par Errors
    
    @par Examples
    
    @code
for (unsigned index = 0; index < algorithm.GetNumberOfSupportedAxes(); ++index) {
    UnsignedM coord = algorithm.GetCoordinate(index);
}
    @endcode
    
    @par See Also
    - GetNumberOfSupportedAxes() - Get the number of supported axes
    */
    virtual UnsignedM GetCoordinate (unsigned AxisIndex) const = 0;

    /**
    @par Synopsis
    
    - myShmooAlgorithm.End();
    
    @par Description
    
    The End is a pure virtual method that inherited classes should implement
    to return true if the end of the sweep has been reached, false otherwise.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ BoolM containing the end condition. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
for (algorithm.Begin(); algorithm.End() != true; algorithm.Next()) {
    UnsignedM x = algorithm.GetCoordinate(0);
    UnsignedM y = algorithm.GetCoordinate(1);
    UnsignedM z = algorithm.GetCoordinate(2);
}
    @endcode
    
    @par See Also
    - Begin() - Start the loop
    - Next() - Determine the next point
    */
    virtual BoolM End () const = 0;

    /**
    @par Synopsis
    
    - myShmooAlgorithm.Cleanup ();
    
    @par Description
    
    The virtual method will clean up the setup data.
    It may occur prematurely in case of abort.
    
    @par Errors
    
    @par Examples
    
    @code
algorithm.Cleanup();
    @endcode
    
    @par See Also
    - Setup() - Set up for the given Shmoo
    */
    virtual void Cleanup ();
};

/** @brief ShmooFormatter object for formatting Shmoo output
@details
The ShmooFormatter object is the base class all formatter objects inherit from.
The formatter can turn raw data into a human-readable form at run time.
The user can obtain the names of the available formatters
using the Shmoo object API @ref Shmoo::GetAvailableFormatters() "GetAvailableFormatters()".

@par Example of a 1D ASCII Standard Output Formatter

@code
class ShmooFormatterASCIISearch: public ShmooFormatter
{
public:
	ShmooFormatterASCIISearch (): ShmooFormatter("ASCII_SEARCH")
	{}

	void Execute (const Shmoo& shmoo) 
	{
		// Output main heading:
		cout << RunTime.GetActiveFlowNode().GetName() << ":";
		cout << RunTime.GetActiveTestBlockName() << ":";
		cout << shmoo.GetName() << ":" << endl;
	
		const ShmooData& data = shmoo.GetData();
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			// Output site heading:
			SITE s = *siter;
			cout << s << endl;

			char symbol;
			unsigned current_x = 0;
			unsigned trans_num = data.GetNumberOfTransitions(s);
			for (unsigned trans = 0; trans < trans_num; ++trans)
			{
				unsigned trans_x = data.GetTransitionCoordinate(trans, s);
				symbol = (data.GetIntValue(0, s, current_x) == TM_PASS) ? 
							'*': '.';
				for (; current_x < trans_x; ++current_x)
					cout << symbol;
			}

			// Finish the plot after the last transition:		
			unsigned max_x = shmoo.GetAxis(0).GetNumberOfSteps() - 1;
			symbol = (symbol == '*') ? '.': '*';
			for (; current_x <= max_x; ++current_x)
				cout << symbol;
			cout << "First transition: " << shmoo.GetTransitionValue(0)[s] << endl;
		}
	 }
};

// Register the formatter with the manager:
ShmooFormatterASCIISearch MyShmooFormatterASCIISearch;
@endcode

@par Built-in Formatters

The built-in formatters use the following characters to describe
the pass/fail result per point. The built-in formatters support one or two axes.

@verbatim
  * : Pass
  . : Fail
  ^ : Parameter check fail
  ? : Unknown
@endverbatim
*/
class ShmooFormatter
{
    /// Formatter name
    StringS Name;

    /// Output path
    static StringS OutputPath;

public:
    /**
    @par Synopsis
    
    - ShmooFormatter myShmooFormatter(Name);
    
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
    
    The constructor creates a new ShmooFormatter using the Name and
    registers it to the formatter manager. If the same name formatter exists,
    it will be overridden.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @cell{ Name of ShmooFormatter object to create in the form of a StringS structured variable. }
      @endrow
    @endtable
    
    */
    ShmooFormatter (const StringS& Name);
    /// Destructor - unregisters the formatter with the manager.
    virtual ~ShmooFormatter();

    /**
    @par Synopsis
    
    - StringS myFormatName = myShmooFormatter.GetName ();
    
    @par Description
    
    The GetName method will return a string variable containing the ShmooFormatter name.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ StringS containing the ShmooFormatter name. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
StringS name = formatter.GetName();
    @endcode
    
    */
    StringS GetName () const;

    /**
    @par Synopsis
    
    - ShmooFormatter::SetOutputPath (Path);
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ StringS Path }
         @cell{ I }
         @cell{ Valid string variable. }
      @endrow
    @endtable
    
    @par Description
    
    The SetOutputPath static method is used to set the output path
    for file formatters. The default is the test program directory.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Path }
         @cell{ The file output path. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
ShmooFormatter::SetOutputPath("./log");
    @endcode
    
    @par See Also
    - GetOutputPath() - Get the output path
    */
    static void SetOutputPath (const StringS& Path);

    /**
    @par Synopsis
    
    - StringS1D myOutputPath = ShmooFormatter::GetOutputPath ();
    
    @par Description
    
    The GetOutputPath static method will return the output path for file formatters.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ StringS1D containing the file output path. }
      @endrow
    @endtable
    
    @par Examples
    
    @code
StringS1D path = ShmooFormatter::GetOutputPath();
    @endcode
    
    @par See Also
    - SetOutputPath() - Set the output path
    */
    static StringS GetOutputPath ();

    /**
    @par Synopsis
    
    - myShmooFormatter.Execute (shmoo)
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Shmoo shmoo }
         @cell{ I }
         @cell{ Valid Shmoo object reference }
      @endrow
    @endtable
    
    @par Description
    
    The Execute is a pure virtual method that inherited classes should
    implement to produce the formatted output for a given Shmoo object.
    
    @starttable 
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ shmoo }
         @cell{ Shmoo object to execute }
      @endrow
    @endtable
    
    @par Errors
    - ERR0002 - Invalid parameter.
    
    @par Examples
    
    @code
formatter.Execute(shmoo);
    @endcode
    
    */
    virtual void Execute (const Shmoo& shmoo) = 0;
};

/** @brief Used to create a context for setup by pin mode.

 SetupContext is used when variance by pin is enabled. The SetupContext
 tells the Shmoo where in the user software the pin hardware setup
 begins and ends. During Shmoo execution the Shmoo applies the pin
 filter upon the construction of the SetupContext object (i.e., only the
 pin being varied gets set up, other pins remain unchanged), and clears
 the pin filter upon the SetupContext object destruction. There can be
 multiple SetupContext objects encountered per Shmoo execution.

 This object is not required if all setups are performed using TestGroup entry objects.
 
 Example usage:
 @code
   {
   SetupContext pinSetup;
   // context dependent pin setup code here
   }
 @endcode */
class SetupContext
{
public:
    SetupContext();
    ~SetupContext();
private:
    bool changed;
};


/** @} */

} // namespace

