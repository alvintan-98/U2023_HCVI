#pragma once

#include <Unison.h>

namespace UTL {
    namespace APPS {
    
    
    namespace AnalyzerLink
    {
    
        class AnalyzerBuffers
            {
                public:
                static AnalyzerBuffers& get();
                
                std::set<std::string> GetBreakpointBuffers(const std::string &bpname) const;
                
                void InsertBreakpointBuffer(const std::string &breakpointName, const std::string &bufferName);
                
                std::set<std::string> GetFreeBuffers() const;
                
                void InsertFreeBuffer(const std::string &name);
                
                void ClearBuffers(const std::string &breakpointName);
                void ClearFreeBuffer(const std::string &Name);
                void ClearAllBuffers();
                    
                private:
                AnalyzerBuffers() {}
                std::map<std::string, std::set<std::string>> m_breakpoint_buffers;
                std::set<std::string> m_freeBuffers;
            };
        
        
    }
    
    };
};