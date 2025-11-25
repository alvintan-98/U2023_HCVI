#pragma once

#include <Unison.h>

namespace UTL {
    namespace APPS {
    
/// @brief AnalyzerLink contains functions to send complex RF time domain data from RedDragon to the Unison Waveform Analyzer tool
/*!
    The preferred way to call these functions is to use the namespace scope followed by the function call, for example AnalyzerLink::SendTimeDomain(..).
    
    Data can be sent to the analyzer by passing in a complex time domain array using the SendTimeDomain() and passing the time domain array, or by initiating a data transfer from 
    the last digitizer capture directly to the analyzer by using SendTimeDomain() without passing any array.
    
    There are two intended use models supported. 
    
    1. The Send commands will make the data immediately available to the Waveform Analyzer and 
    it persists in the Analyzer for the duration of the program until or until the data is overwritten. 
    
    Examples:
    \code
    {
        AnalyzerLink::SendTimeDomain("NameForMySendCaptureInAnalyzerTool", MeasurePin, RF_DATA_RAW, SampleRate); // Transfer complex time domain from digitizer memory to Waveform Analyzer

        AnalyzerLink::SendTimeDomain("NameForMySendTimeDomainInAnalyzerTool", MeasurePin, TimeDomainArray, SampleRate);    // Transfer complex time domain from array to Waveform Analyzer

        //deletes do not normally need to be called
        AnalyzerLink::DeleteData("NameForMySendTimeTimeDomainInAnalyzerTool"); // Delete Data sent for "NameForMySendTimeTimeDomainInAnalyzerTool"
        AnalyzerLink::DeleteAllData();// Delete all data sent
    }
    \endcode
    
    2. The AddTimeDomainToBreakPoint will associate the capture with the specified breakpoint that can be enabled with the unison breakpoint tool. 
    The user can then call AnalyzerLink::Breakpoint() to initiate the breakpoint. After this call all the data associated with the breakpoint will 
    be cleared from the Analyzer. The breakpoint use model is useful for larger programs where users only wish to view specific traces at a time.
    
    \code
    {
        AnalyzerLink::RegisterBreakpoint("MyDebugBreakpoint");
        
        AnalyzerLink::AddTimeDomainToBreakpoint("MyDebugBreakpoint", "NameForMySendCaptureInAnalyzerTool", MeasurePin, RF_DATA_RAW, SampleRate); // Transfer complex time domain from digitizer memory to Waveform Analyzer

        AnalyzerLink::AddTimeDomainToBreakpoint("MyDebugBreakpoint", "NameForMySendTimeDomainInAnalyzerTool", MeasurePin, TimeDomainArray, SampleRate);    // Transfer complex time domain from array to Waveform Analyzer
        
        AnalyzerLink::Breakpoint("MyDebugBreakpoint");
     }
     \endcode
    
*/
    
    namespace AnalyzerLink
    {
        /// @brief Transfer complex time domain to Waveform Analyzer
        /// 
        /// time domain is available in Analyzer until explicitly deleted or overwritten
        /// 
        /// @param [in] Name name of trace
        /// @param [in] Pin associated with data
        /// @param [in] Data Complex time domain data
        /// @param [in] SampleRate sample rate of time domain capture
        void SendTimeDomain(const StringS &Name, const PinM &Pin, const FloatM1D &Data, const FloatS &SampleRate);
        
        /// @brief Transfer complex time domain to Waveform Analyzer
        /// 
        /// time domain is only available until Breakpoint() is called with the associated Breakpoint name
        /// Any number of captures can be added to one breakpoint
        /// 
        /// @param [in] BreakpointName name to group the trace with
        /// @param [in] Name name of trace
        /// @param [in] Pin associated with data
        /// @param [in] Data Complex time domain data
        /// @param [in] SampleRate Sample rate of time domain capture
        void AddTimeDomainToBreakpoint(const StringS &BreakpointName, const StringS &Name, const PinM &Pin, const FloatM1D &Data, const FloatS &SampleRate);
        
        /// @brief Transfer complex time domain to Waveform Analyzer
        /// 
        /// time domain is available in Analyzer until explicitly deleted or overwritten
        /// Data is transfered directly from digitizer memory of last capture
        /// 
        /// @param [in] Name name of trace
        /// @param [in] Pin associated with data
        /// @param [in] DataReadbackMode determines whether transfer is calibrated or raw
        /// @param [in] SampleRate sample rate of time domain capture
        void SendTimeDomain(const StringS &Name, const PinM &Pin, const RFDataModeS &DataReadbackMode, const FloatS &SampleRate);
        
        /// @brief Transfer complex time domain to Waveform Analyzer
        /// 
        /// time domain is only available until Breakpoint() is called with the associated Breakpoint name
        /// Data is transfered directly from digitizer memory of last capture
        /// Any number of captures can be added to one breakpoint
        /// 
        /// @param [in] BreakpointName name to group the trace with
        /// @param [in] Name name of trace
        /// @param [in] Pin associated with data
        /// @param [in] DataReadbackMode determines whether transfer is calibrated or raw
        /// @param [in] SampleRate Sample rate of time domain capture
        void AddTimeDomainToBreakpoint(const StringS &BreakpointName, const StringS &Name, const PinM &Pin, const RFDataModeS &DataReadbackMode, const FloatS &SampleRate);
        
        /// @brief Stop at Unison breakpoint and then clear associated data
        /// 
        /// will automatically register the breakpoint if not already registered
        /// @param [in] BreakpointName name of breakpoint
        void Breakpoint(const StringS &BreakpointName);
        
        /// @brief Manually clear data sent using Send Commands
        /// 
        /// @param [in] Name name of data trace
        void DeleteData(const StringS &Name);
        
        /// @brief Manually clear all data sent to analyzer
        void DeleteAllData();
        
        /// @brief Manually clear data grouped with a breakpoint
        /// 
        /// @param [in] BreakpointName name of breakpoint to delete traces from
        void DeleteBreakpointData(const StringS &BreakpointName);
        
        /// @brief Manually register breakpoint with Unison
        /// 
        /// @param [in] BreakpointName breakpoint to be registered
        void RegisterBreakpoint(const StringS &BreakpointName);
      };
    
    };
};