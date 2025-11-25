#include "declarations.h"
#include <iomanip>

namespace LTXC
{
    namespace
    {
        void generateEnum(std::stringstream & strm, EnumData const & data)
        {
            // Format is:

            // static UTL::EnumData::EnumValue UTL_EnumValues1[] =
            // {
            //     {"TM_PASS", UTL::TM_PASS},
            //     {"TM_FAIL", UTL::TM_FAIL},
            //     {"TM_NOTEST", UTL::TM_NOTEST},
            //     {"TM_PARAM_FAIL", UTL::TM_PARAM_FAIL},
            //     {"TM_REPAIRABLE", UTL::TM_REPAIRABLE},
            //     {"TM_TIMEOUT", UTL::TM_TIMEOUT},
            // };
            // static UTL::EnumData UTL_EnumData1("TM_RESULT", &typeid(UTL::TM_RESULT), 6, UTL_EnumValues1, "/vobs/release/x86_64_linux_2.6.32/unison/ltx/include/GlobalEnums.h", 38, 1);

            static size_t count = 0;
            ++count;
            strm << "static UTL::EnumData::EnumValue UTL_EnumValues" << count << "[] =\n{\n";
            bool first = true;
            for(auto & val : data.vals)
            {
                if (!first)
                    strm << ",\n";
                strm << "    {\"" << val.shortName << "\", static_cast<" << data.type << ">(" << val.name << ")}";
                first = false;
            }
            strm << "\n};\n";
            strm << "static UTL::EnumData UTL_EnumData" << count << "(\"" << data.shortName << "\", "
                 << "&typeid(" << data.name << "), " << data.vals.size() << ", UTL_EnumValues" << count << ", "
                 << "\"" << data.fileName << "\", " << data.lineNumber << ", " << (data.forExpr ? "true" : "false") << ");\n";
        }    
    }

    void generateEnumCode(std::stringstream & strm, Context const & ctx)
    {
        if (ctx.enums.empty())
            return;

        strm << "// Enum Data\n\n";
        for(auto & val : ctx.enums)
        {
            generateEnum(strm, val.second);
        }
    }
}
