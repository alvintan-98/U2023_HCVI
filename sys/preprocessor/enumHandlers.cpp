#include "declarations.h"
#include "matchers.h"

using namespace clang;
using namespace clang::ast_matchers;
using namespace LTXC;

namespace
{
    class EnumHandler : public MatchFinder::MatchCallback
    {
    public:
        EnumHandler(std::map<std::string, EnumData> & enums)
            : enums(enums)
        {}
        virtual void run(MatchFinder::MatchResult const & result) override
        {
            auto * decl = result.Nodes.getNodeAs<EnumDecl>("enum");
            if (!decl)
                return;

            if (decl->getName().empty())
                return;
            
            auto * func = result.Nodes.getNodeAs<Decl>("func");

            std::string enumName = GetQualifiedName(*decl);

            auto it = enums.lower_bound(enumName);
            if (it != enums.end() && it->first == enumName)
            {
                if (func)
                    it->second.forExpr = true;
                return;
            }

            EnumData data {};
            // If we got a bound functionDecl, then this is an enum
            // used in an applib function, thus needs to be true for 'forExpr'
            data.forExpr = func != nullptr;
            data.shortName = decl->getNameAsString();
            data.name = enumName;
            data.type = decl->getPromotionType().getCanonicalType().getAsString();

            for(auto * val : decl->enumerators())
            {
                data.vals.push_back({val->getNameAsString(), GetQualifiedName(*val)});
            }

            auto & SM = result.SourceManager;

            auto sourceLoc = decl->getBeginLoc();
            sourceLoc = SM->getFileLoc(sourceLoc);
            PresumedLoc PLoc = SM->getPresumedLoc(sourceLoc, true);

            if (PLoc.isInvalid())
            {
                data.fileName = SM->getFilename(sourceLoc).str();
                data.lineNumber = SM->getSpellingLineNumber(sourceLoc);
            }
            else
            {
                data.fileName = PLoc.getFilename();
                data.lineNumber = PLoc.getLine();
            }

            enums.insert(it, {enumName, std::move(data)});
        }
        std::map<std::string, EnumData> & enums;
    };

    void registerHandlersAndMatchers(clang::ast_matchers::MatchFinder & finder,
        std::vector<std::unique_ptr<callback_type>> & handlers,
        Context & ctx)
    {
        auto enumHandler = std::make_unique<EnumHandler>(ctx.enums);

        // Looks for a public, non-anonymous, enums
        auto myEnumDecl =
            enumDecl(
                unless(
                    anyOf(
                        isPrivate(),
                        isProtected(),
                        matchesName("(anonymous)")))).bind("enum");

        // Looks for a template with one template argument which is an enum
        // matching the above enum requirements
        auto enumTemplateDecl =
            classTemplateSpecializationDecl(
                templateArgumentCountIs(1),
                hasAnyTemplateArgument(
                    refersToType(
                        hasDeclaration(
                            myEnumDecl))));

        // Look for all enum SVs used anywhere (value or typedef)
        auto allEnumSVMatcher =
            namedDecl(
                anyOf(
                    valueDecl(
                        hasType(
                            basicVar(
                                enumTemplateDecl))),
                    typedefNameDecl(
                        hasType(
                            basicVar(
                                enumTemplateDecl)))));


        finder.addMatcher(allEnumSVMatcher, enumHandler.get());

        // Look for all enum member variables in a TMFamily derived class
        auto enumFieldsInTMFamily =
            fieldDecl(
                allEnumSVMatcher,
                hasParent(
                    cxxRecordDecl(
                        isDerivedFrom("::UTL::TMFamily")).bind("func")));

        finder.addMatcher(enumFieldsInTMFamily, enumHandler.get());

        // Look specifically for enums used in applib functions

        auto applibFunc =
            functionDecl(
                isValidApplibFunction(),
                anyOf(
                    returns(basicVar(enumTemplateDecl)),
                    returns(anything())),
                forEachDescendant(
                    parmVarDecl(
                        hasType(
                            basicVar(
                                enumTemplateDecl))))).bind("func");
        
        finder.addMatcher(applibFunc, enumHandler.get());

        // Look for applib functions that return an enum

        auto applibFuncReturnsEnum =
            functionDecl(
                isValidApplibFunction(),
                returns(
                    basicVar(
                        enumTemplateDecl))).bind("func");
        
        finder.addMatcher(applibFuncReturnsEnum, enumHandler.get());
        
        handlers.push_back(std::move(enumHandler));
    }
    
    struct doRegister
    {
        doRegister()
        {
            registeredHandlers().push_back(&registerHandlersAndMatchers);
        }

    } _dummy;
}
