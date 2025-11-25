#include "VarSupport.h"
#include <tbb/enumerable_thread_specific.h>

typedef boost::intrusive::list<
            utl_BasicVar,
            boost::intrusive::constant_time_size<false>
        > intrusive_list_type;

typedef tbb::enumerable_thread_specific<intrusive_list_type>
        thread_intrusive_list_type;

namespace
{
    thread_intrusive_list_type & MultisiteVars()
    {
        static thread_intrusive_list_type * instance = 
                new thread_intrusive_list_type;
        return *instance;
    }
}

void utl_BasicVar::AppendToMultisiteVarList()
{
    MultisiteVars().local().push_back(*this);
}

void utl_BasicVar::UpdateSites(int old_max)
{
    for(auto & varlist : MultisiteVars())
    {
        for(auto & obj : varlist)
        {
            obj.RegenVars(old_max);
        }
    }
}