#include "declarations.h"
#include "matchers.h"

#include <sstream>
#include <regex>


using namespace clang;
using namespace clang::ast_matchers;
using namespace LTXC;

namespace
{
    std::shared_ptr<LTXC::BIFGroup> getGroupsTasks(const std::string & fullName, Context & ctx, bool isQualified = true)
    {
        //find the name of the class with and without its namespace.
        auto found = fullName.rfind("::");
        std::string shortName;
        bool hasNamespace = false;
        if (found != std::string::npos)
        {
            shortName = fullName.substr(found+2);
            hasNamespace = true;
        }
        else
            shortName = fullName;
        std::shared_ptr<LTXC::BIFGroup> & root = ctx.bifGroups[shortName];
        if (!root)
        {
            root = std::shared_ptr<LTXC::BIFGroup>(new LTXC::BIFGroup());
            if (hasNamespace)
            {
                ctx.bifGroups[fullName] = root;
                root->name = fullName;
            }
        }
        else if (ctx.bifGroups.find(fullName) == ctx.bifGroups.end() && hasNamespace)
        {
            //base name is in map but fill name is not
            if(root->name.empty())
            {
                //Its has yet to see a guaranteed qualified
                ctx.bifGroups[fullName] = root;
                root->name = fullName;
            }
            else 
            {
                //Already have base name as guaranteed qualified
                std::cerr << "Multiple BIF groups found with the class name '" << shortName << "'. "
                          << "BIF group named '" << fullName << "' will be ignored.\n";
                return NULL;
            }
        }
        else if (!root->name.empty() && fullName != root->name && isQualified)
        {
            //This name is in the map but is not the first one to claim the root
            std::cerr << "Multiple BIF groups found with the class name '" << shortName << "'. "
                          << "BIF group named '" << fullName << "' will be ignored.\n";
                return NULL;
        }
        return root;
    }

    class MethodHandler : public MatchFinder::MatchCallback
    {
    public:
        MethodHandler(Context & ctx)
            : ctx(ctx)
        {}

        virtual void run(MatchFinder::MatchResult const & result) override
        {
            auto * methodDecl = result.Nodes.getNodeAs<CXXMethodDecl>("method");
            if (!methodDecl)
                return;

            auto * classDecl = result.Nodes.getNodeAs<CXXRecordDecl>("class");
            if (!classDecl)
                return;

            auto & SM = *result.SourceManager;
            auto className = GetQualifiedName(*classDecl);
            auto groupPtr = getGroupsTasks(className, ctx);
            if(!groupPtr) return;
            auto & group = *groupPtr;
            group.name = className;
            group.shortName = classDecl->getNameAsString();

            auto shortName = methodDecl->getNameAsString();
            auto & task = group.tasks[shortName];
            ++task.count;

            if (task.count != 1)
                return;

            task.func = GetFunctionData(*methodDecl, SM);
        }

        Context & ctx;
    };

    class TaskPragmaHandler : public MatchFinder::MatchCallback
    {
    public:
        TaskPragmaHandler(Context & ctx)
            : ctx(ctx)
        {}

        virtual void run(MatchFinder::MatchResult const & result) override
        {
            auto * assertDecl = result.Nodes.getNodeAs<StaticAssertDecl>("assert");
            if (!assertDecl)
                return;

            auto * classDecl = result.Nodes.getNodeAs<CXXRecordDecl>("class");
            if (!classDecl)
                return;

            auto * assertExpr = assertDecl->getAssertExpr();
            if (!assertExpr)
                return;

            auto * implicitExpr = assertExpr->IgnoreImplicitAsWritten();
            if (!implicitExpr)
                return;

            auto * stringLitExpr = dyn_cast<StringLiteral>(implicitExpr);
            if (!stringLitExpr)
                return;

            if (stringLitExpr->getString().str() != "UTL::BIFGroupTask")
                return;
            auto & SM = *result.SourceManager;

            std::vector<std::string> bifParts;
            std::string bifString = assertDecl->getMessage()->getString().str();

            static std::regex regex { "^\\s*(\\w[\\w\\d]*)\\s+(\"(?:[^\"\\\\]|\\\\.)+\")\\s+(BIF_GROUP_MT_PER_SITE|BIF_GROUP_PER_SITE|BIF_GROUP_SINGLE)\\s*$" };
            std::smatch matches;
            if (!std::regex_match(bifString, matches, regex))
            {
                DisplayError(*assertDecl, SM,
                    "Invalid pragma syntax: #pragma UTL BIFGroupTask " + bifString);
                return;
            }

            auto className = GetQualifiedName(*classDecl);
            auto groupPtr = getGroupsTasks(className, ctx);
            if(!groupPtr) return;
            auto & group = *groupPtr;
            group.name = className;

            auto fileLine = GetFileLine(*assertDecl, SM);
            BIFTaskPragma data {
                matches[1].str(),  // task name
                matches[2].str(),  // task comment
                matches[3].str(),  // task type
                fileLine.first,    // filename
                fileLine.second }; // Line number

            auto it = group.tasks.lower_bound(data.task);
            // First, check to see if this task already has an entry
            // If it does, check to see if it already has a pragma
            // If it does, error, if not, set the pragma data
            if (it != group.tasks.end() && it->first == data.task)
            {
                auto & pragma = it->second.pragma;
                if (!pragma.task.empty())
                {
                    DisplayError(*assertDecl, SM, "Multiple pragmas seen for task: " + data.task);
                    return;
                }
                pragma = std::move(data);
            }
            // Otherwise, set the pragma data for a task not yet defined
            else
            {
                BIFTask task {};
                task.pragma = data;
                group.tasks.insert(it, {data.task, std::move(task)});
            }

        }

        Context & ctx;
    };

    class InstantiationHandler : public MatchFinder::MatchCallback
    {
    public:
        InstantiationHandler(Context & ctx)
            : ctx(ctx)
        {}

        virtual void run(MatchFinder::MatchResult const & result) override
        {
            auto * assertDecl = result.Nodes.getNodeAs<StaticAssertDecl>("assert");
            if (!assertDecl)
                return;

            auto * assertExpr = assertDecl->getAssertExpr();
            if (!assertExpr)
                return;

            auto * implicitExpr = assertExpr->IgnoreImplicitAsWritten();
            if (!implicitExpr)
                return;

            auto * stringLitExpr = dyn_cast<StringLiteral>(implicitExpr);
            if (!stringLitExpr)
                return;

            if (stringLitExpr->getString().str() != "UTL::BIFGroupInstantiate")
                return;

            auto className = assertDecl->getMessage()->getString().str();
            auto groupPtr = getGroupsTasks(className, ctx, false);
            if (groupPtr)
            {
                auto & group = *groupPtr;
                if(group.instantiated)
                {
                    auto & SM = *result.SourceManager;
                    DisplayError(*assertDecl, SM,
                        "Multiple pragmas instantiating the same BIF group " + className +".", true);
                }
                ++group.instantiated;
            }
        }

        Context & ctx;
    };

    void registerHandlersAndMatchers(clang::ast_matchers::MatchFinder & finder,
        std::vector<std::unique_ptr<callback_type>> & handlers,
        Context & ctx)
    {
        auto methodHandler = std::make_unique<MethodHandler>(ctx);
        auto taskPragmaHandler = std::make_unique<TaskPragmaHandler>(ctx);
        auto instantiateHandler = std::make_unique<InstantiationHandler>(ctx);

        // Search for methods in classes that inherit from BIFGroup
        // Ignore the unison BIFChain class.
        // Methods must be public and contain the right type of arguments
        // and return bool.
        auto methodMatcher =
            cxxMethodDecl(
                isExpansionInMainFile(),
                isDefinition(),
                isUserProvided(),
                returns(booleanType()),
                hasOnlyBasicVarParams(),
                unless(
                    anyOf(
                        isPrivate(),
                        isProtected(),
                        hasParent(
                            cxxRecordDecl(hasName("::BIFChain"))))),
                ofClass(
                    cxxRecordDecl(
                        isDerivedFrom(
                            hasName("::BIFGroup"))).bind("class"))).bind("method");
        finder.addMatcher(methodMatcher, methodHandler.get());

        // Look for classes that contain static asserts
        auto taskPragmaMatcher =
            traverse(TK_IgnoreUnlessSpelledInSource,
                staticAssertDecl(
                    hasParent(
                        cxxRecordDecl(
                            isDerivedFrom(
                                hasName("::BIFGroup"))).bind("class"))).bind("assert"));

        finder.addMatcher(taskPragmaMatcher, taskPragmaHandler.get());

        // Find static asserts - we'll use this to find the BIFGroupInstantiate pragma
        // We'll limit this to asserts in non-named declarations
        // that are expanded in the main source file.
        // This cuts out a lot of static asserts, including ones in bif groups, STL, etc.
        auto instantiateMatcher =
            staticAssertDecl(
                  anyOf(
                    hasParent(
                        namespaceDecl()),
                    unless(
                        hasParent(
                            namedDecl()))),
                isExpansionInMainFile()).bind("assert");
        finder.addMatcher(instantiateMatcher, instantiateHandler.get());

        handlers.push_back(std::move(methodHandler));
        handlers.push_back(std::move(taskPragmaHandler));
        handlers.push_back(std::move(instantiateHandler));
    }
    
    struct doRegister
    {
        doRegister()
        {
            registeredHandlers().push_back(&registerHandlersAndMatchers);
        }

    } _dummy;
}
