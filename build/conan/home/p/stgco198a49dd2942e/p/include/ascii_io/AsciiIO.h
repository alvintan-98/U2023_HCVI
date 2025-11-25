#pragma once
#include "OpenFileFactory.h"
#include <memory>
#include <string>
#include <vector>

namespace stgcore {
namespace ProgramData {
    class BaseObject;
    class LimitTable;
    class MTDPattern;
    class Pattern;
    class Pattern_Vector;
} // namespace ProgramData
} // namespace stgcore
#include <functional>

#pragma GCC visibility push(default)
namespace stgcore {
namespace AsciiIO {
    struct UnisonProgramData
    {
        UnisonProgramData()
            : successful(true)
        {
        }
        std::string                                                    firstLine;
        double                                                         revision;
        std::vector<std::shared_ptr<stgcore::ProgramData::BaseObject>> objects;
        bool                                                           successful;

        struct ParseError
        {
            std::string location;
            std::string message;
        };
        std::vector<ParseError> errors; // vector of source location and error message
    };
    struct WriteUnisonSyntaxResult
    {
        std::vector<std::string> errors; // vector of errors
    };
    UnisonProgramData
    ParseUnisonSyntax(const std::string&                      tpFile,
                       const std::shared_ptr<OpenFileFactory>& factory = std::make_shared<OpenFileFactory>(),
                       bool trace_parsing = false, bool trace_scanning = false);

    WriteUnisonSyntaxResult
    WriteUnisonSyntax(const std::string&                                                    outputPath,
               const std::vector<std::shared_ptr<stgcore::ProgramData::BaseObject>>& objects,
               const std::shared_ptr<OpenFileFactory>&                               factory = std::make_shared<OpenFileFactory>());

    // Pattern vector data can be quite large, to the point that we don't want to have it all in memory at once.
    // This API is designed to enable writing the header, then stream the vector data, then write the end
    void WriteMTDPattern(std::ostream& out, stgcore::ProgramData::MTDPattern const& pattern);
    // WritePatternHeader, WritePatternVector and WritePatternFooter apply to either Pattern or domain within an MTDPattern
    void WritePatternHeader(std::ostream& out, stgcore::ProgramData::Pattern const& pattern, bool isDomain);
    void WritePatternVector(std::ostream& out, stgcore::ProgramData::Pattern_Vector const& vector);
    void WritePatternFooter(std::ostream& out);

    // Pattern parsing is done via callbacks to prevent requiring the whole pattern to
    // be in memory at once. The following structure defines the available callbacks.
    struct ParsePatternCallbacks
    {
        // This callback is called when the MTDPattern object is complete
        virtual void MTDPattern(stgcore::ProgramData::MTDPattern const& /* mtdPattern */) {}
        // This callback is called when the Pattern or Domain header is complete
        virtual void Pattern(stgcore::ProgramData::Pattern const& /* pattern */) {}
        // This callback is called for each vector within a Pattern or Domain
        virtual void Vector(stgcore::ProgramData::Pattern_Vector const& /* vector */) {}
        // This callback is called after the vectors of a Pattern or Domain
        virtual void EndPattern() {}
        // This callback is called when parsing encounters an error
        virtual void Error(std::string const& /* location */, std::string const& /* errorMessage */) {}
    };
    void ParsePattern(const std::string& tpFile, std::shared_ptr<ParsePatternCallbacks> const& callbacks, bool trace_parsing = false, bool trace_scanning = false);

    struct LimitCSVResult
    {
        bool        successful;
        std::string message; // error or warning message
    };
    inline std::string dfltFunc(const std::string& str) { return str; }

    LimitCSVResult ReadLimitCSVFile(stgcore::ProgramData::LimitTable&              limitTable,
                                    const std::string&                             filename,
                                    std::function<std::string(const std::string&)> func = dfltFunc);
    LimitCSVResult WriteLimitCSVFile(const stgcore::ProgramData::LimitTable&        limitTable,
                                     const std::string&                             filename,
                                     bool                                           isLimitTablePrivate = false,
                                     std::function<std::string(const std::string&)> func                = dfltFunc);
} // namespace AsciiIO
} // namespace stgcore
#pragma GCC visibility pop
