#include "clang/ASTMatchers/ASTMatchers.h"
#include "clang/ASTMatchers/ASTMatchFinder.h"
#include "clang/Tooling/Tooling.h"
#include "declarations.h"
#include "iostream"
#include <fstream>

using namespace clang;
using namespace clang::ast_matchers;
using namespace clang::tooling;
using namespace LTXC;
 
namespace
{
    class LiteralMatcher : public MatchFinder::MatchCallback
    {
    public:
        LiteralMatcher(LTXC::Context &ctx): ctx(ctx){};
        virtual void run(MatchFinder::MatchResult const & Result) override
        {
            if (auto *UDL = Result.Nodes.getNodeAs<UserDefinedLiteral>("literal"))
            {
                auto *SM = Result.SourceManager;
                const LangOptions &LangOpts = Result.Context->getLangOpts();
                // Get the token range for the user-defined literal token
                SourceLocation UDLStartLoc = UDL->getUDSuffixLoc();
                SourceRange UDLTokenRange = UDL->getSourceRange();
                SourceLocation UDLEndLoc = Lexer::getLocForEndOfToken(UDLTokenRange.getEnd(), 0, *SM, LangOpts);
                unsigned length = SM->getFileOffset(UDLEndLoc) - SM->getFileOffset(UDLStartLoc);
                std::string UDLTokenText = Lexer::getSourceText(CharSourceRange::getTokenRange(UDLTokenRange), *SM, LangOpts).str();
                std::string units = UDLTokenText.substr(UDLTokenText.length() - length);

                const char* replacement = GetUnitReplacement(units.c_str());
                if (replacement == nullptr)
                    return;
                  
                Replacement rep(*SM, UDLStartLoc, length, replacement);
                auto err = ctx.replacements[rep.getFilePath().str()].add(rep);
                if (err)
                    llvm::errs() << "Replacing unit failed in " << rep.getFilePath() << ". " << llvm::toString(std::move(err)) << "\n";
            }
        }

        Context ctx; 
    };

    void registerHandlersAndMatchers(clang::ast_matchers::MatchFinder & finder,
         std::vector<std::unique_ptr<callback_type>> & handlers,
         Context & ctx)
    {
        auto literalHandler = std::make_unique<LiteralMatcher>(ctx);
        // Looks for user defined literal
        finder.addMatcher(userDefinedLiteral(unless(isExpansionInSystemHeader())).bind("literal"), literalHandler.get());

        handlers.push_back(std::move(literalHandler));
    }

    struct doRegister
    {
        doRegister()
        {
            registeredHandlers().push_back(&registerHandlersAndMatchers);
        }
    } _dummy;
}

