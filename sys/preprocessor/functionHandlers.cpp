#include "declarations.h"
#include "matchers.h"

#include "clang/AST/Decl.h"

#include <iostream>
#include <sstream>
#include <chrono>
#include <ctime>
#include <random>

using namespace clang;
using namespace clang::ast_matchers;
using namespace LTXC;

namespace LTXC
{
    FunctionData GetFunctionData(FunctionDecl const & decl, SourceManager const & SM)
    {
        FunctionData data {};

        auto firstDeclPtr = &decl;
        {
            auto tmp = decl.getPreviousDecl();
            while(tmp)
            {
                firstDeclPtr = tmp;
                tmp = tmp->getPreviousDecl();
            }
        }
        auto & firstDecl = *firstDeclPtr;

        auto funcName = GetQualifiedName(decl);

        // Printing policy so we don't print struct/class Type, the namespace, etc.
        auto printPolicy = decl.getASTContext().getPrintingPolicy();
        printPolicy.SuppressScope = true;
        printPolicy.AnonymousTagLocations = false;
        printPolicy.PolishForDeclaration = true;
        printPolicy.SuppressUnwrittenScope = true;
        printPolicy.SuppressTagKeyword = true;
        printPolicy.TerseOutput = true;
        
        auto fullPrintPolicy = printPolicy;
        // Include namespace:
        fullPrintPolicy.SuppressScope = false;
        fullPrintPolicy.TerseOutput = false;

        auto returnType = decl.getReturnType().getCanonicalType();

        auto fullReturnType = returnType.getAsString(fullPrintPolicy);

        // Deal with the return type
        auto nonRefReturnType = returnType.getNonReferenceType();
        auto unqualReturnType = nonRefReturnType.getUnqualifiedType();

        data.fullReturnType = fullReturnType;
        data.returnType = unqualReturnType.getAsString(printPolicy);
        data.returnIsRef = returnType->isReferenceType();
        data.returnIsConst = nonRefReturnType.isConstQualified();

        // Record parameter names, types, and if it's a non-const ref
        for(auto & param : firstDecl.parameters())
        {
            auto type = param->getType().getCanonicalType();
            auto nonRefType = type.getNonReferenceType();
            auto unqualType = nonRefType.getUnqualifiedType();

            bool isConst = nonRefType.isConstQualified();
            bool isRef = type->isReferenceType();

            auto varName = GetQualifiedName(*param);
            auto typeName = unqualType.getAsString(printPolicy);

            auto fullTypeName = type.getAsString(fullPrintPolicy);

            data.params.push_back({
                varName, typeName, fullTypeName, isRef, isConst
            });
        }

        // Generate a unique variable name
        {
            std::stringstream strm;
            strm << "MID_UFP_" << decl.getNameAsString();
            auto filenameHash = std::hash<std::string>{}(SM.getFilename(decl.getBeginLoc()).str());
            auto posInFile = std::hash<unsigned int>{}(SM.getFileOffset(decl.getBeginLoc()));

            // Combine the hashes using a 'pretty good' hash combiner (in boost but we don't have boost included in the preprocessor)
            auto combineHash = [](auto lh, auto rh){
                lh ^= rh + 0x9e3779b9 + (lh << 6) + (lh >> 2);
                return lh;
            };
            strm << '_' << combineHash(filenameHash, posInFile);

            std::stringstream randStrm;
            static std::random_device rd;
            static std::mt19937_64 gen(rd());
            randStrm << gen();

            // CLOCK_REALTIME has more precision compared to chrono::system_clock (nano vs miliseconds)
            // so try it first, but then try system clock
            struct timespec time;
            if (clock_gettime(CLOCK_REALTIME, &time) == 0)
                randStrm << '_' << time.tv_sec << '_' << time.tv_nsec;
            else
                randStrm << '_' << std::chrono::system_clock::now().time_since_epoch().count();

            strm << '_' << std::hash<std::string>{}(randStrm.str());

            data.uniqueId = strm.str();
        }

        // File/line number
        auto fileLine = GetFileLine(decl, SM);
        data.fileName = fileLine.first;
        data.lineNumber = fileLine.second;
        data.declPreOffset = SM.getFileOffset(firstDecl.getBeginLoc());

        data.name = funcName;
        data.shortName = decl.getNameAsString();

        return data;
    }
}

namespace
{
    class FunctionHandler : public MatchFinder::MatchCallback
    {
    public:
        FunctionHandler(Context & ctx)
            : ctx(ctx)
        {}
        virtual void run(MatchFinder::MatchResult const & result) override
        {
            auto * decl = result.Nodes.getNodeAs<FunctionDecl>("func");
            if (!decl)
                return;

            // Ignore template instantiations
            if (decl->isTemplateInstantiation())
                return;
            
            // Ignore methods and static functions
            // except for methods that are static functions
            auto * method = dyn_cast<CXXMethodDecl>(decl);
            auto * canonicalDecl = decl->getCanonicalDecl();
            if (!canonicalDecl)
                canonicalDecl = decl;
            
            bool isStatic = canonicalDecl->getStorageClass() == SC_Static;
            if ((isStatic && !method) ||
                (method && !isStatic))
                return;

            // we don't touch constructors or destructors
            auto * ctorDecl = dyn_cast<CXXConstructorDecl>(decl);
            if (ctorDecl)
                return;
            auto * dtorDecl = dyn_cast<CXXDestructorDecl>(decl);
            if (dtorDecl)
                return;

            // Ignore predeclarations
            if (!decl->isThisDeclarationADefinition())
                return;

            // Ignore anything we can't link to
            auto linkage = decl->getLinkageInternal();
            switch(linkage)
            {
            case clang::Linkage::NoLinkage:
            case clang::Linkage::VisibleNoLinkage:
                return;
            default: break;
            }

            auto firstDecl = decl;
            {
                auto tmp = decl->getPreviousDecl();
                while(tmp)
                {
                    firstDecl = tmp;
                    tmp = tmp->getPreviousDecl();
                }
            }

            auto & SM = result.SourceManager;
            auto key = SM->getFileOffset(firstDecl->getBeginLoc());
            auto & data = ctx.funcs[key];
            auto pragmaCopy = std::move(data.pragma);
            data = GetFunctionData(*decl, *SM);
            data.pragma = std::move(pragmaCopy);
        }

        Context & ctx;
    };

    class FunctionAttributeHandler : public MatchFinder::MatchCallback
    {
    public:
        FunctionAttributeHandler(Context & ctx)
            : ctx(ctx)
        {}
        virtual void run(MatchFinder::MatchResult const & result) override
        {
            auto * funcDecl = result.Nodes.getNodeAs<FunctionDecl>("func");
            if (!funcDecl)
                return;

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

            auto * msg = assertDecl->getMessage();
            if (!msg)
                return;
           
            if (stringLitExpr->getString().str() != "UTL::SetFunctionAttribute")
                return;

            auto firstDecl = funcDecl;
            {
                auto tmp = funcDecl->getPreviousDecl();
                while(tmp)
                {
                    firstDecl = tmp;
                    tmp = tmp->getPreviousDecl();
                }
            }

            auto & SM = result.SourceManager;
            auto key = SM->getFileOffset(firstDecl->getBeginLoc());
            // Object to store the data
            auto & data = ctx.funcs[key];
            if (!data.pragma.empty())
                data.pragma += ";";
            data.pragma += msg->getString().str();
        }
        Context & ctx;
    };

    void registerHandlersAndMatchers(clang::ast_matchers::MatchFinder & finder,
        std::vector<std::unique_ptr<callback_type>> & handlers,
        Context & ctx)
    {
        auto functionHandler = std::make_unique<FunctionHandler>(ctx);
        auto attributeHandler = std::make_unique<FunctionAttributeHandler>(ctx);

        auto voidOrBasicVarReturn = 
            anyOf(
                returns(
                    voidType()),
                returns(
                    isBasicVar()));
        
        // A function declaration that returns void or a basic var,
        // is defined in the main cpp file, is not a method
        // and has only SV parameters
        auto applibFunction = functionDecl(isValidApplibFunction()).bind("func");
        finder.addMatcher(applibFunction, functionHandler.get());

        // Matches any applib function that have static_asserts
        // Bind the assert and the function
        auto attributeMatch = 
            functionDecl(
                isValidApplibFunction(),
                forEachDescendant(staticAssertDecl().bind("assert"))).bind("func");
        finder.addMatcher(attributeMatch, attributeHandler.get());

        handlers.push_back(std::move(functionHandler));
        handlers.push_back(std::move(attributeHandler));
    }
    
    struct doRegister
    {
        doRegister()
        {
            registeredHandlers().push_back(&registerHandlersAndMatchers);
        }

    } _dummy;
}
