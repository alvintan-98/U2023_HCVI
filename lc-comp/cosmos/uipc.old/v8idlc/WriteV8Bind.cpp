//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

#include "WriteV8Bind.h"
#include "Exception.h"
#include <iostream>
#include <stdexcept>
#include <stdint.h>
#include <typeinfo>
#include <sstream>
#include <locale>
#include <algorithm>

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

WriteV8BindHeader::WriteV8BindHeader(ostream& out, const string& basename)
    : out(out)
{
    level = 0;

    // Write the start of the file.

    out << "#pragma once\n"
        << "#include \"" << basename << ".h\"\n"
        << "#include \"uipc/lib/bindings/V8.h\"\n"
        << "namespace V8BindUipc\n{\n"
        << "    struct Tag_" << basename << " {};\n"
        << "    void registerModule(ModuleLookup &, Tag_" << basename << ");\n"
        << "}\n\n";
}


void WriteV8BindHeader::write(Top* top)
{
    // Write the definitions for all interface classes.

    for (size_t i = 0; i < top->children.size(); ++i)
        top->children[i]->write(*this);
}


void WriteV8BindHeader::write(Include* include)
{
    string basename = include->filename;

    size_t pos = basename.rfind(".idl");
    if (pos != string::npos)
        basename.erase(pos);

    out << "#include \"" << basename << ".v8bind.h\"\n";
}


void WriteV8BindHeader::write(Namespace* ns)
{
    for (size_t i = 0; i < ns->children.size(); ++i)
        ns->children[i]->write(*this);
}

void WriteV8BindHeader::write(Structure* s)
{
    std::string name = s->nestedName();
    out << indent(level) << "namespace v8pp { template <> struct convert<" << name << ", void> : convert_as_shared_ptr<" << name << "> {}; }\n";
}

void WriteV8BindHeader::write(Interface* iface)
{
    if (iface->forwardDeclared)
        return;

    // Servant
    std::string parentName = iface->nestedName();

    std::stringstream wrapperNameStrm;
    wrapperNameStrm << "V8AsyncWrapper_" << calcCrc(iface->nestedName());
    std::string wrapperName = wrapperNameStrm.str();

    out << indent(level) << "namespace v8pp { template <> struct is_wrapped_class<" << parentName << "> : std::false_type {}; }\n";

    // Create the wrapper class we need to support async
    // This is because v8pp doesn't have an easy way to use a lambda as a method call
    // So we need a real class to wrap the methods to call V8BindUipc::WrapAsync
    // We enable shared_from_this to let us get the shared_ptr to pass to the async
    // thread, keeping the object alive.
    out << indent(level) << "namespace V8BindUipc { namespace detail {\n";
    out << indent(level + 1) << "// V8Bind11 Async wrapper around: " << iface->nestedName() << '\n';
    out << indent(level + 1) << "struct " << wrapperName << " : " << parentName << ", std::enable_shared_from_this<" << wrapperName << ">\n"
        << indent(level + 1) << "{\n"
        << indent(level + 2) << "using ParentType = " << parentName << ";\n"
        // Inherit the constructors
        << indent(level + 2) << "using ParentType::" << iface->name() << ";\n";

    // Write the per-method wrappers:
    level += 2;
    for (size_t i = 0; i < iface->methods.size(); ++i)
        iface->methods[i]->write(*this);
    level -= 2;

    out << indent(level + 1) << "};\n"
        << indent(level + 1) << "template<> struct is_async_wrapped<" << parentName << "> : std::true_type { using type = " << wrapperName << "; };\n"
        << indent(level) << "} }\n";
}

void WriteV8BindHeader::write(Method* m)
{
    // For async, we create wrapper methods that return a V8 promise.
    // We have a helper function in UipcV8Traits.h that does all the major work for us,
    // we just need to pass it a lambda that returns a value and takes no arguments to call.
    out << "\n"
        << indent(level) << "Local<Promise> " << m->name() << m->argumentSignature(true, true, false) << "\n"
        << indent(level) << "{\n"
        << indent(level + 1) << "auto thisPtr = shared_from_this();\n"
        << indent(level + 1) << "return V8BindUipc::WrapAsync(\n"
        << indent(level + 2) << "[thisPtr";

    // Lambdas have no way to auto-move arguments, but provide 'var=std::move(var)'
    for (size_t i = 0; i < m->arguments.size(); ++i)
        out << ", " << m->arguments[i]->name() << " = std::move(" << m->arguments[i]->name() << ")";

    out << "]() {\n"
        // Call the real method
        << indent(level + 3) << "return (*thisPtr).ParentType::" << m->name() << "(";

    // Pass the arguments:
    for (size_t i = 0; i < m->arguments.size(); ++i)
    {
        if (i > 0)
            out << ',';
        out << '\n'
            << indent(level + 4) << "std::move(" << m->arguments[i]->name() << ")";
    }

    if (m->arguments.size())
        out << '\n'
            << indent(level + 3);

    out << ");\n"
        << indent(level + 2) << "});\n"
        << indent(level) << "}\n";
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

WriteV8BindSource::WriteV8BindSource(ostream& out, const string& basename)
    : out(out)
{
    level = 1;

    out << "#include \"" << basename << ".v8bind.h\"\n"
        << "#include \"uipc/lib/bindings/V8.h\"\n"
        << "#include <memory>\n"
        << "#include <functional>\n"
        << "#include <stdexcept>\n"
        << "#include <iostream>\n\n"
        << "namespace V8BindUipc\n"
        << "{\n"
        << "    using TagType = Tag_" << basename << ";\n\n";
}


WriteV8BindSource::~WriteV8BindSource()
{
    out << "}\n";
}


void WriteV8BindSource::write(Top* top)
{
    out << indent(level) << "void registerModule(ModuleLookup &m, TagType)\n"
        << indent(level) << "{\n"
        << indent(level + 1) << "Isolate* isolate = Isolate::GetCurrent();\n";

    ++level;
    for (size_t i = 0; i < top->children.size(); ++i)
        top->children[i]->write(*this);
    --level;

    out << indent(level) << "}\n";
}


void WriteV8BindSource::write(Namespace* ns)
{
    string nName = ns->nestedName();

    out << indent(level) << "// Namespace: " << nName << "\n";
    // If this is the common namespace, then treat it as the top level namespace:
    out << indent(level) << "[[maybe_unused]] v8pp::module & ns_" << calcCrc(nName) << " = m.get(\"" << nName << "\");\n";

    for (size_t i = 0; i < ns->children.size(); ++i)
        ns->children[i]->write(*this);
}


void WriteV8BindSource::write(Interface* iface)
{
    if (iface->forwardDeclared)
        return;

    // Servant
    std::string parentName = iface->nestedName();

    std::stringstream wrapperNameStrm;
    wrapperNameStrm << "V8AsyncWrapper_" << calcCrc(iface->nestedName());
    std::string wrapperName = wrapperNameStrm.str();

    // V8 class object
    out
        << indent(level) << "// Interface: " << iface->nestedName() << '\n'
        << indent(level) << "{\n"
        << indent(level + 1) << "auto obj = v8pp::class_<detail::" << wrapperName << ", v8pp::shared_ptr_traits>(isolate)\n"
        << indent(level + 2) << ".ctor<" << iface->nestedName() << " const &>()\n"
        << indent(level + 2) << ".ctor<" << iface->nestedName() << "Servant const &>()";

    // per-method bindings:
    for (size_t i = 0; i < iface->methods.size(); ++i)
    {
        out << '\n'
            << indent(level + 2) << ".function(\"" << iface->methods[i]->name() << "\", &detail::" << wrapperName << "::" << iface->methods[i]->name() << ")";
    }
    out << ";\n"
        << indent(level + 1) << "ns_" << calcParentCrc(iface->parent) << ".class_(\"" << iface->name() << "\", obj);\n"
        << indent(level) << "}\n\n";
}

void WriteV8BindSource::write(Method* m)
{
    // For async, we create wrapper methods that return a V8 promise.
    // We have a helper function in UipcV8Traits.h that does all the major work for us,
    // we just need to pass it a lambda that returns a value and takes no arguments to call.
    out << "\n"
        << indent(level) << "Local<Promise> " << m->name() << m->argumentSignature(true, true, false) << "\n"
        << indent(level) << "{\n"
        << indent(level + 1) << "auto thisPtr = shared_from_this();\n"
        << indent(level + 1) << "return V8BindUipc::WrapAsync(\n"
        << indent(level + 2) << "[thisPtr";

    // Lambdas have no way to auto-move arguments, but provide 'var=std::move(var)'
    for (size_t i = 0; i < m->arguments.size(); ++i)
        out << ", " << m->arguments[i]->name() << " = std::move(" << m->arguments[i]->name() << ")";

    out << "]() {\n"
        // Call the real method
        << indent(level + 3) << "return (*thisPtr).ParentType::" << m->name() << "(";

    // Pass the arguments:
    for (size_t i = 0; i < m->arguments.size(); ++i)
    {
        if (i > 0)
            out << ',';
        out << '\n'
            << indent(level + 4) << "std::move(" << m->arguments[i]->name() << ")";
    }

    if (m->arguments.size())
        out << '\n'
            << indent(level + 3);

    out << ");\n"
        << indent(level + 2) << "});\n"
        << indent(level) << "}\n";
}

void WriteV8BindSource::write(Structure* s)
{
    out << indent(level) << "// Struct: " << s->nestedName() << "\n"
        << indent(level) << "{\n";
    // Class def
    std::string classDef = std::string("v8pp::class_<") + s->nestedName() + ", v8pp::shared_ptr_traits>";
    out << indent(level + 1) << "auto obj = " << classDef << "(isolate)";

    // Member var read/write access
    for (size_t i = 0; i < s->members.size(); ++i)
        out << '\n'
            << indent(level + 2) << ".var(\"" << s->members[i]->name() << "\", &" << s->nestedName() << "::" << s->members[i]->name() << ")";

    out << '\n'
        << indent(level + 2) << ".function(\"toJSON\", [](const v8::FunctionCallbackInfo<v8::Value>& args)\n"
        << indent(level + 3) << "{\n"
        << indent(level + 4) << "v8::Isolate* aIsolate = args.GetIsolate();\n" // rename isolate to avoid cppcheck error
        << indent(level + 4) << "auto this_ = " << classDef << "::unwrap_object(aIsolate, args.This());\n"
        << indent(level + 4) << "args.GetReturnValue().Set(V8BindUipc::ToV8(*this_, aIsolate));\n"
        << indent(level + 3) << "})\n"
        // Brace init with members
        << indent(level + 2) << ".ctor<";

    // Member types
    for (size_t i = 0; i < s->members.size(); ++i)
    {
        if (i != 0)
            out << ',';
        out << '\n'
            << indent(level + 3) << "// " << s->members[i]->name()
            << '\n'
            << indent(level + 3) << s->members[i]->type->cppType();
    }
    out << '\n'
        << indent(level + 3) << ">([](v8::FunctionCallbackInfo<v8::Value> const& args) -> std::shared_ptr<" << s->nestedName() << "> {\n"
        // This constructor acts as the default if no args are passed, so we check here if none were passed and create the default:
        << indent(level + 4) << "if (args.Length() == 0) return std::make_shared<" << s->nestedName() << ">();\n"
        << indent(level + 4) << "return std::make_shared<" << s->nestedName() << ">(" << s->nestedName() << " {";

    // Otherwise, we convert the args
    // TODO: Make this have a nice error message if not enough args/wrong types passed
    for (size_t i = 0; i < s->members.size(); ++i)
    {
        if (i != 0)
            out << ',';
        out << '\n'
            << indent(level + 5) << "v8pp::from_v8<" << s->members[i]->type->cppType() << ">(args.GetIsolate(), args[" << i << "])";
    }
    if (s->members.size())
        out << '\n';

    out << indent(level + 5) << "});\n"
        << indent(level + 3) << "});\n";
    out << indent(level + 1) << "ns_" << calcParentCrc(s->parent) << ".class_(\"" << s->name() << "\", obj);\n";
    out << indent(level) << "}\n\n";
}


void WriteV8BindSource::write(Union*)
{
    // TODO: Implement this if necessary
    throw std::runtime_error("Not implemented");
}

void WriteV8BindSource::write(Enum* node)
{
    if (node->members.empty())
        return;

    out << indent(level) << "// Enum: " << node->nestedName() << "\n"
        << indent(level) << "{\n";
    // Class def
    ++level;
    out << indent(level) << "struct " << node->name() << "_type {};\n"
        << indent(level) << "auto obj = v8pp::class_<" << node->name() << "_type>(isolate)\n";
    ++level;
    for (size_t i = 0; i < node->members.size(); ++i)
    {
        if (i != 0)
            out << '\n';
        out << indent(level) << ".static_(\"" << node->members[i].name << "\", " << i << ", true)\n";
        auto lowercase = node->members[i].name;
        std::transform(lowercase.begin(), lowercase.end(), lowercase.begin(), [](unsigned char c) { return std::tolower(c); });
        if (lowercase != node->members[i].name)
            out << indent(level) << ".static_(\"" << lowercase << "\", " << i << ", true)\n";
        out << indent(level) << ".static_(\"" << i << "\", \"" << node->members[i].name << "\", true)";
    }
    out << ";\n";
    --level;

    out << indent(level) << "ns_" << calcParentCrc(node->parent) << ".class_(\"" << node->name() << "\", obj);\n";

    --level;
    out << indent(level) << "}\n\n";
}

//-----------------------------------------------------------------------------
// V8 typescript declarations
//-----------------------------------------------------------------------------


WriteV8BindTypes::WriteV8BindTypes(ostream& out)
    : out(out)
{
    level = 0;
}


WriteV8BindTypes::~WriteV8BindTypes()
{
}


void WriteV8BindTypes::write(Top* top)
{
    out << "/* eslint-disable */\n";
    for (size_t i = 0; i < top->children.size(); ++i)
        top->children[i]->write(*this);
}


void WriteV8BindTypes::write(Namespace* ns)
{
    out << indent(level) << "export namespace " << ns->name() << " {\n";
    ++level;
    for (size_t i = 0; i < ns->children.size(); ++i)
        ns->children[i]->write(*this);
    --level;
    out << indent(level) << "}\n";
}

namespace {
    std::string v8Type(Type* type)
    {
        if (type)
            switch (type->type)
            {
            case Type::VOID:
                return "void";
            case Type::BOOL:
                return "boolean";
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
                return "number";
            case Type::STRING:
                return "string";
            case Type::ENUM:
                return type->enumeration->name();
            case Type::STRUCT:
                return type->structure->name();
            case Type::UNION:
                return type->unionn->name();
            case Type::ARRAY:
            {
                std::stringstream strm;
                strm << v8Type(type->array) << "[]";
                return strm.str();
            }
            case Type::MAP:
            {
                std::stringstream strm;
                strm << "{ [key: " << v8Type(type->map.first) << "]: " << v8Type(type->map.second) << " }";
                return strm.str();
            }
            case Type::INTERFACE:
                return type->interface->name();
            }
        return "any";
    }
}

void WriteV8BindTypes::write(Interface* iface)
{
    if (iface->forwardDeclared)
        return;

    out << indent(level) << "// " << iface->name() << "\n"
        << indent(level) << "export class " << iface->name() << " {";

    ++level;
    for (size_t i = 0; i < iface->methods.size(); ++i)
    {
        writeMethod(iface->methods[i], false);
    }
    --level;
    out << '\n'
        << indent(level) << "}\n";


    out << indent(level) << "// " << iface->name() << "\n"
        << indent(level) << "export interface " << iface->name() << "Interface {";

    ++level;
    for (size_t i = 0; i < iface->methods.size(); ++i)
    {
        writeMethod(iface->methods[i], true);
    }
    --level;
    out << '\n'
        << indent(level) << "}\n";
}

void WriteV8BindTypes::writeMethod(Method* m, bool optional)
{
    out << '\n'
        << indent(level) << (optional ? "" : "public ") << m->name() << (optional ? "?(" : "(");
    // Pass the arguments:
    for (size_t i = 0; i < m->arguments.size(); ++i)
    {
        if (i > 0)
            out << ", ";
        out << m->arguments[i]->name() << ": " << v8Type(m->arguments[i]->type);
    }
    if (optional)
        out << "): " << v8Type(m->returnType) << ";";
    else
        out << "): Promise<" << v8Type(m->returnType) << ">;";
}

void WriteV8BindTypes::write(Structure* s)
{
    out << indent(level) << "// " << s->name() << "\n"
        << indent(level) << "export class " << s->name() << " {";

    // per-method bindings:
    ++level;
    for (size_t i = 0; i < s->members.size(); ++i)
    {
        out << '\n'
            << indent(level) << "public " << s->members[i]->name() << ": " << v8Type(s->members[i]->type) << ';';
    }
    out << '\n'
        << indent(level) << "public toJSON?(): " << s->name() << ";";
    --level;
    out << '\n'
        << indent(level) << "}\n";
}


void WriteV8BindTypes::write(Union*)
{
    // TODO: Implement this if necessary
    throw std::runtime_error("Not implemented");
}


void WriteV8BindTypes::write(Enum* node)
{
    out << indent(level) << "// " << node->name() << '\n'
        << indent(level) << "export const enum " << node->name() << " {\n";
    ++level;
    for (size_t i = 0; i < node->members.size(); ++i)
    {
        out << indent(level) << node->members[i].name << " = " << i << ",\n";
    }
    --level;
    out << indent(level) << "}\n";
}
