#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "Expression.h"
#include "Background.h"
#include "References.h"
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    enum class PinConnection_Resource
    {
        PerSite, // Tester resource is not shared across sites
        Relayed, // Tester resource is relayed to multiple sites
        Shared,  // Tester resource is somehow connected to multiple sites concurrently
    };
    template <>
    PinConnection_Resource from_string<PinConnection_Resource>(const std::string& label);
    std::string            to_string(PinConnection_Resource);
    std::ostream&          operator<<(std::ostream&, PinConnection_Resource);
    template <>
    std::map<std::string, PinConnection_Resource> getMap<PinConnection_Resource>();

    enum class AdapterBoard_SerialMapType
    {
        SitesOnly,    // Iterate over sites only
        PinsAndSites, // Iterate over pins and sites
        Reference,    // Refer to another SerializationMap
    };
    template <>
    AdapterBoard_SerialMapType from_string<AdapterBoard_SerialMapType>(const std::string& label);
    std::string                to_string(AdapterBoard_SerialMapType);
    std::ostream&              operator<<(std::ostream&, AdapterBoard_SerialMapType);
    template <>
    std::map<std::string, AdapterBoard_SerialMapType> getMap<AdapterBoard_SerialMapType>();

    class AdapterBoard_CalibrationRTD
    {
    public:
        Field<std::string> slotChannel; // Hardware slot and channel for this calibration data
        Field<Expression>  rtd;         // One-way electrical trace length (timing delay) for this AdapterBoard trace

        AdapterBoard_CalibrationRTD();
        AdapterBoard_CalibrationRTD(AdapterBoard_CalibrationRTD const& other) = default;
        AdapterBoard_CalibrationRTD& operator=(AdapterBoard_CalibrationRTD const& other) = default;
        virtual ~AdapterBoard_CalibrationRTD();

        virtual bool operator==(AdapterBoard_CalibrationRTD const& rhs) const;
        virtual bool operator!=(AdapterBoard_CalibrationRTD const& rhs) const;
        virtual bool operator<(AdapterBoard_CalibrationRTD const& rhs) const;

        virtual void         initialize();                                                  // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, AdapterBoard_CalibrationRTD const&); // ostream operator
    };

    class AdapterBoard_MapRowSite
    {
    public:
        Field<int>              site;   // AdapterBoard site number
        std::vector<Field<int>> values; // List of values for this site

        AdapterBoard_MapRowSite();
        AdapterBoard_MapRowSite(AdapterBoard_MapRowSite const& other) = default;
        AdapterBoard_MapRowSite& operator=(AdapterBoard_MapRowSite const& other) = default;
        virtual ~AdapterBoard_MapRowSite();

        virtual bool operator==(AdapterBoard_MapRowSite const& rhs) const;
        virtual bool operator!=(AdapterBoard_MapRowSite const& rhs) const;
        virtual bool operator<(AdapterBoard_MapRowSite const& rhs) const;

        virtual void         initialize();                                              // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, AdapterBoard_MapRowSite const&); // ostream operator
    };

    class AdapterBoard_PinMapRow
    {
    public:
        Field<std::string>                          name;  // PinName for the Pin in this row
        std::vector<Field<AdapterBoard_MapRowSite>> sites; // List of Site-to-Iteration mapping for this PinMapRow

        AdapterBoard_PinMapRow();
        AdapterBoard_PinMapRow(AdapterBoard_PinMapRow const& other) = default;
        AdapterBoard_PinMapRow& operator=(AdapterBoard_PinMapRow const& other) = default;
        virtual ~AdapterBoard_PinMapRow();

        virtual bool operator==(AdapterBoard_PinMapRow const& rhs) const;
        virtual bool operator!=(AdapterBoard_PinMapRow const& rhs) const;
        virtual bool operator<(AdapterBoard_PinMapRow const& rhs) const;

        virtual void         initialize();                                             // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, AdapterBoard_PinMapRow const&); // ostream operator
    };

    class AdapterBoard_InstanceMap
    {
    public:
        std::vector<Field<std::string>> siteRanges; // Sites assigned to this instance, each entry can be a single site or a min..max array of sites.

        AdapterBoard_InstanceMap();
        AdapterBoard_InstanceMap(AdapterBoard_InstanceMap const& other) = default;
        AdapterBoard_InstanceMap& operator=(AdapterBoard_InstanceMap const& other) = default;
        virtual ~AdapterBoard_InstanceMap();

        virtual bool operator==(AdapterBoard_InstanceMap const& rhs) const;
        virtual bool operator!=(AdapterBoard_InstanceMap const& rhs) const;
        virtual bool operator<(AdapterBoard_InstanceMap const& rhs) const;

        virtual void         initialize();                                               // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, AdapterBoard_InstanceMap const&); // ostream operator
    };

    class AdapterBoard_SiteInfo
    {
    public:
        Field<int>         site;        // AdapterBoard site number
        Field<std::string> slotChannel; // Tester hardware slot and channel

        AdapterBoard_SiteInfo();
        AdapterBoard_SiteInfo(AdapterBoard_SiteInfo const& other) = default;
        AdapterBoard_SiteInfo& operator=(AdapterBoard_SiteInfo const& other) = default;
        virtual ~AdapterBoard_SiteInfo();

        virtual bool operator==(AdapterBoard_SiteInfo const& rhs) const;
        virtual bool operator!=(AdapterBoard_SiteInfo const& rhs) const;
        virtual bool operator<(AdapterBoard_SiteInfo const& rhs) const;

        virtual void         initialize();                                            // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, AdapterBoard_SiteInfo const&); // ostream operator
    };

    class AdapterBoard_UserExpression
    {
    public:
        Field<std::string> name;       // Expression Name
        Field<Expression>  expression; // Expression

        AdapterBoard_UserExpression();
        AdapterBoard_UserExpression(AdapterBoard_UserExpression const& other) = default;
        AdapterBoard_UserExpression& operator=(AdapterBoard_UserExpression const& other) = default;
        virtual ~AdapterBoard_UserExpression();

        virtual bool operator==(AdapterBoard_UserExpression const& rhs) const;
        virtual bool operator!=(AdapterBoard_UserExpression const& rhs) const;
        virtual bool operator<(AdapterBoard_UserExpression const& rhs) const;

        virtual void         initialize();                                                  // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, AdapterBoard_UserExpression const&); // ostream operator
    };

    class AdapterBoard_PinConnection
    {
    public:
        Field<std::string>                        name;       // Name - typically unneeded
        Field<PinConnection_Resource>             resource;   // Pin resource type (ie, Sharing type)
        std::vector<Field<AdapterBoard_SiteInfo>> sites;      // List of Adapterboard Slot/Channel assignments
        Field<std::string>                        instrument; // Instrument(s) appropriate for this Pin

        AdapterBoard_PinConnection();
        AdapterBoard_PinConnection(AdapterBoard_PinConnection const& other) = default;
        AdapterBoard_PinConnection& operator=(AdapterBoard_PinConnection const& other) = default;
        virtual ~AdapterBoard_PinConnection();

        virtual bool operator==(AdapterBoard_PinConnection const& rhs) const;
        virtual bool operator!=(AdapterBoard_PinConnection const& rhs) const;
        virtual bool operator<(AdapterBoard_PinConnection const& rhs) const;

        virtual void         initialize();                                                 // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, AdapterBoard_PinConnection const&); // ostream operator
    };

    class AdapterBoard_PinGroupMap
    {
    public:
        Field<Expression>                          pinGroup;   // PinGroup for the map
        std::vector<Field<AdapterBoard_PinMapRow>> pinMapRows; // List of PinMapRow objects

        AdapterBoard_PinGroupMap();
        AdapterBoard_PinGroupMap(AdapterBoard_PinGroupMap const& other) = default;
        AdapterBoard_PinGroupMap& operator=(AdapterBoard_PinGroupMap const& other) = default;
        virtual ~AdapterBoard_PinGroupMap();

        virtual bool operator==(AdapterBoard_PinGroupMap const& rhs) const;
        virtual bool operator!=(AdapterBoard_PinGroupMap const& rhs) const;
        virtual bool operator<(AdapterBoard_PinGroupMap const& rhs) const;

        virtual void         initialize();                                               // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, AdapterBoard_PinGroupMap const&); // ostream operator
    };

    class AdapterBoard_SerialMap
    {
    public:
        Field<std::string>                              name;            // Name of the Serialization Map
        Field<AdapterBoard_SerialMapType>               type;            // Type of the Serialization Map
        Field<Expression>                               reference;       // Lookup reference to another Serialization Map in the same AdapterBoard
        std::vector<Field<AdapterBoard_MapRowSite>>     mapRowSites;     // List of Serialization mappings for Site Serialization Maps
        std::vector<Field<AdapterBoard_UserExpression>> userExpressions; // List of Serialization Map Expressions updated each loop
        std::vector<Field<AdapterBoard_PinGroupMap>>    pinGroupMap;     // List of PinGroup mappings for Site and Pin Serialization Maps

        AdapterBoard_SerialMap();
        AdapterBoard_SerialMap(AdapterBoard_SerialMap const& other) = default;
        AdapterBoard_SerialMap& operator=(AdapterBoard_SerialMap const& other) = default;
        virtual ~AdapterBoard_SerialMap();

        virtual bool operator==(AdapterBoard_SerialMap const& rhs) const;
        virtual bool operator!=(AdapterBoard_SerialMap const& rhs) const;
        virtual bool operator<(AdapterBoard_SerialMap const& rhs) const;

        virtual void         initialize();                                             // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, AdapterBoard_SerialMap const&); // ostream operator
    };

    class AdapterBoard_Pin
    {
    public:
        Field<int>                                     x;           // X-coordinate in the Unison Package GUI canvas
        Field<int>                                     y;           // Y-coordinate in the Unison Package GUI canvas
        Field<int>                                     shape;       // Shape in the Unison Package GUI canvas
        Field<std::string>                             name;        // Pin Name
        Field<std::string>                             ppid;        // Package Pin ID
        Field<PinType_Reference>                       type;        // PinType
        Field<std::string>                             comment;     // Pin comments
        std::vector<Field<AdapterBoard_PinConnection>> connections; // List of Pin hardware connections

        AdapterBoard_Pin();
        AdapterBoard_Pin(AdapterBoard_Pin const& other) = default;
        AdapterBoard_Pin& operator=(AdapterBoard_Pin const& other) = default;
        virtual ~AdapterBoard_Pin();

        virtual bool operator==(AdapterBoard_Pin const& rhs) const;
        virtual bool operator!=(AdapterBoard_Pin const& rhs) const;
        virtual bool operator<(AdapterBoard_Pin const& rhs) const;

        virtual void         initialize();                                       // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, AdapterBoard_Pin const&); // ostream operator
    };

    class AdapterBoard : public BaseObject
    {
    public:
        std::vector<Field<AdapterBoard_Pin>>            pins;           // List of Pins in the AdapterBoard object
        std::vector<Field<Background>>                  backgrounds;    // List of background text objects for the AdapterBoard in the Unison Package GUI
        Field<int>                                      maxSiteNumber;  // Max number of Sites for this AdapterBoard
        std::vector<Field<AdapterBoard_CalibrationRTD>> calibrationRTD; // List of hardcoded channel calibration data from AdapterBoard design
        Field<bool>                                     syncToConfig;   // Internal Cohu use only
        std::vector<Field<AdapterBoard_SerialMap>>      serialMap;      // List of AdapterBoard Serialization Map objects
        std::vector<Field<AdapterBoard_InstanceMap>>    instanceMap;    // List of instances for this AdapterBoard

        AdapterBoard();
        AdapterBoard(AdapterBoard const& other) = default;
        AdapterBoard& operator=(AdapterBoard const& other) = default;
        virtual ~AdapterBoard();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                     // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, AdapterBoard const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
