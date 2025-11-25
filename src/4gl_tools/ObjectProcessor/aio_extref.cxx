// #include "aio_stage1.hxx"
// #include "aio.hxx"
#include "EVO_ExternalRef.hxx"

#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/ExternalReference.h"
#include "TestProg.hxx"
#include <memory>

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetExternalRef function (which takes a EVO_ExternalRef BaseSymbol object as input and
// outputs a ProgramData::ExternalReference object) with the central dispatcher.
std::shared_ptr<ProgramData::ExternalReference> GetExternalRef(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction reg(EV_EXTERNAL_REF, GetExternalRef);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::ExternalReference& programDataExternalReference)
{
    if (object->GetType() != EV_EXTERNAL_REF)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_ExternalRef* externalRef = static_cast<EVO_ExternalRef*>(object);
    if (externalRef == nullptr || externalRef->IsLoaded())
        return;
    externalRef->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataExternalReference, object);

    if (programDataExternalReference.path)
        externalRef->set_source_path(programDataExternalReference.path->c_str());

    if (programDataExternalReference.type)
    {
        switch (programDataExternalReference.type.value())
        {
        case ProgramData::ExternalReferenceType::UnitTestLibrary:
            externalRef->set_external_type("__UnitTestLibrary");
            break;
        }
    }
    if (programDataExternalReference.cacheFile)
        externalRef->set_cache_file(programDataExternalReference.cacheFile->c_str());

    if (programDataExternalReference.cachePath)
        externalRef->set_cache_path(programDataExternalReference.cachePath->c_str());

    for (const ProgramData::Field<std::string>& file : programDataExternalReference.files)
        if (file)
            externalRef->add_source_file(file->c_str());

    if (programDataExternalReference.objectInfo)
        externalRef->set_special_info(programDataExternalReference.objectInfo->c_str());


    if (externalRef->get_external_type_val() == EVO_ExternalRef::UTSO && programDataExternalReference.cacheFile)
        EV_CURTP->addUtso(externalRef->get_cache_fullname(1));

    // find the first child object and make it the start of the list
    // this assumes that the child objects are already loaded
    if (!programDataExternalReference.childObjects.empty())
    {
        BaseSymbol* firstChildObject = GetReferencedObject(programDataExternalReference.childObjects.front());
        if (firstChildObject)
            externalRef->set_object_list(0, firstChildObject, "", 1);
    }
}

std::shared_ptr<ProgramData::ExternalReference> GetExternalRef(const BaseSymbol* object)
{
    tr_check_shm_sem_c                              CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::ExternalReference> rval(new ProgramData::ExternalReference());

    // verify passed in object is externalRef
    if (!object || object->GetType() != EV_EXTERNAL_REF)
        throw runtime_error(string(__FUNCTION__) + " passed in object is not an external ref object");

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const EVO_ExternalRef* externalRef = static_cast<const EVO_ExternalRef*>(object);

    // Only set this field for UTSO, default is EVO but we don't want that to be written
    if (externalRef->get_external_type_val() == EVO_ExternalRef::UTSO)
        rval->type = ProgramData::ExternalReferenceType::UnitTestLibrary;

    const char* path = externalRef->get_source_path();
    if (path && *path)
        rval->path = path;

    const char* cacheFile = externalRef->get_cache_file();
    if (cacheFile && *cacheFile)
        rval->cacheFile = cacheFile;

    const char* cachePath = externalRef->get_cache_path();
    if (cachePath && *cachePath)
        rval->cachePath = cachePath;

    const char* objectInfo = externalRef->get_special_info();
    if (objectInfo && *objectInfo)
        rval->objectInfo = objectInfo;

    int totalFiles = externalRef->total_files();
    for (int sourceFileIndex = 0; sourceFileIndex < totalFiles; ++sourceFileIndex)
    {
        const char* file = externalRef->get_source_file(sourceFileIndex);
        if (file && file[0])
            rval->files.push_back(file);
    }

    // Add child objects
    const BaseSymbol* childListObject = externalRef->get_object_list(0);
    for (; childListObject; childListObject = childListObject->GetNextEvaObject())
    {
        try
        {
            std::shared_ptr<ProgramData::BaseObject> saveObject = ProgramDataObjectFactory::instance().GetProgramDataObject(childListObject);
            rval->childObjects.push_back(saveObject);
        }
        catch (std::exception&)
        {
        }
    }
    return rval;
}
#ifdef LEGACY_ASCII

/////////////////////////////////////////////////////////////////////////////////
// Legacy code

// #include "HP_Object.hxx"
// #include "HPObj4Shm.hxx"
// #include "aio_extref.hxx"

// void StuffExternalRefObject(HP_ObjectNode* node)
// {
//     EVO_ExternalRef* obj = static_cast<EVO_ExternalRef*>(((HPObj4Shm*)node)->GetObjectPointer());
//     if (obj)
//     {
//         EVA_ExternalReference* ref = static_cast<EVA_ExternalReference*>(EVA_ObjectList::instance()->Find(node->GetNames().c_str()));
//         if (ref && !ref->isLoaded)
//         {
//             obj->set_source_path(ref->path.c_str());
//             obj->set_external_type(ref->type.c_str());
//             obj->set_cache_file(ref->cacheFile.c_str());
//             obj->set_cache_path(ref->cachePath.c_str());
//             for (auto file : ref->files)
//                 obj->add_source_file(file.c_str());
//             obj->set_special_info(ref->objectInfo.c_str());
//             obj->set_autobin_state(ref->autoBinCreate ? TRUE : FALSE);
//             ref->isLoaded = true;
//             obj->SetLoaded();
//             if( obj->get_external_type_val() == EVO_ExternalRef::UTSO && !ref->cacheFile.empty() )
//                 EV_CURTP->addUtso( obj->get_cache_fullname( 1 ));
//         }
//     }
// }
#endif