#pragma once

#include <iostream>

#include "clang/Tooling/Core/Replacement.h"
#include "clang/ASTMatchers/ASTMatchFinder.h"

#include <memory>
#include <sstream>
#include <regex>

namespace clang
{
    class Decl;
    class NamedDecl;
    class FunctionDecl;
    class SourceManager;
}

namespace LTXC
{
    struct Context;

    const char * GetUnitReplacement(const char * str);
    std::string GetQualifiedName(clang::NamedDecl const & decl);
    std::pair<std::string, size_t> GetFileLine(clang::Decl const &, clang::SourceManager const &);
    void DisplayError(clang::Decl const &, clang::SourceManager const &, std::string const & error, bool isWarning = false);
    void DisplayError(std::string const & fileName, size_t lineNumber, std::string const & error, bool isWarning = false);

    // Generators
    void processFuncData(Context & ctx);
    void generateFuncCode(std::stringstream & strm, Context const & ctx);
    void generateMidFuncCode(std::stringstream & strm, Context const & ctx);
    void generateEnumCode(std::stringstream & strm, Context const & ctx);
    
    void generateBifCode(std::stringstream & ii, std::stringstream & mid, Context const & ctx);


    std::unique_ptr<clang::DiagnosticConsumer> getDiagnosticConsumer(std::map<std::string, clang::tooling::Replacements> &);

    typedef clang::ast_matchers::MatchFinder::MatchCallback callback_type;
    typedef std::function<
        void(clang::ast_matchers::MatchFinder &,
            std::vector<std::unique_ptr<callback_type>> &,
            Context &)
        > register_type;
    std::vector<register_type> & registeredHandlers();


    struct ParamData
    {
        std::string varName;
        std::string typeName;
        std::string fullType;
        bool isRef;
        bool isConst;
    };
    struct FunctionData
    {
        std::string name;
        std::string shortName;
        std::vector<ParamData> params;
        std::string returnType;
        std::string fullReturnType;
        bool returnIsRef, returnIsConst;
        std::string uniqueId;
        std::string fileName;
        size_t lineNumber;
        size_t declPreOffset; // offset in .pre file of first declaration
        std::string pragma;
        bool constQualified;
    };
    std::ostream & operator<<(std::ostream & strm, FunctionData const & val);
    FunctionData GetFunctionData(clang::FunctionDecl const &, clang::SourceManager const &);

    struct EnumVal
    {
        std::string shortName;
        std::string name;
    };
    struct EnumData
    {
        std::string shortName;
        std::string name;
        std::string type;
        std::vector<EnumVal> vals;
        std::string fileName;
        bool forExpr;
        size_t lineNumber;
    };

    struct BIFTaskPragma
    {
        std::string task;
        std::string comment;
        std::string type;
        std::string fileName;
        size_t lineNumber;
    };

    struct BIFTask
    {
        FunctionData func;
        BIFTaskPragma pragma;
        size_t count;
    };


    struct BIFGroup
    {
        int instantiated;
        bool written;
        bool isQualified;
        std::string name;
        std::string shortName;
        std::map<std::string, BIFTask> tasks;
    };

    struct Context
    {
        // The offset of the first declaration is used as the key
        // This keeps the funcs map sorted by first declarations order
        // We do this because we only use the first declaration for overloaded functions
        std::map<size_t, FunctionData> funcs;
        std::map<std::string, EnumData> enums;
        std::map<std::string, std::shared_ptr<LTXC::BIFGroup>> bifGroups;
        std::map<std::string, clang::tooling::Replacements> & replacements;
    };

}
