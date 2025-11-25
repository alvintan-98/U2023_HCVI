#include "declarations.h"
#include <map>
#include <iomanip>
#include <iostream>

/*



            auto foundIt = ctx.seenFuncDecls.find(val.name);
            if (foundIt != ctx.seenFuncDecls.end())
            {
                std::cerr << "The function \"" << val << "\" has been overloaded by\n"
                          << "the function \"" << foundIt->second << "\".\n"
                          << "Only the first declaration will be available.\n";
                continue;
            }
            ctx.seenFuncDecls.insert(foundIt, {val.name, val});

*/

namespace LTXC
{
    std::ostream & operator<<(std::ostream & strm, FunctionData const & val)
    {
        strm << val.returnType << " " << val.name << "(";
        int numOfParams = val.params.size();
        for (auto & parameter : val.params)
        {
            strm << parameter.fullType;
            if (--numOfParams > 0)
            {
                strm << ", ";
            }
        }
        strm << ")";
        return strm;
    }

    void processFuncData(Context & ctx)
    {
        std::map<std::string, size_t> seen;

        for(auto & valPair : ctx.funcs)
        {
            auto & val = valPair.second;
            auto it = seen.lower_bound(val.name);
            // If we've already seen a function with this name
            // clear the unique id so this instance will be skipped
            if (it != seen.end() && it->first == val.name)
            {
                val.uniqueId.clear();

                std::cerr << "The function \"" << ctx.funcs[it->second] << "\" has been overloaded by\n"
                          << "the function \"" << val << "\".\n"
                          << "Only the first declaration will be available.\n";

                continue;
            }
            seen.insert(it, {val.name, valPair.first});
        }


    }

    void generateFuncCode(std::stringstream & strm, Context const & ctx)
    {
        // Creates unique symbols pointing to functions
        strm << "\n// Function pointers\n";
        for(auto & valPair : ctx.funcs)
        {
            auto & val = valPair.second;
            if (val.uniqueId.empty())
                continue;

            strm << "// " << val.declPreOffset << "\n";
            strm << "auto " << val.uniqueId << " __attribute__((unused)) = static_cast<" << val.fullReturnType << "(";

            strm << "*)(";
            int numOfParams = val.params.size();
            for (auto & parameter : val.params)
            {
                strm << parameter.fullType;
                if (--numOfParams > 0)
                {
                    strm << ", ";
                }
            }
            strm << ") " << ">(&" << val.name << ");\n";
        }
    }

    void generateMidFuncCode(std::stringstream & strm, Context const & ctx)
    {
        char currentTime[1024];
        time_t now = time(0);
        tm t;
        strftime(currentTime, 1023, "%b %e %Y %H:%M:%S", localtime_r(&now, &t));

        // Creates mid data for functions
        size_t count = 0;
        for(auto & valPair : ctx.funcs)
        {
            ++count;
            auto & val = valPair.second;
            if (val.uniqueId.empty())
                continue;

            bool returnsVoid = val.returnType == "void";

            std::string returnType = returnsVoid ? "void" : "UTL::BasicVar";
            if (!returnsVoid)
            {
                if (val.returnIsConst)
                    returnType += " const";
                if (val.returnIsRef)
                    returnType += " &";
            }
            
            strm << "static UTL::BasicVar UTL_Execute" << count << "(UTL::BasicVar *";
            if (!val.params.empty())
                strm << "params";
            strm << ", int)\n{\n"
                 << "    extern " << returnType << "(*" << val.uniqueId << ")(";

            {
                bool first = true;
                for(auto & param : val.params)
                {
                    if (!first)
                        strm << ", ";
                    strm << "UTL::BasicVar";
                    if (param.isConst)
                        strm << " const";
                    if (param.isRef)
                        strm << " &";
                    first = false;
                }
            }

            strm << ");\n    ";
            if (!returnsVoid)
                strm << "return ";
            strm << "(*" << val.uniqueId << ")(";

            {
                bool first = true;
                for(size_t it = 0; it < val.params.size(); ++it)
                {
                    if (!first)
                        strm << ", ";
                    strm << "params[" << it << "]";
                    first = false;
                }
            }

            strm << ");\n";

            
            if (returnsVoid)
                strm << "    return UTL::BasicVar();\n";

            strm << "}\n";

            strm << "static UTL::FunctionData::ParamData UTL_Params" << count << "[] =\n{\n";
            {
                bool first = true;
                for(auto & param : val.params)
                {
                    bool isNonConstRef = !param.isConst && param.isRef;
                    if (!first)
                        strm << ",\n";
                    strm << "    {" << std::quoted(param.varName) << ", " 
                         << std::quoted(param.typeName) << ", "
                         << (isNonConstRef ? "UTL::FunctionData::OUTPUT" : "UTL::FunctionData::INPUT") << "}";
                    first = false;
                }
            }
            strm << "\n};\n";

            strm << "static UTL::FunctionData UTL_FunctionData" << count << "("
                 << std::quoted(val.name) << ", " // function name
                 << std::quoted(val.returnType) << ",\n" // return type
                 << "    " << std::quoted(val.pragma) << ",\n" // pragma options
                 << "    " << val.params.size() // Number of params
                 << ", UTL_Params" << count // Name of type above
                 << ", &UTL_Execute" << count // Name of function above
                 << ", " << std::quoted(currentTime) << ",\n"
                 << "    " << std::quoted(val.fileName) << ", " << val.lineNumber << ");\n\n\n";
        }
    }
}
