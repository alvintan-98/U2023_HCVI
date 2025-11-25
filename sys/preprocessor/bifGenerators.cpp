#include "declarations.h"

#include <iomanip>
#include <regex>

namespace LTXC
{
    namespace
    {
        bool hasMultisiteArguments(FunctionData const & data)
        {
            static std::regex regex { "^(?!Pin).*?M" };
            for(auto & param : data.params)
            {
                if (std::regex_match(param.typeName, regex))
                    return true;
            }
            return false;
        }

        struct BIFContext
        {
            std::set<std::string> groups;
            std::vector<std::pair<std::string, std::string>> ids;
        };

        std::vector<std::string> split(std::string const & str, std::string const & pattern)
        {
            std::regex regex { pattern };
            std::sregex_token_iterator it { str.begin(), str.end(), regex, -1 }, end;
            return {it, end};
        }

        std::string generateClassDeclaration(std::string const & func)
        {
            std::string ret;
            std::string closingBraces;

            auto pieces = split(func, "::");
            auto it = pieces.begin(), end = pieces.end();
            for(; it != end; ++it)
            {
                if (it+1 != end)
                {
                    ret += "namespace " + *it + " { ";
                    closingBraces += " }";
                }
                else
                    ret += "class " + *it + ";";
            }
            
            ret += closingBraces;

            return ret;
        }
    }

    // Generates a function call
    // Has to handle references correctly, method pointer calling, etc.
    void generateExecFunc(std::stringstream & mid, std::string const & id, BIFGroup const & group, BIFTask const & task)
    {
        mid << "static bool " << id << "_exec(BIFGroup * instance, UTL::ArrayOfBasicVar & args)\n"
            << "{\n";
        size_t count = 0;
        for(auto & param : task.func.params)
        {
            mid << "    UTL::" << param.typeName << " arg" << count << " = args[" << count << "].Get" << param.typeName << "();\n";
            ++count;
        }
        mid << "    bool ret = (reinterpret_cast<" << group.name << "&>(*instance).*" 
                    << task.func.uniqueId << ")(";

        bool first = true;

        for(count = 0; count < task.func.params.size(); ++count)
        {
            if (!first)
                mid << ", ";
            first = false;
            mid << "arg" << count;
        }

        mid         << ")"
                    << ";\n";

        count = 0;
        for(auto & param : task.func.params)
        {
            if (param.isRef && !param.isConst)
                mid << "    args[" << count << "] = arg" << count << ";\n";
            ++count;
        }

        mid << "    return ret;\n"
            << "}\n";
    }
    void generateSpecFunc(std::stringstream & mid, std::string const & id, BIFGroup const & group, BIFTask const & task)
    {
        size_t paramCount = task.func.params.size();
        mid << "static void " << id << "_spec(UTL::ArrayOfBasicVar & arguments, std::vector<std::string> & argNames, std::vector<ArgType> & direction)\n"
            << "{\n"
            << "    arguments.Resize(" << paramCount << ", UTL::SV_CONTENT_LOSE);\n"
            << "    argNames.resize(" << paramCount << ");\n"
            << "    direction.resize(" << paramCount << ");\n";

        size_t count = 0;
        for(auto & param : task.func.params)
        {
            const char * argType = "ArgTypeInput";
            if (param.isRef && !param.isConst)
                argType = "ArgTypeOutput";
            mid << "    arguments[" << count << "] = UTL::" << param.typeName << "();\n";
            mid << "    argNames[" << count << "] = \"" << param.varName << "\";\n";
            mid << "    direction[" << count << "] = " << argType << ";\n";
            ++count;
        }

        mid << "}\n";
    }
    void generateDescFunc(std::stringstream & mid, std::string const & id, BIFGroup const & group, BIFTask const & task)
    {
        mid << "static UTL::StringS " << id << "_desc()\n"
            << "{\n"
            << "    return " << task.pragma.comment << ";\n"
            << "}\n";
    }
    void generateModeFunc(std::stringstream & mid, std::string const & id, BIFGroup const & group, BIFTask const & task)
    {
        mid << "static BIF_GROUP_MODE " << id << "_mode()\n"
            << "{\n"
            << "    return " << task.pragma.type << ";\n"
            << "}\n";
    }

    void generateBifCode(std::stringstream & ii, std::stringstream & mid, BIFGroup const & group, BIFTask const & task, BIFContext & ctx)
    {
        if (task.pragma.type != "BIF_GROUP_SINGLE")
        {
            if (hasMultisiteArguments(task.func))
            {
                DisplayError(task.func.fileName, task.func.lineNumber,
                    "BIFGroup task function: " + task.func.name
                        + " has multisite parameters, which is only legal with the mode BIF_GROUP_SINGLE");
            }
        }
        ii << "auto " << task.func.uniqueId << " = &" << task.func.name << ";\n";
        mid << "extern bool (" << group.name << "::*" << task.func.uniqueId << ")(";
        bool firstArg = true;
        for(auto & arg : task.func.params)
        {
            if (!firstArg)
                mid << ", ";
            mid << arg.fullType;
            firstArg = false;
        }
        mid << ");\n";

        static size_t count = 0;
        ++count;

        std::stringstream tmpStrm;
        tmpStrm << "BIF_" << group.shortName << "_" << task.func.shortName << "_" << count;
        auto bifId = tmpStrm.str();

        generateExecFunc(mid, bifId, group, task);
        generateSpecFunc(mid, bifId, group, task);
        generateDescFunc(mid, bifId, group, task);
        generateModeFunc(mid, bifId, group, task);

        //SPR 172435 Removing the namespace when registering this bif
        auto pieces = split(task.func.name, "::");
        ctx.ids.push_back({pieces[pieces.size()-2]+"::"+pieces.back(), bifId});

        mid << "\n\n";
    }

    void generateBifCode(std::stringstream & ii, std::stringstream & mid, BIFGroup const & group, BIFContext & ctx)
    {
        for(auto & taskPair : group.tasks)
        {
            auto & task = taskPair.second;
            // If there's no pragma for this method, skip it
            if (task.pragma.task.empty())
                continue;
            // If we saw a pragma but no method
            if (!task.count)
            {
                DisplayError(task.pragma.fileName, task.pragma.lineNumber,
                    "no task matching pragma: #pragma UTL BIFGroupTask " + task.pragma.task + " " + task.pragma.comment + " " + task.pragma.type);
                continue;
            }
            // If there are two definitions for this method, error
            if (task.count > 1)
            {
                DisplayError(task.func.fileName, task.func.lineNumber,
                    "More than one BIFGroup task function named: " + task.func.name + " - BIF Tasks do not support overloading");
                continue;
            }

            if (ctx.groups.empty())
            {
                mid << "// BIF Groups\n"
                    << "#include <BIFGroup.h>\n"
                    << "#include <vector>\n\n";
            }
            auto it = ctx.groups.find(group.name);
            if (it == ctx.groups.end())
            {
                mid << generateClassDeclaration(group.name) << "\n";
                ctx.groups.insert(group.name);
            }

            generateBifCode(ii, mid, group, task, ctx);
        }
    }

    void generateBifCode(std::stringstream & ii, std::stringstream & mid, Context const & ctx)
    {
        BIFContext bifCtx {};

        for(auto groupPair : ctx.bifGroups)
        {
            auto group = groupPair.second;
            // Skip if not instantiated or if already written
            if (!group || group->instantiated == 0 || group->written)
                continue;
            group->written = true;
            generateBifCode(ii, mid, *group, bifCtx);
        }

        mid << "// Register all bifs\n"
            << "static bool RegisterBifs()\n"
            << "{\n";

        for(auto & id : bifCtx.ids)
        {
            mid << "    UTLRegisterBIFGroupWrapper(\""
                << id.first << "\", "
                << id.second << "_exec, "
                << id.second << "_spec, "
                << id.second << "_desc, "
                << id.second << "_mode);\n";
        }

        mid << "    return true;\n"
            << "}\n"
            << "static bool __attribute__((unused)) bifRegisterDummyVar = RegisterBifs();\n\n";
    }
}
