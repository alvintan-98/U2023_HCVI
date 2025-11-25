#pragma once
#include "shmptr_template.hxx"
#include <stdint.h>

namespace LTXC
{
//
// This file contains utility classes for managing transaction counters.
//
// There are two classes: the transaction counter and the transaction tracker.
// The counter keeps the transaction count. It also supports are heirachical dependency tree.
// If you add dependants to a tracker, then whenever you get the count from the tracker, it will
// also check its dependants for changes.
// The transaction count class cannot be used standalone, it is designed to be used with the tracker
// class.
//
// The tracker class is used to keep a local cache of the transaction count and check for changes.
// 
class TransactionCounterShm;
class TransactionTrackerShm;
class TransactionTracker;
typedef BaseSharedShmP<TransactionCounterShm> TransactionCounterPtr;
typedef BaseSharedShmP<TransactionTrackerShm> TransactionTrackerPtr;

const uint64_t TC_INITIAL_VALUE = 0;
const uint64_t TC_UNINITIALIZED_VALUE = 0xffffffffffffffffull;
const int TC_INDEX_NOT_FOUND = -1;
//
// Virtual memory version of the counter class
class TransactionCounter
{
 private:
    uint64_t m_tc;                                       // the transaction count
    unsigned int m_globalFlags;                       // Flags to mark dirty when TC changes
    TransactionCounter(TransactionCounter &);            // no copies allowed
    uint64_t GetCount() const;                                 // don't get the count directly, use the tracker class
    operator uint64_t() const { return GetCount(); }
 
 public:
    TransactionCounter(unsigned int globalFlags = 0); // base constructor
    ~TransactionCounter();                          // destructor
    TransactionCounter& operator++(int);            // increment the transaction count

    friend class TransactionTracker;
};

//
// Virtual memory version of the tracker class, can follow virtual or shared memory counters
class TransactionTracker
{
 private:
    const TransactionCounterShm* m_tcShm;           // pointer to the transaction count which we are monitoring
    const TransactionCounter* m_tcVM;               // pointer to the transaction count which we are monitoring
    uint64_t m_localCache;                          // local cache of the last count seen
    bool m_errorFlag;                               // error flag, means the last update failed
    TransactionTracker* m_next;                     // next entry in linked list
    TransactionTracker (const TransactionTracker&); // no copies allowed
    TransactionTracker& operator=(const TransactionTracker&);

 public:
    TransactionTracker ();                          // constructor
    TransactionTracker (const TransactionCounter*);       // constructor with initialization
    TransactionTracker (const TransactionCounterShm*);    // constructor with initialization
    ~TransactionTracker ();                         // destructor

    void AddTransactionCounter (const TransactionCounter*);       // Add a counter to the list of what we are following
    void AddTransactionCounter (const TransactionCounterShm*);    // Add a counter to the list of what we are following
    void RemoveTransactionCounter (const TransactionCounter*);    // Remove a counter from the list of what we are following
    void RemoveTransactionCounter (const TransactionCounterShm*); // Remove a counter from the list of what we are following

    bool IsCurrent() const;   // true if the tranction count matches the local cache, and no error
    bool HasError() const;    // true if the error flag is set and the count has not changed
    bool MakeCurrent();       // update the local cache to match the transaction count, 
                              //   return true if there was a difference
    void FlagDirty();         // set the localCache to TC_UNINITIALIZED_VALUE
    void FlagError();         // flag a fail on the last update

    uint64_t GetCount() const;
    operator uint64_t() const { return GetCount(); }

    friend class TransactionCounter;
};

// 
// Shared memory version of the counter class, can only have shared memory counters
// as dependants.
class TransactionCounterShm : public BaseSharedObject
{
 private:
    uint64_t m_tc;                                       // the transaction count
    unsigned int m_globalFlags;                       // Flags to mark dirty when TC changes
    TransactionCounterShm(TransactionCounterShm &);      // no copies allowed
    uint64_t GetCount() const;                           // don't get the count directly, use the tracker class
    operator uint64_t() const { return GetCount(); }
 
 public:
    TransactionCounterShm(unsigned int globalFlags = 0); // base constructor
    ~TransactionCounterShm();                          // destructor
    TransactionCounterShm& operator++(int);            // increment the transaction count

    friend class TransactionTracker;
    friend class TransactionTrackerShm;
};

//
// Shared memory version of the tracker class, can only follow counters
// in shared memory
class TransactionTrackerShm : public BaseSharedObject
{
 private:
    TransactionCounterPtr m_tc;                     // pointer to the transaction count which we are monitoring
    uint64_t m_localCache;                          // local cache of the last count seen
    bool m_errorFlag;                               // error flag, means the last update failed
    TransactionTrackerPtr m_next;
    TransactionTrackerShm (const TransactionTrackerShm&); // no copies allowed
    TransactionTrackerShm& operator=(const TransactionTrackerShm&);

 public:
    TransactionTrackerShm ();                                // constructor
    TransactionTrackerShm (const TransactionCounterShm*);    // constructor with initialization
    ~TransactionTrackerShm ();                               // destructor

    void AddTransactionCounter (const TransactionCounterShm*);   // set the counter we are following
    void RemoveTransactionCounter (const TransactionCounterShm*);// set the counter we are following

    bool IsCurrent() const;   // true if the tranction count matches the local cache
    bool HasError() const;    // true if the error flag is set and the count has not changed
    bool MakeCurrent();       // update the local cache to match the transaction count, 
                              //   return true if there was a difference
    void FlagDirty();         // set the localCache to TC_UNINITIALIZED_VALUE
    void FlagError();         // flag a fail on the last update

    uint64_t GetCount() const { return m_tc->GetCount(); };
    operator uint64_t() const { return m_tc->GetCount(); }

    friend class TransactionCounterShm;
};
}
