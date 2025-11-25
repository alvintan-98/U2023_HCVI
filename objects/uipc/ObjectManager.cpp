#include "ObjectManager.h"
#include "ObjectManagerSupport.h"
#include "Object.h"
#include "Server.h"
#include "EnumSupport.h"

#include "utl_ObjectAccessor.h"


#include "mtplib/ev_type.h"
#include "mtplib/mtp_sock_ipc_dispatch.hxx"
#include "symtab.hxx"
#include "UTLErrorHandlerSA.hxx"
#include "TestProg.hxx"

#include <boost/container/flat_map.hpp>
#include <boost/container/flat_set.hpp>
#include <boost/thread/lock_algorithms.hpp>
#include <mutex>
#include <array>

#include "X11/Xlib.h"

// Defined in utlrt_main.cpp
extern Display * DisplayP;

namespace LTXC
{
    namespace ObjectAccess
    {
        // Calls the proper servant creator for the object type
        template<typename T, typename... Args>
        typename T::result_type
        CallServantImpl(ObjectType type, T functor, Args&&... args)
        {
            // The Helper template functions are implemented per object in
            // their respective .cpp file
            // Note that there is no default case. This is to ensure a compile
            // time error if a new value is added to the ObjectType enum.
            switch(type)
            {
                case AXIS_OBJECT:
                    return functor.template operator()<AXIS_OBJECT>(std::forward<Args>(args)...);
                case SHMOO_OBJECT:
                    return functor.template operator()<SHMOO_OBJECT>(std::forward<Args>(args)...);
                case MARGIN_OBJECT:
                    return functor.template operator()<MARGIN_OBJECT>(std::forward<Args>(args)...);
                case TEST_GROUP_OBJECT:
                    return functor.template operator()<TEST_GROUP_OBJECT>(std::forward<Args>(args)...);
                case LEVELS_OBJECT:
                    return functor.template operator()<LEVELS_OBJECT>(std::forward<Args>(args)...);
                case SPEC_OBJECT:
                    return functor.template operator()<SPEC_OBJECT>(std::forward<Args>(args)...);
                case PATTERN_OBJECT:
                    return functor.template operator()<PATTERN_OBJECT>(std::forward<Args>(args)...);
                case PATTERN_SETUP_OBJECT:
                    return functor.template operator()<PATTERN_SETUP_OBJECT>(std::forward<Args>(args)...);    
                case SYNC_TABLE_OBJECT:
                    return functor.template operator()<SYNC_TABLE_OBJECT>(std::forward<Args>(args)...);
                case WAVEFORM_TABLE_OBJECT:
                    return functor.template operator()<WAVEFORM_TABLE_OBJECT>(std::forward<Args>(args)...);
                case MEMORY_DESCRIPTOR_OBJECT:
                    return functor.template operator()<MEMORY_DESCRIPTOR_OBJECT>(std::forward<Args>(args)...);
                case FLOW_OBJECT:
                    return functor.template operator()<FLOW_OBJECT>(std::forward<Args>(args)...);
                case FLOWNODE_OBJECT:
                    return functor.template operator()<FLOWNODE_OBJECT>(std::forward<Args>(args)...);
                case SUBFLOW_OBJECT:
                    return functor.template operator()<SUBFLOW_OBJECT>(std::forward<Args>(args)...);
                case FUNCTION_CALL_OBJECT:
                    return functor.template operator()<FUNCTION_CALL_OBJECT>(std::forward<Args>(args)...);
                case LIMIT_TABLE_OBJECT:
                    return functor.template operator()<LIMIT_TABLE_OBJECT>(std::forward<Args>(args)...);
                case BIN_MAP_OBJECT:
                    return functor.template operator()<BIN_MAP_OBJECT>(std::forward<Args>(args)...);
                case BIN_OBJECT:
                    return functor.template operator()<BIN_OBJECT>(std::forward<Args>(args)...);
                case ADAPTERBOARD_OBJECT:
                    return functor.template operator()<ADAPTERBOARD_OBJECT>(std::forward<Args>(args)...);
                case PIN_TYPE_OBJECT:
                    return functor.template operator()<PIN_TYPE_OBJECT>(std::forward<Args>(args)...);    
                case SERIALIZATION_MAP_OBJECT:
                    return functor.template operator()<SERIALIZATION_MAP_OBJECT>(std::forward<Args>(args)...);
                case PIN_STATE_OBJECT:
                    return functor.template operator()<PIN_STATE_OBJECT>(std::forward<Args>(args)...);
                case TIMING_OBJECT:
                  return functor.template operator()<TIMING_OBJECT>(std::forward<Args>(args)...);
                case ALIAS_MAP_OBJECT:
                    return functor.template operator()<ALIAS_MAP_OBJECT>(std::forward<Args>(args)...);
                case FORMAT_SET_OBJECT:
                    return functor.template operator()<FORMAT_SET_OBJECT>(std::forward<Args>(args)...);
                case GDT_OBJECT:
                    return functor.template operator()<GDT_OBJECT>(std::forward<Args>(args)...);
                case PATTERN_DEBUG_OBJECT:
                    return functor.template operator()<PATTERN_DEBUG_OBJECT>(std::forward<Args>(args)...);
                case WAVEFORM_CAPTURE_OBJECT:
                    return functor.template operator()<WAVEFORM_CAPTURE_OBJECT>(std::forward<Args>(args)...);
                case CONCURRENT_TEST_GROUP_OBJECT:
                    return functor.template operator()<CONCURRENT_TEST_GROUP_OBJECT>(std::forward<Args>(args)...);
                case PIN_GROUP_OBJECT:
                    return functor.template operator()<PIN_GROUP_OBJECT>(std::forward<Args>(args)...);
                case CALIBRATION_OBJECT:
                    return functor.template operator()<CALIBRATION_OBJECT>(std::forward<Args>(args)...);
                case APPLICATION_LIBRARY_OBJECT:
                    return functor.template operator()<APPLICATION_LIBRARY_OBJECT>(std::forward<Args>(args)...);
                case BREAK_POINT_OBJECT:
                    return functor.template operator()<BREAK_POINT_OBJECT>(std::forward<Args>(args)...);
                case EXTERNAL_REF_OBJECT:
                    return functor.template operator()<EXTERNAL_REF_OBJECT>(std::forward<Args>(args)...);
                case IMMEDIATE_MODE_OBJECT:
                    return functor.template operator()<IMMEDIATE_MODE_OBJECT>(std::forward<Args>(args)...);
                case MASK_OBJECT:
                    return functor.template operator()<MASK_OBJECT>(std::forward<Args>(args)...);
                case MEMORY_BITMAP_OBJECT:
                    return functor.template operator()<MEMORY_BITMAP_OBJECT>(std::forward<Args>(args)...);
                case MIXED_SIGNAL_DIGITAL_OBJECT:
                    return functor.template operator()<MIXED_SIGNAL_DIGITAL_OBJECT>(std::forward<Args>(args)...);
                case PIN_OBJECT:
                    return functor.template operator()<PIN_OBJECT>(std::forward<Args>(args)...);
                case WAFER_DESCRIPTOR_OBJECT:
                    return functor.template operator()<WAFER_DESCRIPTOR_OBJECT>(std::forward<Args>(args)...);
                case PARAM_OBJECT:
                    return functor.template operator()<PARAM_OBJECT>(std::forward<Args>(args)...);
                case OPERATOR_VARIABLE_OBJECT:
                    return functor.template operator()<OPERATOR_VARIABLE_OBJECT>(std::forward<Args>(args)...);
                case TEST_PROG_OBJECT:
                    return functor.template operator()<TEST_PROG_OBJECT>(std::forward<Args>(args)...);
                case INVALID_OBJECT:
                case MAX_OBJECT:
                    break;
            }
            throw std::runtime_error("Unknown object type requested");
        }
        
        namespace
        {
            typedef std::lock_guard<std::recursive_mutex> lock_type;

            typedef std::pair<ObjectData, ServantPointerType> obj_map_value_type;
            typedef boost::container::flat_map<BaseSymbol*, obj_map_value_type> obj_map_type;
            obj_map_type & ObjectMap()
            {
                static obj_map_type * instance = new obj_map_type;
                return *instance;
            }

            typedef boost::container::flat_map<LTXC::Uipc::Object, ServantPointerType> client_obj_map_type;
            //typedef std::map<LTXC::Uipc::Object, ServantPointerType> client_obj_map_type;
            client_obj_map_type & ClientObjectMap()
            {
                static client_obj_map_type * instance = new client_obj_map_type;
                return *instance;
            }
            // Use this mutex for both maps above
            std::recursive_mutex & object_map_mutex()
            {
                static std::recursive_mutex * instance = new std::recursive_mutex;
                return *instance;
            }

            struct CreateObject
            {
                typedef BaseSymbol* result_type;
                template<ObjectType type>
                result_type operator()(std::string const & name) const
                {
                    return Helper<type>::CreateObject(name);
                }
            };

            // Functor to forward CreateServant to the right ObjectType helper template
            struct CreateServant
            {
                typedef ServantPointerType result_type;
                template<ObjectType type>
                result_type operator()(BaseSymbol *ptr) const
                {
                    return Helper<type>::CreateServant(ptr);
                }
            };

            // Prerequisite - ShmSemaphore must be locked/in scope
            void CleanupObjectMap(std::vector<BaseSymbol*> const & symbols)
            {
                typedef boost::container::flat_set<BaseSymbol*> ptr_set_type;

                // Lock the access to ObjectMap
                lock_type lock(object_map_mutex());

                // Create a set of the symbols
                // flat_set only does one allocation and is faster to iterate/search/etc
                ptr_set_type ptr_set(symbols.begin(), symbols.end());
                auto setEnd = ptr_set.end();

                // For each BaseSymbol in the object map...
                //      if the symbol has been deleted(is not in the set above)
                //      remove it from the ObjectMap
                auto & objMap = ObjectMap();
                for(auto it = objMap.begin(); it != objMap.end(); )
                {
                    if (ptr_set.find(it->first) == setEnd)
                    {
                        auto & ptr = it->second.second;
                        auto * servant = ptr.get();
                        auto * objPtr = dynamic_cast<ObjectPointer *>(servant);
                        if (objPtr)
                            objPtr->clear();
                        it = objMap.erase(it);
                    }
                    else
                        ++it;
                }
            }
        }

        std::shared_ptr<LTXC::Uipc::Servant> GetClientFromObject(UTL::Object const & obj)
        {
            std::shared_ptr<LTXC::Uipc::Servant> ret;
            BaseSymbol * ptr = GetBaseSymbolFromObject(obj);
            if (!ptr)
                return ret;

            lock_type lock(object_map_mutex());
            auto & objMap = ObjectMap();
            auto it = objMap.find(ptr);
            if (it != objMap.end())
                ret = it->second.second;

            return ret;
        }

        ExpressionValue GetExpressionValues(Expr const * expr, GetDataContext const & context)
        {
            ExpressionValue ret {};
            if (!expr)
            {
                ret.Valid = false;
                return ret;
            }

            ret.Name = expr->DisplayCell(ev_ShowExprName) ? : "";
            ret.Expr = expr->DisplayCell(ev_ShowExpr) ? : "";
            ret.Units = expr->DisplayCell(ev_ShowUnits) ? : "";

            // format site range
            int numSites = context.sites.size();
            if (numSites == 1)
            {
                // empty site implives active site
                if (context.sites[0] == SITE::NO_SITES ||
                    context.sites[0] == SITE::LOADED_SITES)
                    ret.Range = expr->FormatRange(EV_CURTP->GetLoadedSites());
                else if (context.sites[0] == SITE::ACTIVE_SITES)
                    ret.Range = expr->FormatRange(EV_CURTP->GetActiveSites());
                // else use current site
                else
                {
                    ev_SiteInfo site(static_cast<ev_SiteNumber>(LTXC::ObjectAccess::ConvertSite(context.sites[0])));
                    ret.Range = expr->FormatRange(site);
                }
            }
            else
            {
                ev_SiteInfo sites;
                for (int i = 0; i < numSites; ++i)
                {
                    sites.AddSite(static_cast<ev_SiteNumber>(LTXC::ObjectAccess::ConvertSite(context.sites[i])));
                }
                ret.Range = expr->FormatRange(sites);
            }

            ret.Valid = true;
            // If we see ?? or ???, expr is not valid
            size_t size = ret.Range.size();
            if ((size == 2 || size == 3) &&
                ret.Range.find_first_not_of('?') == std::string::npos)
                ret.Valid = false;

            return ret;
        }

        // Given a UTL::Object, it looks up the BaseSymbol for the object
        // And if it finds a Servant already created for that BaseSymbol,
        // returns it. Otherwise it creates a new servant and returns that.
        ObjectData ObjectManagerServantImpl::serve(BaseSymbol * ptr)
        {
            if (!ptr)
                throw std::runtime_error("Invalid object - no internal pointer");

            auto type = ConvertType(ptr->GetType());

            lock_type lock(object_map_mutex());
            auto & objMap = ObjectMap();
            auto it = objMap.find(ptr);
            if (it != objMap.end())
                return it->second.first;

            auto servant = CallServantImpl(type, CreateServant(), ptr);
            auto & clientMap = ClientObjectMap();

            Server::instance().serve(servant);
            auto name = ptr->GetName();
            if (!name || name[0] == '\0')
                throw std::runtime_error("Can not serve anonymous, unnamed objects to tool");

            ObjectData data
                {
                    *servant,
                    name ? name : "",
                    type,
                    ptr->GetTransactionId()
                };
            ptr->SetInUipcObjectMap();
            objMap.insert(it, obj_map_type::value_type{ptr, {data, servant}});
            clientMap.insert(client_obj_map_type::value_type{*servant, servant});
            return data;
        }
        ObjectData ObjectManagerServantImpl::serve(UTL::Object & obj)
        {
            return serve(GetBaseSymbolFromObject(obj));
        }
        // Equivalent to Object::Create
        // temporary == true means we will create a temporary object
        // that won't save to the UNA
        ObjectData ObjectManagerServantImpl::CreateImpl(const std::string &name, ObjectType type, bool temporary, bool allowDuplicate)
        {
            // If temporary or allowing duplicate names, ignore reported errors
            ShmSemaphore sem(temporary || allowDuplicate);
            SetProcessTypeAsUI ui;
            
            // Allow duplicates for temporary objects, for example multiple QuickAxis objects in a quick shmoo.
            if (!allowDuplicate && !temporary && !IsValidObjectName(name))
                throw std::runtime_error(std::string("Object with that name already exists: ") + name);

            auto ptr = CallServantImpl(type, CreateObject(), name);
            if (!ptr)
                throw std::runtime_error(std::string("Failed to create object: ") + name);

            // If temporary, set flag to prevent saving to una
            if (temporary)
                ptr->SetCreatedByObjectAccessor();

            auto data = GetObjectData(*uipcGetServer(), ptr);
            if (!data)
                throw std::runtime_error(std::string("Failed to create object: ") + name);

            RefreshLegacyTools();

            return data->first;
        }
        // Equivalent to Object::Find
        ObjectData ObjectManagerServantImpl::Find(const std::string &name)
        {
            ShmSemaphore sem;
            UTL::Object obj(UTL::Object::Find(name.c_str()));
            if (obj.Valid())
                return serve(obj);
            else
                throw std::runtime_error(std::string("Object not found: ") + name);
        }
        // Equivalent to Object::Find
        ObjectData ObjectManagerServantImpl::Find(const std::string &name, ObjectType type)
        {
            ShmSemaphore sem;
            UTL::Object obj(UTL::Object::Find(name.c_str(), ConvertType(type)));
            if (obj.Valid())
                return serve(obj);
            else
                throw std::runtime_error(std::string("Object not found: ") + name);
        }

        // Used to short the returned objects list by name
        struct CompareName
        {
            bool operator()(ObjectData const & lh, ObjectData const & rh) const
            {
                return lh.name < rh.name;
            }
        };


        void UpdateObjectMap(BaseSymbol * ptr)
        {
            auto & objMap = ObjectMap();
            auto it = objMap.find(ptr);
            
            if (it != objMap.end())            
                it->second.first.name = ptr->GetName();
        }

        boost::optional<std::pair<ObjectData, ServantPointerType>> GetObjectData(
            LTXC::Uipc::LocalServer & server,
            BaseSymbol * ptr,
            bool do_create)
        {
            boost::optional<std::pair<ObjectData,ServantPointerType>> ret;

            // Lock the access to ObjectMap
            lock_type lock(object_map_mutex());
            
            auto & objMap = ObjectMap();
            auto it = objMap.find(ptr);
            
            // If the type is already in the ObjectMap, return it
            if (it != objMap.end())
            {
                ret = std::make_pair(it->second.first, it->second.second);
                return ret;
            }

            if (!do_create)
                return ret;

            // Otherwise, grab the fullname, create an ObjectAccessor for it,
            // create the servant, store it in the ObjectMap, and return it.
            // Note that this could potentially be optimized if a method to 
            // create a UTL::Object directly from a BaseSymbol was written.
            try
            {
                auto type = ConvertType(ptr->GetType());
                auto fullname = ptr->GetFullName();
                auto servant = CallServantImpl(type, CreateServant(), ptr);
                auto & clientMap = ClientObjectMap();
                server.serve(servant);
                ObjectData data
                    {
                        *servant,
                        fullname,
                        type,
                        ptr->GetTransactionId(),
                        std::vector<ObjectData>{},
                        ptr->IsReadOnly()
                    };
                ptr->SetInUipcObjectMap();
                objMap.insert(it, obj_map_type::value_type{ptr, {data, servant}});
                clientMap.insert(client_obj_map_type::value_type(*servant, servant));
                ret = std::make_pair(data, servant);
            }
            catch(std::exception &)
            {

            }
            return ret;
        }

        // Gets the symbol list, filters by type, returns the UIPC types
        // in list, sorted by object name
        std::vector<LTXC::ObjectAccess::ObjectData>
        ObjectManagerServantImpl::GetObjectsOfType(LTXC::ObjectAccess::ObjectType type)
        {
            return GetObjectsOfTypes(std::vector<ObjectType>{type});
        }

        std::vector<LTXC::ObjectAccess::ObjectData>
        ObjectManagerServantImpl::GetObjectsOfTypes(std::vector<LTXC::ObjectAccess::ObjectType> const & types)
        {
            std::vector<LTXC::ObjectAccess::ObjectData> ret;

            // Lock the access to the symbol table / BaseSymbols
            ShmSemaphore sem(true);

            // Lock the access to ObjectMap
            lock_type lock(object_map_mutex());

            std::vector<BaseSymbol*> symbols = EV_CURTP->GetSymbolTable().GetSymbolList();
            CleanupObjectMap(symbols);

            boost::container::flat_set<ObjectType> typesSet(types.begin(), types.end());

            // Reserve the vector size to only do one allocation
            ret.reserve(symbols.size());
            // For each symbol...
            for(auto * ptr : symbols)
            {
                ev_type type = ptr->GetType();
                if (!ValidType(type))
                    continue;
                
                auto objType = ConvertType(type);
                if (typesSet.count(objType) == 0)
                    continue;
                // Skip anonymous objects
                auto name = ptr->GetName();
                if (!name)
                    continue;

                // skip temporary test group objects
                if ((type == EV_TESTGROUP || type == EV_CTESTGROUP) &&
                    static_cast<EVO_SharedFlowNode *>(ptr)->IsTempObj())
                    continue;

                auto data = GetObjectData(*uipcGetServer(), ptr);
                if (data)
                {
                    auto dataCopy = data->first;
                    auto & servant = data->second;
                    if (servant)
                    {
                        auto * objectPtr = dynamic_cast<ObjectServantImpl*>(servant.get());
                        if (objectPtr)
                            objectPtr->expandChildren(dataCopy);
                    }
                    ret.push_back(dataCopy);
                }
            }

            std::sort(ret.begin(), ret.end(), CompareName());

            return ret;
        }

        //Temp function for starting legacy tools
        void ObjectManagerServantImpl::LaunchTool(const std::string &objName)
        {
            // Lock the access to the symbol table / BaseSymbols
            ShmSemaphore sem(true);

            // Lock the access to ObjectMap
            lock_type lock(object_map_mutex());

            BaseSymbol *obj = TR_FindSymbol(objName.c_str());
            if(obj)
            {
                EV_Comm_Container *commholder = EV_CURTP->GetCommContainer();
                if(commholder)
                {
                    EV_Comm_tool_ref type = EVC_last_tool;
                    ev_type objType = obj->GetType();
                    const char* name = obj->GetName();//objName.c_str();

                    switch(objType)
                    {
                    case EV_FLOWNODE:
                    case EV_SHARED_FLOWNODE:
                    //case EV_TESTGROUP:
                    case EV_FUNCTION_CALL:
                    case EV_WAFER_DESCRIPTOR:
                    case EV_CTESTGROUP:
                    case EV_IMM_MODE:
                    case EV_APPL_LIB:
                    //case EV_LIMIT_STRUCT:
                    //case EV_LIMIT_TABLE:
                    //case EV_BIN:
                    //case EV_BIN_MAP:
                    case EV_TEST_OPTIONS:
                        type = EVC_ide;
                        break;
                    case EV_FLOW:
                    case EV_NEW_FLOW:
                    case EV_SUBFLOW:
                    case EV_SHARED_SUBFLOW:
                        //type = EVC_flow;
                        break;
                    case EV_PIN_STATE:
                        type = EVC_pinstate;
                        break;
                    case EV_LEVELS:
                        type = EVC_levels;
                        break;
                    case EV_AXIS:
                        //type = EVC_axis;
                        break;
                    case EV_LOADBOARD:
                    case EV_PIN_TYPE:
                    case EV_PIN_GROUP:
                    case EV_PIN:
                    case EV_CONNECTION_SETUP:
                    case EV_CALIBRATION:
                    case EV_SERMAP:
                        type = EVC_device;
                        break;
                    case EV_SPEC:
                    case EV_MASK:
                    case EV_PARAM:
                        type = EVC_spec;
                        break;
                    case EV_MEMORY_BITMAP:
                        type = EVC_bitmap;
                        break;
                    case EV_MEMORY_DESCRIPTOR:
                        type = EVC_memory;
                        break;
                    case EV_MARGIN:
                        //type = EVC_margin;
                        break;
                    case EV_PATTERN_MAP:
                    case EV_PATTERN_GROUP:
                    case EV_TI_PATTERN:
                        type = EVC_pattern;
                        break;
                    case EV_WFCAPTURE:
                    case EV_WFC_TABLE:
                        type = EVC_wf_capture;
                        break;
                    case EV_LOG:
                        type = EVC_log;
                        break;
                    case EV_SHMOO:
                        //type = EVC_plot_data;
                        break;
                    case EV_PATTERN_DEBUG:
                        type = EVC_pattern_debug;
                        break;
                    case EV_GDT:
                        type = EVC_gdt;
                        break;
                    case EV_UWAVEFORM_TABLE:
                    case EV_PAT_SETUP:
                    case EV_SYNC_REFERENCE:
                    case EV_ALIAS_MAP:
                    case EV_FORMAT_SET:
                        type = EVC_psetup;
                        break;
                    case EV_BREAKPOINT:
                        type = EVC_break;
                        break;
                    default:
                        break;
                    }
                    if (type != EVC_last_tool)
                    {
                        EV_Comm *comm = commholder->alloc_comm(NULL, 0, type);
                        comm->examine_object((char *) name, objType);
                        commholder->dealloc_comm(comm);
                    }
                }
            }
        }

        std::string ObjectManagerServantImpl::GetValidObjectCloneName()
        {
            // Lock the access to the symbol table / BaseSymbols
            ShmSemaphore sem(true);

            // Lock the access to ObjectMap
            lock_type lock(object_map_mutex());

            std::string sNewNameBase = "CloneObject_";
            std::string sNewName = "";
            std::string sIndex;
            int index = 0;
            do
            {
                if (index > 100000)
                {
                    throw std::runtime_error(std::string("Could not find valide clone name!"));
                }

                std::ostringstream ostIndex;
                ostIndex << index;
                sIndex = ostIndex.str();

                sNewName = sNewNameBase + sIndex;

                index++;

            }while (!IsValidObjectName(sNewName));

            return sNewName;
        }

        // There should only be one ObjectManager instance.
        ObjectManagerServantImpl * ObjectManagerServantImpl::instance()
        {
            static ObjectManagerServantImpl * instance = new ObjectManagerServantImpl();
            return instance;
        }

        // Allow for removing ptrs from the ObjectMap externally
        // This is used by the UIPC accessor Object::Delete
        // to keep the map clean when the change happened from UIPC
        void RemoveFromObjectMap(BaseSymbol * ptr)
        {
            lock_type lock(object_map_mutex());
            auto & objMap = ObjectMap();
            auto & clientMap = ClientObjectMap();
            auto it = objMap.find(ptr);
            if (it == objMap.end())
                return;

            auto & objData = it->second.first;
            auto & servant = it->second.second;
            auto & obj = objData.obj;

            if (servant)
            {
                auto * objPtr = dynamic_cast<ObjectPointer *>(servant.get());
                if (objPtr)
                    objPtr->clear();
            }

            clientMap.erase(obj);
            objMap.erase(it);
        }

        // Simple wrapper around the ObjectAccess code to reduce the
        // include dependencies.
        // Prerequisite: The ShmSemaphore needs to be grabbed prior to calling this.
        BaseSymbol * GetBaseSymbolFromObject(UTL::Object const & obj)
        {
            return UTL::utl_ObjectAccessor::instance().GetSymbol(obj);
        }

        // Simple wrapper for destroying a BaseSymbol
        // Exists to reduce include dependencies.
        void DestroyBaseSymbol(BaseSymbol * ptr)
        {
            ShmSemaphore sem;
            SetProcessTypeAsUI ui;

            // For AliasMap objects we should call UNO_AliasMap::DestroyAliasMap()
            // instead of BaseSymbol::Destruct()
            switch(ptr->GetType())
            {
                case EV_ALIAS_MAP:
                    (static_cast<UNO_AliasMap *>(ptr))->DestroyAliasMap();
                    break;
                default:
                    ptr->Destruct();
            }

            RefreshLegacyTools();
        }

        void RefreshLegacyTools()
        {        
            EV_CURTP->Notify(EV_TP_NT_STARTBATCH);
            EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);
            if (DisplayP)
                XFlush(DisplayP);
        }

        bool IsValidObjectName(std::string const & name)
        {
            return
                // Symbol name does not exist already
                !TR_SymbolExists(name.c_str()) &&
                // name != program name
                (!EV_CURTP->GetProgName() || name != EV_CURTP->GetProgName()) &&
                // Name isn't a valid UTL::Object
                !UTL::Object::Find(name.c_str()).Valid();
        }

        // Simple wrapper around SharedMemory::lock to reduce the
        // include dependencies
        namespace
        {
            __thread bool semLockedInThread = false;
            boost::recursive_mutex & shmMutex()
            {
                static boost::recursive_mutex * instance = new boost::recursive_mutex;
                return *instance;   
            }
            ExprProcessType exprProcType;
            bool processTypeWasSet = false;
        }

        SetProcessTypeAsUI::SetProcessTypeAsUI() : setType(!processTypeWasSet)
        {
            if (processTypeWasSet)
                return;

            processTypeWasSet = true;
            exprProcType = Expr::GetProcessType();
            Expr::SetProcessType(EXPR_PROC_UI);
        }
        SetProcessTypeAsUI::~SetProcessTypeAsUI()
        {
            if (!setType)
                return;

            processTypeWasSet = false;
            Expr::SetProcessType(exprProcType);
        }

        typedef SharedMemory::lock shmem_mutex_type;
        ShmSemaphore::ShmSemaphore(bool noThrow) :
            shmLock(SharedMemory::Mutex(), boost::defer_lock),
            uipcLock(shmMutex(), boost::defer_lock),
            dispatchLock(SockIpcDispatch::DispatchMutex(), boost::defer_lock),
            setLock(false),
            noThrow(noThrow)
        {
            // If we've already locked using this semaphore, continue
            // without doing anything
            // This allows for recursive semaphores within the same thread
            // while doing minimal checking.
            if (!semLockedInThread)
            {
                boost::lock(shmLock, uipcLock, dispatchLock);
                UipcErrorHasOccurred() = false;
                InUipcUseExceptions() = true;
                ResetUipcErrorText();
                setLock = true;
                semLockedInThread = true;
            }
        }
        
        ShmSemaphore::~ShmSemaphore() noexcept(false)
        {
            // If we set the lock, handle everything
            // This will let execution continue until we return to the first
            // semaphore and unlock it.
            if (setLock)
            {
                semLockedInThread = false;
                InUipcUseExceptions() = false;
                // Generally using uncaught_exception in a destructor, or
                // throwing exceptions from a destructor is not ideal.
                // In this case, our destructor is acting less as a
                // destructor, and more as 'at end of function' common
                // code.
                // The check for uncaught_exception here will prevent throwing if
                // an exception was already thrown.
                if (!noThrow && UipcErrorHasOccurred() && !std::uncaught_exception())
                {
                    const char * message = GetUipcErrorText();
                    if (message)
                        // If there was a valid context for the error:
                        throw std::runtime_error(message);
                    else
                        // If we are in UIPC, always use an exception,
                        // even if we don't know what caused the error:
                        throw std::runtime_error("An error has occurred");
                }
            }
        }

        // Don't fill out the UTL::Object here
        // Let that happen on first use
        // This is because UTL::Object::Create will cause a create event before the
        // UTL::Object is initialized. Instead, it'll be looked up on first use.
        ObjectPointer::ObjectPointer(BaseSymbol * ptr) : data(), ptr(ptr), initialized(false), baseSymbolOnly(false)
        {
        }

        void ObjectPointer::initialize()
        {
            initialized = true;
            if (ptr && !baseSymbolOnly)
            {
                ShmSemaphore sem;
                data = std::make_shared<UTL::Object>(ptr->GetFullName());
            }
        }
    }
}
