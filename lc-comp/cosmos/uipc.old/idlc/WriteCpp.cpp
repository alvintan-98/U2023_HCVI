//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

//#include "ParseTree.h"
#include "WriteCpp.h"
#include <iostream>
#include <algorithm>
#include <stdint.h>

using namespace std;

extern uint32_t calcCrc(const string& text);


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a

static string indent(int level)
{
	string result;

	for (int i = 0; i < level; ++i)
		result += "    ";

	return result;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a

WriteCppHeader::WriteCppHeader(ostream& out)
    : out(out)
{
    level = 0;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a

void WriteCppHeader::write(Top* node)
{
	// Write the start of the file.

    out << "#include \"uipc/lib/UipcClient.h\"\n"
        << "#include \"uipc/lib/UipcException.h\"\n"
        << "#include \"uipc/lib/UipcLocalServer.h\"\n"
        << "#include \"uipc/lib/UipcObject.h\"\n"
        << "#include \"uipc/lib/UipcTraits.h\"\n"
        << "#include <string>\n"
        << "#include <vector>\n"
        << "\n"
        << "#pragma once\n"
        << "\n";

    // CentOS 6 support
    out << "#ifndef SUPPORTS_OVERRIDE_AND_CONSTEXPR\n"
        << "#if __linux__ && !defined(__clang__)\n"
        << "#define SUPPORTS_OVERRIDE_AND_CONSTEXPR ((__GNUC__ * 10000 + __GNUC_MINOR__ * 100 + __GNUC_PATCHLEVEL__) > 40600)\n"
        << "#else\n"
        << "#define SUPPORTS_OVERRIDE_AND_CONSTEXPR 1\n"
        << "#endif\n"
        << "#endif\n";

    // Override
    out << "#ifndef CLASS_MEMBER_OVERRIDE\n"
        << "#if SUPPORTS_OVERRIDE_AND_CONSTEXPR\n"
        << "#define CLASS_MEMBER_OVERRIDE override\n"
        << "#else\n"
        << "#define CLASS_MEMBER_OVERRIDE\n"
        << "#endif\n"
        << "#endif\n\n";

	// Write the definitions for all interface classes.

    for (size_t i = 0; i < node->children.size(); ++i)
        node->children[i]->write(*this);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a

void WriteCppHeader::write(Include* node)
{
    string basename = node->filename;

	size_t pos = basename.rfind(".idl");
	if (pos != string::npos)
		basename.erase(pos);

	out << "#include \"" << basename << ".h\"\n";
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a

void WriteCppHeader::write(Namespace* node)
{
    out << indent(level) << (node->isInline ? "inline " : "") << "namespace " << node->name() << "\n";
    out << indent(level++) << "{\n";

    for (size_t i = 0; i < node->children.size(); ++i)
        node->children[i]->write(*this);

    out << indent(--level) << "}\n";
    out << endl;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a

void WriteCppHeader::write(Interface* node)
{
    if (node->forwardDeclared)
		return;
	
	// Write the client class declaration.

    out << indent(level) << "class " << node->name() << " : public ";
    if (node->base)
        out << node->base->name() << "\n";
	else
        out << "LTXC::Uipc::Client"
            << "\n";

    out << indent(level) << "{\n";
    out << indent(level) << "public:\n";

    out << indent(++level) << node->name() << "();\n";
    out << indent(level) << node->name() << "(LTXC::Uipc::RemoteServer &comms, const std::string &name);\n";
    out << indent(level) << node->name() << "(const LTXC::Uipc::Object &obj);\n";
    out << indent(level) << node->name() << " &operator=(const LTXC::Uipc::Object &obj);\n";
    out << indent(level) << "virtual ~" << node->name() << "();\n";
    out << "\n";
    out << indent(level) << "static const uint32_t uipcClassId = " << calcCrc(node->nestedName()) << "U;\n";

    if (!node->methods.empty())
        out << "\n";

    for (size_t i = 0; i < node->methods.size(); ++i)
        write(node->methods[i], false);

    out << indent(--level) << "};"
        << "\n";
	out << "\n";

	// Write the server class declaration.

    out << indent(level) << "class " << node->name() << "Servant : virtual public ";
    if (node->base)
        out << node->base->name() << "Servant\n";
	else
		out << "LTXC::Uipc::Servant\n";

	out << indent(level) << "{\n";
	out << indent(level) << "public:\n";
    out << indent(++level) << node->name() << "Servant();\n";
    out << indent(level) << "virtual ~" << node->name() << "Servant();\n";
	out << "\n";
    out << indent(level) << "static const uint32_t uipcClassId = " << calcCrc(node->nestedName()) << "U;\n";
    out << indent(level) << "virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;\n";

    if (!node->methods.empty())
        out << "\n";

    for (size_t i = 0; i < node->methods.size(); ++i)
        write(node->methods[i], true);

    out << "\n";
    out << indent(level) << node->name() << "Servant(const " << node->name() << "Servant &) = delete;\n";
    out << indent(level) << node->name() << "Servant &operator=(const " << node->name() << "Servant &) = delete;\n";
    out << "\n";

    out << indent(--level) << "protected:\n";
    out << indent(++level) << "virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;\n";
    out << indent(level) << "virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;\n";
    out << indent(--level) << "};\n";
    out << "\n";
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a

void WriteCppHeader::write(Member* node)
{
    out << indent(level) << node->type->cppType() << " " << node->name() << ";\n";
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a


void WriteCppHeader::write(Structure* node)
{
    out << indent(level) << "struct " << node->name();

    if (node->base)
        out << " : public " << node->base->name();

    out << "\n"
        << indent(level++) << "{\n";

    for (size_t i = 0; i < node->members.size(); ++i)
        node->members[i]->write(*this);
    out << "\n";

    // Write the constructors

    out << indent(level) << node->name() << "();\n";
    out << indent(level) << node->name() << "(const " << node->name() << "&);\n";

    if (!node->members.empty())
    {
        out << indent(level) << node->name() << "(";
        for (size_t i = 0; i < node->members.size(); ++i)
        {
            out << node->members[i]->type->argument("", true, false);
            out << node->members[i]->name();
            if (i < node->members.size() - 1)
                out << ", ";
        }
        out << ");\n";
    }

    out << indent(level) << node->name() << "& operator=(const " << node->name() << "&);\n";

    out << indent(--level) << "};\n";
    out << "\n";
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a

void WriteCppHeader::write(Union* node)
{
    // Write the class declaration.

    out << indent(level) << "class " << node->name() << "\n";

    out << indent(level) << "{\n";
    out << indent(level) << "public:\n";

    out << indent(level + 1) << node->name() << "();\n";
    out << "\n";

    for (size_t i = 0; i < node->members.size(); ++i)
        writeGetSet(node, node->members[i]);

    out << "\n";

    out << indent(level + 1) << "enum class UipcMember\n";
    out << indent(level + 1) << "{\n";
    for (size_t i = 0; i < node->members.size(); ++i)
    {
        out << indent(level + 2) << node->members[i]->name();
        if (i < node->members.size() - 1)
            out << ", ";
        out << "\n";
    }
    out << indent(level + 1) << "};\n";
    out << "\n";

    out << indent(level + 1) << "UipcMember uipcGetWhichMember() const;\n";
    out << indent(level + 1) << "void uipcEncode(LTXC::Uipc::Comms *comms) const;\n";
    out << indent(level + 1) << "void uipcDecode(LTXC::Uipc::Comms *comms);\n";
    out << "\n";

    out << indent(level) << "private:\n";
    out << indent(level + 1) << "UipcMember uipcWhichMember;\n";
    out << "\n";

    for (size_t i = 0; i < node->members.size(); ++i)
        out << indent(level + 1) << node->members[i]->type->cppType() << " " << node->members[i]->name() << "UipcValue;\n";

    out << indent(level) << "};"
        << "\n";
    out << "\n";
}


void WriteCppHeader::writeGetSet(Union*, Member* member)
{
    ++level;

    switch (member->type->type)
    {
    case Type::VOID:
    case Type::BOOL:
    case Type::CHAR:
    case Type::BYTE:
    case Type::SHORT:
    case Type::USHORT:
    case Type::INT:
    case Type::UINT:
    case Type::LONG:
    case Type::ULONG:
    case Type::FLOAT:
    case Type::DOUBLE:
    case Type::ENUM:
        out << indent(level) << member->type->cppType() << " &" << member->name() << "();\n";
        out << indent(level) << member->type->cppType() << " " << member->name() << "() const;\n";
        out << indent(level) << "void " << member->name() << "(" << member->type->cppType() << " value);\n";
        break;
    case Type::STRING:
    case Type::STRUCT:
    case Type::UNION:
    case Type::ARRAY:
    case Type::MAP:
    case Type::INTERFACE:
        out << indent(level) << member->type->cppType() << " &" << member->name() << "();\n";
        out << indent(level) << "const " << member->type->cppType() << " &" << member->name() << "() const;\n";
        out << indent(level) << "void " << member->name() << "(const " << member->type->cppType() << " &value);\n";
        out << indent(level) << "void " << member->name() << "(" << member->type->cppType() << " &&value);\n";
        break;
    }

    --level;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a

void WriteCppHeader::write(Enum* node)
{
    // Write the declaration

    out << indent(level) << "enum class " << node->name() << "\n";
    out << indent(level) << "{\n";

    for (size_t i = 0; i < node->members.size(); ++i)
    {
        out << indent(level + 1) << node->members[i].name;
        if (i < node->members.size() - 1)
            out << ", ";
        out << "\n";
    }

    out << indent(level) << "};\n";
    out << indent(level) << "#if !defined(_MSC_VER) || _MSC_VER > 1900\n"
        << indent(level) << "inline bool operator<(" << node->name() << " lh," << node->name() << " rh)\n"
        << indent(level) << "{\n"
        << indent(level + 1) << "return static_cast<size_t>(lh) < static_cast<size_t>(rh);\n"
        << indent(level) << "}\n"
        << indent(level) << "#endif\n";
    out << "\n";
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a

WriteCppHeaderNoNamespace::WriteCppHeaderNoNamespace(ostream& out)
    : out(out)
{
    level = 0;
}


void WriteCppHeaderNoNamespace::write(Top* node)
{
    for (size_t i = 0; i < node->children.size(); ++i)
        node->children[i]->write(*this);
}


void WriteCppHeaderNoNamespace::write(Namespace* node)
{
    for (size_t i = 0; i < node->children.size(); ++i)
        node->children[i]->write(*this);
}


void WriteCppHeaderNoNamespace::write(Interface* node)
{
    if (node->forwardDeclared)
        return;

    // Write out the Interface's traits

    out << "#if SUPPORTS_OVERRIDE_AND_CONSTEXPR\n";
    out << "namespace LTXC\n";
    out << "{\n";
    out << "    namespace Uipc\n";
    out << "    {\n";
    out << "        template <> struct traits< ::" << node->nestedName() << "> : std::true_type\n";
    out << "        {\n";
    out << "        public:\n";
    out << "            static constexpr const char * name = \"" << node->nestedName() << "\";\n";
    out << "            static const size_t numElements = " << node->methods.size() << ";\n";
    // Minimum of the array size is 1 to support visual studio 2015 being buggy
    out << "            static constexpr const char * names[" << std::max(static_cast<size_t>(1), node->methods.size()) << "] = { ";
    for (auto& method : node->methods)
    {
        out << '"' << method->name() << "\", ";
    }
    out << "};\n";

    out << "        };\n";
    out << "    }\n";
    out << "}\n";
    out << "#endif\n\n";
}


void WriteCppHeaderNoNamespace::write(Structure* node)
{
    out << "extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const " << node->nestedName() << " &arg);\n";
    out << "extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, " << node->nestedName() << " &arg);\n\n";

    // Write out the structure traits

    out << "#if SUPPORTS_OVERRIDE_AND_CONSTEXPR\n";
    out << "namespace LTXC\n";
    out << "{\n";
    out << "    namespace Uipc\n";
    out << "    {\n";
    out << "        template <> struct traits< ::" << node->nestedName() << "> : std::true_type\n";
    out << "        {\n";
    out << "        public:\n";
    out << "            static constexpr const char * name = \"" << node->nestedName() << "\";\n";
    out << "            static const size_t numElements = " << node->members.size() << ";\n";
    out << "            template<class Func>\n";
    out << "            static constexpr void apply(const ::" << node->nestedName() << " & obj, Func && func)\n";
    out << "            {\n";
    for (auto& member : node->members)
    {
        out << "                func(\"" << member->name() << "\", obj." << member->name() << ");\n";
    }
    out << "            }\n";
    out << "        };\n";
    out << "    }\n";
    out << "}\n";
    out << "#endif\n\n";
}


void WriteCppHeaderNoNamespace::write(Union* node)
{
    out << "#if SUPPORTS_OVERRIDE_AND_CONSTEXPR\n";
    out << "namespace LTXC\n";
    out << "{\n";
    out << "    namespace Uipc\n";
    out << "    {\n";
    out << "        template <> struct traits< ::" << node->nestedName() << "> : std::true_type\n";
    out << "        {\n";
    out << "        public:\n";
    out << "            static constexpr const char * name = \"" << node->nestedName() << "\";\n";
    out << "            static const size_t numElements = " << node->members.size() << ";\n";
    out << "            template<class Func>\n";
    out << "            static constexpr void apply(const ::" << node->nestedName() << " & obj, Func && func)\n";
    out << "            {\n";
    out << "                switch(obj.uipcGetWhichMember())\n";
    out << "                {\n";
    for (auto& member : node->members)
    {
        out << "                    case ::" << node->nestedName() << "::UipcMember::" << member->name() << ":\n";
        out << "                        func(\"" << member->name() << "\", obj." << member->name() << "());\n";
        out << "                        break;\n";
    }
    out << "                }\n";
    out << "            }\n";
    out << "        };\n";
    out << "    }\n";
    out << "}\n";
    out << "#endif\n\n";
}


void WriteCppHeaderNoNamespace::write(Enum* node)
{
    out << "extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, " << node->nestedName() << " arg);\n";
    out << "extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, " << node->nestedName() << " &result);\n\n";

    // Write out the enum's traits

    out << "#if SUPPORTS_OVERRIDE_AND_CONSTEXPR\n";
    out << "namespace LTXC\n";
    out << "{\n";
    out << "    namespace Uipc\n";
    out << "    {\n";
    out << "        template <> struct traits< ::" << node->nestedName() << "> : std::true_type\n";
    out << "        {\n";
    out << "        public:\n";
    out << "            static constexpr const char * name = \"" << node->nestedName() << "\";\n";
    out << "            static const size_t numElements = " << node->members.size() << ";\n";
    // Minimum of the array size is 1 to support visual studio 2015 being buggy
    out << "            static constexpr const char * names[" << std::max(static_cast<size_t>(1), node->members.size()) << "] = { ";
    for (auto& memberName : node->members)
    {
        out << '"' << memberName.name << "\", ";
    }
    out << "};\n";

    out << "        };\n";
    out << "    }\n";
    out << "}\n";
    out << "#endif\n\n";
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a

WriteCppSource::WriteCppSource(std::ostream& out, const string& basename)
    : out(out)
{
    level = 0;

    std::string localBasename = basename;

    auto pos = localBasename.rfind("/");
    if (pos != string::npos)
        localBasename.erase(0, pos + 1);

    out << "#include \"" << localBasename << ".h\"" << endl;
	out << "#include \"uipc/lib/UipcClassHierarchy.h\"" << endl;
	out << "#include \"uipc/lib/UipcLocalServer.h\"" << endl;
	out << "#include \"uipc/lib/UipcObject.h\"" << endl;
	out << "#include \"uipc/lib/UipcRemoteServer.h\"" << endl;
	out << "#include \"uipc/lib/UipcServerInputComms.h\"" << endl;
	out << "#include <sstream>" << endl;
	out << endl;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a

void WriteCppSource::write(Top* node)
{
    for (size_t i = 0; i < node->children.size(); ++i)
        node->children[i]->write(*this);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a

void WriteCppSource::write(Namespace* node)
{
    for (size_t i = 0; i < node->children.size(); ++i)
        node->children[i]->write(*this);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a

void WriteCppSource::write(Interface* node)
{
    if (node->forwardDeclared)
        return;

    writeInterfaceClient(node);
    writeInterfaceServer(node);
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a

void WriteCppSource::write(Structure* node)
{
    // Write the constructors

    out << node->nestedName() << "::" << node->name() << "()\n";
    for (size_t i = 0; i < node->members.size(); ++i)
        out << "    " << (i == 0 ? ": " : ", ") << node->members[i]->name() << "()\n";
    out << "{\n";
    out << "}\n";
    out << "\n";

    // Copy constructor
    out << node->nestedName() << "::" << node->name() << "(const " << node->name() << "& rhs)\n";
    if (node->base)
    {
        out << "    : " << node->base->name() << "(rhs)\n";
        if (!node->members.empty())
            out << "    , ";
    }
    else if (!node->members.empty())
        out << "    : ";

    for (size_t i = 0; i < node->members.size(); ++i)
    {
        out << node->members[i]->name() << "(rhs." << node->members[i]->name() << ")\n";
        if (i < node->members.size() - 1)
            out << "    , ";
    }
    out << "{\n";
    out << "}\n";
    out << "\n";

    // Constructor with arguments

    if (!node->members.empty())
    {
        out << node->nestedName() << "::" << node->name() << "(";
        for (size_t i = 0; i < node->members.size(); ++i)
        {
            out << node->members[i]->type->argument("", true, false);
            out << node->members[i]->name();
            if (i < node->members.size() - 1)
                out << ", ";
        }
        out << ")\n    : ";

        for (size_t i = 0; i < node->members.size(); ++i)
        {
            out << node->members[i]->name() << "(" << node->members[i]->name() << ")\n";
            if (i < node->members.size() - 1)
                out << "    , ";
        }
        out << "{\n";
        out << "}\n";
        out << "\n";
    }

    // Assignment Operator
    //
    out << node->nestedName() << "& " << node->nestedName() << "::operator=(const " << node->name() << "& rhs)\n";
    out << "{\n";
    if (node->base)
        out << "    " << node->base->name() << "::operator=(rhs);\n";

    //  FIX_ME: When we upgrade compilers and std::string are thread safe or are not copy on write, then remove the .c_str() for std::string!
    for (size_t i = 0; i < node->members.size(); ++i)
        out << "    " << node->members[i]->name() << " = rhs." << node->members[i]->name() << (node->members[i]->type->type == Type::STRING?".c_str()":"") << ";\n";
    out << "    return *this;\n";
    out << "}\n";
    out << "\n";

    // Write the encoder.

    out << "void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const " << node->nestedName() << " &arg)\n";
    out << "{\n";
    out << "    comms->writeFieldId('s');\n";

    size_t     size = node->members.size();
    Structure* b    = node->base;

	while (b)
	{
		size += b->members.size();
		b = b->base;
	}
	
    out << "    comms->writeUint(" << size << ");\n";

    ++level;
    writeStructureEncode(node);
    --level;

    out << "}\n\n";

    // Write the decoder.

    out << "void uipcDecodeStruct(LTXC::Uipc::Comms *comms, " << node->nestedName() << " &arg)\n";
    out << "{\n";

    writeStructureInitializers(node);

    out << "    comms->checkFieldId('s');\n";
    out << "    uint32_t length = comms->readUint();\n";
    
	out << "    for (uint32_t i = 0; i != length; ++i)\n";
	out << "    {\n";
    out << "        uint32_t member = comms->readUint();\n";
	out << "        switch (member)\n";
	out << "        {\n";

    level += 2;
    writeStructureDecode(node);
    level -= 2;

    out << "        default:\n";
    out << "            comms->skipField();\n";
	out << "            break;\n";
	out << "        }\n";
	out << "    }\n";
	out << "}\n\n";
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a

void WriteCppSource::write(Union* node)
{
    writeUnionConstructor(node);
    writeUnionWhichMember(node);
    writeUnionEncode(node);
    writeUnionDecode(node);

    for (size_t i = 0; i < node->members.size(); ++i)
        writeUnionGetSet(node, node->members[i]);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a

void WriteCppSource::write(Enum* node)
{
    // Write the encoder.

    out << "void uipcEncodeEnum(LTXC::Uipc::Comms *comms, " << node->nestedName() << " arg)\n";
    out << "{\n";
    out << "    switch (arg)\n";
    out << "    {\n";

    for (size_t i = 0; i < node->members.size(); ++i)
    {
        out << "    case " << node->nestedName() << "::" << node->members[i].name << ":\n";
        out << "        comms->writeUint(" << calcCrc(node->members[i].name) << "U);\n";
        out << "        break;\n";
    }

    out << "    default:\n";
    out << "        throw std::runtime_error(\"sending unknown enum value\");\n";
    out << "        break;\n";
    out << "    }\n";
    out << "}\n\n";

    // Write the decoder.

    out << "void uipcDecodeEnum(LTXC::Uipc::Comms *comms, " << node->nestedName() << " &result)\n";
    out << "{\n";
    out << "    uint32_t arg = comms->readUint();\n";
    out << "    switch (arg)\n";
    out << "    {\n";

    for (size_t i = 0; i < node->members.size(); ++i)
    {
        out << "    case " << calcCrc(node->members[i].name) << "U:\n";
        out << "        result = " << node->nestedName() << "::" << node->members[i].name << ";\n";
        out << "        break;\n";
    }

    out << "    }\n";
    out << "}\n\n";
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a


void WriteCppHeader::write(Method* node, bool server)
{
    out << indent(level);
    if (server)
        out << "virtual ";
    out << node->returnType->cppType() << " " << node->name();
    out << node->argumentSignature(true, !server, server);
    if (server)
        out << " { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + \" has not been implemented.\"); }";
    out << ";" << endl;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------a

void WriteCppSource::writeArgumentEncode(Argument* node)
{
    out << indent(level) << "comms->writeUint(" << calcCrc(node->name()) << "U); //" << node->name() << "\n";

    writeTypeEncode(node->type, node->name());
}


void WriteCppSource::writeArgumentDecode(Argument* node)
{
    writeTypeDecode(node->type, node->name());
}


void WriteCppSource::writeStructureInitializers(Structure* node)
{
    if (node->base)
        writeStructureInitializers(node->base);

    for (size_t i = 0; i < node->members.size(); ++i)
    {
        string memberName = "arg." + node->members[i]->name();
        writeTypeInitializer(node->members[i]->type, memberName);
    }
}


void WriteCppSource::writeStructureEncode(Structure* node)
{
    if (node->base)
        writeStructureEncode(node->base);

    for (size_t i = 0; i < node->members.size(); ++i)
    {
        out << indent(1) << "comms->writeUint(" << calcCrc(node->members[i]->name()) << "U);\n";

        string memberName = "arg." + node->members[i]->name();
        writeTypeEncode(node->members[i]->type, memberName);
    }
}


void WriteCppSource::writeStructureDecode(Structure* node)
{
    if (node->base)
        writeStructureDecode(node->base);

    for (size_t i = 0; i < node->members.size(); ++i)
    {
        out << indent(level++) << "case " << calcCrc(node->members[i]->name()) << "U:\n";

        string memberName = "arg." + node->members[i]->name();
        writeTypeDecode(node->members[i]->type, memberName);

		out << indent(level--) << "break;\n";
	}
}


void WriteCppSource::writeUnionConstructor(Union* node)
{
    out << node->nestedName() << "::" << node->name() << "()\n";
    out << "{\n";
    out << indent(1) << "uipcWhichMember = UipcMember::" << node->members[0]->name() << ";\n";

    for (size_t i = 0; i < node->members.size(); ++i)
        writeTypeInitializer(node->members[i]->type, node->members[i]->name() + "UipcValue");

    out << "}\n";
    out << "\n";
}


void WriteCppSource::writeUnionWhichMember(Union* node)
{
    out << node->nestedName() << "::UipcMember " << node->nestedName() << "::uipcGetWhichMember() const\n";
	out << "{\n";
	out << indent(1) << "return uipcWhichMember;\n";
	out << "}\n";
	out << "\n";
}


void WriteCppSource::writeUnionEncode(Union* node)
{
    out << "void " << node->nestedName() << "::uipcEncode(LTXC::Uipc::Comms *comms) const\n";
    out << "{\n";
    out << indent(1) << "comms->writeFieldId('u');\n";
	out << "\n";
	out << indent(1) << "switch (uipcWhichMember)\n";
	out << indent(1) << "{\n";

    for (size_t i = 0; i < node->members.size(); ++i)
	{
        out << indent(1) << "case UipcMember::" << node->members[i]->name() << ":\n";
        out << indent(2) << "comms->writeUint(" << calcCrc(node->members[i]->name()) << "U);\n";
        int l = level;
        level = 2;
        writeTypeEncode(node->members[i]->type, node->members[i]->name() + "UipcValue");
        level = l;
        out << indent(2) << "break;\n";
    }

    out << indent(1) << "}\n";
    out << "}\n"
        << endl;
}


void WriteCppSource::writeUnionDecode(Union* node)
{
    out << "void " << node->nestedName() << "::uipcDecode(LTXC::Uipc::Comms *comms)\n";
    out << "{\n";

    out << indent(1) << "comms->checkFieldId('u');\n";

    out << indent(1) << "uint32_t uipcDiscriminator = comms->readUint();\n";
	out << indent(1) << "switch (uipcDiscriminator)\n";
	out << indent(1) << "{\n";

    for (size_t i = 0; i < node->members.size(); ++i)
	{
        out << indent(1) << "case " << calcCrc(node->members[i]->name()) << "U:\n";
        int l = level;
        level = 2;
        writeTypeDecode(node->members[i]->type, node->members[i]->name() + "UipcValue");
        level = l;
        out << indent(2) << "uipcWhichMember = UipcMember::" << node->members[i]->name() << ";\n";
        out << indent(2) << "break;\n";
    }

    out << indent(1) << "default:\n";
    out << indent(2) << "comms->skipField();\n";
    out << indent(2) << "break;\n";
    out << indent(1) << "}\n";
    out << "}\n"
        << endl;
}


void WriteCppSource::writeUnionGetSet(Union* node, Member* member)
{
    switch (member->type->type)
    {
    case Type::VOID:
    case Type::BOOL:
    case Type::CHAR:
    case Type::BYTE:
    case Type::SHORT:
    case Type::USHORT:
    case Type::INT:
    case Type::UINT:
    case Type::LONG:
    case Type::ULONG:
    case Type::FLOAT:
    case Type::DOUBLE:
    case Type::ENUM:
        out << member->type->cppType() << " & " << node->nestedName() << "::" << member->name() << "()\n";
        out << "{\n";
        out << indent(1) << "if (uipcWhichMember != UipcMember::" << member->name() << ")\n";
        out << indent(2) << "throw std::runtime_error(\"value not set\");\n";
        out << indent(1) << "return " << member->name() << "UipcValue;\n";
        out << "}\n";
        out << "\n";

        out << member->type->cppType() << " " << node->nestedName() << "::" << member->name() << "() const\n";
        out << "{\n";
        out << indent(1) << "if (uipcWhichMember != UipcMember::" << member->name() << ")\n";
        out << indent(2) << "throw std::runtime_error(\"value not set\");\n";
        out << indent(1) << "return " << member->name() << "UipcValue;\n";
        out << "}\n";
        out << "\n";

        out << "void " << node->nestedName() << "::" << member->name() << "(" << member->type->cppType() << " value)\n";
        out << "{\n";
        out << indent(1) << member->name() << "UipcValue = std::move(value);\n";
        out << indent(1) << "uipcWhichMember = UipcMember::" << member->name() << ";\n";
        out << "}\n";
        out << "\n";
        break;

    case Type::STRING:
    case Type::STRUCT:
    case Type::UNION:
    case Type::ARRAY:
    case Type::MAP:
    case Type::INTERFACE:
        out << member->type->cppType() << " &" << node->nestedName() << "::" << member->name() << "()\n";
        out << "{\n";
        out << indent(1) << "if (uipcWhichMember != UipcMember::" << member->name() << ")\n";
        out << indent(2) << "throw std::runtime_error(\"value not set\");\n";
        out << indent(1) << "return " << member->name() << "UipcValue;\n";
        out << "}\n";
        out << "\n";

        out << "const " << member->type->cppType() << " &" << node->nestedName() << "::" << member->name() << "() const\n";
        out << "{\n";
        out << indent(1) << "if (uipcWhichMember != UipcMember::" << member->name() << ")\n";
        out << indent(2) << "throw std::runtime_error(\"value not set\");\n";
        out << indent(1) << "return " << member->name() << "UipcValue;\n";
        out << "}\n";
        out << "\n";

        out << "void " << node->nestedName() << "::" << member->name() << "(const " << member->type->cppType() << " &value)\n";
        out << "{\n";
        out << indent(1) << member->name() << "UipcValue = value;\n";
        out << indent(1) << "uipcWhichMember = UipcMember::" << member->name() << ";\n";
        out << "}\n";
        out << "\n";

        out << "void " << node->nestedName() << "::" << member->name() << "(" << member->type->cppType() << " &&value)\n";
        out << "{\n";
        out << indent(1) << member->name() << "UipcValue = value;\n";
        out << indent(1) << "uipcWhichMember = UipcMember::" << member->name() << ";\n";
        out << "}\n";
        out << "\n";
        break;
    }
}


void WriteCppSource::writeInterfaceClient(Interface* node)
{
    string fullname = node->nestedName();
	string parentName;

    if (node->base)
        parentName = node->base->nestedName();
	else
		parentName = "LTXC::Uipc::Client";

    // Write the class hierarchy

    if (node->base)
    {
        out << "static LTXC::Uipc::ClassHierarchy uipc" << node->name() << "(" << fullname << "::uipcClassId, {" << parentName << "::uipcClassId});\n";
        out << "\n";
    }

	// Write the default constructor.

    out << fullname << "::" << node->name() << "() : " << parentName << "()\n";
	out << "{\n";
    out << "    oref->classId = " << fullname << "::uipcClassId;\n";
	out << "}\n";
	out << "\n";

	// Write the named constructor.

    out << fullname << "::" << node->name() << "(LTXC::Uipc::RemoteServer &server, const std::string &name) : " << parentName << "(server.getNamedObject(" << fullname << "::uipcClassId, name))\n";
	out << "{\n";
	out << "}\n";
	out << "\n";

	// Write the copy constructor.

    out << fullname << "::" << node->name() << "(const LTXC::Uipc::Object &obj) : " << parentName << "(obj)\n";
	out << "{\n";
	out << indent(1) << "if (!LTXC::Uipc::ClassHierarchy::isParentOf(" << fullname << "::uipcClassId, obj.uipcGetClassId()))\n";
	out << indent(2) << "throw LTXC::Uipc::CommsException(\"incompatible object\");\n";
	out << "}\n";
	out << "\n";

	// Write operator =

	out << fullname << " &" << fullname << "::operator=(const LTXC::Uipc::Object &rhs)\n";
	out << "{\n";
	out << indent(1) << "if (!LTXC::Uipc::ClassHierarchy::isParentOf(" << fullname << "::uipcClassId, rhs.uipcGetClassId()))\n";
	out << indent(2) << "throw LTXC::Uipc::CommsException(\"incompatible object\");\n";
    out << "\n";
	out << indent(1) << parentName << "::operator=(rhs);\n";
	out << indent(1) << "return *this;\n";
	out << "}\n";
	out << "\n";

	// Write the destructor

    out << node->nestedName() << "::~" << node->name() << "()\n";
	out << "{\n";
	out << "}\n";
	out << "\n";

	// Now write all the user's methods.

    for (size_t i = 0; i < node->methods.size(); ++i)
        writeMethodClient(node->methods[i]);
}


void WriteCppSource::writeInterfaceServer(Interface* node)
{
	// Constructors.

    out << node->nestedName() << "Servant::" << node->name() << "Servant() : ";
    if (node->base)
        out << node->base->name() << "Servant()\n";
	else
		out << "LTXC::Uipc::Servant()\n";

	out << "{\n";
    out << "    oref->classId = " << node->nestedName() << "Servant::uipcClassId;\n";
    out << "}\n";
    out << "\n";

    out << node->nestedName() << "Servant::~" << node->name() << "Servant()\n";
	out << "{\n";
	out << "}\n";
	out << "\n";

    out << "std::vector<uint32_t> " << node->nestedName() << "Servant::uipcGetParentClassIds() const\n";
	out << "{\n";
	out << "    std::vector<uint32_t> result;\n";
    if (node->base)
        out << "    result.push_back(" << calcCrc(node->base->nestedName()) << "U);\n";
    out << "    return result;\n";
    out << "}\n";
    out << "\n";

    // Write the uipcDecodeMethodCall implementation

    out << "bool " << node->nestedName() << "Servant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)\n";
	out << "{\n";
    out << "    switch (methodId)\n";
    out << "    {\n";

    // Specialization for the uipcGetInterfaceMethods() method

    out << "    case " << calcCrc("uipcGetInterfaceMethods") << "U:\n";
    out << "        {\n";
    out << "        comms->readEndOfData();\n";
    out << "        std::vector<std::string> methods;\n";
    out << "        uipcGetInterfaceMethods(methods);\n";
    out << "        comms->writeNoException();\n";
    out << "        comms->writeArrayOfString(methods);\n";
    out << "        comms->writeEndOfData();\n";
    out << "        }\n";
    out << "        break;\n";

    // Specialization for the uipcPing() method. Why is this not in a base class??

    out << "    case " << calcCrc("uipcPing") << "U: // uipcPing()\n";
    out << "        {\n";
    out << "        comms->readEndOfData();\n";
    out << "        comms->writeNoException();\n";
    out << "        comms->writeEndOfData();\n";
    out << "        }\n";
    out << "        break;\n";

    // All the user-defined methods

    ++level;
    for (size_t i = 0; i < node->methods.size(); ++i)
        writeMethodServer(node->methods[i]);
    --level;

    out << indent(1) << "default:\n";
    out << indent(2) << "return ";
    if (node->base)
        out << node->base->name() << "Servant::uipcDecodeMethodCall(comms, methodId);\n";
	else
		out << "false;\n";

    out << indent(1) << "}\n";
    out << indent(1) << "return true;\n";
	out << "}\n\n";

    // Write the uipcGetInterfaceMethods implementation

    out << "void " << node->nestedName() << "Servant::uipcGetInterfaceMethods(std::vector<std::string> &";
    if ((node->methods.size() > 0) || node->base)
		out << "methods";
	out << ")\n";
	out << "{\n";

    for (size_t i = 0; i < node->methods.size(); ++i)
        out << indent(1) << "methods.push_back(\"" << node->methods[i]->signature() << "\");\n";

    if (node->base)
        out << node->base->name() << "Servant::uipcGetInterfaceMethods(methods);\n";
    out << "}\n\n";
}


void WriteCppSource::writeMethodClient(Method* node)
{
    out << "\n";
    out << node->returnType->cppType() << " " << node->nestedName();
    out << node->argumentSignature(true, true, false) << "\n";
	out << "{\n";
	out << indent(1) << "try\n";
	out << indent(1) << "{\n";
    out << indent(2) << "if (!commsMgr) throw std::runtime_error(\"method call on disconnected object\");\n";
    out << indent(2) << "std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();\n";
    out << indent(2) << "LTXC::Uipc::Comms *comms = ptr.get();\n";
    out << indent(2) << "comms->writeMethodCall(oref->objectId, " << calcCrc(node->name()) << "U);\n";
    out << indent(2) << "comms->writeUint(" << node->arguments.size() << ");\n";

    for (size_t i = 0; i < node->arguments.size(); ++i)
    {
        int l = level;
        level = 2;
        writeArgumentEncode(node->arguments[i]);
        level = l;
    }

    out << indent(2) << "comms->writeEndOfData();\n";

    if (!node->noWait)
    {
        out << indent(2) << "comms->checkExceptions();\n";

        if (node->returnType->type != Type::VOID)
        {
            out << indent(2);
            writeTypeDefinition(node->returnType, "uipcResult");
            int l = level;
            level = 2;
            writeTypeDecode(node->returnType, "uipcResult");
            level = l;
        }

        out << indent(2) << "comms->readEndOfData();\n";

        if (node->returnType->type != Type::VOID)
            out << indent(2) << "return uipcResult;\n";
	}

	out << indent(1) << "}\n";
	out << indent(1) << "catch (LTXC::Uipc::CommsException &exp)\n";
	out << indent(1) << "{\n";
	out << indent(2) << "std::stringstream error;\n";
    out << indent(2) << "error << \", method " << node->nestedName() << "\";\n";
	out << "\n";
	out << indent(2) << "if (oref)\n";
	out << indent(2) << "{\n";
	out << indent(3) << "error << \", object \" << oref->objectId;\n";
	out << indent(3) << "error << \", class \" << oref->classId;\n";
    out << indent(3) << "error << \", server host \" << oref->ipAddress.host;\n";
    out << indent(3) << "error << \", server port \" << oref->ipAddress.port;\n";
	out << indent(3) << "error << \", server pid \" << oref->pid;\n";
	out << indent(2) << "}\n";
	out << indent(2) << "else\n";
	out << indent(3) << "error << \", object reference is null\";\n";
	out << "\n";
	out << indent(2) << "exp.addContext(error.str());\n";
	out << indent(2) << "throw;\n";
	out << indent(1) << "}\n";
    out << "}\n"
        << endl;
}


void WriteCppSource::writeMethodServer(Method* node)
{
    out << indent(level++) << "case " << calcCrc(node->name()) << "U: // " << node->name() << "\n";
    out << indent(level++) << "{\n";

	// Declare all the arguments and the return value.

    for (size_t i = 0; i < node->arguments.size(); ++i)
        writeTypeDefinition(node->arguments[i]->type, node->arguments[i]->name());

    out << "\n";
    if (node->returnType->type != Type::VOID)
        out << indent(level) << node->returnType->cppType() << " uipcResult;\n";

	// Decode the in and in/out arguments from the input stream.

    out << indent(level) << "uint32_t length = comms->readUint();\n";
 
    out << indent(level) << "for (uint32_t i = 0; i != length; ++i)\n";
    out << indent(level) << "{\n";

    if (node->arguments.empty())
    {
        out << indent(level + 1) << "comms->readUint();\n"; // member
        out << indent(level + 1) << "comms->skipField();\n";
    }
    else
    {
        out << indent(level + 1) << "uint32_t member = comms->readUint();\n";
        out << indent(level + 1) << "switch (member)\n";
        out << indent(level + 1) << "{\n";

        for (size_t i = 0; i < node->arguments.size(); ++i)
        {
            out << indent(level + 1) << "case " << calcCrc(node->arguments[i]->name()) << "U:\n";
            level += 2;
            writeTypeDecode(node->arguments[i]->type, node->arguments[i]->name());
            level -= 2;
            out << indent(level + 2) << "break;\n";
        }

        out << indent(level + 1) << "default:\n";
        out << indent(level + 2) << "comms->skipField();\n";
        out << indent(level + 2) << "break;\n";
        out << indent(level + 1) << "}\n";
    }

    out << indent(level) << "}\n";
    out << indent(level) << "comms->readEndOfData();\n";

		out << indent(level) << "try\n";
		out << indent(level++) << "{\n";

    if (!node->noWait && node->returnType->type != Type::VOID)
        out << indent(level) << "uipcResult = " << node->name() << "(";
		else
        out << indent(level) << node->name() << "(";

    for (size_t i = 0; i < node->arguments.size(); ++i)
    {
        if (node->arguments[i]->needsStdMove())
            out << "std::move(" << node->arguments[i]->name() << ")";
        else
            out << node->arguments[i]->name();

        if (i < node->arguments.size() - 1)
            out << ", ";
    }

    out << ");\n";

    out << indent(--level) << "}\n";
    out << indent(level) << "catch (std::exception &" << (!node->noWait ? "exp" : "") << ")\n";
    out << indent(level++) << "{\n";
    // For nowait, we can't pass the exception back
    if (!node->noWait)
    {
        out << indent(level) << "comms->writeException(" << calcCrc("LTXC::Uipc::RemoteException") << "U, exp);\n";
		out << indent(level) << "break;\n";
    }
    out << indent(--level) << "}\n";

    // And we don't write noException or end of data:
    if (!node->noWait)
    {
        out << indent(level) << "comms->writeNoException();\n";
        writeTypeEncode(node->returnType, "uipcResult");

        out << indent(level) << "comms->writeEndOfData();\n";
    }

    out << indent(--level) << "}\n";
	out << indent(--level) << "break;\n";
}


void WriteCppSource::writeTypeEncode(Type* node, const string& varName)
{
    switch (node->type)
    {
    case Type::VOID:
        break;
    case Type::BOOL:
        out << indent(level) << "comms->writeBool(" << varName << ");\n";
        break;
    case Type::CHAR:
        out << indent(level) << "comms->writeChar(" << varName << ");\n";
        break;
    case Type::BYTE:
        out << indent(level) << "comms->writeByte(" << varName << ");\n";
        break;
    case Type::SHORT:
        out << indent(level) << "comms->writeShort(" << varName << ");\n";
        break;
    case Type::USHORT:
        out << indent(level) << "comms->writeUshort(" << varName << ");\n";
        break;
    case Type::INT:
        out << indent(level) << "comms->writeInt(" << varName << ");\n";
        break;
    case Type::UINT:
        out << indent(level) << "comms->writeUint(" << varName << ");\n";
        break;
    case Type::LONG:
        out << indent(level) << "comms->writeLong(" << varName << ");\n";
        break;
    case Type::ULONG:
        out << indent(level) << "comms->writeUlong(" << varName << ");\n";
        break;
    case Type::FLOAT:
        out << indent(level) << "comms->writeFloat(" << varName << ");\n";
        break;
    case Type::DOUBLE:
        out << indent(level) << "comms->writeDouble(" << varName << ");\n";
        break;
    case Type::STRING:
        out << indent(level) << "comms->writeString(" << varName << ");\n";
        break;
    case Type::ENUM:
		out << indent(level) << "uipcEncodeEnum(comms, " << varName << ");\n";
		break;
    case Type::STRUCT:
		out << indent(level) << "uipcEncodeStruct(comms, " << varName << ");\n";
		break;
    case Type::UNION:
		out << indent(level) << varName << ".uipcEncode(comms);\n";
		break;
    case Type::ARRAY:
        writeArrayEncode(node->array, varName);
		break;
    case Type::MAP:
        writeMapEncode(node->map, varName);
        break;
    case Type::INTERFACE:
        out << indent(level) << "comms->writeObject(" << varName << ");\n";
        break;
    }
}


void WriteCppSource::writeArrayEncode(Type* node, const string& varName)
{
    switch (node->type)
    {
    case Type::VOID:
        break;
    case Type::BOOL:
        out << indent(level) << "comms->writeArrayOfBool(" << varName << ");\n";
        break;
    case Type::CHAR:
        out << indent(level) << "comms->writeArrayOfChar(" << varName << ");\n";
        break;
    case Type::BYTE:
        out << indent(level) << "comms->writeArrayOfByte(" << varName << ");\n";
        break;
    case Type::SHORT:
        out << indent(level) << "comms->writeArrayOfShort(" << varName << ");\n";
        break;
    case Type::USHORT:
        out << indent(level) << "comms->writeArrayOfUshort(" << varName << ");\n";
        break;
    case Type::INT:
        out << indent(level) << "comms->writeArrayOfInt(" << varName << ");\n";
        break;
    case Type::UINT:
        out << indent(level) << "comms->writeArrayOfUint(" << varName << ");\n";
        break;
    case Type::LONG:
        out << indent(level) << "comms->writeArrayOfLong(" << varName << ");\n";
        break;
    case Type::ULONG:
        out << indent(level) << "comms->writeArrayOfUlong(" << varName << ");\n";
        break;
    case Type::FLOAT:
        out << indent(level) << "comms->writeArrayOfFloat(" << varName << ");\n";
        break;
    case Type::DOUBLE:
        out << indent(level) << "comms->writeArrayOfDouble(" << varName << ");\n";
        break;
    case Type::STRING:
        out << indent(level) << "comms->writeArrayOfString(" << varName << ");\n";
        break;
    case Type::ENUM:
        out << indent(level) << "comms->writeArrayHeader(" << varName << ".size(), 'e');\n";
        out << indent(level) << "for (size_t i" << level << " = 0; i" << level << " != " << varName << ".size(); ++i" << level << ")\n";
        out << indent(level + 1) << "uipcEncodeEnum(comms, " << varName << "[i" << level << "]);\n";
        break;
    case Type::STRUCT:
        out << indent(level) << "comms->writeArrayHeader(" << varName << ".size(), 's');\n";
        out << indent(level) << "for (size_t i" << level << " = 0; i" << level << " != " << varName << ".size(); ++i" << level << ")\n";
        out << indent(level + 1) << "uipcEncodeStruct(comms, " << varName << "[i" << level << "]);\n";
        break;
    case Type::UNION:
        out << indent(level) << "comms->writeArrayHeader(" << varName << ".size(), 'u');\n";
        out << indent(level) << "for (size_t i" << level << " = 0; i" << level << " != " << varName << ".size(); ++i" << level << ")\n";
        out << indent(level + 1) << varName << "[i" << level << "].uipcEncode(comms);\n";
        break;
    case Type::ARRAY:
        out << indent(level) << "comms->writeArrayHeader(" << varName << ".size(), 'a');\n";
        out << indent(level) << "for (size_t i" << level << " = 0; i" << level << " != " << varName << ".size(); ++i" << level << ")\n";
        out << indent(level) << "{\n";
        out << indent(level + 1) << "auto &array = " << varName << "[i" << level << "];\n";
        ++level;
        writeArrayEncode(node->array, "array");
        --level;
        out << indent(level) << "}\n";
        break;
    case Type::MAP:
        out << indent(level) << "comms->writeArrayHeader(" << varName << ".size(), 'a');\n";
        out << indent(level) << "for (size_t i" << level << " = 0; i" << level << " != " << varName << ".size(); ++i" << level << ")\n";
        out << indent(level) << "{\n";
        out << indent(level + 1) << "auto &map = " << varName << "[i" << level << "];\n";
        ++level;
        writeMapEncode(node->map, "map");
        --level;
        out << indent(level) << "}\n";
        break;
    case Type::INTERFACE:
        out << indent(level) << "comms->writeArrayHeader(" << varName << ".size(), 'o');\n";
        out << indent(level) << "for (size_t i" << level << " = 0; i" << level << " != " << varName << ".size(); ++i" << level << ")\n";
        out << indent(level + 1) << "comms->writeObject(" << varName << "[i" << level << "]);\n";
        break;
    }
}


void WriteCppSource::writeMapEncode(const pair<Type*, Type*>& m, const string& varName)
{
    // A map is encoded as an array of structures which have 2 members (key and value)

    out << indent(level) << "comms->writeArrayHeader(" << varName << ".size(), 's');\n";
    out << indent(level) << "for (auto it" << level << " = " << varName << ".cbegin(); it" << level << " != " << varName << ".cend(); ++it" << level << ")\n";
    out << indent(level) << "{\n";
    out << indent(level + 1) << "comms->writeFieldId('s');\n";
    out << indent(level + 1) << "comms->writeUint(2);\n";

    out << indent(level + 1) << "comms->writeUint(" << calcCrc("key") << "U); // key\n";
    writeTypeEncode(m.first, "it" + to_string(level) + "->first");
    out << indent(level + 1) << "comms->writeUint(" << calcCrc("value") << "U); // value\n";
    writeTypeEncode(m.second, "it" + to_string(level) + "->second");

    out << indent(level) << "}\n";
}


void WriteCppSource::writeTypeDecode(Type* node, const string& varName)
{
    switch (node->type)
    {
    case Type::VOID:
        break;
    case Type::BOOL:
        out << indent(level) << varName << " = comms->readBool();\n";
        break;
    case Type::CHAR:
        out << indent(level) << varName << " = comms->readChar();\n";
        break;
    case Type::BYTE:
        out << indent(level) << varName << " = comms->readByte();\n";
        break;
    case Type::SHORT:
        out << indent(level) << varName << " = comms->readShort();\n";
        break;
    case Type::USHORT:
        out << indent(level) << varName << " = comms->readUshort();\n";
        break;
    case Type::INT:
        out << indent(level) << varName << " = comms->readInt();\n";
        break;
    case Type::UINT:
        out << indent(level) << varName << " = comms->readUint();\n";
        break;
    case Type::LONG:
        out << indent(level) << varName << " = comms->readLong();\n";
        break;
    case Type::ULONG:
        out << indent(level) << varName << " = comms->readUlong();\n";
        break;
    case Type::FLOAT:
        out << indent(level) << varName << " = comms->readFloat();\n";
        break;
    case Type::DOUBLE:
        out << indent(level) << varName << " = comms->readDouble();\n";
        break;
    case Type::STRING:
        out << indent(level) << varName << " = comms->readString();\n";
        break;
    case Type::Type::ENUM:
		out << indent(level) << "uipcDecodeEnum(comms, " << varName << ");\n";
		break;
    case Type::Type::STRUCT:
		out << indent(level) << "uipcDecodeStruct(comms, " << varName << ");\n";
		break;
    case Type::Type::UNION:
		out << indent(level) << varName << ".uipcDecode(comms);\n";
		break;
    case Type::Type::ARRAY:
        writeArrayDecode(node->array, varName);
		break;
    case Type::Type::MAP:
        writeMapDecode(node->map, varName);
        break;
    case Type::INTERFACE:
        out << indent(level) << varName << " = comms->readObject();\n";
        break;
    }
}


void WriteCppSource::writeArrayDecode(Type* node, const string& varName)
{
    switch (node->type)
    {
    case Type::VOID:
        break;
    case Type::BOOL:
        out << indent(level) << varName << " = comms->readArrayOfBool();\n";
        break;
    case Type::CHAR:
        out << indent(level) << varName << " = comms->readArrayOfChar();\n";
        break;
    case Type::BYTE:
        out << indent(level) << varName << " = comms->readArrayOfByte();\n";
        break;
    case Type::SHORT:
        out << indent(level) << varName << " = comms->readArrayOfShort();\n";
        break;
    case Type::USHORT:
        out << indent(level) << varName << " = comms->readArrayOfUshort();\n";
        break;
    case Type::INT:
        out << indent(level) << varName << " = comms->readArrayOfInt();\n";
        break;
    case Type::UINT:
        out << indent(level) << varName << " = comms->readArrayOfUint();\n";
        break;
    case Type::LONG:
        out << indent(level) << varName << " = comms->readArrayOfLong();\n";
        break;
    case Type::ULONG:
        out << indent(level) << varName << " = comms->readArrayOfUlong();\n";
        break;
    case Type::FLOAT:
        out << indent(level) << varName << " = comms->readArrayOfFloat();\n";
        break;
    case Type::DOUBLE:
        out << indent(level) << varName << " = comms->readArrayOfDouble();\n";
        break;
    case Type::STRING:
        out << indent(level) << varName << " = comms->readArrayOfString();\n";
        break;
    case Type::ENUM:
        out << indent(level++) << "{\n";
        out << indent(level) << "size_t uipcLength" << level << " = comms->readArrayHeader('e');\n";
        out << indent(level) << varName << ".resize(uipcLength" << level << ");\n";
        out << indent(level) << "for (size_t i" << level << " = 0; i" << level << " != uipcLength" << level << "; ++i" << level << ")\n";
        out << indent(level + 1) << "uipcDecodeEnum(comms, " << varName << "[i" << level << "]);\n";
        out << indent(--level) << "}\n";
        break;
    case Type::STRUCT:
        out << indent(level++) << "{\n";
        out << indent(level) << "size_t uipcLength" << level << " = comms->readArrayHeader('s');\n";
        out << indent(level) << varName << ".resize(uipcLength" << level << ");\n";
        out << indent(level) << "for (size_t i" << level << " = 0; i" << level << " != uipcLength" << level << "; ++i" << level << ")\n";
        out << indent(level + 1) << "uipcDecodeStruct(comms, " << varName << "[i" << level << "]);\n";
        out << indent(--level) << "}\n";
        break;
    case Type::UNION:
        out << indent(level++) << "{\n";
        out << indent(level) << "size_t uipcLength" << level << " = comms->readArrayHeader('u');\n";
        out << indent(level) << varName << ".resize(uipcLength" << level << ");\n";
        out << indent(level) << "for (size_t i" << level << " = 0; i" << level << " != uipcLength" << level << "; ++i" << level << ")\n";
        out << indent(level + 1) << varName << "[i" << level << "].uipcDecode(comms);\n";
        out << indent(--level) << "}\n";
        break;
    case Type::ARRAY:
        out << indent(level++) << "{\n";
        out << indent(level) << "size_t uipcLength" << level << " = comms->readArrayHeader('a');\n";
        out << indent(level) << varName << ".resize(uipcLength" << level << ");\n";
        out << indent(level) << "for (size_t i" << level << " = 0; i" << level << " != uipcLength" << level << "; ++i" << level << ")\n";
        out << indent(level) << "{\n";
        out << indent(level + 1) << "auto &array = " << varName << "[i" << level << "];\n";
        ++level;
        writeArrayDecode(node->array, "array");
        --level;
        out << indent(level) << "}\n";
        out << indent(--level) << "}\n";
        break;
    case Type::MAP:
        out << indent(level++) << "{\n";
        out << indent(level) << "size_t uipcLength" << level << " = comms->readArrayHeader('a');\n";
        out << indent(level) << varName << ".resize(uipcLength" << level << ");\n";
        out << indent(level) << "for (size_t i" << level << " = 0; i" << level << " != uipcLength" << level << "; ++i" << level << ")\n";
        out << indent(level) << "{\n";
        out << indent(level + 1) << "auto &map = " << varName << "[i" << level << "];\n";
        ++level;
        writeMapDecode(node->map, "map");
        --level;
        out << indent(level) << "}\n";
        out << indent(--level) << "}\n";
        break;
    case Type::INTERFACE:
        out << indent(level++) << "{\n";
        out << indent(level) << "size_t uipcLength" << level << " = comms->readArrayHeader('o');\n";
        out << indent(level) << varName << ".resize(uipcLength" << level << ");\n";
        out << indent(level) << "for (size_t i" << level << " = 0; i" << level << " != uipcLength" << level << "; ++i" << level << ")\n";
        out << indent(level + 1) << varName << "[i" << level << "] = comms->readObject();\n";
        out << indent(--level) << "}\n";
        break;
        break;
    }
}


void WriteCppSource::writeMapDecode(const pair<Type*, Type*>& m, const string& varName)
{
    // A map is encoded as an array of structures which have 2 members (key and value)

    out << indent(level++) << "{\n";
    out << indent(level) << "size_t uipcLength" << level << " = comms->readArrayHeader('s');\n";
    out << indent(level) << "for (size_t i" << level << " = 0; i" << level << " != uipcLength" << level << "; ++i" << level << ")\n";
    out << indent(level++) << "{\n";

    out << indent(level) << "comms->checkFieldId('s');\n";
    out << indent(level) << "if (comms->readUint() != 2)\t// Length\n";
    out << indent(level + 1) << "throw std::runtime_error(\"map length is not two\");\n";

    out << indent(level) << "comms->readUint();\n"; // The key
    writeTypeDefinition(m.first, "UipcMapKey");
    writeTypeDecode(m.first, "UipcMapKey");

    out << indent(level) << "comms->readUint();\n"; // The value
    writeTypeDefinition(m.second, "UipcMapValue");
    writeTypeDecode(m.second, "UipcMapValue");

    out << indent(level) << varName << "[UipcMapKey] = UipcMapValue;\n";
    out << indent(--level) << "}\n";
    out << indent(--level) << "}\n";
}


void WriteCppSource::writeTypeDefinition(Type* node, const string& varName)
{
    out << indent(level) << node->cppType() << " " << varName;

    switch (node->type)
    {
    case Type::VOID:
        break;
    case Type::BOOL:
        out << " = false";
        break;
    case Type::CHAR:
        out << " = '\\0'";
        break;
    case Type::BYTE:
    case Type::SHORT:
    case Type::USHORT:
    case Type::INT:
    case Type::UINT:
    case Type::LONG:
    case Type::ULONG:
        out << " = 0";
        break;
    case Type::FLOAT:
    case Type::DOUBLE:
        out << " = 0.0";
        break;
    case Type::STRING:
        break;
    case Type::ENUM:
        out << " = ";
        out << node->enumeration->nestedName() << "::";
        out << node->enumeration->members[0].name;
        break;
    case Type::STRUCT:
    case Type::UNION:
    case Type::ARRAY:
    case Type::MAP:
    case Type::INTERFACE:
        break;
    }

    out << ";\n";
}


void WriteCppSource::writeTypeInitializer(Type* node, const string& varName)
{
    switch (node->type)
	{
    case Type::VOID:
        break;
    case Type::BOOL:
		out << indent(1) << varName << " = false;\n";
		break;
    case Type::CHAR:
		out << indent(1) << varName << " = '\\0';\n";
		break;
    case Type::BYTE:
    case Type::SHORT:
    case Type::USHORT:
    case Type::INT:
    case Type::UINT:
    case Type::LONG:
    case Type::ULONG:
		out << indent(1) << varName << " = 0;\n";
		break;
    case Type::FLOAT:
    case Type::DOUBLE:
		out << indent(1) << varName << " = 0.0;\n";
		break;
    case Type::STRING:
		break;
	case Type::ENUM:
		out << indent(1) << varName << " = ";
        out << node->enumeration->nestedName() << "::";
        out << node->enumeration->members[0].name << ";\n";
		break;
	case Type::STRUCT:
	case Type::UNION:
	case Type::ARRAY:
    case Type::MAP:
    case Type::INTERFACE:
		break;
	}
}
