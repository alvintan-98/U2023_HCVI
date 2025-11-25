#include "GetVisibleObjectPointers.h"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

std::vector<BaseSymbol*> GetVisibleObjectPointers(ev_type type)
{
    int numobj = TR_GetNumOfNames(type, NULL, NULL, true);
    std::vector<BaseSymbol*> retVec(numobj, NULL);
    int visibleSize = 0;
    if( numobj > 0 )
    {
        BaseSymbol** base_list = new BaseSymbol*[ numobj ];
        memset( base_list, 0, sizeof( BaseSymbol* ) * numobj );

        numobj = EV_GetObjectPtrList(base_list, numobj, type, NULL, true, NULL );
        for (int i = 0; i < numobj; ++i)
        {
            if (stgcore::PrivacyWrappers::IsDisplayAccessAllowed(base_list[i]))
            {
                retVec[visibleSize] = base_list[i];
                ++visibleSize;
            }
        }
        delete [] base_list;
        retVec.resize(visibleSize);
        retVec.shrink_to_fit();
    }
    return retVec;
}

BaseSymbol* FindVisibleObjectPointer(const char * objName, ev_type objType)
{
    BaseSymbol* ret = TR_FindSymbol(objName, objType);
    if (ret)
        return stgcore::PrivacyWrappers::IsDisplayAccessAllowed(ret) ? ret : NULL;
    return NULL;
}