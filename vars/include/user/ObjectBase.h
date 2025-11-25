#pragma once

#include "UnisonGlobals.h"
#include "StringVars.h"


// ****************************** Unison ***************************************
// ObjectBase.h
// Object base class and site classes.
// ****************************** Unison ***************************************

// ***************************************************************************** 
// Object class. 
// The Object class is the base class for all object access classes.
/** @file
@brief Defines @ref Object_Access "Object Access" structured variables */
/** @defgroup Object_Access Object Access
@{
@ingroup ObjectAccess

The Object class is inherited by all Unison object types. Methods 
described here can be used on any of the Unison objects.
*/

namespace UTL
{

// Forward Declarations
class Adapterboard;
class PinType;
class Bin;
class BinMap;
class DeviceSetup;
class Mask;
class Parameter;
class Sites;
class Spec;
class WaferMap;
class Expression;
class Log;
class OpVar;
class Flow;
class FlowNode;
class SubFlow;
class TestGroup;
class Levels;
class Axis;
class Margin;
class Search;
class BitMap;
class MemoryDescriptor;
class Pattern;
class PatternBurst;
class PatternSetup;
class WaveformTable;
class TimeSet;
class FunctionCall;
class RunTimeCache;
class TestProgram;
class SyncTable;
class SerMap;
class LimitTable;
class LimitStruct;
class DataPlot;
class PlotWS;

std::ostream &operator << (std::ostream &, const Object &);

/** @brief Base class for all UTL Objects */
class Object {
    public:
        /** @defgroup ObjectAccess_INSTANTIATION Instantiation and Initialization
        @{
        @ingroup Object_Access
        */
                        // Administration
        /** 
        Create an object of a specific type, or unspecified by using 
        OBJECT_TYPE::OBJ_NO_TYPE.
         */
        Object(OBJECT_TYPE type = OBJ_NO_TYPE);             // type can be forced with optional type parameter
        /** 
        Will find an object based off specified name and optionally 
        specified type. Will fault if the object is not found.
        The type may be a specific type, or unspecified by using 
        OBJECT_TYPE::OBJ_NO_TYPE.
         */
        explicit Object(const StringS &, OBJECT_TYPE type = OBJ_NO_TYPE); // will lookup a Unison object by name and optionally by type
        /** See @ref Object(const StringS&, OBJECT_TYPE) */
        Object(const char *, OBJECT_TYPE type);             // will lookup a Unison object by name and optionally by type
        /** Instantiate an object reference initialized to a built-in value such as #UTL_VOID */
        explicit Object(const MagicVar &);                           // initialize with UTL_VOID, etc.
        /** See @ref Object(const StringS&, OBJECT_TYPE) */
        Object(const char*);
        /** Instantiate an object reference initialized to the value of another object reference */
        Object(const Object &);
        /** Object reference destructor */
        ~Object();
                        // Assignment
        /** See @ref NNType_Constructors */
        Object &operator = (const Object &);
        /** See @ref NNType_Constructors */
        Object &operator = (const MagicVar &);
        /** See @ref NNType_Constructors */
        Object &operator = (const char*);
        /** See @ref NNType_Constructors */
        Object &operator = (const StringS &);               // will lookup a Unison object by name
        /** @} */
    
        /** @defgroup ObjectAccess_COND Conditional Operators
        @{
        @ingroup Object_Access
    @par Object Conditional Operators
        
    @starttable
      @startrow
         @header{ Operator }
         @header{ Description }
      @endrow
      @startrow
         @cell{ == }
         @cell{ Equal to }
      @endrow
      @startrow
         @cell{ != }
         @cell{ Not equal to }
      @endrow
    @endtable

    @starttable
      @startrow
         @header{ Operator }
         @header{ Description }
         @header{ Synopsis }
      @endrow
      @startrow
         @cell{ == }
         @cell{ Logical equal with a value of the same type. }
         @cell{

               @code bool <Type>::operator== (const <Type>& val) const; @endcode

              }
      @endrow
      @startrow
         @cell{ == }
         @cell{ Logical equal with a built-in value such as #UTL_VOID. }
         @cell{

                @code bool <Type>::operator== (const MagicVar& val) const; @endcode

              }
      @endrow
      @startrow
         @cell{ != }
         @cell{ Logical not-equal with a value of the same type. }
         @cell{

               @code bool <Type>::operator!= (const <Type>& val) const; @endcode

              }
      @endrow
      @startrow
         @cell{ != }
         @cell{ Logical not-equal with a built-in value such as #UTL_VOID. }
         @cell{

               @code bool <Type>::operator!= (const MagicVar& val) const; @endcode

               }
      @endrow
    @endtable

        */
        bool operator == (const Object &) const;
        bool operator == (const MagicVar &) const;
    
        bool operator != (const Object &) const;
        bool operator != (const MagicVar &) const;
        /** @} */
    
        /** @defgroup ObjectAccess_SERVICES Object Access Services
        @{
        @ingroup Object_Access
        */
                        // Services
        /**
        Returns the present type of the object
        */
        OBJECT_TYPE GetType() const;                        // returns the present type of the object
        /**
        Returns the name of the object, such as "myTest".
        
        @par Example
        @code
        StringS thisTest = RunTime.GetActiveTest().GetName();
        @endcode
                
        @sa
        - GetText() - Get the object name with the object type.
        - Print() - Print the object name to cout.
        - operator<<() - Print the object name with the object type to stream
        */
        const StringS GetName() const;                      // will return "" if not valid or object is anonymous

        /**
        Clear out the reference to be empty.
        */
        void Clear();                                       // will reset the Object to empty
        /**
        Return a bool indicating true if the variable points to a valid object.
        */
        bool Valid() const;                                 // indicates that the object is connected
        /**
        Print the object name to cout.
        
        @par Example
        @code
        RunTime.GetActiveTest().Print(); // prints "myTest"
        @endcode
                
        @sa
        - GetName() - Get the object name without the object type.
        - GetText() - returns the object name with the object type.
        - operator<<() - Print the object name with the object type to stream
        */
        void Print() const;                                 // print name and type to cout

        /**
        Returns the object name. The StringS returned is the 
        same as what appears using the stream operator<<(), with the object
        type and the object name, such as "TestGroup(myTest)".
        
        @par Example
        @code
        StringS thisTest = RunTime.GetActiveTest().GetText();
        @endcode
                
        @sa
        - GetName() - Get the object name without the object type.
        - Print() - Print the object name to cout.
        - operator<<() - Print the object name with the object type to stream
        */
        const StringS GetText() const;                      // outputs same text as the stream operator<<
    
        /**
        @par Description
        
        Will lock the basic object to its present type setting until unlocked.
        
        @par See Also
        - UnlockType()
        - GetTypeLock()
        */
        void LockType();                                    // Will lock the type to it's present setting until unlocked
        /**
        @par Description
        
        Will unlock the type if variable is of type Object. Returns true
        if unlock was valid.
        
        @par See Also
        - LockType()
        - GetTypeLock()
        */
        bool UnlockType();                                  // Will unlock the type if variable is Object. Returns true
                                                            // if unlock was valid.
        /**
        @par Description
        
        Return a bool indicating true if the Object type is locked.
        A type lock can be the result of LockType(),
        or that the variable was not created as a basic Object.
        
        @par See Also
        - LockType()
        - UnlockType()
        */
        bool GetTypeLock() const;                           // Is the type locked? Can be the result of the lock flag
                                                            // or that the variable was not created as a BasicVar.
    
        /**
        @par Synopsis
        
        - myObject = Find(ObjectName);             
        - myObject = Find(ObjectName, Type);
        
        @par Description
        
        Finds an existing named object and assigns it to this variable, based off the specified name
        and optionally the specified type. Will set the Object to #UTL_VOID if the specified
        object is not found.
        */
        static Object Find(const StringS & ObjectName);     // finds an object by name
        /** See @ref Find() */
        static Object Find(const char * ObjectName);        // finds an object by name
        /** See @ref Find() */
        static Object Find(const StringS & ObjectName, OBJECT_TYPE Type);   // finds an object by name and type
        /** See @ref Find() */
        static Object Find(const char * ObjectName, OBJECT_TYPE Type);      // finds an object by name and type
    
        /**
        @par Synopsis
        
        - myObject = Create(Type);
        - myObject = Create(ObjectName, Type);
        
        @par Description
        
        Creates a new object of the specified type, optionally with
        an object name. This is not a reference to an existing object.
        
        @par See Also
                
        - Delete() - remove the object created using Create()
        */
        static Object Create( OBJECT_TYPE Type);
        /** See @ref Create() */
        static Object Create( const StringS & ObjectName, OBJECT_TYPE  Type);
        /** See @ref Create() */
        static Object Create( const char* ObjectName, OBJECT_TYPE  Type);

        /**
        @par Description
        
        Delete the object created using Create().
        */
        static void Delete( Object& );
        /** @} */

            
    protected:
        hdr_handle HD;
    
        Object(OBJECT_TYPE, int) {}    // internal
    private:
        const char *SvGuiToolTip() const;
        friend std::ostream &operator << (std::ostream &, const Object &);
};

Object FindObject(const StringS &);
Object FindObject(const char *);
Object FindObject(const StringS &, OBJECT_TYPE);
Object FindObject(const char *, OBJECT_TYPE);

Object GetObject(const StringS &);
Object GetObject(const char *);
Object GetObject(const StringS &, OBJECT_TYPE);
Object GetObject(const char *, OBJECT_TYPE);

Object CreateObject( OBJECT_TYPE );
Object CreateObject( const StringS&, OBJECT_TYPE );
Object CreateObject( const char*,    OBJECT_TYPE );

void DeleteObject( Object& );

/** @} Object_Access */

// ***************************************************************************** 
// SiteIter class

/** @defgroup Site_ITER Site Iterators
@{
@ingroup Sites
        
@par Site Iteration

Any list of sites can be looped through using the SiteIter type. As with any
Structured Variable iterator, the GetValue() BIF returns the site from
the iterator.
        
There are three valid ways you can do the initialization and site loop.
Which you use is dependent upon what you are doing:

    - The first example is best if you intend to use multiple site
    serial site loops of the same Sites configuration. This way you
    initialize the SiteIter once (at the top) and have multiple loops where
    you just tell the SiteIter to reset at the beginning of the loop. This
    can also be used when you are going up and down (there is an RBegin
    method for iterating backwards using decrement).@newline
    Notice the pre-increment versus post increment, it is slightly faster 
    with pre-increment on classes.
    
    @code
Sites SavedSites = ActiveSites;
SiteIter site_iter = SavedSites.Begin();
for (; !site_iter.End(); ++site_iter) {
    // per-site actions
}

// another loop of the same sites
for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
    // per-site actions
}

// another loop of the same sites, in reverse order
for (site_iter.RBegin(); !site_iter.REnd(); --site_iter) {
    // per-site actions
}
    @endcode
            
    - The second example is best if you intend to use multiple
    site loops with different Sites configurations. For example if you
    wanted to re-use the SiteIter for two loops of ActiveSites.

    @code
SiteIter site_iter;
for (site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter) {
    // Active sites per-site actions
}
for (site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter) {
    // More active sites per-site actions
}
    @endcode

	- The last example takes the least amount of lines so it is preferred for small sub-routines to keep them small.

    @code
for (SiteIter site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter) {
    @endcode

@par Site Activation

It may often be the case that the reason for looping through sites is 
to perform a test or other hardware activity on one site at a time.
This may be due to sharing hardware across sites, preventing
site-to-site crosstalk, etc. The RunTime.SetActiveSites() BIF is used
to set the  active site within the loop, and to restore the original
active sites when done.

@code
Sites SavedSites = ActiveSites;
SiteIter site_iter;
SITE current_site;
for (site_iter = SavedSites.Begin(); !site_iter.End(); ++site_iter) {
	current_site = site_iter.GetValue();// GetValue returns the current SITE
	RunTime.SetActiveSites(current_site);
    // perform the per-site activities here:
    IO.Print(IO.Stdout, "Site now is %d\n", IntS(site_iter.GetValue()));
    
}
RunTime.SetActiveSites(SavedSites);
@endcode
						            
*/



/** @brief Sites iterator */
class SiteIter {
    public:
                        // Administration
        /**
        @starttable
          @startrow
             @header{ Synopsis }
             @header{ Description }
          @endrow
          @startrow
             @cell{ SiteIter::SiteIter();   }
             @cell{ Instantiates an iterator and leaves it non-initialized.
                    The initialization must be performed by the assignment operator. }
          @endrow
        @endtable

        @par See Also

        - @ref Type_Iter_Const "Array Iterator Constructors"
        */
        SiteIter();
        /**
        @starttable
          @startrow
             @header{ Synopsis }
             @header{ Description }
          @endrow
          @startrow
             @cell{ SiteIter::SiteIter(const SiteIter&amp; iter); }
             @cell{ Instantiates an iterator and initializes it from an iterator of the same type. }
          @endrow
        @endtable

        @par See Also

        - @ref Type_Iter_Const "Array Iterator Constructors"
        */
        SiteIter(const SiteIter &);
        /**
        @starttable
          @startrow
             @header{ Synopsis }
             @header{ Description }
          @endrow
          @startrow
             @cell{ ~SiteIter(); }
             @cell{ Iterator destructor. }
          @endrow
        @endtable

        @par See Also

        - @ref Type_Iter_Const "Array Iterator Constructors"
        */
        ~SiteIter();
                        // Unary operators
        /**
        @starttable
          @startrow
             @header{ Operator }
             @header{ Description }
          @endrow
          @startrow
             @cell{ ++ }
             @cell{ Iterator pre-increment. }
          @endrow
        @endtable

        @par See Also

        - @ref Type_Iter_Traversal "Array Iterator Traversal"
        */
        SiteIter &operator ++ ();                           // pre increment
        /**
        @starttable
          @startrow
             @header{ Operator }
             @header{ Description }
          @endrow
          @startrow
             @cell{ -- }
             @cell{ Iterator pre-decrement. }
          @endrow
        @endtable

        @par See Also

        - @ref Type_Iter_Traversal "Array Iterator Traversal"
        */
        SiteIter &operator -- ();                           // pre increment
    
        /**
        @starttable
          @startrow
             @header{ Operator }
             @header{ Description }
          @endrow
          @startrow
             @cell{ * }
             @cell{ Get the site the iterator is presently pointing to. }
          @endrow
        @endtable
        */
        operator const SITE * () const;                     // Get the site the iterator is presently pointing to
        /**
        @starttable
          @startrow
             @header{ Operator }
             @header{ Description }
          @endrow
          @startrow
             @cell{ GetValue }
             @cell{ Get the site the iterator is presently pointing to. }
          @endrow
        @endtable
        */
        SITE GetValue () const;                             // Get the site the iterator is presently pointing to
    
                        // Assignment operators
        /**
        @starttable
          @startrow
             @header{ Synopsis }
             @header{ Description }
          @endrow
          @startrow
             @cell{ SiteIter &amp;::%operator =  (const SiteIter&amp;); }
             @cell{ Copy another iterator of the same type. }
          @endrow
        @endtable

        @par See Also

        - @ref Type_Iter_Const "Array Iterator Constructors"
        */
        SiteIter &operator = (const SiteIter &);
                        // Services
        /**
         @starttable
          @startrow
             @header{ Synopsis }
             @header{ Description }
          @endrow
          @startrow
             @cell{ SiteIter::Begin (); }
             @cell{ Sets the iterator ready to iterate through all sites. }
          @endrow
        @endtable

        @par See Also

        - @ref Type_Iter_Traversal "Array Iterator Traversal"
        - RBegin() - iteration starts at the last site
        - End() - true when last site is reached
        */
        void Begin();                                       // start iteration at beginning
        /**
         @starttable
          @startrow
             @header{ Synopsis }
             @header{ Description }
          @endrow
          @startrow
             @cell{ SiteIter::RBegin (); }
             @cell{ Sets the iterator ready to iterate through all sites in reverse order. }
          @endrow
        @endtable
                  
        @par Example
                  
        @code
// loop of sites, in reverse order
for (site_iter.RBegin(); !site_iter.REnd(); --site_iter) {
    // per-site actions
}
        @endcode

        @par See Also

        - @ref Type_Iter_Traversal "Array Iterator Traversal"
        - Begin() - start iteration at the beginning of the sites
        - REnd() - true when first site is reached
        */
        void RBegin();                                      // start reverse iteration at end
        /**
         @starttable
          @startrow
             @header{ Synopsis }
             @header{ Description }
          @endrow
          @startrow
             @cell{ bool SiteIter::End () const;   }
             @cell{ Returns <i>true</i> if the iterator has reached the end position. }
          @endrow
        @endtable

        @par See Also

        - @ref Type_Iter_Traversal "Array Iterator Traversal"
        - Begin() - start iteration at the beginning of the sites
        - REnd() - use with RBegin(), true when first site is reached
        */
        bool End() const;                                   // indicates end has been reached
        /**
         @starttable
          @startrow
             @header{ Synopsis }
             @header{ Description }
          @endrow
          @startrow
             @cell{ bool SiteIter::REnd () const;   }
             @cell{ Returns <i>true</i> if the iterator has reached the end position. }
          @endrow
        @endtable
                  
        @par Example
                  
        @code
// loop of sites, in reverse order
for (site_iter.RBegin(); !site_iter.REnd(); --site_iter) {
    // per-site actions
}
        @endcode

        @par See Also

        - @ref Type_Iter_Traversal "Array Iterator Traversal"
        - RBegin() - iteration starts at the last site
        - End() - use with Begin(), true when last site is reached
        */
        bool REnd() const;                                  // indicates end has been reached - alias to End()

        /**
        Returns the Site name. The StringS returned is the 
        same as what appears using the stream operator<<(), such as
        "SITE_1".
        
        @par Example
        @code
        for( SiteIter sp = ActiveSites.Begin(); !sp.End(); ++sp)
        {
          BoolS error;
          // ...
          if (error) {
              StringS errorMsg = "Error on site "+sp.GetText();
              // ...
              }
        }
        @endcode
                
        @sa
        
        - Print() - Print the object name to cout.
        - operator<<() - Print the object name to stream
        */
        const StringS GetText() const;

        friend class Sites;
        friend std::ostream &operator << (std::ostream &, const SiteIter &);
    private:
        hdr_handle HD;
        SiteIter(int) : HD(UTL_HDVOID) { }
};
/** 
The << operator prints the #SITE.

For example,
@code
SiteIter site_iter = ActiveSites.Begin();
for ( ; !site_iter.End(); ++site_iter) {
    std::cout << "Site is " << site_iter << std::endl;
}
@endcode
This produces a message like
@code
Site is SITE_1
@endcode
*/
std::ostream &operator << (std::ostream &, const SiteIter &);
/** @} Site_ITER */

// ***************************************************************************** 
// Sites class

/** @defgroup Site_ACCESS Sites Access
@{
@ingroup Sites

#Sites are containers of values of the enumeration type #SITE.

@par Printing SITEs

The SiteIter types can be printed directly using std::cout. For example,
@code
SiteIter site_iter = ActiveSites.Begin();
for ( ; !site_iter.End(); ++site_iter) {
    std::cout << "Site is " << site_iter << std::endl;
}
@endcode
This produces a message like
@code
Site is SITE_1
@endcode

The #SITE type cannot be printed directly using IO.Print(). However, it is
possible to cast a #SITE as an IntS, then print that. For example,
@code
for ( site_iter.Begin(); !site_iter.End(); ++site_iter) {
    IO.Print(IO.Stdout, "Site now is %d\n", IntS(site_iter.GetValue()));
}        
@endcode
This produces a message like
@code
Site now is 1
@endcode
*/
    /** @brief Sites object */
    class Sites : public Object {
    public:
        // Administration
        /** @defgroup Sites_INSTANTIATION Sites Instantiation and Initialization
        @{
        @ingroup Site_ACCESS
        */
        /**
        @par Description
        
        Default and initialization constructor.
        */
        Sites(SITE = NO_SITES);                             // default and initialization constructor
        /**
        @par Description
        
        Copy constructor.
        */
        Sites(const Sites &);                               // copy constructor
        /**
        @par Description
        
        Default destructor.
        */
        ~Sites();
        /** @} */
    
        // Set operators
        /** @defgroup Sites_OPERATORS Sites Set Operators
        @{
        @ingroup Site_ACCESS

        @starttable
            @startrow
             @header{ Operator }
             @header{ Description }
             @header{ Synopsis }
          @endrow
          @startrow
             @cell{ + }
             @cell{ add a site to the set of Sites }
             @cell{ Sites operator + (SITE) const; }
          @endrow
          @startrow
             @cell{ + }
             @cell{ add a set of sites to Sites }
             @cell{ Sites operator + (const Sites &) const; }
          @endrow
          @startrow
             @cell{ - }
             @cell{ remove a site from the set of Sites }
             @cell{ Sites operator - (SITE) const; }
          @endrow
          @startrow
             @cell{ - }
             @cell{ remove a set of sites from the set of Sites}
             @cell{ Sites operator - (const Sites &) const; }
          @endrow
        @endtable
        */
        Sites operator + (SITE) const;                // add a site
        Sites operator + (const Sites &) const;       // add sites
        Sites operator - (SITE) const;                // remove a site
        Sites operator - (const Sites &) const;       // remove sites
        Sites operator | (const Sites &) const;       // union sites
        Sites operator & (const Sites &) const;       // intersect sites
        /** @} */
    
        // Conditional operators
        /** @defgroup Sites_COND Sites Conditional Operators
        @{
        @ingroup Site_ACCESS
        
        These operators all compare the set of Sites against another
        Sites variable or against a single Site. All return a single
        boolean value true if the condition is met.

        @starttable
            @startrow
             @header{ Operator }
             @header{ Description }
          @endrow
          @startrow
             @cell{ == }
             @cell{ Sites is the same as the right hand side site or Sites }
          @endrow
          @startrow
             @cell{ != }
             @cell{ Sites is not equal to the right hand side site or Sites }
          @endrow
          @startrow
             @cell{ < }
             @cell{ Sites is a subset of the right hand side site or Sites }
          @endrow
          @startrow
             @cell{ <= }
             @cell{ Sites is a subset of or equal to the right hand side site or Sites }
          @endrow
          @startrow
             @cell{ > }
             @cell{ Sites is a superset of the right hand side site or Sites }
          @endrow
          @startrow
             @cell{ >= }
             @cell{ Sites is a superset of or equal to the right hand side site or Sites }
          @endrow
        @endtable
        */
        /** Compare equal with right hand side site */
        bool operator == (SITE) const;                      // compare equal with site
        /** Compare equal with right hand side sites */
        bool operator == (const Sites &) const;             // compare equal with sites
        /**  Compare not equal with right hand side site */
        bool operator != (SITE) const;                      // compare not equal with site
        /** Compare not equal with right hand side sites */
        bool operator != (const Sites &) const;             // compare not equal with sites
        /** Compare subset with site */
        bool operator < (SITE) const;                       // compare subset with site
        /** Compare subset with sites */
        bool operator < (const Sites &) const;              // compare subset with sites
        /** Compare subset or equal with site */
        bool operator <= (SITE) const;                      // compare subset or equal with site
        /** Compare subset or equal with sites */
        bool operator <= (const Sites &) const;             // compare subset or equal with sites
        /** Compare superset with site */
        bool operator > (SITE) const;                       // compare superset with site
        /** Compare superset with sites */
        bool operator > (const Sites &) const;              // compare superset with sites
        /** Compare superset or equal with site */
        bool operator >= (SITE) const;                      // compare superset or equal with site
        /** Compare superset or equal with sites */
        bool operator >= (const Sites &) const;             // compare superset or equal with sites
        /** @} */
        // Assignment operators
        // Note: All the assignment operators will fault if called
        //       on the LoadedSites global variable.
        /** @defgroup Sites_ASSIGN Sites Assignment Operators
        @{
        @ingroup Site_ACCESS
                
        @par Sites Assignment Operators

        These assignment operators set the value of the Sites set, or add or remove sites from it.
                
        @starttable
            @startrow
             @header{ Operator }
             @header{ Description }
          @endrow
          @startrow
             @cell{ = }
             @cell{ Set Sites equal to a specific #SITE or to another Sites set\, can use SITE::NO_SITES to clear set. }
          @endrow
          @startrow
             @cell{ += }
             @cell{ Add a #SITE or sites to the Sites set. }
          @endrow
          @startrow
             @cell{ -= }
             @cell{ Remove a #SITE or sites from the Sites set. }
          @endrow
        @endtable

        */
        /** Set Sites equal to a specific #SITE, can use SITE::NO_SITES to clear set. */
        Sites &operator = (SITE);                           // set site, can use NO_SITES to clear set
        /** Set Sites equal to another Sites set */
        Sites &operator = (const Sites &);                  // set sites
        /** Add a #SITE to the Sites set */
        Sites &operator += (SITE);                          // add site
        /** Add sites to the Sites set. */
        Sites &operator += (const Sites &);                 // add sites
        /** Remove a #SITE from the Sites set. */
        Sites &operator -= (SITE);                          // remove site
        /** Remove sites from the Sites set. */
        Sites &operator -= (const Sites &);                 // remove sites
        /** Unison sites from the Sites set. */
        Sites &operator |= (const Sites &);                 // remove sites
        /** Intersect sites from the Sites set. */
        Sites &operator &= (const Sites &);                 // remove sites
        /** @} */
    
        // Services
        /** @defgroup Sites_CTL Sites Info and Controls
        @{
        @ingroup Site_ACCESS
        */
        /**
        @par Synopsis
        
        - int DisableFailingSites (BResults);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ BoolM BResults }
             @cell{ I }
             @cell{ Valid BoolM variable. }
          @endrow
        @endtable

        @par Description
                  
        The DisableFailingSites method removes sites based on values in
        the specified BoolM input variable. The method works on active
        sites only. If the boolean for a site is false the method
        removes that site from this Sites variable. The method will
        return the number of sites that were removed by the call.

        For direct manipulation of the sites look at the operator=(),
        operator+=(), and operator-=() methods.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ BResults }
             @cell{ Any value equal to <i><b>false</b></i> will cause the site in that position to be removed from the list. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Integer value representing the number of sites that were disabled from the call. }
          @endrow
        @endtable

        @par Context

        Not supported if executed directly on the #EnabledSites, #ActiveSites,
        #SelectedSites, or #LoadedSites global variables.

        @par Examples
                  
        @code
BoolM result = MyTestFunction(); // some arbitrary user function
Sites my_sites(ActiveSites);
int failCount = my_sites.DisableFailingSites(result);
RunTime.SetActiveSites(my_sites);
        @endcode

        @par See Also

        - operator=() method - direct assignment of sites.

        - operator+=() method - add specified sites.

        - operator-=() method - remove specified sites.

        - GetPassingSites() method - read sites into a variable.

        */
        int DisableFailingSites(const BoolM &results);      // disable any sites with false in results
        /**
        @par Synopsis
        
        - BoolM GetPassingSites ();

        @par Description
                
        The GetPassingSites method will return a BoolM variable with a
        false set into every site that is disabled and a true set into every site that
        is enabled.
                
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ BoolM variable representing the present enabling of the Sites class. }
          @endrow
        @endtable

        @par Errors
        No errors apply.

        @par Examples 

        @code
BoolM res = ActiveSites.GetPassingSites();
if (res.AnyEqual(false)) {
}
        @endcode

        @par See Also

        - DisableFailingSites() method - disable sites based off variable.
        */
        const BoolM &GetPassingSites() const;               // return true in any enabled sites
        /**
        @par Synopsis
        
        - Sites GetExpressionSites ();

        @par Description
                
        The GetExpressionSites method will return a Sites class
        representing the active sites during the execution of an expression function.
        An expression function is a function that is called via the execution of an expression
        in the various Unison objects. This method is a static method so it can be
        called on any Sites object or called using the Sites class scoping (I.E.
        Sites::GetExpressionSites).
                
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Sites class representing the sites during an expression function execution. }
          @endrow
        @endtable

        @par Examples
                  
        @code
Sites expr_sites = ActiveSites.GetExpressionSites();
        @endcode
        */
        static const Sites GetExpressionSites();            // return expression function sites
        /**
        @par Synopsis
        
        - SITE GetLargestSite ();

        @par Description
                
        The GetLargestSite method will return the largest site defined
        within a Sites object.
                
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ #SITE enumerated value representing the largest site enabled in the object. }
          @endrow
        @endtable

        @par Examples
                  
        @code
SITE largest_loaded = LoadedSites.GetLargestSite();
        @endcode

        @par See Also

        - IsSiteEnabled() method.
        */
        SITE GetLargestSite() const;                        // returns the largest site in class
        /**
        @par Synopsis
        
        - int GetNumSites() const;

        @par Description

        Returns number of sites      
        */
        int GetNumSites() const;                            // returns number of sites
        /**
        @par Synopsis
        
        - bool IsSiteEnabled(SITE) const; 

        @par Description

        Returns true if the site is enabled.     
        */
        bool IsSiteEnabled(SITE) const;                     // test if site is enabled
        /** See @ref SiteIter::Begin() */
        SiteIter Begin() const;                       // returns a site iterator for this class pointing to
        // first site.
        /** See @ref SiteIter::RBegin() */
        SiteIter RBegin() const;                      // returns a site iterator for this class pointing to
        // last site. Intended for reverse iteration.
        friend class SiteIter;
        /** @} */
    private:
};

extern Sites ActiveSites;       ///< Global variable representing active sites.
                                 /**<   This variable cannot be modified by the user. To modify active
                                    sites use RunTime.SetActiveSites(). */
extern Sites EnabledSites;      ///< Global variable representing enabled sites (FlowNode sites).
                                 /**<   This variable cannot be modified by the user. */
extern Sites SelectedSites;     ///< Global variable representing selected sites (per program execution sites).
                                 /**<   This variable is normally set by the prober or handler, it cannot be 
                                 modified within the user program. */
extern Sites LoadedSites;       ///< Global variable representing loaded sites.
                                 /**<   This variable cannot be modified by the user. */
extern Sites SuspendedSites;    ///< Global variable representing suspended sites.
                                 /**<   This variable cannot be modified by the user. */

std::ostream &operator << (std::ostream &, const Sites &);
Sites operator + ( SITE lh, SITE rh );
Sites operator + ( SITE lh, const Sites & rh );

}//namespace UTL 

/** @} Site_ACCESS */

