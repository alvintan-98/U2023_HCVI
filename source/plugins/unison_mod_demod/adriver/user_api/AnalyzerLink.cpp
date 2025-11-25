#include "UTL_ModDemodAnalyzerLink.h"
#include "AnalyzerLink.h"


namespace UTL {
    namespace APPS {
    
    
    namespace AnalyzerLink
    {
    
      
 AnalyzerBuffers& AnalyzerBuffers::get() { 
                static AnalyzerBuffers buffers;
                return buffers;
            }
            
            std::set<std::string> AnalyzerBuffers::GetBreakpointBuffers(const std::string &bpname) const 
            {
                if(m_breakpoint_buffers.find(bpname) != m_breakpoint_buffers.end())
                    return m_breakpoint_buffers.at(bpname);
                
                return {};
            }
            
            void AnalyzerBuffers::InsertBreakpointBuffer(const std::string &breakpointName, const std::string &bufferName)
            {
                if(m_breakpoint_buffers.find(breakpointName) != m_breakpoint_buffers.end()) {
                    m_breakpoint_buffers[breakpointName].insert(bufferName);
                }
                else {
                    std::set<std::string> dataNames;
                    dataNames.insert(bufferName);
                    
                    m_breakpoint_buffers.insert(std::make_pair(breakpointName, dataNames));
                }
            }
            
            std::set<std::string> AnalyzerBuffers::GetFreeBuffers() const
            {
                return m_freeBuffers;
            }
            
            void AnalyzerBuffers::InsertFreeBuffer(const std::string &name)
            {
                if(m_freeBuffers.find(name) != m_freeBuffers.end()) {
                    m_freeBuffers.insert(name);
                }
                else {
                    m_freeBuffers.insert(name);
                }
            }
            
            void AnalyzerBuffers::ClearBuffers(const std::string &breakpointName)
            {
                if(m_breakpoint_buffers.find(breakpointName) != m_breakpoint_buffers.end()){
                    for(auto &name : m_breakpoint_buffers.at(breakpointName))
                    {
                        DATABUFF.ReleaseStorage(StringS(name.c_str()));
                        DATABUFF.Delete(StringS(name.c_str()));
                    }
                }
            }
            
            void AnalyzerBuffers::ClearFreeBuffer(const std::string &Name)
            {
                if(m_freeBuffers.find(Name) != m_freeBuffers.end()){

                    DATABUFF.ReleaseStorage(StringS(Name.c_str()));
                    DATABUFF.Delete(StringS(Name.c_str()));
                    
                }
            }
            
            void AnalyzerBuffers::ClearAllBuffers()
            {
                for(auto &name : m_freeBuffers){
                    ClearFreeBuffer(name);
                }
                for(auto &breakpoint : m_breakpoint_buffers){
                    ClearBuffers(breakpoint.first);
                }
            }
            
            
        void SendTimeDomain(const StringS &Name, const PinM &Pin, const FloatM1D &Data, const FloatS &SampleRate)
        {
            StringS complexTag("true");
            
            DATABUFF.Create(Name, DATABUFF_DOUBLE_DATA);
            DATABUFF.Write(Name, Pin, Data);
            DATABUFF.SetAttribute(Name, "SampleRate", CONV.FloatToString(SampleRate));
            DATABUFF.SetAttribute(Name, "Complex", complexTag);
            DATABUFF.SetAttribute(Name, "DisplayVisibility", "true");
            
            AnalyzerBuffers::get().InsertFreeBuffer(std::string(Name));

        }


        void SendTimeDomain(const StringS &Name, const PinM &Pin, const RFDataModeS &DataReadbackMode, const FloatS &SampleRate)
        {
            RF.ReadDataBuffTimeDomain(Pin, DataReadbackMode, Name, UTL_VOID);

            StringS complexTag("true");
            DATABUFF.SetAttribute(Name, "SampleRate", CONV.FloatToString(SampleRate));
            DATABUFF.SetAttribute(Name, "Complex", complexTag);
            DATABUFF.SetAttribute(Name, "DisplayVisibility", "true");
            
            AnalyzerBuffers::get().InsertFreeBuffer(std::string(Name));
        }
        
        void AddTimeDomainToBreakpoint(const StringS &BreakpointName, const StringS &Name, const PinM &Pin, const RFDataModeS &DataReadbackMode, const FloatS &SampleRate)
        {
            RF.ReadDataBuffTimeDomain(Pin, DataReadbackMode, Name, UTL_VOID);

            StringS complexTag("true");
            DATABUFF.SetAttribute(Name, "SampleRate", CONV.FloatToString(SampleRate));
            DATABUFF.SetAttribute(Name, "Complex", complexTag);
            DATABUFF.SetAttribute(Name, "DisplayVisibility", "true");
            
            AnalyzerBuffers::get().InsertBreakpointBuffer(std::string(BreakpointName), std::string(Name));
        }
        
        
        void AddTimeDomainToBreakpoint(const StringS &BreakpointName, const StringS &Name, const PinM &Pin, const FloatM1D &Data, const FloatS &SampleRate)
        {
   
            StringS complexTag("true");
            
            DATABUFF.Create(Name, DATABUFF_DOUBLE_DATA);
            DATABUFF.Write(Name, Pin, Data);
            DATABUFF.SetAttribute(Name, "SampleRate", CONV.FloatToString(SampleRate));
            DATABUFF.SetAttribute(Name, "Complex", complexTag);
            DATABUFF.SetAttribute(Name, "DisplayVisibility", "true");
            
            AnalyzerBuffers::get().InsertBreakpointBuffer(std::string(BreakpointName), std::string(Name));
        }
        
        void Breakpoint(const StringS &BreakpointName)
        {
            RunTime.RegisterBreakpoint(BreakpointName);
            RunTime.Breakpoint(BreakpointName, "Data Available In Waveform Analyzer");
            
            AnalyzerBuffers::get().ClearBuffers(std::string(BreakpointName));
            
        }
        
        void DeleteBreakpointData(const StringS &BreakpointName)
        {
            AnalyzerBuffers::get().ClearBuffers(std::string(BreakpointName));
        }
        
        void DeleteData(const StringS &Name)
        {
            AnalyzerBuffers::get().ClearFreeBuffer(std::string(Name));
        }
        
        void DeleteAllData()
        {
            AnalyzerBuffers::get().ClearAllBuffers();
        }
        
        void RegisterBreakpoint(const StringS &BreakpointName)
        {
            RunTime.RegisterBreakpoint(BreakpointName);
        }

    }

    };
    
    

};