//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

#include "WritePyBind.h"
#include <iostream>
#include <stdint.h>
#include <typeinfo>
#include <sstream>

using namespace std;

extern uint32_t calcCrc(const string& text);


static string indent(int level)
{
    string result;

    for (int i = 0; i < level; ++i)
        result += "    ";

    return result;
}


static uint32_t calcParentCrc(Node* parent)
{
    if (!parent)
        return 0;
    return calcCrc(parent->nestedName());
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

WritePyBindHeader::WritePyBindHeader(ostream& out, const string& basename)
    : out(out)
{
    level = 0;

    // Write the start of the file.

    out << "#pragma once\n"
        << "#include \"" << basename << ".h\"\n"
        << "#include \"uipc/lib/bindings/Py.h\"\n"
        << "namespace PyBindUipc\n{\n"
        << "    struct Tag_" << basename << " {};\n"
        << "    void registerModule(pybind11::module&, Tag_" << basename << ");\n"
        << "}\n\n";
}


void WritePyBindHeader::write(Top* top)
{
    // Write the definitions for all interface classes.

    for (size_t i = 0; i < top->children.size(); ++i)
        top->children[i]->write(*this);
}


void WritePyBindHeader::write(Include* include)
{
    string basename = include->filename;

    size_t pos = basename.rfind(".idl");
    if (pos != string::npos)
        basename.erase(pos);

    out << "#include \"" << basename << ".pybind.h\"\n";
}


void WritePyBindHeader::write(Namespace* ns)
{
    for (size_t i = 0; i < ns->children.size(); ++i)
        ns->children[i]->write(*this);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

WritePyBindSource::WritePyBindSource(ostream& out, const string& basename, const PythonContext& context)
    : out(out)
    , context(context)
{
    level = 1;

    out << "#include \"" << basename << ".pybind.h\"\n"
        << "#include <functional>\n"
        << "#include <stdexcept>\n"
        << "#include <iostream>\n\n"
        << "namespace PyBindUipc\n"
        << "{\n"
        << "    using TagType = Tag_" << basename << ";\n\n";
}


WritePyBindSource::~WritePyBindSource()
{
    out << "}\n";
}


void WritePyBindSource::write(Top* top)
{
    out << indent(level) << "void registerModule(pybind11::module &ns_0, TagType)\n"
        << indent(level) << "{\n"
        << indent(level + 1) << "using namespace pybind11::literals;\n";

    ++level;
    for (size_t i = 0; i < top->children.size(); ++i)
        top->children[i]->write(*this);
    --level;

    out << indent(level) << "}\n";
}


void WritePyBindSource::write(Namespace* ns)
{
    string nName = ns->nestedName();

    out << indent(level) << "// Namespace: " << nName << "\n";
    // If this is the common namespace, then treat it as the top level namespace:
    if (nName == context.commonModule)
        out << indent(level) << "auto & ns_" << calcCrc(nName) << " = ns_0;\n\n";
    else
        out << indent(level) << "auto ns_" << calcCrc(nName) << " = ns_" << calcParentCrc(ns->parent) << ".def_submodule(\"" << ns->name() << "\");\n\n";

    for (size_t i = 0; i < ns->children.size(); ++i)
        ns->children[i]->write(*this);
}


void WritePyBindSource::write(Interface* iface)
{
    if (iface->forwardDeclared)
        return;

    // Servant
    out << indent(level) << "// PyBind11 Trampoline: " << iface->nestedName() << "Servant - required for implementing virtual functions\n";
    std::string parentName = iface->nestedName();

    std::stringstream trampolineName;
    trampolineName << "PyTrampoline_" << calcCrc(iface->nestedName());
    out << indent(level) << "struct " << trampolineName.str() << " : " << parentName << "Servant\n"
        << indent(level) << "{\n"
        << indent(level + 1) << "using PyBindParentType = " << parentName << "Servant;\n"
        << indent(level + 1) << "using PyBindParentType::" << iface->name() << "Servant;\n"
        << indent(level + 1) << "virtual ~" << trampolineName.str() << "() {}\n";

    ++level;
    for (size_t i = 0; i < iface->methods.size(); ++i)
        iface->methods[i]->write(*this);
    --level;

    out << indent(level) << "};\n\n"
        << indent(level) << "// Interface: " << iface->nestedName() << "Servant\n"
        << indent(level) << "pybind11::class_<" << iface->nestedName() << "Servant, " << trampolineName.str() << ", " << (context.hideUipc ? "" : "LTXC::Uipc::Servant, ") << "std::shared_ptr<" << iface->nestedName() << "Servant>>(ns_" << calcParentCrc(iface->parent) << ", \"" << iface->name() << "Servant\", pybind11::multiple_inheritance())\n"
        << indent(level + 1) << ".def(pybind11::init<>())";

    if (!context.hideUipc)
        out << '\n'
            << indent(level + 1) << ".def_property_readonly_static(\"uipcClassId\", [](pybind11::object){ return " << iface->nestedName() << "Servant::uipcClassId; })\n"
            << indent(level + 1) << ".def(\"uipcGetParentClassIds\", &" << iface->nestedName() << "Servant::uipcGetParentClassIds);\n\n";
    else
        out << ";\n\n";

    // Client object
    out << indent(level) << "// " << iface->nestedName() << '\n'
        << indent(level) << "pybind11::class_<" << iface->nestedName() << ", " << (context.hideUipc ? "" : "LTXC::Uipc::Client, ") << "std::shared_ptr<" << iface->nestedName() << ">>(ns_" << calcParentCrc(iface->parent) << ", \"" << iface->name() << "\")\n"
        << indent(level + 1) << ".def(pybind11::init<>())\n"
        << indent(level + 1) << ".def(pybind11::init<" << iface->nestedName() << "Servant const &>())\n"
        << indent(level + 1) << ".def(pybind11::init<" << iface->nestedName() << " const &>())";

    if (!context.hideUipc)
        out << '\n'
            << indent(level + 1) << ".def(pybind11::init<LTXC::Uipc::RemoteServer &, std::string const &>())\n"
            << indent(level + 1) << ".def(pybind11::init<LTXC::Uipc::Object const &>())\n"
            << indent(level + 1) << ".def_property_readonly_static(\"uipcClassId\", [](){ return " << iface->nestedName() << "::uipcClassId; })";

    for (size_t i = 0; i < iface->methods.size(); ++i)
    {
        out << '\n'
            << indent(level + 1) << ".def(\"" << iface->methods[i]->name() << "\", PyBindUipc::WrapAsync(&" << iface->nestedName() << "::" << iface->methods[i]->name() << "))";
    }

    out << ";\n\n"
        << indent(level) << "// Let pybind11 know that the servant can be converted to the client object\n"
        << indent(level) << "pybind11::implicitly_convertible<" << iface->nestedName() << "Servant, " << iface->nestedName() << ">();\n\n";
}

void WritePyBindSource::write(Method* m)
{
    // We need to catch the pybind11 exception and convert it to a different exception to avoid
    // needing the GIL longer than this function lifetime
    out << "\n"
        << indent(level) << "virtual " << m->returnType->cppType() << " " << m->name() << m->argumentSignature(true, false, false) << " override\n"
        << indent(level) << "{\n"
        << indent(level + 1) << "pybind11::gil_scoped_acquire acquire;\n"
        << indent(level + 1) << "try\n"
        << indent(level + 1) << "{\n"
        << indent(level + 2) << "PYBIND11_OVERLOAD(\n"
        << indent(level + 3) << "PYBIND11_TYPE(" << m->returnType->cppType() << "),\n"
        << indent(level + 3) << "PyBindParentType,\n"
        << indent(level + 3) << m->name();

    for (size_t i = 0; i < m->arguments.size(); ++i)
        out << ",\n"
            << indent(level + 3) << "std::move(" << m->arguments[i]->name() << ")";

    out << '\n'
        << indent(level + 2) << ");\n"
        << indent(level + 1) << "}\n"
        << indent(level + 1) << "catch(pybind11::error_already_set & ex)\n"
        << indent(level + 1) << "{\n"
        << indent(level + 2) << "std::runtime_error newEx(ex.what());\n"
        << indent(level + 2) << "std::cerr << newEx.what() << std::endl;\n"
        << indent(level + 2) << "ex.restore();\n"
        << indent(level + 2) << "throw newEx;\n"
        << indent(level + 1) << "}\n"
        << indent(level) << "}\n";
}

void WritePyBindSource::write(Structure* s)
{
    out << indent(level) << "// Struct: " << s->nestedName() << "\n";
    // Class def
    out << indent(level) << "pybind11::class_<" << s->nestedName() << ">(ns_" << calcParentCrc(s->parent) << ", \"" << s->name() << "\")";

    // Member var read/write access
    for (size_t i = 0; i < s->members.size(); ++i)
        out << '\n'
            << indent(level + 1) << ".def_readwrite(\"" << s->members[i]->name() << "\", &" << s->nestedName() << "::" << s->members[i]->name() << ")";
    out << '\n'
        << indent(level + 1) << ".def(pybind11::init<>())\n" // default constructor
        // Brace init with members
        << indent(level + 1) << ".def(pybind11::init<";

    // Member types
    for (size_t i = 0; i < s->members.size(); ++i)
    {
        if (i != 0)
            out << ',';
        out << '\n'
            << indent(level + 2) << "// " << s->members[i]->name()
            << '\n'
            << indent(level + 2) << s->members[i]->type->cppType();
    }
    out << '\n'
        << indent(level + 1) << ">()";
    if (!s->members.empty())
    {
        out << ",\n"
            << indent(level + 1) << "// Keyword arg names:";
    }

    // Keyword args
    for (size_t i = 0; i < s->members.size(); ++i)
    {
        if (i != 0)
            out << ',';
        out << '\n'
            << indent(level + 1) << '"' << s->members[i]->name() << "\"_a";
    }
    out << '\n'
        << indent(level) << ")";
    out << ";\n\n";
}


void WritePyBindSource::write(Union* u)
{
    out << indent(level) << "// Union: " << u->nestedName() << "\n"
        << indent(level) << "pybind11::class_<" << u->nestedName() << ">(ns_" << calcParentCrc(u->parent) << ", \"" << u->name() << "\")\n"
        << indent(level + 1) << ".def(pybind11::init<>())"; // default constructor

    for (size_t i = 0; i < u->members.size(); ++i)
    {
        // Setter/getter per member, allows for var.member = xyz
        out << '\n'
            << indent(level + 1) << ".def_property(\"" << u->members[i]->name() << "\",\n"
            << indent(level + 2) << "[](" << u->nestedName() << " & var){ return std::ref(var." << u->members[i]->name() << "()); },\n"
            << indent(level + 2) << "[](" << u->nestedName() << " & var, " << u->members[i]->type->cppType() << " val){ var." << u->members[i]->name() << "(std::move(val)); })";
    }

    out << ";\n\n";
}


void WritePyBindSource::write(Enum* e)
{
    out << indent(level) << "// Enum: " << e->nestedName() << "\n";
    out << indent(level) << "pybind11::enum_<" << e->nestedName() << ">(ns_" << calcParentCrc(e->parent) << ", \"" << e->name() << "\")";

    for (size_t i = 0; i < e->members.size(); ++i)
        out << '\n'
            << indent(level + 1) << ".value(\"" << e->members[i].name << "\", " << e->nestedName() << "::" << e->members[i].name << ")";

    out << ";\n\n";
}
