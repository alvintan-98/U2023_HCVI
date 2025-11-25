//
// Copyright (C) LTX-Credence A Division of XCerra 2016
//               ALL RIGHTS RESERVED
//
// Author: Pete Reiter
// Module: Device.hxx
#pragma once
#include "BaseSharedObject.hxx"
#include "symtab.hxx"
#include "array_typedefs.hxx"
#include "Chrptr1dArray.hxx"
#include "SiteSegmentMap.hxx"
#include <set>
#include <iosfwd> // forward declare ostream

#include "PinType.hxx" // note: not directly needed, but needed indirectly by lots of cxx files

const int NO_TESTER_CHANNEL = -1;

class Connection;
class EVO_SetupConnection;
namespace UTL {
    class PinM;
}
class EV_Pgid;

enum res_per_site {RESOURCE_PER_SITE = 0, RESOURCE_RELAYED, RESOURCE_SHARED};

//
// This is the per-site resource specification for a pin. It contains the string that was specified
// in the ascii syntax and the unison resource ID that was found for that pin.
class TsCh : public BaseSharedObject
{
public:
    TsCh();
    ~TsCh();

    bool        PutTC(const char *tc);  // store the ascii syntax for the resource
    int         GetTC() const;          // get the unison resource number
    void        GetSlotAndChannel(int& slot, int& channel) const; // lookup slot and channel in the resource manager

    // GetTCStr will get you the substituted resource if @Slot syntax was used, GetAsciiTCStr
    // will get the original string specified in the adapterboard. If @syntax was not used, they
    // will be the same thing.
    const char* GetTCStr() const;
    const char* GetAsciiTCStr() const;

    // Convert the resource string that the user entered to an actual resource
    bool ValidateTCInput(const Connection *conn = 0, const BaseSymbol *lb = NULL,
                         const char *pinName = NULL, ev_SiteNumber site = 1,
                         bool ShowErrors = TRUE);
private:
    sm_chrptr TesterChannelStr; // String representation of the tester channel for use with the tools.
    int       TesterChannel;    // Resource ID. 
    void SetTCStr(const char *str);
};

//
// This is the container that holds the per-site tester channels for a pin. It used to be that we supported
// more than one Connection object per pin. Now there is only one.
class Connection
   : public BaseSharedObject
{
public:
    Connection(const char *name = "");
    Connection(const Connection& column);
    ~Connection();

    int GetResource() const;               // one of RESOURCE_PER_SITE, RESOURCE_RELAYED, RESOURCE_SHARED
    void SetResource(int which = 0);

    const char* GetSetup();                // deprecated
    void PutSetup(EVO_SetupConnection *);  // deprecated

    // connection name - I think it's only used for ascii i/o
    void PutName(const char *name);
    const char* GetName() const { return (Name.GetString()); }
    SharedString* GetNameSharedString() { return (&Name); }

    void PutPgid(int pgid); // store the Pgid for this connection
    int GetPgid() const;    // get the Pgid for this connection

    TsCh* ObtainTsCh(int which);     // get the TsCh pointer, create if not found
    TsCh* GetTsCh(int which) const;  // get the TsCh pointer, NULL if not found
    void InsertTsCh(int which);
    bool DeleteTsCh(int which);

    // Wrappers for TsCh functions
    bool PutTC(const char *tc, ev_SiteNumber = 1, BaseSymbol *parent = NULL);
    const char* GetTCStr(ev_SiteNumber = 1) const;
    const char* GetAsciiTCStr(ev_SiteNumber site = 1) const;
    int GetTC(ev_SiteNumber = 1) const;
    int GetMaxTCSite() const;
    void GetSlotAndChannel(int& slot, int& channel, ev_SiteNumber site = 1) const;
    bool ValidateTCInput(const BaseSymbol *parent = NULL, const char *pinName = NULL, bool ShowErrors = TRUE);

    // get/set comma separated instrument names
    std::string GetInstrumentNames(bool installedOnly = false) const;
    bool        SetInstrumentNames(const char *names, bool checkErrors = false);

    int         GetNumInstruments() const { return (instrumentNames.LargestDefined() + 1); }
    const char* GetInstrumentName(int index) const;

    // return resource type ID if installed instrument, UTL_INVALID_RESOURCE_TYPE otherwise
    int         GetInstrumentType(int index) const;
    bool        ValidateInstrument(int rsrc, const char *tc, const BaseSymbol *lb) const;

private:
    SharedString Name;
    int Resource;                   // Resource/site
    int Pgid;                       // The EVO_Pin Pgid
    BaseSymbolPtr Setup;            // pointer to the setup object
    TsChArray      tsch;            // TsCh site array
    ShmStringArray instrumentNames; // instrument names
    IntArray       instrumentIDs;   // resource type IDs of instrumentNames

    void AddInstrument(const char *name);
    bool CompatibleInstruments(const std::vector<std::string>& namelist, const char *names);
};

//
// enVision pin group container
class EVO_PinGroup
   : public BaseSymbol
{
public:
    EVO_PinGroup(const char *name);
    EVO_PinGroup();
    EVO_PinGroup(const EVO_PinGroup&);
    ~EVO_PinGroup();
    int GetGroupID();
    EVO_PinGroupExpr* GetExpr();

private:
    EVO_PinGroupExprPtr PinExpr;
    EVO_PinGroupExprPtr HiddenExpr;     // used to insure group pgid always appears as a pin group pgid.
    virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0,
                                const char *selector = NULL) const;
    virtual ExprPtr Lookup__vtl(char *aa = NULL, char *bb = NULL, char *cc = NULL, char *dd = NULL, char *ee = NULL);
};

//
// This is the pin object in the adapterboard. It contains a Connection, which is the container
// for the per-site resources.
class PackagePin
   : public BaseSharedObject
{
public:
    PackagePin(BaseSymbol *parent, int index);
    PackagePin(const PackagePin& package_pin, BaseSymbolPtr parent);
    ~PackagePin();

    BaseSymbol* GetParent() const { return (Parent.dref()); } // Loadboard containing this package pin
    //
    // Wrappers for Connection class
    int GetTC(ev_SiteNumber = 1) const;
    const char* GetTCStr(ev_SiteNumber = 1) const;
    void GetSlotAndChannel(int& slot, int& channel, ev_SiteNumber site = 1) const;
    void PutPgid(int pgid, int which = 0); // pgid of the EVO_Pin for this PackagePin
    int GetPgid(int which = 0) const;
    bool ValidateTCInput(bool ShowErrors = TRUE);
    SharedString* GetNameSharedString(int which = 0);

    //
    // Set/Get for object members
    void PutXYpos(int xpos, int ypos);
    int GetXpos() const;
    int GetYpos() const;
    void PutPPID(const char *ppid);            // ppid string in the adapterboard object
    const char* GetPPID() const;
    void PutShapeNumber(int shape);
    int GetShapeNumber() const;
    bool PutComment(const char *the_str);
    const char* GetComment(void) const;
    //
    // EVO_Pin
    void PutPin(const char *name);              // Add this packagePin to the named EVO_Pin object
    int GetPackagePinIndex() const;
    const char* GetPinName(int notused = 0) const; // returns name of the EVO_Pin object
    void SetAsActivePackagePin();               // Flag this package pin as the active instance in the EVO_Pin object
    EVO_Pin* GetPinPtr() const;                 // Get the EVO_Pin object for this pin
    //
    // PinType
    bool PutPinType(const char *type);          // Assign a pin type by name
    bool PutPinType(BaseSymbol *type);          // Assign a pin type by pointer
    const char* GetPinType() const;             // Name of PinType
    const BaseSymbol* GetPinTypePtr() const;    // EVO_PinType*
    //
    // Loadboard
    int GetIndex() const;                       // This PackagePin's index within the Loadboard packagePin array
    Connection* GetConnection(int dummy = 0) const;
    //
    // Deprecated
    void InsertConnection(int) const {}         // There is only one connection
    int GetNumConnections() const { return 1; };// There is only one connection

private:
    BaseSymbolPtr Parent;  // Loadboard to which this packagePin belongs
    BaseSymbolPtr Pin;     // EVO_Pin object to which this packagePin belongs
    int Pgid;              // The EVO_Pin Pgid, cached for convenience
    int Index;             // The Loadboard array index for this packagepin
    int PackagePinIndex;   // The PackagePin position in PackagePinArray of EVO_Pin
    // Members of the object
    sm_chrptr PPID;        // the Package Pin ID of the pin
    int Xpos;              // Screen position information
    int Ypos;
    int ShapeNumber;       // Is it a square, or a round pin
    BaseSymbolPtr Type;    // EVO_PinType for this package pin
    sm_chrptr my_comment;
    ConnectionPtr connection; // Array of TsCh objects per site
};

//
// This is the Unison Pin object. It is different from packagepin in that it spans multipler
// adapterboards. EVO_Pin contains an array of all of the package pins for this pin.
// The ActivePackagePinIndex is an index into the array of the packagepin for the currently
// active adapterboard, or it can be -1 if the EVO_Pin is not in the currently active adapterboard.
class EVO_Pin
   : public BaseSymbol
{
public:
    EVO_Pin(const char *name = NULL, PackagePin *package_pin = NULL, SharedString *ss = NULL);
    EVO_Pin(const EVO_Pin& pin, PackagePin *package_pin = NULL);
    ~EVO_Pin();

    int GetPinNumber(int not_used = 0) const; // this is the pgid in int form

private:
    ExprPtr Pin;              // This expression is of type EXPR_PIN, and contains the pgid (there is only one)
    ExprPtr Lookup__vtl(char*, char*, char*, char*, char*);
    virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0,
                                const char *selector = NULL) const;
    bool PutPinNumber(int number); // assign the pgid to the pin
    const Expr* GetPinExpr() const { return (Pin.dref()); }
};

class VNamePool;
class RALPin;
class Loadboard : public BaseSymbol
{
public:
    enum pg_type {PG_UNION, PG_DIFF};

    Loadboard(const char *name);
    Loadboard();
    Loadboard(const Loadboard& lb);
    ~Loadboard();

    int GetGroupID() const; // get the pgid for a pin group with all of the pins in this loadboard
    //
    // API to manage the array of package pins in this loadboard
    const PackagePin* GetPin(int index) const;
    PackagePin* GetPin(int index, bool is_pgid = false); // get the package pin, if is_pgid is true it gets it from the EVO_Pin object
    bool PinIsInLoadboard(EVO_Pin *pin) const;
    bool PinIsInLoadboard(int pin_pgid) const;
    PackagePin* GetPin(EVO_Pin *pin);
    PackagePin* AllocPin(); // create a new package pin in the loadboard
    void SetPackagePinPgid (int pin_pgid, const PackagePin* packagePin); // set the map from pgid to packagepin
    void DelPin(int which); // remove package pin from this loadboard, but currently does not delete it.
    int NumOfPins() const;  // misnamed, this is actually the upper bound of the pin array, which could have empty slots
    //
    // Background stuff, this is mainly for display purposes in package tool
    void  ChangeBackInt(int which, int where, int data);
    int AllocBack();
    int GetNumBackInt(int ii) const;
    int GetBackInt(int ii, int jj) const;
    void ChangeBackStr(int which, const char *str);
    const char* GetBackStr(int which) const;
    int NumOfBacks() const;
    void DelBack(int which);

    //
    // API for managing serialization maps
    enum UIEvent {STRUCTURE_CHANGED, VALUE_CHANGED, CACHE_CHANGED };
    UTL_SerMap* GetSerMap(int index) const;
    UTL_SerMap* GetSerMap(const char *name) const;
    UTL_SerMap* GetSerMapAndId(const char *sermapName, int& id) const;

    // Insert the given sermap at the given index, moves all existing serialmaps down 1 slot.
    // If given sermap is NULL, a new sermap is created. Returns the sermap.
    UTL_SerMap* InsertSerMap(int index, UTL_SerMap *sermap = NULL);

    // Append given sermap at the end of the list.
    // If given sermap is NULL, a new sermap is created. Returns the sermap.
    UTL_SerMap* AppendSerMap(UTL_SerMap *sermap = NULL);

    // Delete the given Sermap and squeeze its entry out of the sermap array.
    void DeleteSerMap(int index);
    int NumOfSerMaps() const;

    static void RetryLoadingSerMaps();

    // API for managing calibration factors
    int AllocTCCalRow();                                       // ask for a new row, will return row position
    void SetTCCalRowChan(int row, int tester_channel, const char *str = NULL); // stuff the tester channel field
    void SetTCCalRow(int row, const char *str);                // stuff the new string back in or deal with the expression directly
    int GetTCCalRowChan(int row) const;                        // will return tester channel or -1
    const char* GetTCCalRowChanName(int row) const;            // will return the name of the test channel or NULL
    const Expr* GetTCCalRow(int row) const;                    // will return expression or NULL if not allocated
    Expr* AllocTCCalRowExpr(int row);                          // will generate an expression if it's note there yet
    void DeleteTCCalRow(int row);                              // will blast the row out of the arrays
    void ZapTCCalRowChan(int row);                             // will clear tester channel field for given row
    void ZapTCCalRow(int row);                                 // will clear expression field for given row
    int NumTCCalRow() const;                                   // returns the number of TC calibration rows
    bool GetValidCalFactor(int tc, double& offset) const;      // returns false when factor is not in Adapterboard
    void SetCalFactors(const int tc, const float offset); // tester channel's offset, offset in seconds
    //
    // Validation for duplicate tester channel assignments
    int IsTCUsed(const char *tc, std::ostream &out) const;
    int ReportDupTCAssignment(EVC_HeaderType header_type = EVC_HEADER_ON) const;
    //
    // Instance Map API
    bool HasInstances() const;                                        // True if the instance map is not empty
    int GetInstanceCount() const;                                     // Return number of instances defined
    int AddSiteRange(int row, std::string const& siteRange);    // Append a new site range, return the index        
    void SetSiteRange(int row, int column, std::string const& siteRange); // Write site range value

    void AddInstance(std::string const& siteRanges);
    void SetInstanceSites(int instanceNumber, std::string const& siteRanges);
    void RemoveInstance(int instanceNumber);
    bool ValidInstance(const std::string &instance) const;

    std::vector<std::vector<std::string>> GetInstanceMapAsStrings() const;   // return the instance map as lists of site range strings
    std::vector<std::vector<int>> GetInstanceMapAsSiteLists() const;         // return the instance map as lists of sites

public:

    int GetMaxSite() const { return (MaxSite); }
    void SetMaxSite(int max_sites);

    // used by EVe_TestPatterns() etic
    const EV_SiteSegmentMap& GetSiteSegmentMap() const { return (SiteSegmentMap); }

    // Flag for internal-only loadboard features
    void SetSyncToConfig(bool do_sync);
    bool IsSyncToConfig() const		{ return (SyncToConfig); }

    void UpdateUnison(); // Testtool calls this to propagate pins into the testtool process
    void Resolve();      // Execute the loadboard
    void UpdatePinTypes(std::map<int, std::vector<int> > &pinTypeToPinVectorMap);

    bool ValidateLoadboard() const; // used by the unit test to validate the internal consistency of the loadboard
    bool ValidatePinTypes() const; // used by the unit test to validate the pin types

    // Ancestor change actions.
    virtual void SetAncChange__vtl(BaseStatusObj *obj,
                                   const EVO_Status& status,
                                   EVO_StatusData *data);

private:
    PackagePinArray Pin; // Array of pins in this loadboard. 
    PackagePinArray PgidPin; // Array of pins in this loadboard indexed by Pgid
    int NumberOfPins;   // size of the Pin array (why not just use LargestDefined?)
    IntStack FreePin;   // Free positions in the PackagePinArray above. used to
                        // speed up the allocations of new pins in the loadboard

    BackgroundArray LoadBack;// Set of background objects for the loadboard. Lines, boxes, text, etc.
    int NumberOfBacks;  // Total number of background objects in this loadboard
    IntStack FreeBack;  // Free positions of backgrounds. Used to speed up the
                        // allocations of new background objects
    EVO_PinGroupExprPtr AllPins;  // This is a group of pins that contains all of the pins that are on this loadboard.

    int MaxSite;        // This indicates the maximum number of sites supported
                        // by this adapterboard.

    EV_SiteSegmentMap  SiteSegmentMap; // only seems to be used by EVe_TestPatterns()
    EV_ShmString2DArray InstanceMap;   // first index is the instance, second index is a list of string that specify the sites

    // Defines which segments of the tester each site
    // occupies. This is stored as a bit per segment per
    // site. The values in SegmentSiteMap are set in the
    // LoadLoadboard() function which is called before
    // execution whenever the state of the loadboard
    // changes.
    IntArray CalTesterChan;
    Chrptr1dArray CalTesterChanNames;
    ExprArray CalRTD;   // These two variables are used as storage for custom
                        // adapterboard RTD calibration. This is needed because
                        // some types of terminations at the adapterboard are
                        // incabable of being measured automatically. So the
                        // user is provided a means to enter those values.

    bool SyncToConfig;  // used by diagnostic type programs to remove non-configed pins
    UTL_SerMapArray SerMaps;    // Array of SerMap objects for the loadboard.
    static bool unitTestEnableUnisonConfigGen; // backdoor for the unison config gen unit test

    void SetevPG(int pgid, pg_type type); // add or remove pgid from the loadboard's pin group
    int ReportDupTC(EVC_HeaderType header_type = EVC_HEADER_ON) const;
    virtual void CustomAction__vtl(ev_ObjectDataTransport& obdt);

    virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0,
                                const char *selector = NULL) const;

    virtual ExprPtr Lookup__vtl(char *aa = NULL, char *bb = NULL, char *cc = NULL, char *dd = NULL, char *ee = NULL);

    void FlagBaseObjectsDirty();
    bool SetPinMap(ev_SiteNumber site, const std::vector<RALPin>& RALPins);
    std::set<int> ValidateMaxInstrSite(const vector<RALPin>& RALPins, std::set<int> validSites, int maxInstrSite, const std::string& maxInstrName) const;
    std::set<int> ValidateSiteResources(const vector<RALPin>& RALPins, std::set<int> validSites) const;

    bool ResolveAndLoad(bool DisplayErrors = FALSE);

    virtual boolean Execute__vtl();
    friend class PackagePin;
    friend class TestUnisonConfigGen;
};

//
// Deprecated
class EVO_SetupConnection
   : public BaseSymbol
{
public:
    EVO_SetupConnection(const char *name);
    EVO_SetupConnection();
    EVO_SetupConnection(const EVO_SetupConnection& conn);
    ~EVO_SetupConnection();

    void PutConnectName(const char *name) { PutMid(Connect, name); }
    void PutDisconnectName(const char *name) { PutMid(Disconnect, name); }
    EVO_BaseMid* GetConnectPtr();
    EVO_BaseMid* GetDisconnectPtr();
    const char* GetConnectName() const;
    const char* GetDisconnectName() const;
    virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0,
                                const char *selector = NULL) const;
private:
    void PutMid(BaseSymbolPtr&, const char *);
    BaseSymbolPtr Connect;
    BaseSymbolPtr Disconnect;
};

