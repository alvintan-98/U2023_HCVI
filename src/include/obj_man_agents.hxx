#ifndef OBJMAN_AGENTS_HXX
#define OBJMAN_AGENTS_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1994. All rights reserved.

        Module: obj_man_agents.hxx


	A class for supporting agents in object manager tool. i.e. agents
	to find certain objects and agents to change objects in certain way

 ***************************************************************************/


#include <StatusData.hxx>

enum AgentType {					// add new agents here
    RelocateAgent
};

#define AgentExternalHelp "This selection finds objects with external reference"
#define AgentExternalTitle "External Reference"

#define RelocateTitleNum 2
#define RelocateNameString "Relocate"
#define RelocateFTitle1    "Ascii Path"
#define RelocateFTitle2    "Cache Path"

/*----------------------------------------
	base finder agent
----------------------------------------*/
/*
 *	This is the base class for finder agents. Every new finder agent should be drived from it.
 */
class BaseObjFinderAgent {
public:
    BaseObjFinderAgent() {};
    virtual ~BaseObjFinderAgent(){};
    virtual const char *Help() = 0;				// provide help string for the field
    virtual const char *Title() = 0;				// provide title string for the field title
    virtual AgentType GetType() = 0;			// type of the agent associated with this class
    virtual boolean MarkObject(BaseSymbol *Object) = 0;	// specialized routine for this field that determines
							// if the object needs to be marked
};

/*----------------------------------------
	external reference finder
----------------------------------------*/
/*
 *	This is the external reference object finder agent.
 */
class ExternalFinderAgent : public BaseObjFinderAgent {
public:
    ExternalFinderAgent() {};
    ~ExternalFinderAgent() {};
    const char *Help();
    const char *Title();
    AgentType GetType();
    boolean MarkObject(BaseSymbol *Object);
};

/*----------------------------------------
	base performer agent
----------------------------------------*/
/*
 *	This is the base class for performer agents. Every new performer agent should be drived from it.
 */
class BasePerformerAgent {
public:
    BasePerformerAgent() {};
    virtual ~BasePerformerAgent() {};
    virtual const char *OperationName() = 0;		// name of operation to be performed
    virtual int NumberOfParm() = 0;			// num of parameters to the operation
    virtual AgentType GetType() = 0;                    // type of the agent associated with this class
    virtual void DoIt(BaseSymbol *object, const char *, // perform the operation
        const char * = NULL, const char  * = NULL) = 0;	// we go with 3 for now and if needed, expand later
    virtual const char *GetFieldTitle(int num) = 0;	// title string for the given parameter
};

/*----------------------------------------
	object relocate agent
----------------------------------------*/
/*
 *	This is the object relocator agent.
 */
class PerformRelocate : public BasePerformerAgent {
public:
    PerformRelocate() {};
    ~PerformRelocate() {};
    const char *OperationName();
    int NumberOfParm() ;
    AgentType GetType();
    void DoIt(BaseSymbol *object, const char *new_ascii_path, 
        const char * new_cache_path = NULL, const char  * = NULL);
    const char *GetFieldTitle(int num);
};
#endif
