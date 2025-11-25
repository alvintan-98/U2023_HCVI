////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Margin.h
// Created: Friday February 01, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/02/01       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************
#include "UnisonVars.h"
#include "UTL_OA_Shmoo.h"

// UTL namespace
typedef  void (*Callback)();
namespace UTL
{
    /** @file
    @brief Defines @ref MarginAPIs "Margin" object APIs */
    /** @defgroup MarginAPIs Margin
    @{
    @ingroup ObjectAccess
    @par Description
            
    The Margin object is a reference to an instance of the Unison Margin
    object as programmed by the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Characterization&topic=section_MarginTool">Margin Tool</a>.
    The Margin is a container for Shmoo objects. Executing the Margin object
    causes the enabled Shmoo objects to be executed in the user-defined order. The Margin object provides access to
    the parameters of the Margin object for read and situational modification.
            
    @par Instantiation
            
    The Margin object is a reference object. It is not possible to
    create or delete Margin objects from within test program execution. Please use the MarginTool or the
    %Object tab in the TestTool browser to perform these operations.

    @par Examples

    @code
    Margin MyMargin = Margin::Create ("MyMargin");
    
    Shmoo MyClockShmoo = Shmoo::Create ("MyClockShmoo");
    MyClockShmoo.SetAxis(0, "MyClockAxis");	 // X axis
    MyClockShmoo.SetAxis(1, "MyVddAxis");  	 // Y axis
    MyMargin.SetShmoo (0, MyClockShmoo);
    
    Shmoo MyVihShmoo = Shmoo::Create ("MyVihShmoo");
    MyVihShmoo.SetAxis(0, "MyVihAxis");	 // X axis
    MyVihShmoo.SetAxis(1, "MyVddAxis");  	 // Y axis
    MyMargin.SetShmoo (1, MyVihShmoo);
    
    Shmoo MyVilShmoo = Shmoo::Create ("MyVilShmoo");
    MyVilShmoo.SetAxis(0, "MyVilAxis");	 // X axis
    MyVilShmoo.SetAxis(1, "MyVddAxis");  	 // Y axis
    MyMargin.SetShmoo (2, MyVilShmoo);
    
    MyMargin.SetAlgorithm ("SCAN"); 		 
    MyMargin.SetFormatter ("ASCII_STDOUT"); 
    
    MyMargin.Execute(); // The formatter will produce output
    @endcode
    */
    // CONSTANT DECLARATION ****************************************************

    // ENUM DECLARATIONS *******************************************************
    enum MARGIN_MODE
    {
      MARGIN_SCAN,              /**<Scan algorithm.*/
      MARGIN_BINARY_SEARCH,     /**<Binary search algorithm.*/
      MARGIN_LINEAR_SEARCH,     /**<Linear search algorithm.*/
      MARGIN_BINLIN_SEARCH,     /**<Binary to Linear search algorithm.*/
      MARGIN_LINLIN_SEARCH,     /**<2 pass Linear search algorithm.*/
      MARGIN_CUSTOM_ALGORITHM,  /**<Custom algorithm.*/
      MARGIN_NO_ALGORITHM       /**<Unspecified algorithm.*/
    };
    typedef EnumS<MARGIN_MODE>    MarginModeS;

    // CLASS DECLARATION *******************************************************
    /** @brief %Object used for searches */
    class Margin : public Object
    {
        public:
            /**
            @par Synopsis
            - Margin myMargin(Name);
            - Margin myMargin = Name;
            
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
            method are supplied as a convenient way to lookup a Unison object by name.
            These services are functionally the same as the global GetObject() function. If
            the Unison object is not found they will fault, forcing the developer to fix
            the situation.
                      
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
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0013 - %Object not found.
            - ERR0014 - %Object does not match type.
            @par Examples
            @code
            Margin margin1 = "AllTiming";
            margin1 = "AllLevels";
            @endcode
            @par See also
            - Object::GetType - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            Margin();
            /** See @ref Margin() */
            Margin( const Object & );
            /** See @ref Margin() */
            Margin( const Margin & );
            /** See @ref Margin() */
            explicit Margin( const MagicVar & );
            /** See @ref Margin() */
            Margin( const StringS & );
            /** See @ref Margin() */
            Margin( const char * );
            /** See @ref Margin() */
            ~Margin();

            /** See @ref Margin() */
            Margin & operator= ( const Object & );
            /** See @ref Margin() */
            Margin & operator= ( const Margin & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

            /**
            @par Synopsis
            - MarginModeS myMode = myMargin.GetMarginMode();
            @par Description

            Legacy Margin algorithm. The GetMarginMode will return the setting
            of the first Shmoo.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell #MARGIN_MODE enumerated:          
                               - #MARGIN_SCAN          
                               - #MARGIN_BINARY_SEARCH          
                               - #MARGIN_LINEAR_SEARCH          
                               - #MARGIN_BINLIN_SEARCH          
                               - #MARGIN_LINLIN_SEARCH 
                               - #MARGIN_CUSTOM_ALGORITHM
                               - #MARGIN_NO_ALGORITHM
                 @endcell
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            - ERR0002 - Invalid parameter
            @par Examples
            @code
             
            @endcode
            @par See also
             
            */
            MarginModeS GetMarginMode() const;

            /**
            @par Synopsis
            - myMargin.SetMarginMode (Mode);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ MarginModeS Mode }
                 @cell{ I }
                 @startcell #MARGIN_MODE enumerated:          
                               - #MARGIN_SCAN          
                               - #MARGIN_BINARY_SEARCH          
                               - #MARGIN_LINEAR_SEARCH          
                               - #MARGIN_BINLIN_SEARCH          
                               - #MARGIN_LINLIN_SEARCH 
                 @endcell
              @endrow
            @endtable
            @par Description

            Legacy Margin algorithm. The SetMarginMode will set the algorithm
            of all subordinate Shmoos. The search modes will be mapped to
            the serial search algorithms. For example, the MARGIN_BINARY_SEARCH mode
            sets the algorithm to "SERIAL_BINARY_SEARCH".

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Mode }
                 @cell{ Valid #MARGIN_MODE enum. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            - ERR0002 - Invalid parameter
            @par Examples
            @code
             
            @endcode
            @par See also
             
            */
            void        SetMarginMode( const MarginModeS& );

            /**
            @par Synopsis
            - bool myByPin = myMargin.GetMarginByPin ();
            @par Description

            The GetMarginByPin will return the value of Shmoo::GetShmooByPin of the first Shmoo.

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
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            - ERR0002 - Invalid parameter
            @par Examples
            @code
             
            @endcode
            @par See also
             
            */
            bool GetMarginByPin() const;

            /**
            @par Synopsis
            - myMargin.SetMarginByPin (ByPin);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ bool ByPin }
                 @cell{ I }
                 @cell{ False for group margin\, true for per pin margin with group margin. }
              @endrow
            @endtable
            @par Description

            The SetMarginByPin method will set the pin mode of all subordinate Shmoos.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ByPin }
                 @cell{ The ByPin mode. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            - ERR0002 - Invalid parameter
            @par Examples
            @code
             
            @endcode
            @par See also
             
            */
            void SetMarginByPin( bool ByPin );

            /**
            @par Synopsis
            - int myRowCount = myMargin.GetNumberOfRows ();
            @par Description

            The GetNumberOfAxes method will return the total number of rows
            defined in the Margin. If the Margin is empty, the method will return zero.
             
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Number of defined rows. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            - ERR0002 - Invalid parameter
            @par Examples
            @code
             
            @endcode
            @par See also
             
            */
            int GetNumberOfRows() const;

            /**
            @par Synopsis
            - bool myRowEnabled = myMargin.GetRowEnable (int Row);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Row }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfRows method. }
              @endrow
            @endtable
            @par Description

            Legacy row enable support. The Get method will get the value of
            the row enable expression. The rows are enabled upon creation.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Row }
                 @cell{ Row index. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            - ERR0002 - Invalid parameter
            @par Examples
            @code
             
            @endcode
            @par See also
             
            */
            bool GetRowEnable( int Row ) const;

            /**
            @par Synopsis
            - myMargin.SetRowEnable (Row, Enable);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Row }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the 
                        value returned from the GetNumberOfRows method. }
              @endrow
              @startrow
                 @cell{ bool Ena }
                 @cell{ I }
                 @cell{ False to disable row\, true to enable row. }
              @endrow
            @endtable
            @par Description

            Legacy row enable support. The SetRowEnable method will set the value of
            the row enable expression. The rows are enabled upon creation.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Row }
                 @cell{ Row index. }
              @endrow
              @startrow
                 @cell{ Ena }
                 @cell{ Enable or disable the row. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            - ERR0002 - Invalid parameter
            @par Examples
            @code
             
            @endcode
            @par See also
             
            */
            void SetRowEnable( int Row, bool Enable );

            /**
            @par Synopsis
            - Axis myAxis = myMargin.GetAxis (Row);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Row }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the 
                        value returned from the GetNumberOfRows method. }
              @endrow
            @endtable
            @par Description

            Legacy Axis support. The GetAxis method will return the X axis for the Shmoo
            in the specified row.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Row }
                 @cell{ Row index. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            - ERR0002 - Invalid parameter
            @par Examples
            @code
             
            @endcode
            @par See also
             
            */
            Axis GetAxis( int Row ) const;

            /**
            @par Synopsis
            - myMargin.SetAxis (Row, AxisObj);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Row }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the 
                        value returned from the GetNumberOfRows method. }
              @endrow
              @startrow
                 @cell{ Axis AxisObj }
                 @cell{ I }
                 @cell{ Valid Axis object. }
              @endrow
            @endtable
            @par Description

            Legacy Axis support. The SetAxis method will create a Shmoo with a name
            "<margin name>_Shmoo<axis index in the margin>" and
            set its X axis to the given Axis.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Row }
                 @cell{ Row index }
              @endrow
              @startrow
                 @cell{ AxisObj }
                 @cell{ Axis object to set. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            - ERR0002 - Invalid parameter
            @par Examples
            @code
             
            @endcode
            @par See also
            
            */
            void SetAxis( int Row, const Axis& );

            /**
            @par Synopsis
            - BoolM myExecute = myMargin.Execute ();
            @par Description

            Execute all enabled Shmoos.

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
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0001 - Invalid pins
            - ERR0002 - Invalid parameter
            @par Examples
            @code
             
            @endcode
            @par See also
            */
            BoolM Execute();

            /**
            @par Synopsis
            - Margin myMargin = Margin::Find(Name);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler will create from a 
                        string as needed. }
              @endrow
            @endtable
            @par Description
                      
            The Find static method is used to look up a Unison Margin
            based on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison Margin to look up in the form of a StringS structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable of type Margin which will be either invalid or a valid reference 
                        to the requested Margin. If the Name parameter matches a Unison object 
                        of a different type than Margin\, an invalid object reference will be returned. }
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
            Margin margin1 = Margin::Find("AllTiming");
            @endcode
            @par See also
            - FindObject() function - Look up of an existing object by name.
            */
            static Margin Find( const StringS & ); // finds an object by name
            /** See @ref Find() */
            static Margin Find( const char * );    // finds an object by name

            /**
            @par Synopsis 
            
            - Margin myMargin = Margin::Create(Name); 
            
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
            
            The Create method is used to create a Margin in the role of support object
            based on a specified name. Any Unison object created as a result of
            this function will not be saved in the program ASCII source.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Margin to create in the form of a StringS structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable of type Margin which will be either
                        invalid or a valid reference to the requested Margin.
                        If any error occurs in the creation due to the input
                        parameters\, an invalid object reference will be returned. }
              @endrow
            @endtable
            
            @par Errors
            - ERR0012 - Name already in use.
            
            @par Examples
            
            @code
            Margin myMargin = Margin::Create("MyMargin");
            @endcode
            
            @par See Also
            -  Find method - Look up of an existing Margin by name.
            -  DeleteObject function - Delete a support object.
            */
            static Margin Create(const StringS &);
            /** See @ref Create() */
            static Margin Create(const char *);

            /**
            @par Synopsis
            
            - myMargin.SetComment(Comment);
            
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
            
            The SetComment method is used to update the comment of the Margin.
            If the Comment variable is invalid the method will clear the comment field.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Comment }
                 @cell{ The comment of the Margin. }
              @endrow
            @endtable
            
            @par Errors
            - ERR0010 - Invalid object
            
            @par Examples
            
            @code
        margin1.SetComment("Margin1 comment");
        margin1.SetComment(UTL_VOID); // reset the comment
            @endcode
            
            @par See Also
            - GetComment() - Get the comment of the shmoo
            */
            void SetComment(const StringS &Comment);

            /**
            @par Synopsis
            
            - StringS myComment = myMargin.GetComment ();
            
            @par Description
            
            The GetComment method will return a string variable containing the Margin comment.
            If there is no comment the returned value will be an empty string.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS containing the Margin comment. }
              @endrow
            @endtable
            
            @par Errors
            - ERR0010 - Invalid object
            
            @par Examples
            
            @code
        StringS comment = margin1.GetComment();
            @endcode
            
            @par See Also
            - SetComment() - set the Margin comment
            */
            StringS GetComment() const;

            /**
            @par Synopsis
            
            - myMargin.SetShmoo (Row, ShmooObj);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Row }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than or
                        equal to the value returned from the GetNumberOfRows() method. }
              @endrow
              @startrow
                 @cell{ Shmoo ShmooObj }
                 @cell{ I }
                 @cell{ Valid Shmoo object reference }
              @endrow
            @endtable
            
            @par Description
            
            The SetShmoo method is used to set the Shmoo of the Row in the Margin.
            If the Row is same as the value returned from the GetNumberOfRows() method,
            append a new row.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Row }
                 @cell{ Row index. }
              @endrow
              @startrow
                 @cell{ ShmooObj }
                 @cell{ Shmoo object to set. }
              @endrow
            @endtable
            
            @par Errors
            - ERR0002 - Invalid parameter.
            - ERR0010 - Invalid object
            
            @par Examples
            
            @code
            Shmoo shmoo("Shmoo1");
            margin1.SetShmoo(0, shmoo);
            @endcode
            
            @par See Also
            - GetShmoo() - Get an Shmoo by row index
            */
            void SetShmoo(int Row, const Shmoo &ShmooObj);

            /**
            @par Synopsis
            
            - Shmoo myShmoo = myMargin.GetShmoo (Row);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Row }
                 @cell{ I }
                 @cell{ Greater to or equal to zero and less than the value returned from the GetNumberOfRows() method. }
              @endrow
            @endtable
            
            @par Description
            
            The GetShmoo method will return the Shmoo at the specified row within the Margin.
            Return an invalid object if not set.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Shmoo object reference. }
              @endrow
            @endtable
            
            @par Errors
            - ERR0002 - Invalid parameter.
            - ERR0010 - Invalid object
            
            @par Examples
            
            @code
            for (int row = 0; row < margin1.GetNumberOfRows(); ++row) {
                Shmoo shmoo = margin1.GetShmoo(row);
            }
            @endcode
            
            @par See Also
            - SetShmoo() - Set an Shmoo by row index
            */
            Shmoo GetShmoo(int Row) const;

            /**
            @par Synopsis
            
            - myMargin.SetRowEnableExpression (Row, Expr);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Row }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than 
                        the value returned from the GetNumberOfRows() method. }
              @endrow
              @startrow
                 @cell{ Expression Expr }
                 @cell{ I }
                 @cell{ Valid Expression object reference }
              @endrow
            @endtable
            
            @par Description
            
            The SetRowEnableExpression method is used to set the boolean Expression
            of the Row in the Margin. The rows are enabled upon creation and only
            enabled rows are executed.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Row }
                 @cell{ Row Index. }
              @endrow
              @startrow
                 @cell{ Expr }
                 @cell{ Expression object to set. }
              @endrow
            @endtable
            
            @par Errors
            - ERR0002 - Invalid parameter.
            - ERR0010 - Invalid object
            
            @par Examples
            
            @code
            margin1.SetRowEnableExpression(0, expr);
            @endcode
            
            @par See Also
            - GetRowEnableExpression() - Get an RowEnableExpression by row index
            */
            void SetRowEnableExpression(int Row, const Expression &Expr);

            /**
            @par Synopsis
            
            - Expression my Exp = myMargin.GetRowEnableExpression (Row);
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Row }
                 @cell{ I }
                 @cell{ Greater to or equal to zero and less than the value returned from the GetNumberOfRows() method. }
              @endrow
            @endtable
            
            @par Description
            
            The GetRowEnableExpression method will return the boolean Expression
            at the specified row within the Margin. Return an invalid object if not set.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Expression object reference. }
              @endrow
            @endtable
            
            @par Errors
            - ERR0002 - Invalid parameter.
            - ERR0010 - Invalid object
            
            @par Examples
            
            @code
            for (int row = 0; row < margin1.GetNumberOfRows(); ++row) {
                Expression expr = margin1.GetRowEnableExpression(row);
            }
            @endcode
            
            @par See Also
            - SetRowEnableExpression() - Set an RowEnableExpression by row index
            */
            Expression GetRowEnableExpression(int Row) const;

            /**
            @par Synopsis
            
            - myMargin.SetExecType (Mode);
            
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
            
            The SetExecType method is used to modify the point executive type
            of all subordinate Shmoos.
                      
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Mode }
                 @cell{ #SHMOO_EXEC_TYPE enum - one of:
                        - #SHMOO_TESTGROUP - Executes a TestGroup or TestGroup Block for each point.
                        - #SHMOO_CALLBACK - Executes a CallbackFunction for each point. }
              @endrow
            @endtable
            
            @par Errors
            - ERR0010 - Invalid object
            - ERR0002 - Invalid parameter.
            
            @par Examples
            
            @code
            Margin margin1;
            margin1.SetExecType(SHMOO_TESTGROUP);
            @endcode
            
            @par See Also
            - GetExecType() - get the Shmoo ExecType of the first shmoo
            */
            void SetExecType(const ShmooExecTypeS &Mode);

            /**
            @par Synopsis
            
            - ShmooExecTypeS myExecType = myMargin.GetExecType();
            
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
            
            The GetExecType method returns the state of the ExecType setting
            of the first Shmoo.
            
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
            Margin margin2;
            if (margin2.GetExecType() == SHMOO_CALLBACK) {
            }
            @endcode
            
            @par See Also
            - SetExecType() - set the Shmoo ExecType
            */
            ShmooExecTypeS GetExecType() const;

            /**
            @par Synopsis
            
            - myMargin.SetTestGroup (TestGroup);
            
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
            
            The SetTestGroup method is used to update the TestGroup of all subordinate Shmoos.
            It can be "<Test Group Name>" or "<Test Group Name>.<Block Name>".
            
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
            margin1.SetTestGroup("TestGroup1");
            margin1.SetTestGroup("TestGroup1.Block2");
            margin1.SetTestGroup(UTL_VOID); // reset the TestGroup
            @endcode
            
            @par See Also
            - GetTestGroup() - Get the TestGroup name of the firstshmoo
            */
            void SetTestGroup(const StringS &GroupName);

            /**
            @par Synopsis
            
            - StringS myTest = myMargin.GetTestGroup ();
            
            @par Description
            
            The GetTestGroup method will return a string variable containing
            the TestGroup or TestGroup Block name of the first Shmoo.
            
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
            StringS testGrp = margin1.GetTestGroup();
            @endcode
            
            @par See Also
            - SetTestGroup() - set the Shmoo comment
            */
            StringS GetTestGroup() const;

            /**
            @par Synopsis
            
            - myMargin.SetAlgorithm (Algorithm);
            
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
            
            The SetAlgorithm method is used to update the algorithm of all subordinate Shmoos.
            The default is "SCAN" and other built-in options are
            "LINEAR_SEARCH", "BINARY_SEARCH", "BINLIN_SEARCH", "LINLIN_SEARCH",
            "SERIAL_LINEAR_SEARCH", "SERIAL_BINARY_SEARCH",
            "SERIAL_BINLIN_SEARCH", and "SERIAL_LINLIN_SEARCH".
            Serial search algorithms serialize execution for instruments
            which do not support hardware multi-site.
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
            margin1.SetAlgorithm("LINEAR_SEARCH");
            margin1.SetAlgorithm(UTL_VOID); // reset the algorithm
            @endcode
            
            @par See Also
            - GetAlgorithm() - Get the algorithm of the first shmoo
            */
            void SetAlgorithm(const StringS &Algorithm);

            /**
            @par Synopsis
            
            - StringS myAlgorithm = myMargin.GetAlgorithm ();
            
            @par Description
            
            The GetAlgorithm method will return a string variable containing
            the algorithm name of the first Shmoo.
            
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
            StringS algorithm = margin1.GetAlgorithm();
            @endcode
            
            @par See Also
            - SetAlgorithm() - set the Shmoo algorithm
            */
            StringS GetAlgorithm() const;

            /**
            @par Synopsis
            
            - myMargin.SetFormatter (Formatter);
            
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
            
            The SetFormatter method is used to update the formatter of all subordinate Shmoos.
            The default is "ASCII_STDOUT"; the other built-in option is "ASCII_FILE".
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
            margin1.SetFormatter("ASCII_FILE");
            margin1.SetFormatter(UTL_VOID); // reset the formatter
            @endcode
            
            @par See Also
            - GetFormatter() - Get the formatter of the first shmoo
            */
            void SetFormatter(const StringS &Formatter);

            /**
            @par Synopsis
            
            - StringS myFormatter = myMargin.GetFormatter ();
            
            @par Description
            
            The GetFormatter method will return a string variable containing
            the formatter of the first Shmoo.
            If there is no formatter the returned value will be an empty string.
            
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
            StringS formatter = margin1.GetFormatter();
            @endcode
            
            @par See Also
            - SetFormatter() - set the Shmoo formatter
            */
            StringS GetFormatter() const;

        private:
    };
	/** @} */
} // namespace UTL
//------------------------------------------------------------------------------

