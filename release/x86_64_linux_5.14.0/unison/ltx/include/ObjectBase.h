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

class Object {
    public:

                        // Administration

        Object(OBJECT_TYPE type = OBJ_NO_TYPE);             // type can be forced with optional type parameter

        explicit Object(const StringS &, OBJECT_TYPE type = OBJ_NO_TYPE); // will lookup a Unison object by name and optionally by type
        Object(const char *, OBJECT_TYPE type);             // will lookup a Unison object by name and optionally by type
        explicit Object(const MagicVar &);                           // initialize with UTL_VOID, etc.
        Object(const char*);
        Object(const Object &);
        ~Object();
                        // Assignment
        Object &operator = (const Object &);
        Object &operator = (const MagicVar &);
        Object &operator = (const char*);
        Object &operator = (const StringS &);               // will lookup a Unison object by name
    

        bool operator == (const Object &) const;
        bool operator == (const MagicVar &) const;
    
        bool operator != (const Object &) const;
        bool operator != (const MagicVar &) const;
    

                        // Services

        OBJECT_TYPE GetType() const;                        // returns the present type of the object

        const StringS GetName() const;                      // will return "" if not valid or object is anonymous


        void Clear();                                       // will reset the Object to empty

        bool Valid() const;                                 // indicates that the object is connected

        void Print() const;                                 // print name and type to cout


        const StringS GetText() const;                      // outputs same text as the stream operator<<
    

        void LockType();                                    // Will lock the type to it's present setting until unlocked

        bool UnlockType();                                  // Will unlock the type if variable is Object. Returns true
                                                            // if unlock was valid.

        bool GetTypeLock() const;                           // Is the type locked? Can be the result of the lock flag
                                                            // or that the variable was not created as a BasicVar.
    

        static Object Find(const StringS & ObjectName);     // finds an object by name
        static Object Find(const char * ObjectName);        // finds an object by name
        static Object Find(const StringS & ObjectName, OBJECT_TYPE Type);   // finds an object by name and type
        static Object Find(const char * ObjectName, OBJECT_TYPE Type);      // finds an object by name and type
    

        static Object Create( OBJECT_TYPE Type);
        static Object Create( const StringS & ObjectName, OBJECT_TYPE  Type);
        static Object Create( const char* ObjectName, OBJECT_TYPE  Type);


        static void Delete( Object& );

            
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


// ***************************************************************************** 
// SiteIter class





class SiteIter {
    public:
                        // Administration

        SiteIter();

        SiteIter(const SiteIter &);

        ~SiteIter();
                        // Unary operators

        SiteIter &operator ++ ();                           // pre increment

        SiteIter &operator -- ();                           // pre increment
    

        operator const SITE * () const;                     // Get the site the iterator is presently pointing to

        SITE GetValue () const;                             // Get the site the iterator is presently pointing to
    
                        // Assignment operators

        SiteIter &operator = (const SiteIter &);
                        // Services

        void Begin();                                       // start iteration at beginning

        void RBegin();                                      // start reverse iteration at end

        bool End() const;                                   // indicates end has been reached

        bool REnd() const;                                  // indicates end has been reached - alias to End()


        const StringS GetText() const;

        friend class Sites;
        friend std::ostream &operator << (std::ostream &, const SiteIter &);
    private:
        hdr_handle HD;
        SiteIter(int) : HD(UTL_HDVOID) { }
};

std::ostream &operator << (std::ostream &, const SiteIter &);

// ***************************************************************************** 
// Sites class


    class Sites : public Object {
    public:
        // Administration


        Sites(SITE = NO_SITES);                             // default and initialization constructor

        Sites(const Sites &);                               // copy constructor

        ~Sites();
    
        // Set operators

        Sites operator + (SITE) const;                // add a site
        Sites operator + (const Sites &) const;       // add sites
        Sites operator - (SITE) const;                // remove a site
        Sites operator - (const Sites &) const;       // remove sites
        Sites operator | (const Sites &) const;       // union sites
        Sites operator & (const Sites &) const;       // intersect sites
    
        // Conditional operators

        bool operator == (SITE) const;                      // compare equal with site
        bool operator == (const Sites &) const;             // compare equal with sites
        bool operator != (SITE) const;                      // compare not equal with site
        bool operator != (const Sites &) const;             // compare not equal with sites
        bool operator < (SITE) const;                       // compare subset with site
        bool operator < (const Sites &) const;              // compare subset with sites
        bool operator <= (SITE) const;                      // compare subset or equal with site
        bool operator <= (const Sites &) const;             // compare subset or equal with sites
        bool operator > (SITE) const;                       // compare superset with site
        bool operator > (const Sites &) const;              // compare superset with sites
        bool operator >= (SITE) const;                      // compare superset or equal with site
        bool operator >= (const Sites &) const;             // compare superset or equal with sites
        // Assignment operators
        // Note: All the assignment operators will fault if called
        //       on the LoadedSites global variable.

        Sites &operator = (SITE);                           // set site, can use NO_SITES to clear set
        Sites &operator = (const Sites &);                  // set sites
        Sites &operator += (SITE);                          // add site
        Sites &operator += (const Sites &);                 // add sites
        Sites &operator -= (SITE);                          // remove site
        Sites &operator -= (const Sites &);                 // remove sites
        Sites &operator |= (const Sites &);                 // remove sites
        Sites &operator &= (const Sites &);                 // remove sites
    
        // Services


        int DisableFailingSites(const BoolM &results);      // disable any sites with false in results

        const BoolM &GetPassingSites() const;               // return true in any enabled sites

        static const Sites GetExpressionSites();            // return expression function sites

        SITE GetLargestSite() const;                        // returns the largest site in class

        int GetNumSites() const;                            // returns number of sites

        bool IsSiteEnabled(SITE) const;                     // test if site is enabled
        SiteIter Begin() const;                       // returns a site iterator for this class pointing to
        // first site.
        SiteIter RBegin() const;                      // returns a site iterator for this class pointing to
        // last site. Intended for reverse iteration.
        friend class SiteIter;
    private:
};

extern Sites ActiveSites;       // Global variable representing active sites.
                                 /*   This variable cannot be modified by the user. To modify active
                                    sites use RunTime.SetActiveSites(). */
extern Sites EnabledSites;      // Global variable representing enabled sites (FlowNode sites).
                                 /*   This variable cannot be modified by the user. */
extern Sites SelectedSites;     // Global variable representing selected sites (per program execution sites).
                                 /*   This variable is normally set by the prober or handler, it cannot be 
                                 modified within the user program. */
extern Sites LoadedSites;       // Global variable representing loaded sites.
                                 /*   This variable cannot be modified by the user. */
extern Sites SuspendedSites;    // Global variable representing suspended sites.
                                 /*   This variable cannot be modified by the user. */

std::ostream &operator << (std::ostream &, const Sites &);
Sites operator + ( SITE lh, SITE rh );
Sites operator + ( SITE lh, const Sites & rh );

}//namespace UTL 


