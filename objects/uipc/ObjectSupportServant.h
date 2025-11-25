#pragma once
#include "client_lib/ObjectSupportInterface.h"

namespace UTL { class Object; }

namespace LTXC
{
    namespace ObjectAccess
    {
        class ObjectSupportServantImpl : public LTXC::ObjectAccess::ObjectSupportServant
        {
        public:
            virtual ~ObjectSupportServantImpl() {}
            
            virtual std::vector<LTXC::ObjectAccess::Spec> GetSpecs();
            virtual std::vector<LTXC::ObjectAccess::Spec> GetSpecs(const std::string &units);
            virtual PinData GetPins();
            virtual ActiveObjects GetActiveObjects();
            virtual void AbortExecution();
            virtual void RestoreShmoos();
            virtual std::vector<LTXC::ObjectAccess::ExpressionWithError> GetExpressions(const std::vector<std::string> &list, const GetDataContext &context);
            virtual std::vector<std::string> GetFlowEntryPoints();
            virtual std::string GetTestPathName();
            virtual std::string GetObjectPathName(const std::string &objName);
            virtual std::vector<std::string> GetObjectsPathNames(const std::vector<std::string> &objNames);
            virtual bool AddExtRef(const std::string &extRefFileName, const std::string &extRefPath);
            virtual std::string  MoveObject(const std::string &objectFullName, const std::string &extRefPath);
            virtual void  MoveObjectToTestProgram(const std::string &objectFullName);

            // sbadalya
            virtual FileBrowserStruct GetFileBrowserStruct();
            static ObjectSupportServantImpl * instance();
        };
        
    }
}
