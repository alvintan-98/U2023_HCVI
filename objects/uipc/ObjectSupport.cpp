#include "ObjectSupportServant.h"
#include "ObjectManagerSupport.h"
#include "ObjectManager.h"
#include "client_lib/Common.h"
#include <array>
#include <boost/bind.hpp>

#include <TestProg.hxx>
// /vobs/src/include/TestProg.hxx

#include "UTL_OA_TestGroup.h"
#include "UTL_OA_RunTimeCache.h"
#include "UTL_OA_TestProgram.h"
#include "UTL_OA_BinMap.h"

#include "Device.hxx"
#include "expr.hxx"
#include "EVO_Spec.hxx"
#include "UNO_Shmoo.h"
#include "UTL_ShmooData.h"
#include "UTLErrorHandlerSA.hxx"
#include "EVResource.hxx"
#include <EVO_ExternalRef.hxx>


namespace LTXC
{
    namespace ObjectAccess
    {
        // There should only be one ObjectSupport instance.
        ObjectSupportServantImpl * ObjectSupportServantImpl::instance()
        {
            static ObjectSupportServantImpl * instance = new ObjectSupportServantImpl();
            return instance;
        }

        // Spec API

        namespace
        {
            Attrib GetAttrib(Expr * expr, std::string const & units, EVO_Parameter::ParamExpression type)
            {
                Attrib ret;
                if (type == EVO_Parameter::SELECTED)
                    ret.name = "Selected";
                else
                    ret.name = EVO_Parameter::GetParamExprTag(type) ? : "Unknown";
                ret.value = expr->DisplayCell(ev_ShowValue);
                ret.units = units;
                return ret;
            }

            std::vector<LTXC::ObjectAccess::Attrib> GetAttribs(EVO_Parameter * ptr, std::string const & units)
            {
                std::vector<LTXC::ObjectAccess::Attrib> ret;

                std::array<EVO_Parameter::ParamExpression, 3> attribs = {
                    EVO_Parameter::MINIMUM,
                    EVO_Parameter::TYPICAL,
                    EVO_Parameter::MAXIMUM
                };

                for(auto type : attribs)
                {
                    auto expr = ptr->GetExpr(type);
                    if (expr)
                    {
                        std::string exprUnits = expr->GetUnit();
                        if (units.empty() || exprUnits == units)
                            ret.push_back(GetAttrib(expr, exprUnits, type));
                    }
                }

                return ret;
            }
            std::vector<LTXC::ObjectAccess::Param> getParams(EVO_Spec * ptr, std::string const & units)
            {
                std::vector<LTXC::ObjectAccess::Param> ret;
                auto count = ptr->NumberOfParameters();
                for(decltype(count) it = 0; it < count; ++it)
                {
                    EVO_Parameter * paramPtr = ptr->GetParameter(it);
                    if (paramPtr)
                    {
                        auto name = paramPtr->GetName();
                        if (!name)
                            continue;

                        auto attribs = GetAttribs(paramPtr, units);
                        if (attribs.empty())
                            continue;

                        Param param { name, {}, attribs };
                        auto expr = paramPtr->GetExpr(EVO_Parameter::SELECTED);
                        if (expr)
                            param.selected = GetAttrib(expr, expr->GetUnit(), EVO_Parameter::SELECTED);
                        ret.push_back(param);
                    }
                }
                return ret;
            }

            std::vector<std::string> getCategories(EVO_Spec * ptr)
            {
                std::vector<std::string> ret;

                auto count = ptr->NumberOfCategories();
                ret.reserve(count);

                for(decltype(count) it = 0; it < count; ++it)
                {
                    const char * name = ptr->GetCategoryName(it);
                    if (!name)
                        continue;
                    ret.push_back(name);
                }

                return ret;
            }

            std::vector<LTXC::ObjectAccess::Spec> getSpecs(std::string const & units)
            {
                std::vector<LTXC::ObjectAccess::Spec> ret;
                ShmSemaphore sem(true);

                std::vector<BaseSymbol*> symbols = EV_CURTP->GetSymbolTable().GetSymbolList();
                for(auto * ptr : symbols)
                {
                    if (ptr->GetType() != EV_SPEC)
                        continue;

                    auto name = ptr->GetName();
                    if (!name)
                        continue;

                    EVO_Spec * specPtr = static_cast<EVO_Spec*>(ptr);
                    auto obj = ObjectManagerServantImpl::instance()->serve(specPtr);

                    Spec spec;
                    spec.obj = obj;
                    spec.name = name;
                    spec.params = getParams(specPtr, units);
                    spec.categories = getCategories(specPtr);
                    if (spec.params.empty())
                        continue;

                    ret.push_back(spec);
                }
                return ret;
            }
        }


        std::vector<LTXC::ObjectAccess::Spec> ObjectSupportServantImpl::GetSpecs()
        {
            return getSpecs("");
        }

        std::vector<LTXC::ObjectAccess::Spec> ObjectSupportServantImpl::GetSpecs(std::string const & units)
        {
            return getSpecs(units);
        }

        namespace
        {
            void GetActivePins(PinData & data)
            {
                Loadboard * lb = static_cast<Loadboard*>(EV_CURTP->GetActiveLoadboard());
                if (!lb)
                    return;

                auto count = lb->NumOfPins();
                for(decltype(count) it = 0; it < count; ++it)
                {
                    PackagePin * pin = lb->GetPin(it);
                    if (!pin)
                        continue;
                    auto name = pin->GetPinName();
                    if (!name)
                        continue;
                    data.pins.push_back(name);
                }
            }
        }

        PinData ObjectSupportServantImpl::GetPins()
        {
            ShmSemaphore sem(true);
            PinData ret;
            GetActivePins(ret);

            std::vector<BaseSymbol*> symbols = EV_CURTP->GetSymbolTable().GetSymbolList();
            for(auto * ptr : symbols)
            {
                if (ptr->GetType() != EV_PIN_GROUP)
                    continue;

                auto name = ptr->GetName();
                if (!name)
                    continue;

                EVO_PinGroup * ev_group = static_cast<EVO_PinGroup*>(ptr);
                EV_Pgid pg = ev_group -> GetGroupID();

                PinGroup group;
                group.name = name;

                int npins = 0;
                int *pins = pg.GetPinList(npins);
                for(int it = 0; it < npins; ++it)
                {
                    EV_Pgid pin = pins[it];
                    if (pin.IsPin())
                    {
                        auto pinName = pin.GetName();
                        if (!pinName)
                            continue;
                        group.pins.push_back(pinName);
                    }
                }
                ret.groups.push_back(group);
            }
            return ret;
        }

        namespace
        {
            ActiveTestGroup GetActiveTestGroup()
            {
                auto group = UTL::RunTime.GetActiveTest();
                auto block = UTL::RunTime.GetActiveTestBlockName();

                ActiveTestGroup ret {};
                if (!group.Valid())
                    return ret;

                ret.group = ObjectManagerServantImpl::instance()->serve(group);
                ret.block = block.operator const char *();

                return ret;
            }

            ObjectData GetActiveBinMap()
            {
                auto binmap = UTL::TestProg.GetActiveBinMap();

                ObjectData ret {};
                if (!binmap.Valid())
                    return ret;

                ret = ObjectManagerServantImpl::instance()->serve(binmap);
                return ret;
            }
        }

        ActiveObjects ObjectSupportServantImpl::GetActiveObjects()
        {
            ShmSemaphore sem(true);
            ActiveObjects ret = ActiveObjects();
            ret.test_group = GetActiveTestGroup();
            ret.binmap     = GetActiveBinMap();
            return ret;
        }

        void ObjectSupportServantImpl::AbortExecution()
        {
            UNO_Shmoo::AbortExecution();
        }

        void ObjectSupportServantImpl::RestoreShmoos()
        {
            ShmSemaphore sem(true);
            UNO_Shmoo::RestoreLastSinglePoint();
        }


        std::vector<LTXC::ObjectAccess::ExpressionWithError> ObjectSupportServantImpl::GetExpressions(const std::vector<std::string> &list, GetDataContext const & context)
        {
            ShmSemaphore sem(true);
            SetProcessTypeAsUI ui;

            std::vector<LTXC::ObjectAccess::ExpressionWithError> ret;

            ret.reserve(list.size());
            for(auto & str : list)
            {
                if (str.empty())
                    continue;

                ExpressionWithError data {};
                try
                {
                    UipcErrorHasOccurred() = false;
                    ResetUipcErrorText();

                    Expr expr;
                    expr.Change(str.c_str());
                    // Record first seen error
                    if (UipcErrorHasOccurred())
                        data.error = GetUipcErrorText() ? : "";
                    
                    data.expr = GetExpressionValues(&expr,context);

                    // If we saw no error during the creation of the expr
                    // but did see one while getting the value, log that
                    if (UipcErrorHasOccurred() && data.error.empty())
                        data.error = GetUipcErrorText() ? : "";
                }
                catch(std::exception & ex)
                {
                    data.error = ex.what();
                }
                ret.push_back(std::move(data));
            }

            return ret;
        }

        std::vector<std::string> ObjectSupportServantImpl::GetFlowEntryPoints()
        {
            std::vector<std::string> ret;
            ret.reserve(EVOF_LAST_EVENT);

            EVResource rsrc(EV_FLOW);
            for (int idx = 0; idx < EVOF_LAST_EVENT; ++idx)
                ret.push_back(rsrc.GetResourceLabel(idx));

            return ret;
        }
        
        std::string ObjectSupportServantImpl::GetTestPathName()
        {
            ShmSemaphore sem(true);
            const char *testPathName;
            
            try
            {
                testPathName = GetTestProgFile();
            }
            catch(...)
            {
            }
            
            return testPathName;
        }
        //temp solution: should be changed
        std::string ObjectSupportServantImpl::MoveObject(const std::string &objectFullName, const std::string &extRefPath)
        {
            std::string msg = "";
            ShmSemaphore sem(true);
            
            try
            {
                EVO_ExternalRef* ref = EVO_ExternalRef::SearchExtref(objectFullName.c_str());
                
                if(ref == NULL) //the object is not external ref
                {
                    BaseSymbol *objx = TR_FindSymbol(objectFullName.c_str());
                    if(objx == NULL)
                    {
                        msg = "it is nothing";
                    }
                    else
                    {
                        msg = "it is object";
                        EVO_ExternalRef* targetExtRef = EVO_ExternalRef::SearchExtref(extRefPath.c_str());
                        EVO_ExternalRef::MoveObject(objx, targetExtRef);
                    }
                }
                else
                {
                    msg = "it is external ref";
                    BaseSymbol *bs = ref;
                    EVO_ExternalRef* targetExtRef = EVO_ExternalRef::SearchExtref(extRefPath.c_str());
                    EVO_ExternalRef::MoveObject(bs, targetExtRef);
                }
            }
            catch(...)
            {
                msg = "it is exception";
            }
            
            return msg;
        }

        void  ObjectSupportServantImpl::MoveObjectToTestProgram(const std::string &objectFullName)
        {
            ShmSemaphore sem(true);
            
            try
            {
                EVO_ExternalRef* ref = EVO_ExternalRef::SearchExtref(objectFullName.c_str());
                
                if(ref == NULL) //the object is not external ref
                {
                    BaseSymbol *objx = TR_FindSymbol(objectFullName.c_str());
                    if(objx != NULL)
                    {
                        EVO_ExternalRef::MoveObjectToBegin(objx);
                    }
                }
                else
                {
                    BaseSymbol *bs = ref;
                    EVO_ExternalRef::MoveObjectToBegin(bs);
                }
            }
            catch(...)
            {
                
            }
        }
        
        bool ObjectSupportServantImpl::AddExtRef(const std::string &extRefFileName, const std::string &extRefPath)
        {
            ShmSemaphore sem(true);
            
            try
            {
                EVO_ExternalRef* newExtRef = EVO_ExternalRef::Create( extRefFileName.c_str(), extRefPath.c_str(), (EVO_ExternalRef*) NULL, true );
            }
            catch(...)
            {
                return false;
            }
            
            return true;
        }

        std::string ObjectSupportServantImpl::GetObjectPathName(const std::string &objName)
        {
            ShmSemaphore sem(true);
            
            std::string path = "";
            //+ const char *path = "";
            BaseSymbol *eref = NULL;
            BaseSymbol *objx = TR_FindSymbol(objName.c_str());
            if(objx != NULL)
            {
                
                try
                {
                    BaseSymbol *eref1 = objx->GetExternalRef();
                    while(eref1)
                    {
                            //path = eref1->GetAioLoadFromFilename();
                            path += eref1->GetAioLoadFromFile();
                            path += "\n";
                            
                            objx = eref1;
                            eref1 = objx->GetExternalRef();
//+                             EVO_ExternalRef::Create( fileName.GetFullName().c_str(),fileName.GetPath().c_str(),(EVO_ExternalRef*) NULL, true );
                            //EVO_ExternalRef::Create( "", "", (EVO_ExternalRef*) NULL, true );
                            //bool EVO_ExternalRef::MoveObjectToBegin(BaseSymbol *obj);
                            //
                            //EVO_ExternalRef * targetExtRef = ewFindExternalRef(this, true);
                            //EVO_ExternalRef::MoveObject(bs, targetExtRef)
                            //
                            //EVO_ExternalRef* ref = SearchExtref(const char *fullname);
                            //EVO_ExternalRef* ref = EVO_ExternalRef::SearchExtref("");

                    }
                }
                catch(...)
                {
                    path = "exception";
                }
//                eref = objx->GetExternalRef();  // is it a member of an external ref ?
                // if this came from an external ref, then go find it so we can start there.
//                if(objx->GetType() == EV_EXTERNAL_REF)
                {
//                    path = eref->GetAioLoadFromFile();
                    
//+                     EVO_ExternalRef * ref = (EVO_ExternalRef*)objx;
//+                     std::string filename = ewGetExtRefFullName(eref);
//+                     int num = eref->total_files (); // do all evsos or whatever.
                }
            }
            
            return path;
            
            
//+             BaseSymbol *objx = EV_CURTP->GetFirstObjectInEva();
//+             while( objx ) // walk the dinosaur...
//+             {
//+                 eref = objx->GetExternalRef();  // is it a member of an external ref ?
//+ 
//+                 // if this came from an external ref, then go find it so we can start there.
//+                 if(objx->GetType() == EV_EXTERNAL_REF)
//+                 {
//+                     EVO_ExternalRef * ref = (EVO_ExternalRef*)objx;
//+                     unpack_eref(objectFilesId, ref); // this is in the test prog
//+                 }
//+                 else
//+                 {
//+                     addObjectItem(objectFilesId, objx); // use default, this is in the test prog
//+                 }
//+                 // if this is a shared_subflow, then we have to unpack it to gain access to the TestGroups/ConcurrentTestGroups
//+                 if(objx->GetType() == EV_SHARED_SUBFLOW)
//+                 {
//+                     unpack_subflow(objectFilesId, objx, true); // if we're called from here, we ARE in the test prog
//+                 }
//+ 
//+                 // get the next object
//+                 objx = objx->GetNextEvaObject(); // next!
//+             }
            
            
        }
        
        std::vector<std::string> ObjectSupportServantImpl::GetObjectsPathNames(const std::vector<std::string> &objNames)
        {
            //  GetAIOPathName
            //  GetAioLoadFromFilename
            //  GetAioLoadFromFile
            ////GetExternalRef
            ////GetAioPathEvc
            //  GetAioRefFile
            
            
            ShmSemaphore sem(true);
            
            const char *path;
            std::vector<std::string> files;
            files.clear();
            
            BaseSymbol *ptr = TR_FindSymbol(objNames.at(0).c_str());
            if(ptr != NULL)
                {
                int count = 0;
                int maxCount = 6;
                int i;
                
                while(true)
                {
                    try
                    {
                        for(i = count; i < maxCount; i++)
                        {
                            count++;
                            switch(i)
                            {
                                case 0:  path = ptr->GetAioLoadFromFilename();
                    files.push_back(path);  break;
                                case 1:  path = ptr->GetAioLoadFromFile();              files.push_back(path);  break;
                                case 2:  path = ptr->GetAioRefFile();
                    files.push_back(path);  break;
                                case 3:  path = ptr->GetAioRefFile();                   files.push_back(path);  break;
                                case 4:  path = ptr->GetAioFileName();
                    files.push_back(path);  break;
                                case 5:  path = ptr->GetAioPathName();                  files.push_back(path);  break;
                                    
                                default: path = "????";
                    files.push_back(path);  break;
                            }
                        }
                    }
                    catch(...)
                {
                    files.push_back("");
                    }
                    
                    if(count < maxCount)
                        continue;
                    else
                        break;
                }
            }
            
            return files;
            
        }


        namespace
        {
            std::string ewGetExtRefFullName(EVO_ExternalRef * eref)
            {
                std::string name;
                if(eref)
                {
                    const char *pName = eref->get_source_path();
                    if(pName == NULL || *pName == '\0')
                    {
                        name = "./";
                    }

                    if(name.empty() || name.at(name.length() - 1) != '/') //if(!wxEndsWithPathSeparator(name))
                    {
                        name += "/";
                    }

                    name = eref->get_source_fullname(0, 1);//get_source_file(0);
                }

                return name;
            }

            void unpack_eref(FileBrowserStruct &node, EVO_ExternalRef *eref)
            {
                if(eref == NULL)
                   return;

                node.Type = TYPE_EXT_REF;
                node.Name = eref->get_source_file(0);
                node.ExtRefFullPath = ewGetExtRefFullName(eref);
                //node.ObjData = ObjectManagerServantImpl::instance()->serve(eref); // throw exceptions for ext refs
                try
                {
                    node.ObjData = ObjectManagerServantImpl::instance()->serve(eref);
                }
                catch (...)
                {
                   // fprintf(stderr, "catch... TYPE_EXT_REF... Name: %s\n", node.Name.c_str());
                }

                int num = eref->total_files (); // do all evsos or whatever.

                //fprintf(stderr, "unpack_eref: %d files, fullname = %s",  num, eref->GetFullName());
                //fflush(stderr);

                //wxFileName filename = ewGetExtRefFullName(eref);
                //fprintf(stderr, ", fullpath = %s\n", filename.GetFullPath().c_str());
                //fflush(stderr);
                //fprintf(stderr, ", fullpath = %s\n", ewGetExtRefFullName(eref).c_str());
                //fflush(stderr);

              //wxArrayString columnStrings;
              //setColumnsFilename(columnStrings, filename);

             // fprintf(stderr, "unpack_eref num_files(%d) filename %s\n",
             //         num, filename.GetFullName().IsEmpty()?"empty string" : filename.GetFullName().c_str());

              //wxTreeItemId erefId = addItem(objectFilesId, TF_TREE_FOLDER, columnStrings, -1, browserblob::BT_EXTERNAL_FILES, eref, EV_EXTERNAL_REF, bTestProg);
              //if(erefId.IsOk())
              {
                for(int jj=0; jj<num; jj++)
                {
                  BaseSymbol * objx = eref->get_object_list(jj); // get the head of the list
                  while( objx )                   // and walk it.
                  {
                      FileBrowserStruct subNode = FileBrowserStruct();

                    BaseSymbol * eobj = objx->GetExternalRef();  // is it a member of an external ref ?

                    if(objx->GetType() == EV_EXTERNAL_REF)
                    {
                      EVO_ExternalRef * ref = (EVO_ExternalRef*)objx;
                      unpack_eref(subNode, ref); // if we're called from here, we're NOT in the test prog, we're in an external ref

                      //fprintf(stderr, "************: EXT_REF: %s\n", objx->GetFullName());
                    }
                    else
                    {
                      //addObjectItem(erefId, objx, false);
                      //fprintf(stderr, "************: OBJECT: %s\n", objx->GetFullName());

                      subNode.Type = TYPE_OBJ;
                      subNode.Name = (objx->GetDisplayName()?:"");
                      try
                      {
                          subNode.ObjData = ObjectManagerServantImpl::instance()->serve(objx);
                      }
                      catch (...)
                      {
                          //fprintf(stderr, "catch... TYPE_OBJ... Name: %s\n", subNode.Name.c_str());
                      }
                    }

                    /*if(objx->GetType() == EV_SHARED_SUBFLOW)
                    {
                      //unpack_subflow(erefId, objx, false); // if we're called from here, we're NOT in the test prog, we're in an external ref
                      fprintf(stderr, "************: SHARED_SUBFLOW: %s\n", objx->GetFullName());
                    }*/

                    const char *fullName = objx->GetFullName();
                    const char *name = objx->GetName();
                    const char *nameSafe = objx->GetNameSafe();
                    const char *displayName = objx->GetDisplayName();
                    //fprintf(stderr, "************** fullName: %s, name%s, nameSafe: %s, displayName: %s\n", fullName?:"", name?:"", nameSafe?:"", displayName?:"");

                    if (!subNode.Name.empty())
                    {
                        node.SubNodes.push_back(subNode);
                    }

                    objx = objx->GetNextEvaObject();
                  }
                }
              }
            }
        }

        FileBrowserStruct ObjectSupportServantImpl::GetFileBrowserStruct()
        {
            FileBrowserStruct ret = FileBrowserStruct();

            ShmSemaphore sem(true);

            // first set test program
            //const char *progName = EV_CURTP->GetProgName();
            ret.Name = EV_CURTP->GetAioDefaultFile()?:"";
            ret.Type = TYPE_UNA;
            ret.ExtRefFullPath = EV_CURTP->GetAioDefaultFullFilename()?:"";


            // Fill the tree based on how they are found in the files
            BaseSymbol *objx = EV_CURTP->GetFirstObjectInEva();
            while(objx) // walk the dinosaur...
            {
                FileBrowserStruct subNode = FileBrowserStruct();

                // Per Gary, we'll show all the external refs first.
                BaseSymbol *eref = objx->GetExternalRef();  // is it a member of an external ref ?

                // if this came from an external ref, then go find it so we can start there.
                if(objx->GetType() == EV_EXTERNAL_REF)
                {
                    EVO_ExternalRef *ref = (EVO_ExternalRef*)objx;
                    unpack_eref(subNode, ref); // this is in the test prog
                    //fprintf(stderr, "Main: EXT_REF... FullName: %s, \n", objx->GetFullName());
                    //fprintf(stderr, "Main: EXT_REF...\n");
                }
                else
                {
                    subNode.Type = TYPE_OBJ;
                    subNode.Name = (objx->GetDisplayName()?:"");
                    try
                    {
                        subNode.ObjData = ObjectManagerServantImpl::instance()->serve(objx);
                    }
                    catch (...)
                    {
                        //fprintf(stderr, "catch... TYPE_OBJ... Name: %s\n", subNode.Name.c_str());
                    }
                    //addObjectItem(objectFilesId, objx); // use default, this is in the test prog
                    //fprintf(stderr, "Main: OBJECT: %s\n", objx->GetFullName());
                    //fprintf(stderr, "Main: OBJECT...\n");
                }
// TODO. No need yet
#if 0
                // if this is a shared_subflow, then we have to unpack it to gain access to the TestGroups/ConcurrentTestGroups
                if(objx->GetType() == EV_SHARED_SUBFLOW)
                {
                    // temp ???
                    subNode.Type = TYPE_OBJ;
                    //unpack_subflow(/*objectFilesId, */objx, true); // if we're called from here, we ARE in the test prog
                    //fprintf(stderr, "Main: SHARED_SUBFLOW: %s\n", objx->GetFullName());
                    fprintf(stderr, "Main: SHARED_SUBFLOW...\n");
                }
#endif
                const char *fullName = objx->GetFullName();
                const char *name = objx->GetName();
                const char *nameSafe = objx->GetNameSafe();
                const char *displayName = objx->GetDisplayName();
                //fprintf(stderr, "............. fullName: %s, name%s, nameSafe: %s, displayName: %s\n", fullName?:"", name?:"", nameSafe?:"", displayName?:"");

                if (!subNode.Name.empty())
                {
                    ret.SubNodes.push_back(subNode);
                }
                // get the next object
                objx = objx->GetNextEvaObject(); // next!
            }
            //m_editor->SortChildren(objectFilesId);

            return ret;
        }
    }
}

