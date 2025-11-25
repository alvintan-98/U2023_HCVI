#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "References.h"
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    enum class WaveformCapture_PinsRowMerge
    {
        DriveCompare,    // Merge drive and compare waveforms
        DriveResponse,   // Merge drive and response waveforms
        CompareResponse, // Merge compare and response waveforms
        All,             // Merge all waveforms
        Unmerged,        // Don't merge any waveforms
    };
    template <>
    WaveformCapture_PinsRowMerge from_string<WaveformCapture_PinsRowMerge>(const std::string& label);
    std::string                  to_string(WaveformCapture_PinsRowMerge);
    std::ostream&                operator<<(std::ostream&, WaveformCapture_PinsRowMerge);
    template <>
    std::map<std::string, WaveformCapture_PinsRowMerge> getMap<WaveformCapture_PinsRowMerge>();

    class WaveformCapture_PinsRow
    {
    public:
        Field<std::string>                  pins;           // Pin to capture
        Field<bool>                         bus;            // True to display row as a singular Bus entity
        Field<WaveformCapture_PinsRowMerge> merge;          // Events to merge into single graphical row
        Field<bool>                         enable;         // True to enable row; false to disable row capture
        Field<bool>                         driveEnable;    // True to enable drive event display; false to disable
        Field<bool>                         responseEnable; // True to enable response event display; false to disable
        Field<bool>                         scopeEnable;    // True to enable scope mode for more precise display (slower and more executions); false to use normal mode
        Field<int>                          driveSize;      // Vertical size of drive event display (0-15)
        Field<int>                          responseSize;   // Vertical size of response event display (0-15)
        Field<int>                          scopeSize;      // Vertical size of scope event display (0-15)
        Field<std::string>                  responseVoh;    // Response VoH for unprogrammed pins
        Field<std::string>                  responseVol;    // Response VoL for unprogrammed pins
        Field<std::string>                  scopeHigh;      // Highest point in scope vertical axis (voltage)
        Field<std::string>                  scopeLow;       // Lowest point in scope vertical axis (voltage)

        WaveformCapture_PinsRow();
        WaveformCapture_PinsRow(WaveformCapture_PinsRow const& other) = default;
        WaveformCapture_PinsRow& operator=(WaveformCapture_PinsRow const& other) = default;
        virtual ~WaveformCapture_PinsRow();

        virtual bool operator==(WaveformCapture_PinsRow const& rhs) const;
        virtual bool operator!=(WaveformCapture_PinsRow const& rhs) const;
        virtual bool operator<(WaveformCapture_PinsRow const& rhs) const;

        virtual void         initialize();                                              // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, WaveformCapture_PinsRow const&); // ostream operator
    };

    class WaveformCapture : public BaseObject
    {
    public:
        std::vector<Field<WaveformCapture_PinsRow>> pinsRows;                 // Array of Pins rows
        Field<std::string>                          start;                    // Vector count to start capture at
        Field<std::string>                          stop;                     // Vector count to stop capture at
        Field<std::string>                          resolution;               // Resolution the data is sampled at
        Field<std::string>                          steps;                    // Number of voltage steps for scope mode
        Field<std::string>                          resultDatalog;            // Name of the Capture Datalog object that will contain the capture data
        Field<FunctionCall_Reference>               onContinuousFunctionCall; // FunctionCall object to call if pattern is left in continous loop

        WaveformCapture();
        WaveformCapture(WaveformCapture const& other) = default;
        WaveformCapture& operator=(WaveformCapture const& other) = default;
        virtual ~WaveformCapture();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                        // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, WaveformCapture const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
