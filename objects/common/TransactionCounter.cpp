#include <TransactionCounter.h>
#include <TestProg.hxx>

using namespace LTXC;

// Constructor
TransactionCounter::TransactionCounter(unsigned int globalFlags) : 
m_tc(TC_INITIAL_VALUE), 
m_globalFlags(globalFlags)
{
}

// Destructor
TransactionCounter::~TransactionCounter()
{
}

//
// Increment the transaction counter. Skip over the special value that indicates the transaction
// counter is uninitialized (not that we are likely to hit that with a 64-bit int).
TransactionCounter& TransactionCounter::operator++(int i)
{
    m_tc++;

    // if globalFlags is non-zero, set the global flags
    EV_CURTP -> SetChangeFlags (m_globalFlags);
    return *this;
}

//
// Return the transaction count. 
uint64_t TransactionCounter::GetCount() const
{
    return m_tc;
}

//
// base constructor, allows us to make the tracker a class member and initialize it later.
TransactionTracker::TransactionTracker () : m_localCache(TC_UNINITIALIZED_VALUE), 
    m_tcShm(NULL), m_tcVM(NULL), m_errorFlag(false), m_next(NULL)
{
}

//
// constructor with initialization of the counter pointer
TransactionTracker::TransactionTracker (const TransactionCounter* tc) : m_localCache(TC_UNINITIALIZED_VALUE), 
    m_tcVM(tc), m_tcShm(NULL), m_errorFlag(false), m_next(NULL)
{
}

//
// constructor with initialization of the counter pointer
TransactionTracker::TransactionTracker (const TransactionCounterShm* tc) : m_localCache(TC_UNINITIALIZED_VALUE), 
    m_tcVM(NULL), m_tcShm(tc), m_errorFlag(false), m_next(NULL)
{
}

//
// destructor
TransactionTracker::~TransactionTracker () 
{
    if (m_next) delete m_next;
}

TransactionTracker& TransactionTracker::operator=(const TransactionTracker& other)
{
    m_tcShm = other.m_tcShm;
    m_tcVM = other.m_tcVM;
    m_localCache = other.m_localCache;
    m_errorFlag = other.m_errorFlag;
    m_next = other.m_next;
    return *this;
}

//
// set the counter we are following
void TransactionTracker::AddTransactionCounter (const TransactionCounter* tc)
{
    if (m_tcVM == NULL && m_tcShm == NULL)    // uninitialized counter
        m_tcVM = tc;
    else if (m_next == NULL)                  // initialized counter at the end of the list
        m_next = new TransactionTracker (tc);
    else                                      // pass it down the list
        m_next->AddTransactionCounter(tc);
    FlagDirty();                              // mark us dirty
}

//
// set the counter we are following
void TransactionTracker::AddTransactionCounter (const TransactionCounterShm* tc)
{
    if (m_tcVM == NULL && m_tcShm == NULL)    // uninitialized counter
        m_tcShm = tc;
    else if (m_next == NULL)                  // initialized counter at the end of the list
        m_next = new TransactionTracker (tc);
    else                                      // pass it down the list
        m_next->AddTransactionCounter(tc);
    FlagDirty();                              // mark us dirty
}
//
// set the counter we are following
void TransactionTracker::RemoveTransactionCounter (const TransactionCounter* tc)
{
    if (tc == m_tcVM) // we need to remove this one
    {
        if (m_next) // there is one that follows this one
        {   // copy the next tracker's info into this one and then delete it.
            TransactionTracker* nextTT = m_next;
            operator=(*m_next);
            delete nextTT;
        }
        else // this is the end of the list, null out this record
        {
            m_tcVM = NULL;
            m_tcShm = NULL;
        }
    }
    else if (m_next && tc == m_next-> m_tcVM) // we need to remove the next one
    {
        TransactionTracker* nextTT = m_next;  // delete it and copy the next pointer
        m_next = m_next->m_next;
        delete nextTT;
    }
    else if (m_next) // pass it down the line
    {
        m_next->RemoveTransactionCounter(tc);
    }
}

//
// set the counter we are following
void TransactionTracker::RemoveTransactionCounter (const TransactionCounterShm* tc)
{
    if (tc == m_tcShm) // we need to remove this one
    {
        if (m_next) // there is one that follows this one
        {   // copy the next tracker's info into this one and then delete it.
            TransactionTracker* nextTT = m_next;
            operator=(*m_next);
            delete nextTT;
        }
        else // this is the end of the list, null out this record
        {
            m_tcVM = NULL;
            m_tcShm = NULL;
        }
    }
    else if (m_next && tc == m_next-> m_tcShm) // we need to remove the next one
    {
        TransactionTracker* nextTT = m_next;  // delete it and copy the next pointer
        m_next = m_next->m_next;
        delete nextTT;
    }
    else if (m_next) // pass it down the line
    {
        m_next->RemoveTransactionCounter(tc);
    }
}

//
// true if the tranction count matches the local cache
bool TransactionTracker::IsCurrent() const
{
    uint64_t count = (m_tcVM) ? m_tcVM->GetCount() : ((m_tcShm) ? m_tcShm->GetCount() : m_localCache);
    bool rval = (m_localCache == count && !m_errorFlag);
    if (m_next && rval)
        rval = m_next->IsCurrent();
    return rval;
}

//
// return the error flag, if the count has bumped there is no error anymore. Note that only the first
// element in the list should have the error flag set, but a counter bump anywhere in the list causes
// this to return false.
bool TransactionTracker::HasError() const
{
    uint64_t count = (m_tcVM) ? m_tcVM->GetCount() : ((m_tcShm) ? m_tcShm->GetCount() : m_localCache);
    bool countIsCurrent = (m_localCache == count);
    if (m_next && countIsCurrent)
        countIsCurrent = m_next->IsCurrent();
    bool rval = (countIsCurrent && m_errorFlag);
    return rval;
}

//
// update the local cache to match the transaction count
//   return true if there was a difference
bool TransactionTracker::MakeCurrent()
{
    uint64_t count = (m_tcVM) ? m_tcVM->GetCount() : ((m_tcShm) ? m_tcShm->GetCount() : m_localCache);
    bool rval = ((m_localCache != count) || m_errorFlag);
    if (m_next)
        rval |= m_next->MakeCurrent();

    m_localCache = count;
    m_errorFlag = false;
    return rval;
}

//
// set the localCache to TC_UNINITIALIZED_VALUE
void TransactionTracker::FlagDirty()
{
    m_localCache = TC_UNINITIALIZED_VALUE;
}

//
// flag a fail on the last update. Update the local cache first so we know the state that had the
// error.
void TransactionTracker::FlagError()
{
    MakeCurrent();
    m_errorFlag = true;
}

//
// Get the count from the underlying counter.
uint64_t TransactionTracker::GetCount() const
{
    uint64_t count = m_localCache;
    if (m_tcVM)
    {
        count = m_tcVM->GetCount();
    }
    else if (m_tcShm)
    {
        count = m_tcShm->GetCount();
    }

    return count;
}

// Constructor
TransactionCounterShm::TransactionCounterShm(unsigned int globalFlags) : 
m_tc(TC_INITIAL_VALUE), 
m_globalFlags(globalFlags)
{
}

// Destructor
TransactionCounterShm::~TransactionCounterShm()
{
}

//
// Increment the transaction counter. Skip over the special value that indicates the transaction
// counter is uninitialized (not that we are likely to hit that with a 64-bit int).
TransactionCounterShm& TransactionCounterShm::operator++(int i)
{
    m_tc++;

    // if globalFlags is non-zero, set the global flags
    EV_CURTP -> SetChangeFlags (m_globalFlags);

    return *this;
}

//
// Return the transaction count.
uint64_t TransactionCounterShm::GetCount() const
{
    return m_tc;
}

//
// base constructor, allows us to make the tracker a class member and initialize it later.
TransactionTrackerShm::TransactionTrackerShm () : m_localCache(TC_UNINITIALIZED_VALUE), m_errorFlag(false)
{
}

//
// constructor with initialization of the counter pointer
TransactionTrackerShm::TransactionTrackerShm (const TransactionCounterShm* tc) : m_localCache(TC_UNINITIALIZED_VALUE), m_tc(tc), m_errorFlag(false)
{
}

//
// destructor
TransactionTrackerShm::~TransactionTrackerShm () 
{
}

TransactionTrackerShm& TransactionTrackerShm::operator=(const TransactionTrackerShm& other)
{
    m_tc = other.m_tc.dref();
    m_localCache = other.m_localCache;
    m_errorFlag = other.m_errorFlag;
    m_next = other.m_next.dref();
    return *this;
}

//
// set the counter we are following
void TransactionTrackerShm::AddTransactionCounter (const TransactionCounterShm* tc)
{
    if (m_tc.IsNull())        // uninitialized counter
        m_tc = tc;
    else if (m_next.IsNull()) // initialized counter at the end of the list
        m_next = new (BASE_SHARED_SHMINFO) TransactionTrackerShm (tc);
    else                      // pass it down the list
        m_next.dref()->AddTransactionCounter(tc);
    FlagDirty();              // mark us dirty
}

//
// set the counter we are following
void TransactionTrackerShm::RemoveTransactionCounter (const TransactionCounterShm* tc)
{
    if (tc == m_tc.dref()) // we need to remove this one
    {
        if (!m_next.IsNull()) // there is one that follows this one
        {   // copy the next tracker's info into this one and then delete it.
            TransactionTrackerShm* nextTT = m_next.dref();
            operator=(*nextTT);
            delete nextTT;
        }
        else // this is the end of the list, null out this record
        {
            m_tc.SetNull();
        }
    }
    else if (!m_next.IsNull() && tc == m_next.dref()-> m_tc.dref()) // we need to remove the next one
    {
        TransactionTrackerShm* nextTT = m_next.dref();  // delete it and copy the next pointer
        m_next = nextTT->m_next;
        delete nextTT;
    }
    else if (!m_next.IsNull()) // pass it down the line
    {
        m_next.dref()->RemoveTransactionCounter(tc);
    }
}
// true if the tranction count matches the local cache
bool TransactionTrackerShm::IsCurrent() const
{
    uint64_t count = (!m_tc.IsNull()) ? m_tc.dref()->GetCount() : m_localCache;
    bool rval = (m_localCache == count && !m_errorFlag);
    if (!m_next.IsNull() && rval)
        rval = m_next.dref()->IsCurrent();
    return rval;
}

//
// return the error flag, if the count has bumped there is no error anymore. Note that only the first
// element in the list should have the error flag set, but a counter bump anywhere in the list causes
// this to return false.
bool TransactionTrackerShm::HasError() const
{
    uint64_t count = (!m_tc.IsNull()) ? m_tc.dref()->GetCount() : m_localCache;
    bool countIsCurrent = (m_localCache == count);
    if (!m_next.IsNull() && countIsCurrent)
        countIsCurrent = m_next.dref()->IsCurrent();
    bool rval = (countIsCurrent && m_errorFlag);
    return rval;
}

//
// update the local cache to match the transaction count
//   return true if there was a difference
bool TransactionTrackerShm::MakeCurrent()
{
    uint64_t count = (!m_tc.IsNull()) ? m_tc.dref()->GetCount() : m_localCache;
    bool rval = ((m_localCache != count) || m_errorFlag);
    if (!m_next.IsNull())
        rval |= m_next.dref()->MakeCurrent();

    m_localCache = count;
    m_errorFlag = false;
    return rval;
}

//
// set the localCache to TC_UNINITIALIZED_VALUE
void TransactionTrackerShm::FlagDirty()
{
    m_localCache = TC_UNINITIALIZED_VALUE;
}

//
// flag a fail on the last update. Update the local cache first so we know the state that had the
// error.
void TransactionTrackerShm::FlagError()
{
    MakeCurrent();
    m_errorFlag = true;
}
