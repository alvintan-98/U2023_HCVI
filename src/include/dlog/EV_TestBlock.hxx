//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_TestBlock.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_TESTBLOCK_HXX
#define EV_TESTBLOCK_HXX

#include <dlog/EV_DlogBase.hxx>

//
// A TestBlock is defined as from the beginning of one FlowNode to the beginning
// of the next FlowNode.
//
// An object of this class goes into the datalog stream to gather up data and
// set static variables in the EV_DlogBase class to be consumed by subsequent
// datalog events. These are things such as:
// - title type
// - test object name
// -
//
// This needs to be in the datalog event stream so that buffered datalogging can
// work. I.e. when this event is datalogged in buffered mode (by having its
// member function DlogBufferedFormat called), it will set up those same
// variables again just like it did during the actual execution of the program.
//
// Note that this is really a kind of QUASI dlog event in that it does not
// actually do any datalogging but just sets up data to be used by other datalog
// events.
//

class EVO_FlowNode;

class EV_TestBlock
  : public EV_DlogBase
{
  public:

    // enumeration to declare some class local constants.
    enum
    {
        MAX_OBJNAME_LEN=1024
    };

    // The constructor should go out and get the active test block's executable
    // object's name and store it locally, and reset the DlogTitle static member
    // in EV_DlogBase.
    EV_TestBlock(const EVO_FlowNode* active_node, boolean immediate = FALSE);
    EV_TestBlock(const EVO_Test* active_test, boolean immediate = FALSE, boolean sub_test = FALSE);

    ~EV_TestBlock();

    const char* GetTestObjectName() { return TestObjectName; }
    ev_type GetTestObjectType() const { return TestObjectType; }
    static const char* GetActiveTestObjectName() { return ActiveTestObjectName; }
    static ev_type GetActiveTestObjectType() { return ActiveTestObjectType; }
    static const char* GetLastTestObjectName() { return LastTestObjectName; }
    static ev_type GetLastTestObjectType() { return LastTestObjectType; }
    static const char* GetActiveCCTestObjectName() { return ActiveCCTestObjectName; }
    static const char* GetLastCCTestObjectName() { return LastCCTestObjectName; }
    
    EV_DATALOG_ENUM GetEvent() { return EV_VIRTUAL_DLOG_EVENT; }
    void DebugDump();
  private:
    char TestObjectName[MAX_OBJNAME_LEN];
    ev_type TestObjectType;
    boolean SubTest;   // TRUE when this test is a part of ConcurrentTest.
    
    static const char* ActiveTestObjectName;
    static ev_type ActiveTestObjectType;

    static const char* LastTestObjectName;
    static ev_type LastTestObjectType;

    static const char* ActiveCCTestObjectName;
    static const char* LastCCTestObjectName;
    
    boolean DoUserDlog(unsigned32, boolean);
    void Execute();
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate);

    // ensure that these are not automatically implemented.
    const EV_TestBlock& operator=(const EV_TestBlock&);
    EV_TestBlock(const EV_TestBlock&);

};

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

