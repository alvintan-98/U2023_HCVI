//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

#include "WriteOAS3.h"
#include "Exception.h"
#include <iostream>
#include <stdexcept>
#include <stdint.h>
#include <typeinfo>
#include <sstream>
#include <locale>
#include <algorithm>

using namespace std;

static string indent(int level)
{
    string result;

    for (int i = 0; i < level; ++i)
        result += "    ";

    return result;
}

static string removeEscapeSequences(std::string str)
{
    size_t pos = str.find_first_of("\\");
    while (pos != string::npos)
    {
        size_t endpos = str.find_first_of("\n");
        if (endpos != string::npos)
            str.erase(pos);
        else
            str.erase(pos, endpos - pos + 1);
        pos = str.find_first_of("\\");
    }
    return str;
}

static string removeNewlines(std::string str)
{
    str.erase(std::remove(str.begin(), str.end(), '\n'), str.end());
    return str;
}

static string processComment(std::string str)
{
    return removeNewlines(removeEscapeSequences(str));
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

WriteOAS3Source::WriteOAS3Source(ostream& out, const string&)
    : out(out)
    , firstMember(true)
{
}

WriteOAS3Source::~WriteOAS3Source()
{
}

void WriteOAS3Source::write(Top* node)
{
    out << indent(0) << "{" << endl;
    out << indent(1) << "\"components\": {" << endl;
    out << indent(2) << "\"schemas\": {" << endl;

    for (size_t i = 0; i < node->children.size(); ++i)
        node->children[i]->write(*this);

    out << endl
        << indent(2) << "}" << endl;
    out << indent(1) << "}" << endl;
    out << indent(0) << "}" << endl;
}

void WriteOAS3Source::write(Namespace* node)
{
    for (size_t i = 0; i < node->children.size(); ++i)
    {
        node->children[i]->write(*this);
    }
}


void WriteOAS3Source::write(Interface*)
{
    // TODO: Implement this if necessary
}

void WriteOAS3Source::write(Method*)
{
    // TODO: Implement this if necessary
}


string getType(Type* type, int level)
{
    string result;
    switch (type->type)
    {
    case Type::VOID:
        result = indent(level) + "\"type\" : \"null\"\n";
        break;
    case Type::BOOL:
        result = indent(level) + "\"type\" : \"boolean\"\n";
        break;
    case Type::CHAR:
        result = indent(level) + "\"type\" : \"string\"\n";
        break;
    case Type::BYTE:
        result = indent(level) + "\"type\" : \"string\",\n";
        result += indent(level) + "\"format\" : \"byte\"\n";
        break;
    case Type::SHORT:
        result = indent(level) + "\"type\" : \"integer\"\n";
        break;
    case Type::USHORT:
        result = indent(level) + "\"type\" : \"integer\"\n";
        break;
    case Type::INT:
        result = indent(level) + "\"type\" : \"integer\",\n";
        result += indent(level) + "\"format\" : \"int32\"\n";
        break;
    case Type::UINT:
        result = indent(level) + "\"type\" : \"integer\"\n";
        break;
    case Type::LONG:
        result = indent(level) + "\"type\" : \"integer\",\n";
        result += indent(level) + "\"format\" : \"int64\"\n";
        break;
    case Type::ULONG:
        result = indent(level) + "\"type\" : \"integer\"\n";
        break;
    case Type::FLOAT:
        result = indent(level) + "\"type\" : \"number\",\n";
        result += indent(level) + "\"format\" : \"float\"\n";
        break;
    case Type::DOUBLE:
        result = indent(level) + "\"type\" : \"number\",\n";
        result += indent(level) + "\"format\" : \"double\"\n";
        break;
    case Type::STRING:
        result = indent(level) + "\"type\" : \"string\"\n";
        break;
    case Type::ENUM:
        result = indent(level) + "\"$ref\" : \"#/components/schemas/" + type->enumeration->name() + "\"\n";
        break;
    case Type::STRUCT:
        result = indent(level) + "\"$ref\" : \"#/components/schemas/" + type->structure->name() + "\"\n";
        break;
    case Type::UNION:
        result = indent(level) + "\"$ref\" : \"#/components/schemas/" + type->unionn->name() + "\"\n";
        break;
    case Type::INTERFACE:
        result = indent(level) + "\"$ref\" : \"#/components/schemas/" + type->interface->name() + "\"\n";
        break;
    case Type::ARRAY:
        result = indent(level) + "\"type\" : \"array\",\n";
        result += indent(level) + "\"items\" : {\n";
        result += getType(type->array, level + 1);
        result += indent(level) + "}\n";
        break;
    case Type::MAP:
        result = indent(level) + "\"type\" : \"object\"\n";
        break;
    }
    return result;
}

void WriteOAS3Source::write(Structure* s)
{
    level = 3;
    if (firstMember)
        firstMember = false;
    else
        out << "," << endl;

    out << indent(level) << "\"" << s->name() << "\" : {\n"
        << indent(level + 1) << "\"description\" : \"" << processComment(s->token.preComment) << "\",\n"
        << indent(level + 1) << "\"type\" : \"object\",\n"
        << indent(level + 1) << "\"properties\" : {\n";

    // Member types
    for (size_t i = 0; i < s->members.size(); ++i)
    {

        out << indent(level + 2) << "\"" << s->members[i]->name() << "\" : {\n"
            << indent(level + 3) << "\"description\" : \"" << processComment(s->members[i]->token.postComment) << "\",\n";

        out << getType(s->members[i]->type, level + 3);

        out << indent(level + 2) << "}" << ((i < (s->members.size() - 1)) ? "," : "") << endl;
    }

    out << indent(level + 1) << "}\n";
    out << indent(level) << "}";
}


void WriteOAS3Source::write(Union*)
{
    // TODO: Implement this if necessary
    throw std::runtime_error("Not implemented");
}

void WriteOAS3Source::write(Enum* node)
{
    level = 3;
    if (firstMember)
        firstMember = false;
    else
        out << "," << endl;

    if (node->members.empty())
        return;

    out << indent(level) << "\"" << node->name() << "\" : {\n"
        << indent(level + 1) << "\"description\" : \"" << processComment(node->token.preComment) << "\",\n"
        << indent(level + 1) << "\"type\" : \"string\",\n"
        << indent(level + 1) << "\"enum\" : [\n";

    for (size_t i = 0; i < node->members.size(); ++i)
    {
        out << indent(level + 2) << "\"" << node->members[i].name << "\"" << ((i < (node->members.size() - 1)) ? "," : "") << endl;
    }
    out << indent(level + 1) << "]\n";
    out << indent(level) << "}";
}
