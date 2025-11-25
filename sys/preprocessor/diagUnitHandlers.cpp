#include "clang/Tooling/Core/Replacement.h"
#include "clang/Basic/SourceManager.h"
#include "clang/Lex/LexDiagnostic.h"
#include "clang/Lex/Lexer.h"
#include "clang/Sema/SemaDiagnostic.h"


#include "clang/Frontend/CompilerInstance.h"
#include "clang/Frontend/TextDiagnosticPrinter.h"
#include "clang/Lex/Lexer.h"
#include "clang/Tooling/CommonOptionsParser.h"
#include "llvm/Support/raw_ostream.h"

#include <regex>
#include <memory>

#include "declarations.h"

using namespace clang;
using namespace clang::tooling;
using namespace llvm;
namespace LTXC
{
    class UnitDiagHandler : public DiagnosticConsumer
    {
    public:
        UnitDiagHandler(std::map<std::string, clang::tooling::Replacements> & replacements) : replacements(replacements) {}
        // Return false here, otherwise we hit the max diag count
        // and stop replacing units
        virtual bool IncludeInDiagnosticCounts () const override
        {
            return false;
        }
        void handleSuffixDiags(DiagnosticsEngine::Level diagLevel, Diagnostic const & info)
        {
            if (info.getNumArgs() == 0)
                return;

            auto doReplace = [&](std::string const & suffix) {
                auto * replacement = LTXC::GetUnitReplacement(suffix.c_str());
                if (!replacement)
                    return;
                auto & loc = info.getLocation();
                Replacement rep(info.getSourceManager(), loc, suffix.size(), replacement);
                auto err = replacements[rep.getFilePath().str()].add(rep);
                if (err)
                    llvm::errs() << "Replacing unit failed in " << rep.getFilePath() << ". " << llvm::toString(std::move(err)) << "\n";
            };

            switch(info.getArgKind(0))
            {
                case DiagnosticsEngine::ArgumentKind::ak_declarationname:
                {
                    auto declName = DeclarationName::getFromOpaqueInteger(info.getRawArg(0));
                    if (declName.getNameKind() != DeclarationName::NameKind::CXXLiteralOperatorName)
                        return;

                    auto id = declName.getCXXLiteralIdentifier();
                    if (!id)
                        return;

                    doReplace(id->getName().str());
                    break;
                }
                case DiagnosticsEngine::ArgumentKind::ak_std_string:
                {
                    auto suffix = info.getArgStdStr(0);
                    doReplace(info.getArgStdStr(0));
                    break;
                }
                default:
                    return;
            }

        }

        void handleOtherDiags(DiagnosticsEngine::Level diagLevel, Diagnostic const & info)
        {
            // Handles units that would normally be real c++ things, like 1E1
            auto & loc = info.getLocation();
            auto & sourceManager = info.getSourceManager();

            // Decompose the location into a FID/Offset pair.
            std::pair<FileID, unsigned> locInfo = sourceManager.getDecomposedLoc(loc);
            FileID fileID = locInfo.first;
            unsigned fileOffset = locInfo.second;

            // Get information about the buffer it points into.
            bool invalid = false;
            StringRef bufData = sourceManager.getBufferData(fileID, &invalid);
            if (invalid)
                return;

            const char *bufStart = bufData.data();
            const char *bufEnd = bufStart + bufData.size();

            const char * diagStart = bufStart + fileOffset;

            // Make sure we have at least 4 characters before the end of the file
            if (diagStart+4 >= bufEnd)
                return;

            std::smatch match;
            std::regex uiRegex("\\d(UI)\\b");
            std::regex unitRegex("^(\\w+)\\b");
            std::string diagStr;

            if (info.getID() == diag::ext_imaginary_constant)
            {
                // We're looking for something like 123UI. 123.UI and 123.123UI don't go through this diagnostic as they are floating point.
                // but diagStr is pointing at the I right now. Let's go far enough back that we find the U and a number
                // You know, it'd be nice if we could force these units to be prefixed by _ or something standard like that.
                diagStart -= 2;
                if (diagStart < bufStart)
                    return;
                diagStr = std::string(diagStart, 6);
                if (!std::regex_search(diagStr, match, uiRegex))
                    return;
            }
            else
            {
                // Read in those 4 characters
                diagStr = std::string(diagStart, 4);
                // Search for letters followed by a break (space, comma, etc)
                if (!std::regex_search(diagStr, match, unitRegex))
                    return;
            }

            // Get the match:
            std::string suffix = match.str(1);
            // See if there's a replacement for it:
            auto * replacement = LTXC::GetUnitReplacement(suffix.c_str());
            if (!replacement)
                return;
            
            // Replace it:
            Replacement rep(info.getSourceManager(), loc, suffix.size(), replacement);
            auto err = replacements[rep.getFilePath().str()].add(rep);
            if (err)
                llvm::errs() << "Replacing unit failed in " << rep.getFilePath() << ". " << llvm::toString(std::move(err)) << "\n";
        }

        void handleLiteralToken(const SourceLocation location, Diagnostic const & info, const SourceManager &SM)
        {
            const LangOptions DefaultLangOptions;
            Token token;
            // Get the token of the source location
            if(Lexer::getRawToken(location, token, SM, DefaultLangOptions))
                // Token retrieval failed
                return;
            // Token must be a Literal token ie 10ms
            if (SM.isInSystemHeader(token.getLocation()) || !token.isLiteral())
                return;

            // Get the full literal string
            const std::string str(token.getLiteralData(), token.getLength());
            std::regex pattern(R"(([0-9]*\.?[0-9]?)([a-zA-Z]{1,4}))");
            std::string replacement;
            std::smatch matches;
            // Split the literal string into two parts "10" and "ms"
            if (std::regex_match(str, matches, pattern))
            {
                // Extract the numeric and unit parts
                std::string numericPart = matches[1];
                std::string unitPart = matches[2];

                // Get the replacement value for the units
                auto * unitReplacement = LTXC::GetUnitReplacement(unitPart.c_str());
                if (unitReplacement == nullptr)
                    return;

                Replacement rep(SM, token.getLocation(), token.getLength(), numericPart + unitReplacement);
                auto err = replacements[rep.getFilePath().str()].add(rep);
                if (err)
                    llvm::errs() << "Replacing unit failed in " << rep.getFilePath() << ". " << llvm::toString(std::move(err)) << "\n";
            }
        }


        // Looks at all source locations for the error and passes them to handleLiteralToken
        void handleLiteral(DiagnosticsEngine::Level diagLevel, Diagnostic const & info)
        {
             // Get the SourceManager from the Diagnostic
            const SourceManager &SM = info.getSourceManager();
            SourceLocation DiagLocation = info.getLocation();
            if (SM.isInSystemHeader(DiagLocation))
                return;
            handleLiteralToken(DiagLocation, info, SM);
 
            // Iterate over the source ranges
            for (const CharSourceRange &range : info.getRanges()) 
                handleLiteralToken(range.getBegin(), info, SM);
        }


        virtual void HandleDiagnostic(DiagnosticsEngine::Level diagLevel, Diagnostic const & info) override
        {
            switch(info.getID())
            {
            case diag::err_invalid_suffix_constant:
            case diag::err_ovl_no_viable_literal_operator:
                handleSuffixDiags(diagLevel, info);
                break;
            case diag::err_exponent_has_no_digits:
            case diag::err_invalid_digit:
            case diag::ext_imaginary_constant: // Handles UI
                handleOtherDiags(diagLevel, info);
                break;
            default:
                handleLiteral(diagLevel, info); // Check if the error has literal tokens and replace them if needed
                handleOtherDiags(diagLevel, info);
                handleSuffixDiags(diagLevel, info);
                break;
            }
        }

        std::map<std::string, clang::tooling::Replacements> & replacements;
    };
    
    std::unique_ptr<DiagnosticConsumer> getDiagnosticConsumer(std::map<std::string, clang::tooling::Replacements> & replacements)
    {
        return std::make_unique<UnitDiagHandler>(replacements);
    }
}
