#pragma once
#include "pugixml.hpp"
#include <string>
#include <vector>

class generator
{
public:
    generator() {}
    virtual ~generator() {}

    virtual void                        generate(const std::string& outputPath, const std::string& schemaPath) = 0;
    virtual void                        buildTypesDatabase(const std::string& schemaPath);
    virtual std::vector<std::string>    getFileList(const std::string& schemaPath) const;
    virtual pugi::xpath_node_set        getIncludeDeclarations() const;
    virtual pugi::xpath_node_set        getEnumerations() const;
    virtual pugi::xpath_node_set        getObjects() const;
    virtual std::vector<pugi::xml_node> getObjectsSortedByDependency() const;
    static pugi::xpath_node_set         getMembers(const pugi::xml_node& node);
    virtual std::string                 getComment(const pugi::xml_node& node) const;
    virtual std::string                 getDefault(const pugi::xml_node& node) const;
    virtual std::string                 getName(const pugi::xml_node& node) const;
    virtual std::string                 mapXsdType(const std::string& xsdType) const;
    virtual std::string                 getType(const pugi::xml_node& node, const std::string& ns = "") const;
    static std::string                  getBaseClass(const pugi::xml_node& node);
    static bool                         isPrimitiveType(const pugi::xml_node& node);
    static bool                         isBaseObject(const pugi::xml_node& node);
    static bool                         derivedFromBaseObject(const pugi::xml_node& node);
    virtual bool                        isEnumeration(const std::string& type) const;
    static bool                         isArray(const pugi::xml_node& node);
    static bool                         isRestriction(const pugi::xml_node& node);
    static bool                         isDependantOn(const pugi::xml_node& a, const pugi::xml_node& b);
    virtual void                        dump(const pugi::xml_node& node, int level = 0) const;

protected:
    bool                                isEnumeratedType(const pugi::xml_node& node);

    pugi::xml_node     root;
    pugi::xml_document doc;
    std::string        inputPath;
    std::vector<std::string> pd_enumerations;
    std::vector<std::string> pd_base_objects;
    std::vector<std::string> pd_objects;
    std::vector<std::string> pd_arrays;
};
