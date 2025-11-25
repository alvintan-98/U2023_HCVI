#include <cstdlib>

#include "clang/Tooling/Refactoring.h"
#include "clang/Tooling/CommonOptionsParser.h"

#include "clang/ASTMatchers/ASTMatchFinder.h"
#include "clang/Frontend/CompilerInstance.h"
#include "clang/Rewrite/Core/Rewriter.h"

#include "clang/Lex/Token.h"
#include "clang/Lex/Preprocessor.h"
#include "clang/Lex/LexDiagnostic.h"

#include "clang/Sema/SemaDiagnostic.h"

using namespace clang;
using namespace clang::ast_matchers;
using namespace clang::tooling;
using namespace llvm;

#include <iomanip>
#include <iostream>
#include <fstream>
#include <sstream>
#include <memory>
#include <regex>
#include <ctime>
#include <array>
#include <sys/time.h>

#include "declarations.h"
#include "matchers.h"

using namespace LTXC;

#include "UnisonRelease.h"

// Apply a custom category to all command-line options so that they are the
// only ones displayed.
static cl::OptionCategory MyToolCategory("LTXC Preprocessor");

namespace LTXC
{
    bool globalFailStatus = false;

    std::string GetQualifiedName(NamedDecl const & decl)
    {
        std::string QualName;
        raw_string_ostream OS(QualName);
        auto printPolicy = decl.getASTContext().getPrintingPolicy();
        printPolicy.SuppressScope = false;
        printPolicy.AnonymousTagLocations = false;
        printPolicy.PolishForDeclaration = true;
        printPolicy.SuppressUnwrittenScope = true;
        decl.printQualifiedName(OS, printPolicy);
        return OS.str();
    }

    std::pair<std::string, size_t> GetFileLine(Decl const & decl, SourceManager const & SM)
    {
        // File/line number
        auto sourceLoc = decl.getBeginLoc();
        sourceLoc = SM.getFileLoc(sourceLoc);
        PresumedLoc PLoc = SM.getPresumedLoc(sourceLoc, true);

        if (PLoc.isInvalid())
            return std::make_pair(SM.getFilename(sourceLoc).str(), SM.getSpellingLineNumber(sourceLoc));
        else
            return std::make_pair(PLoc.getFilename(), PLoc.getLine());
    }

    void DisplayError(std::string const & fileName, size_t lineNumber, std::string const & error, bool isWarning)
    {
        if(!isWarning) globalFailStatus = true;
        std::cerr << fileName << ":" << lineNumber << " error: " << error << std::endl;
    }

    void DisplayError(Decl const & decl, SourceManager const & SM, std::string const & error, bool isWarning)
    {
        auto data = GetFileLine(decl, SM);
        DisplayError(data.first, data.second, error, isWarning);
    }

    std::vector<register_type> & registeredHandlers()
    {
        static std::vector<register_type> * instance = new std::vector<register_type>;
        return *instance;
    }
}

class MyMatcher : public MatchFinder
{
public:
    MyMatcher(Context & ctx)
    {
        for(auto & handler : LTXC::registeredHandlers())
        {
            handler(*this, handlers, ctx);
        }
    }

    std::vector<std::unique_ptr<LTXC::callback_type>> handlers;
};



class MyPragmaHandler : public PragmaHandler
{
public:
    MyPragmaHandler(const char * type)
        : PragmaHandler(type)
    {}

    virtual void HandlePragma(Preprocessor & PP, PragmaIntroducer, Token & firstToken) override
    {
        if (firstToken.is(tok::eod))
            return;

        auto location = firstToken.getLocation();

        std::stringstream typeStrm;
        std::string type = PP.getSpelling(firstToken);
        typeStrm << "\"" << "UTL::" << type << "\"";
        PP.Lex(firstToken);

        std::stringstream tmpStrm;
        bool first = true;
        while (firstToken.isNot(tok::eod))
        {
            if (!first && firstToken.hasLeadingSpace())
                tmpStrm << " ";
            tmpStrm << PP.getSpelling(firstToken);
            PP.Lex(firstToken);
            first = false;
        }

        // Otherwise it's a function attribute, which we'll turn into an invisible static_assert
        std::stringstream strm;
        strm << std::quoted(tmpStrm.str());

        std::unique_ptr<Token[]> toksPtr = std::make_unique<Token[]>(7);
        Token * toks = toksPtr.get();

        // Put together a static_cast call, which is fairly safe to
        // insert anywhere. This won't actually show up in the source
        // output, just the AST tree.
        // Static assert will look like: static_assert("UTL::SetFunctionAttribute","stuff after that");
        toks[0].startToken();
        toks[0].setKind(tok::kw_static_assert);
        PP.CreateString("static_assert", toks[0]);
        // Set location of the token for error messages later
        toks[0].setLocation(location);

        toks[1].startToken();
        toks[1].setKind(tok::l_paren);
        PP.CreateString("(", toks[1]);

        toks[2].startToken();
        toks[2].setKind(tok::string_literal);
        PP.CreateString(typeStrm.str(), toks[2]);

        toks[3].startToken();
        toks[3].setKind(tok::comma);
        PP.CreateString(",", toks[3]);

        toks[4].startToken();
        toks[4].setKind(tok::string_literal);
        PP.CreateString(strm.str(), toks[4]);

        toks[5].startToken();
        toks[5].setKind(tok::r_paren);
        PP.CreateString(")", toks[5]);

        toks[6].startToken();
        toks[6].setKind(tok::semi);
        PP.CreateString(";", toks[6]);

        PP.EnterTokenStream(std::move(toksPtr), 7, true, false);
    }
};

class MyFrontend : public ASTFrontendAction {
public:
    MyFrontend(Context & ctx)
        : matcher(ctx)
    {}
    virtual bool BeginInvocation(CompilerInstance & CI) override
    {
        // Handle the '5UI' case, where UI is a gnu extension for imaginary constants
        CI.getDiagnostics().setSeverity(diag::ext_imaginary_constant, diag::Severity::Remark, SourceLocation());
        return true;
    }
    virtual std::unique_ptr<ASTConsumer> CreateASTConsumer (CompilerInstance &CI, StringRef InFile) override
    {
        CI.getPreprocessor().AddPragmaHandler("UTL", new MyPragmaHandler("SetFunctionAttribute"));
        CI.getPreprocessor().AddPragmaHandler("UTL", new MyPragmaHandler("BIFGroupInstantiate"));
        CI.getPreprocessor().AddPragmaHandler("UTL", new MyPragmaHandler("BIFGroupTask"));
        return matcher.newASTConsumer();
    }

    MyMatcher matcher;
};

class MyFactory : public FrontendActionFactory
{
public:
    MyFactory(Context & ctx)
        : ctx(ctx)
    {}
    virtual std::unique_ptr<clang::FrontendAction> create() override
    {
        return std::make_unique<MyFrontend>(ctx);
    }
    Context & ctx;
};

#define STR(str) #str
#define STRING(str) STR(str)

int main(int argc, const char **argv) {
    if (argc != 4)
        return 1;

    const char * args[] = { "preprocessor", argv[1], "--", "g++", "-xc++", STRING(MBITS), "-std=c++20" };
    int argsCount = 7;

    //const char **newArgsConst = newArgs;
    //CommonOptionsParser optionsParser(argc, argv, MyToolCategory);
    CommonOptionsParser optionsParser(argsCount, args, MyToolCategory);
    RefactoringTool tool(optionsParser.getCompilations(),
                         optionsParser.getSourcePathList());

    // GCC 4.4 headers don't seem to declare this all the time, or we
    // forget to include typeinfo, etc... This was a suggested fix for clang when searching online.
    tool.mapVirtualFile("Unison/preprocessor_patch.h", "namespace std { class type_info; }");

    tool.appendArgumentsAdjuster(
        getInsertArgumentAdjuster(
            CommandLineArguments{"-include", "Unison/preprocessor_patch.h"},
            ArgumentInsertPosition::END));

    auto & replacements = tool.getReplacements();

    auto diags = LTXC::getDiagnosticConsumer(replacements);
    tool.setDiagnosticConsumer(diags.get());

    LTXC::Context ctx { .replacements = replacements };
    MyFactory factory { ctx };

    tool.run(&factory);

    // Post process function data
    processFuncData(ctx);

    // Output to stdout
    {
        auto Files = optionsParser.getSourcePathList();
        // Write every file to stdout. Right now we just barf the files without any
        // indication of which files start where, other than that we print the files
        // in the same order we see them.
        LangOptions DefaultLangOptions;
        IntrusiveRefCntPtr<DiagnosticOptions> DiagOpts =
            new DiagnosticOptions();
        IgnoringDiagConsumer DiagnosticPrinter;
        //TextDiagnosticPrinter DiagnosticPrinter(errs(), &*DiagOpts);
        DiagnosticsEngine Diagnostics(
            IntrusiveRefCntPtr<DiagnosticIDs>(new DiagnosticIDs()),
            &*DiagOpts, &DiagnosticPrinter, false);
        auto &FileMgr = tool.getFiles();
        SourceManager Sources(Diagnostics, FileMgr);
        Rewriter Rewrite(Sources, DefaultLangOptions);

        // Get the file id
        auto fileName = Files.front();
        auto fileEntry = *FileMgr.getFile(fileName);
        // Allocate the buffer in case no replacements are made
        auto fileID = Sources.getOrCreateFileID(fileEntry, SrcMgr::C_User);
        Sources.setMainFileID(fileID);

        // Apply the rewrites
        tool.applyAllReplacements(Rewrite);

        // Save the output
        auto & buffer = Rewrite.getEditBuffer(fileID); 

        // Generate code for enums and functions
        std::stringstream iiGenStrm, midCppGenStrm;
        
        // Write out Unison Version info to ii file
        iiGenStrm << std::endl;
        iiGenStrm << "static const char * __attribute__((used)) ";
        iiGenStrm << "UTL_UnisonVersion = \"" << UTL_UNISON_VERSION_KEY << " "
                  << STRING(UTL_UNISON_VERSION) << "\";" << std::endl;
        iiGenStrm << std::endl;

        midCppGenStrm << "#include <UnisonInclude.h>\n\n";
        // Generate from collected data
        generateEnumCode(iiGenStrm, ctx);
        iiGenStrm << std::endl;
        generateFuncCode(iiGenStrm, ctx);
        iiGenStrm << std::endl << std::endl;
        generateMidFuncCode(midCppGenStrm, ctx);
        midCppGenStrm << std::endl;

        generateBifCode(iiGenStrm, midCppGenStrm, ctx);
        iiGenStrm << std::endl;
        midCppGenStrm << std::endl;


        // Write it into the rewriter buffer
        Replacement rep(Sources, Sources.getLocForEndOfFile(fileID), 0, iiGenStrm.str());
        rep.apply(Rewrite);
        //////std::cerr << cppGenStrm.str();
        // Output the buffer to stdout

        std::error_code EC;
        raw_fd_ostream outputFile(argv[2], EC, sys::fs::F_None);
        buffer.write(outputFile);

        // mid file
        std::ofstream midFile;
        midFile.open(argv[3]);
        midFile << midCppGenStrm.str();
        midFile.close();
    }

    return globalFailStatus ? -1 : 0;
}
