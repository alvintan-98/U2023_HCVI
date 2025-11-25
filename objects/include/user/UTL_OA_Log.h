////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Log.h
// Created: Tuesday January 22, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/22       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "UnisonVars.h"
#include "ObjectEnums.h"

// UTL namespace
typedef  void (*Callback)();
namespace UTL
{
    /** @file
    @brief Defines @ref LogAPIs "Log" object APIs */
    /** @defgroup LogAPIs Log
    @{
    @ingroup ObjectAccess
    The Log object is a reference to an instance of the Unison Log
    object as viewed in the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Debug_Tools&topic=section_LogTool">Log Tool</a>.
    The Log object provides access to the
    parameters of the Log object for read and situational modification.
    The Log object is a feature of Unison that provides the user
    with a container for arbitrary data. The typical use of the Log object is to
    display custom data from a test or test method to the user or to do a custom
    collection of data. The feature includes a GUI based tool called LogTool that
    can display and format the data for a user. The data in the Log object can also
    be read from external interfaces using the Program Control object.
    The object is constructed of an arbitrary array of columns. Each
    column can have a different number of rows and can have different data types.
    
    @par Instantiation
    
    The Log object is both an access and a support object, and can
    be created and deleted by the user.
    */
    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************
   /** @brief Struct used for Log object columns */
    struct LogColumnInfo
    {
        StringS  Name;        /**< Name or title of column.*/
        VarTypeS Type;        /**< Data type of column.*/
        StringS  Units;       /**< Expression units of column.*/
        BoolS Siteless;       /**< True if siteless variables (versus multisite variables) are used.*/
    };

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    /** @brief %Object used for storing arbitrary user data */
    class Log : public Object
    {
        public:
            /**
            @par Synopsis
            
            - Log myLog(Name);
            - Log myLog = Name;
            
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
            - ERR0013 - Object not found.
            - ERR0014 - Object does not match type.
            @par Examples
            @code
            Log log1 = "GlobalData";
            log1 = "LocalData1";
            @endcode
            @par See also
            - Object::GetType - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.         
            */
            Log();
            /** See @ref Log() */
            Log( const Object & );
            /** See @ref Log() */
            Log( const Log & );
            /** See @ref Log() */
            explicit Log( const MagicVar & );
            /** See @ref Log() */
            Log( const StringS & );
            /** See @ref Log() */
            Log( const char * );
            /** See @ref Log() */
            ~Log();

            /** See @ref Log() */
            Log & operator= ( const Object & );
            /** See @ref Log() */
            Log & operator= ( const Log & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

            /**
            @par Synopsis
            
            - Log myLog = Log::Find(Name);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler will create from 
                        a string as needed. }
              @endrow
            @endtable
            @par Description
                      
            The Find static method is used to look up a Unison Log based
            on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison Log to look up in the form of a StringS structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable of type Log which will be either invalid or a valid reference to 
                        the requested Log. If the Name parameter matches a Unison object of a 
                        different type than Log\, an invalid object reference will be returned. }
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
            Log log1 = Log::Find("GlobalData");
            @endcode
            @par See also
            - FindObject() function - Look up of an existing object by name.
            */
            static Log Find( const StringS & ); // finds an object by name
	    /** See @ref Find() */
            static Log Find( const char * );    // finds an object by name

            /**
            @par Synopsis
            
            - Log myLog = Log::Create ();
            - Log myLog = Log::Create (Name);
            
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
                      
            The Create method is used to create a Log in the role of support
            object, optionally based on a specified name. Any Unison object created as a
            result of this function will not be saved in the program ASCII source.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Optional name of Log to create in the form of a StringS structured 
                        variable. If the Name parameter is not supplied the Unison version of 
                        the object will be created as a temporary and automatically deleted once 
                        the Log variable goes out of scope. If the name is supplied\, the Unison 
                        Log object will not be automatically deleted so it can be found later. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable of type Log which will be either invalid or a valid reference to 
                        the requested Log. If any error occurs in the creation due to the input 
                        parameters\, an invalid object reference will be returned. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0012 - String already in use.
            @par Examples
            @code
            Log log = Log::Find("GlobalData");
            if (log == UTL_VOID)
             log = Log::Create("GlobalData");
            @endcode
            @par See also
            - Find() function - Look up of an existing Log by name.
            - DeleteObject() function - Delete a support object.
            */
            static Log Create(); // create an anonymous object
	    /** See @ref Create() */
            static Log Create( const StringS & ); // create a named object
	    /** See @ref Create() */
            static Log Create( const char * );    // create a named object

            /**
            @par Synopsis
            
            - StringS myTitle = myLog.GetTitle ();
            
            @par Description
                    
            The GetTitle method returns the optional title string from the
            Log object.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS variable containing a copy of the title string or an empty 
                        string if the title has not been defined. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            @par Examples
            @code
            StringS title = log1.GetTitle();
            @endcode
            @par See also
            - SetTitle() method - setting the title string.
            */
            StringS GetTitle() const;

            /**
            @par Synopsis
            
            - myLog.SetTitle (Str);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Str }
                 @cell{ I }
                 @cell{ Valid string variable. }
              @endrow
            @endtable
            @par Description
                      
            The SetTitle method is used to program the title string on the
            Log object. There is no real limit on the length of the title string.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Str }
                 @cell{ StringS variable containing title string or empty string to clear 
                        the title. If the variable is not valid the method will error. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter.
            @par Examples
            @code
            log1.SetTitle("Global Test Program Data");
            @endcode
            @par See also
            - GetTitle() method - read the Log title.
            */
            void SetTitle( const char* );
	    /** See @ref SetTitle() */
            void SetTitle( const StringS & );

            /**
            @par Synopsis
            
            - int myColumnCount = myLog.GetNumberOfColumns ();
            
            @par Description
                    
            The GetNumberOfColumns method returns the number of defined
            columns on the Log object.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value greater than or equal to zero representing the 
                        number of columns defined on the Log object. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            @par Examples
            @code
            int num_cols = log1.GetNumberOfColumns();
            @endcode
            @par See also
            - GetColumnInfo() method - get configuration information for specified column.
            - SetColumnInfo() method - set configuration information for specified column.
            */
            int            GetNumberOfColumns() const;

            /**
            @par Synopsis
            
            - LogColumnInfo myColumnInfo = myLog.GetColumnInfo (ColIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int ColIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfColumns method. }
              @endrow
            @endtable
            @par Description
                      
            The GetColumnInfo method returns the column configuration
            information for a specified column number.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ColIndex  }
                 @cell{ Integer column number. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ Info }
                 @startcell Single site structure:          
                         - StringS Name - Name or title of column.          
                         - VarTypeS Type - Data type of column.          
                         - #SV_INT - Int variable.          
                         - #SV_UINT - Unsigned variable.          
                         - #SV_FLOAT - Float variable.          
                         - #SV_BOOL - Bool variable.          
                         - #SV_STRING - String variable.          
                         - #SV_PIN - PinML object.          
                         - #SV_ENUM - Enum variable.          
                         - StringS Units - Optional expression units of column. 
                 @endcell
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter.
            @par Examples
            @code
            int num_cols = log1.GetNumberOfColumns();
            for (int ii = 0; ii < num_cols; ii++) {
             LogColumnInfo info = log1.GetColumnInfo(ii);
            }
            @endcode
            @par See also
            - GetNumberOfColumns() method - number of defined columns.        
            - SetColumnInfo() method - set configuration information for specified column. 
            */
            LogColumnInfo GetColumnInfo( int ColIndex ) const;

            /**
            @par Synopsis
            
            - myLog.SetColumnInfo (ColIndex, Info);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int ColIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than or equal to 
                        the value returned from the GetNumberOfColumns method. }
              @endrow
              @startrow
                 @cell{ LogColumnInfo Info }
                 @cell{ I }
                 @cell{ Valid LogColumnInfo. }
              @endrow
            @endtable
            @par Description
                      
            The SetColumnInfo method is used to define a column on the Log
            or change an existing column configuration. To add a column the column index
            should be equal to the number returned from the GetNumberOfColumns method.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ColIndex  }
                 @cell{ Integer column number. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ Info }
                 @startcell Single site structure:          
                         - StringS Name - name or title of column.          
                         - VarTypeS Type - data type of column.          
                         - #SV_INT - Int variable.          
                         - #SV_UINT - Unsigned variable.          
                         - #SV_FLOAT - Float variable.          
                         - #SV_BOOL - Bool variable.          
                         - #SV_STRING - String variable.          
                         - #SV_PIN - PinML object.          
                         - #SV_ENUM - Enum variable. 
                         - StringS Units - optional expression units of column.
                         - BoolS Siteless - false if using M variable, true if using S variable.
                 @endcell
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter.
            @par Examples
            @code
            LogColumnInfo info;
            info.Name = "Operator Name";
            info.Type = SV_STRING;
            info.Siteless = true;
            log1.SetColumnInfo(log1.GetNumberOfColumns(), info);
            @endcode
            @par See also
            - GetNumberOfColumns() method - number of defined columns.        
            - GetColumnInfo() method - get configuration information for specified column.
            */
            void           SetColumnInfo( int                   ColIndex,
                                          const LogColumnInfo& Info );

            /**
            @par Synopsis
            
            - int myRowCount = myLog.GetNumberOfRows (ColIndex);
            - int myRowCount = myLog.GetNumberOfRows (Site, ColIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ SITE Site }
                 @cell{ I }
                 @cell{ Valid SITE value or #NO_SITES. }
              @endrow
              @startrow
                 @cell{ int ColIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfColumns method. }
              @endrow
            @endtable
            @par Description
                      
            The GetNumberOfRows method will return the number of rows on a
            specified column index. For multsite columns the method will return
            the largest number of rows found in the Active sites. The method
            with the Site variable is used to find the number of rows on a
            specific site. For siteless columns the value of the Site variable
            must be #NO_SITES or the method will fault.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Site }
                 @cell{ Site to search in or #NO_SITES to look for site-less data. }
              @endrow
              @startrow
                 @cell{ ColIndex  }
                 @cell{ Integer column number. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer greater than or equal to zero representing the number of rows in 
                        the specified column. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter.
            @par Examples
            @code
            int num_rows = log1.GetNumberOfRows(0);
            @endcode
            @par See also
            - GetNumberOfColumns() method - number of defined columns.        
            - SetValue() method - assign value of a cell.
            - GetValue() method - read value of a cell.
            */
            int      GetNumberOfRows( int ColIndex ) const;
            int      GetNumberOfRows( SITE Site, int ColIndex ) const;

            /**
            @par Synopsis
            
            - int myRow = myLog.FindRow (ColIndex, Value, SITE, Instance);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int ColIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfColumns method. }
              @endrow
              @startrow
                 @cell{ BasicVar Value  }
                 @cell{ I }
                 @cell{ Valid IntS\, UnsignedS\, FloatS\, BoolS\, or StringS value. }
              @endrow
              @startrow
                 @cell{ SITE Site }
                 @cell{ I }
                 @cell{ Valid SITE value or #NO_SITES. }
              @endrow
              @startrow
                 @cell{ int Instance }
                 @cell{ I }
                 @cell{ Integer value greater than zero. }
              @endrow
            @endtable
            @par Description
                      
            The FindRow method is used to find a row index based off a specified cell
            value base on a specified SITE number. If the Site parameter is set to
            #NO_SITES the routine will look for site-less information. Otherwise the
            routine will search in the specified site index of a multisite value. The
            Instance parameter is used to specify and nth instance of the value so
            redundancies can be in the data.@newline
            If the specified conditions are found the method will return that row
            index. Otherwise the routine will return a negative one (-1) indicating
            that the data was not found.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ColIndex  }
                 @cell{ Integer column number. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ Value }
                 @cell{ Value to search for. If the value is not a valid type the method will error. }
              @endrow
              @startrow
                 @cell{ Site }
                 @cell{ Site to search in or #NO_SITES to look for site-less data. }
              @endrow
              @startrow
                 @cell{ Instance }
                 @cell{ Instance of the value to search for. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Row index number where value was found or negative 1 (-1) if it was not found. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter.
            @par Examples
            @code
            int row = log1.FindRow(name_col, "Min");
            @endcode
            @par See also
            - GetNumberOfColumns() method - number of defined columns.
            - GetNumberOfRows() method - number of rows on specific column.
            */
            int FindRow( int ColIndex, const BasicVar &Value, SITE site = NO_SITES, int Instance = 1 ) const;

            /**
            @par Synopsis
            
            - BasicVar myValue = myLog.GetValue (ColIndex, RowIndex);
            - BasicVar myValue = myLog.GetValue (Site, ColIndex, RowIndex);
            - FloatM myValue = myLog.GetFloatValue (ColIndex, RowIndex);
            - FloatM myValue = myLog.GetFloatValue (Site, ColIndex, RowIndex);
            - IntM myValue = myLog.GetIntValue (ColIndex, RowIndex);
            - IntM myValue = myLog.GetIntValue (Site, ColIndex, RowIndex);
            - UnsignedM myValue = myLog.GetUnsignedValue (ColIndex, RowIndex);
            - UnsignedM myValue = myLog.GetUnsignedValue (Site, ColIndex, RowIndex);
            - BoolM myValue = myLog.GetBoolValue (ColIndex, RowIndex);
            - BoolM myValue = myLog.GetBoolValue (Site, ColIndex, RowIndex);
            - PinML myPins = myLog.GetPinValue (ColIndex, RowIndex);
            - StringM myValue = myLog.GetStringValue (ColIndex, RowIndex);
            - StringM myValue = myLog.GetStringValue (Site, ColIndex, RowIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ SITE Site }
                 @cell{ I }
                 @cell{ Valid SITE value or #NO_SITES. }
              @endrow
              @startrow
                 @cell{ int ColIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfColumns method. }
              @endrow
              @startrow
                 @cell{ int RowIndex  }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfRows method for the specified column. }
              @endrow
            @endtable
            @par Description
                      
            The GetValue method is used to read the data in a cell of the
            Log object for a specified column and row. The GetValue method returns a
            BasicVar variable which can be cast up to its representative type. Alternative
            type specific methods are supplied for common types.
                      
            An alternative method for reading a specific site is also supplied for use with
            expression functions (user functions). This alternative will always return a
            site-less variable. When the cell is configured to site-less data the value can
            be read with this method by specifying #NO_SITES for the Site variable.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ColIndex  }
                 @cell{ Integer column number. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ RowIndex }
                 @cell{ Integer row number. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable with copy of the data in the cell. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter.
            @par Examples
            @code
            FloatM value1 = log1.GetValue(value_col, 0);
            @endcode
            @par See also
            - GetNumberOfColumns() method - number of defined columns.
            - GetNumberOfRows() method - number of rows on specific column.
            - SetValue() method - assign value of a cell.
            */
            BasicVar GetValue( int ColIndex, int RowIndex ) const;
            /** See @ref GetValue() */
            FloatM   GetFloatValue( int ColIndex, int RowIndex ) const;
            /** See @ref GetValue() */
            FloatS   GetFloatValue( SITE site, int ColIndex, int RowIndex ) const;
            /** See @ref GetValue() */
            IntM     GetIntValue( int ColIndex, int RowIndex ) const;
            /** See @ref GetValue() */
            IntS     GetIntValue( SITE site, int ColIndex, int RowIndex ) const;
            /** See @ref GetValue() */
            UnsignedM     GetUnsignedValue( int ColIndex, int RowIndex ) const;
            /** See @ref GetValue() */
            UnsignedS     GetUnsignedValue( SITE site, int ColIndex, int RowIndex ) const;
            /** See @ref GetValue() */
            BoolM    GetBoolValue( int ColIndex, int RowIndex ) const;
            /** See @ref GetValue() */
            BoolS    GetBoolValue( SITE site, int ColIndex, int RowIndex ) const;
            /** See @ref GetValue() */
            PinML    GetPinValue( int ColIndex, int RowIndex ) const;
            /** See @ref GetValue() */
            StringM  GetStringValue( int ColIndex, int RowIndex ) const;
            /** See @ref GetValue() */
            StringS  GetStringValue( SITE site, int ColIndex, int RowIndex ) const;

            /**
            @par Synopsis
            
            - myLog.SetValue (ColIndex, RowIndex, Value);
            - myLog.SetValue (Site, ColIndex, RowIndex, Value);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ SITE Site }
                 @cell{ I }
                 @cell{ Valid SITE value or #NO_SITES. }
              @endrow
              @startrow
                 @cell{ int ColIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfColumns method. }
              @endrow
              @startrow
                 @cell{ int RowIndex  }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero. }
              @endrow
              @startrow
                 @cell{ BasicVar Value }
                 @cell{ I }
                 @cell{ Valid BasicVar variable. }
              @endrow
            @endtable
            @par Description
                      
            The SetValue method is used to define the value of a cell on the
            Log object at the specified column and row. The method will accept row values
            greater than the defined number of rows at which the column will allocate
            enough rows to store the value at the defined row index. The interface for the
            value uses BasicVar which is the base class for the IntS, IntM, FloatS, FloatM, 
            UnsignedS, UnsignedM, BoolS, BoolM, StringS, StringS, and PinML.
                      
            It should be noted that a cell is either multi-valued or site-less depending
            upon how the Column was defined in SetColumnInfo. The method will insure the 
            correct usage for the cell configuration (M or S). The optional SITE parameter 
            is used to specify a single site for use with expression functions (user functions) 
            which are automatically iterated by site. This can also be used to program a 
            site-less cell but the Site parameter must to set to #NO_SITES.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Site  }
                 @cell{ Optional SITE value to update a specific site. If the cell is configured
                        as site-less and the Site parameter is not set to #NO_SITES the method
                        will error. } 
              @endrow
              @startrow
                 @cell{ ColIndex  }
                 @cell{ Integer column number. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ RowIndex }
                 @cell{ Integer row number. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ Value }
                 @cell{ BasicVar base class for variable to store. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter.
            @par Examples
            @code
            log.SetValue(value_col, 23, 2nsec);
            @endcode
            @par See also         
            - SetColumnInfo() method - set configuration information for specified column.
            - GetNumberOfColumns() method -number of defined columns.
            - GetValue() method - read value of a cell.
            */
            void     SetValue( int ColIndex, int RowIndex, const BasicVar& Value );
            /** See @ref SetValue() */
            void     SetValue( SITE Site, int ColIndex, int RowIndex, const BasicVar& Value );

            /**
            @par Synopsis
            
            - myLog.Clear (ColIndex, RowIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int ColIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to negative one (-1) and less 
                        than the value returned from the GetNumberOfColumns method. }
              @endrow
              @startrow
                 @cell{ int RowIndex  }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to negative one (-1) and less than the 
                        value returned from the GetNumberOfRows method for the specified column. }
              @endrow
            @endtable
            @par Description
                      
            The Clear method is used to clear data out of the Log object
            before stuffing new information. The interface provides the user with the
            mechanism to clear all data, clear a specific column, clear a specific row, or
            clear a specific cell.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ColIndex }
                 @cell{ Integer column index. Use negative one (-1) to clear all columns of the 
                        specified row index. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ RowIndex }
                 @cell{ Integer row index. Use negative one (-1) to clear all rows of the specified 
                        column index. If the value is out of range the method will error. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter.
            @par Examples
            @code
            log1.Clear(2,4); // clear cell at column 2, row 4
            log1.Clear(3, -1); // clear all rows of column 3
            log1.Clear(-1, 6); // clear all columns of row 6 if defined
            log1.Clear(-1, -1);  // clear all data
            @endcode
            @par See also        
            - GetNumberOfColumns() method - number of defined columns.        
            - GetNumberOfRows() method - number of rows on specific column.
            */
            void Clear( int ColIndex, int RowIndex );


        private:
    };
	/** @} */

    // FUNCTION DECLARATION ****************************************************
    Log CreateLog();
    Log CreateLog( const StringS & );
    Log CreateLog( const char* );

} // namespace UTL
//------------------------------------------------------------------------------

