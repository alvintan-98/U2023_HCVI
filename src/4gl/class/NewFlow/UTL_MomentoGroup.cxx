//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UTL_MomentoGroup.cxx
// Created: Apr 05, 2013
// Description:
//

#include <NewFlow.hxx>

///////////////////////////////////////////////////////////////////////////////////////
//
//           Helper classes for the flownode_momento
//
// The next three classes are used to capture the state of the flownode in a container
// ( memento pattern ). These containers only need contain the essential data to apply 
// to a created flownode to make it appear to be like the cut/copied flownode. A lot
// of what is in a (shared)flownode is specific to that instance of the subflow/flownode, 
// so creating a new flownode allows the subflow and flownode establish that information,
// then, overlaying the captured data on top of that will create a functional
// duplicate of the other flownode.  Allowances can be made to preserve, cross reference,

void specpair_holder::set_spec_name ( const char *spec )
{
    if ( spec )
    {
        spec_name = new char[strlen(spec)+1];
        strcpy ( spec_name, spec ); 
    }
    else spec_name = NULL;
}

void specpair_holder::set_cat_name ( const char *cat )
{
    if ( cat )
    {
        cat_name = new char[strlen(cat)+1];
        strcpy ( cat_name, cat ); 
    }
    else cat_name = NULL;
}

void port_holder::set_action ( const char *value )
{
    if ( value )
    {
        action_expr = new char[strlen(value)+1];
        strcpy ( action_expr, value ); 
    }
    else action_expr = NULL;
}


///////////////////////////////////////////////////////////////////////////////////////
//
//           class flownode_momento
//
flownode_momento::flownode_momento() : subflow(false), nameCnt(-1), copy(0)
{
    former_state = -1; 		// the state number it was in its former life.
    uif_number = -1;	       	// its ui number ( where it inport is )
    was_x = 0;
    was_y= 0;                   // its old ui position in screen
    port_number = -1;		// it's port number ( used mainly if empty )
    is_sync = -1;	       	// was it a sync point ?
    exec_name = NULL;		// exec object, add option to clone ?
    suspend_name = NULL;       	// suspend object
    cal_name = NULL;	       	// calibration object
    port_select = NULL;		// port select expression string
    num_ports = 0;	       	// how many ports we are carrying
    ports = NULL;		// array of port definitions ( flat array )
    num_specs = 0;	       	// how many specpairs we are carrying
    specs = NULL;        	// array of spec pairs ( flat array )
    num_ids = 0;
}

flownode_momento::~flownode_momento()
{
    if (exec_name) delete[] exec_name;
    if (suspend_name) delete [] suspend_name;
    if (cal_name) delete[] cal_name;
    if (port_select) delete[] port_select;
    if (ports)
      {
 	delete[] ports;
	ports = NULL;
      }
    if (specs)
      {
 	delete [] specs;
	specs = NULL;
      }

    if (copy) {
        if (subflow) {
            EVO_SharedSubFlow *sharedSubFlow = ((EVO_SubFlow *)copy)->GetSharedSubFlow();
            if (sharedSubFlow)
                sharedSubFlow->Destruct();
        }
        else { // test group
            EVO_SharedFlowNode *flownode = ((EVO_Test *)copy)->GetTestGroupSharedFlowNodeParent();
            if (flownode)
                flownode->Destruct();
        }
    }
}

void flownode_momento::set_test_id (const char *value)
{
    // copy in the new value
    if (value)
        test_id = value;
    else
        test_id.clear();
}

void flownode_momento::zap_test_id()
{
    test_id.clear();
}

void flownode_momento::set_exec_name ( const char *value )
{
    if ( value )
    {   
      exec_name = new char[strlen(value)+1];
      strcpy ( exec_name, value );
    }
}
void flownode_momento::set_suspend_name ( const char *value )
{
    if ( value )
    {
        suspend_name = new char[strlen(value)+1];
        strcpy ( suspend_name, value ); 
    }
}
void flownode_momento::set_port_select ( const char *value )
{
    if ( value )
    {
      port_select = new char[strlen(value)+1];
      strcpy ( port_select, value );
    }
}
void flownode_momento::set_cal_name ( const char *value )
{
    if ( value )
    {
        cal_name = new char[strlen(value)+1];
        strcpy ( cal_name, value ); 
    }
}
void flownode_momento::make_ports( int number_of_ports )
{
    if ( number_of_ports > 0 )
    {
        ports = new port_holder[number_of_ports];
        num_ports = number_of_ports;
    }
}

void flownode_momento::make_specs( int number_of_specs )
{
    if ( number_of_specs > 0 )
    {
        specs = new specpair_holder[number_of_specs ];
        num_specs = number_of_specs;
    }
}

void flownode_momento::set_port ( int number, int uif, const char *action )
{
    if ( number < num_ports )
    {
       ports[number].set_uif(uif);
       ports[number].set_action( action );
    }
}

void flownode_momento::set_port_connection(int number, int connection)
{
    if ( number < num_ports )
      ports[number].set_connection(connection);
}

int flownode_momento::get_port_uif (int number )
{
    if ( number < num_ports )
        return ( ports[number].get_uif() );
    return ( -1);
}

int flownode_momento::get_port_connection (int number) 
{
    if ( number < num_ports )
        return ( ports[number].get_connection() );
    return ( -1);
}

char *flownode_momento::get_port_action (int number)
{
    if ( number < num_ports )
        return ( ports[number].get_action() );
    return ( NULL );
}

void flownode_momento::set_spec ( int number, const char *spec, const char *cat )
{
    if ( number < num_specs )
    {
        specs[number].set_spec_name (spec );
        specs[number].set_cat_name (cat );
    }
}

char *flownode_momento::get_spec_name ( int specpair )
{
    if ( specpair < num_specs )
        return ( specs[specpair].get_spec_name() );
    return ( NULL );
}

char *flownode_momento::get_cat_name ( int specpair )
{
    if ( specpair < num_specs )
        return ( specs[specpair].get_cat_name() );
    return ( NULL );
}

void flownode_momento::copyTest(ev_type testType, EVO_Test *obj)
{
    static int cnt = -1;
    ev_type type = (testType == EV_CTEST ? EV_CTESTGROUP : EV_TESTGROUP);

    while (1) {
        char newName[128];
        sprintf(newName, "%s%d", getTempNamePrefix(), ++cnt);
        if (!TR_FindSymbol(newName)) {
            // create a dummy flownode and copy the test object
            EVO_FlowNode *flownode = new(BASE_SHARED_SHMINFO) EVO_FlowNode(type, newName);
            flownode->SetTempObj(); // mark it as temp obj
            copy = obj->Clone(flownode->GetSharedFlowNode());
            flownode->PutExecuteObj(copy);
            break;
        }
    }
}

const char *flownode_momento::getNewName(bool allowSubflow)
{
    // not a test group nor subflow or not allowed for subflow
    if (name.empty() || subflow && !allowSubflow)
        return 0;

    return EVO_FlowNode::GenerateNewName(name, nameCnt);
}

const char *flownode_momento::getNewName(int index)
{
    int cnt = -1;
    if (index < flownodeNames.size())
      return EVO_FlowNode::GenerateNewName(flownodeNames[index], cnt);

    return 0;
}

EVO_FlowNode *flownode_momento::createFlowNodeCopy(bool cloneExec)
{
    // create a new flow node
    EVO_FlowNode *flownode = 0;
    ev_type       type     = (copy ? copy->GetType() : EV_NOTHING);
    switch (type) {
        case EV_UTEST: flownode = new(BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP);  break;
        case EV_CTEST: flownode = new(BASE_SHMINFO) EVO_FlowNode(EV_CTESTGROUP); break;
        default      : flownode = new(BASE_SHMINFO) EVO_FlowNode();              break;
    }

    // copy to the new flow node and rename if testgroup
    if (flownode) {
        flownode->PutCopy(this, cloneExec);
         
        const char *newName = getNewName();
        if (newName)
          flownode->Rename(newName);

        // SPR145836 - Copy the exit expression if we had an old name
        // The name is only set of this node is a TestGroup or a Subflow and that is
        // all I want to handle for now
        const char *newDisplayName = flownode->GetDisplayName();
        if (newDisplayName != NULL  &&  !name.empty()  &&  port_select != NULL) {

          std::string newExitExpr(port_select);

          // if the old name and new name are different, then we need to replace
          // any occurence of the old name in the exit expression with the new name
          if (strcmp(name.c_str(), newDisplayName) != 0) {
            std::string newNameStr(newDisplayName);
            size_t index = 0;
            while ((index = newExitExpr.find(name, index)) != std::string::npos) {
              newExitExpr.replace(index, name.length(), newNameStr);
              index += newNameStr.length();
            }
          }

          flownode->SetPortSelect(newExitExpr.c_str());

        }
    }

    return flownode;
}

void flownode_momento::addFlowNodeName(const char *name)
{
    flownodeNames.push_back(name);
}

const char *flownode_momento::getTempNamePrefix()
{
    return "LTXC_UNISON_FLOWNODE_MOMENTO_PARENT_";
}



///////////////////////////////////////////////////////////////////////////////////////
//
//           class UTL_MomentoGroup
//

UTL_MomentoGroup::UTL_MomentoGroup()
  : group(), pastedNodes()
{
}


UTL_MomentoGroup::~UTL_MomentoGroup()
{
  Clear();
}


void UTL_MomentoGroup::AddGroup(FlowNodeVector& fnList, bool groupIsBeingCut)
{
  // first add all the momentos
  for (FlowNodeVector::iterator it = fnList.begin(); it != fnList.end(); ++it) {
    EVO_FlowNode *fn = *it;
    flownode_momento *momento = new flownode_momento();
    fn->GetCopy(momento);
    group.push_back(momento);

    // if node is the start point of its subflow, then save the name of the parent
    // subflow that his group is in so that if it is pasted into the same subflow we
    // can restore the start node if it doesn't have one
    if (momento->get_is_start_point()) {
      subFlowParentName = fn->GetSubFlowParent()->GetFullName();

      // if we are cutting the node then we need to reset the start point in the subflow
      if (groupIsBeingCut) 
        fn->GetSubFlowParent()->SetStartState(-1);
    }
  }

  // now save arc connection information -- for each port that is connected to
  // something, we search the list to see if the node it is connected to is there, 
  // and if it is then store the index of that node's memento
  int numNodes = fnList.size();
  for (int fnIndex = 0; fnIndex < numNodes; fnIndex++) {
    EVO_FlowNode *fn = fnList[fnIndex];
    int numPorts = fn->NumOfChildren();
    for (int p = 0; p < numPorts; p++) {
      EVO_FlowNode *child = fn->GetChild(p);
      if (child != NULL) {
        // search the FlowNode list and see if this child is there
        for (int childIndex = 0; childIndex < numNodes; childIndex++) {
          EVO_FlowNode *thisNode = fnList[childIndex];
          if (child == thisNode) {
            group[fnIndex]->set_port_connection(p, childIndex);
            break;
          }
        }
      }
    }
  }
}


const UTL_MomentoGroup::FlowNodeVector& UTL_MomentoGroup::PasteGroup(EVO_SubFlow *subFlow)
{
  // clear content from any previous paste of this group
  pastedNodes.clear();

  // if we did not get a subflow don't do anything
  if (subFlow == NULL) 
    return pastedNodes;

  // first make all the nodes
  for (MomentoVector::iterator it = group.begin(); it != group.end(); ++it) {
    flownode_momento *momento = *it;
    EVO_FlowNode *fn = momento->createFlowNodeCopy(false);
    subFlow->PutFlowNode(fn);
    pastedNodes.push_back(fn);

    // If this node was the start point in the subflow it was cut from and we are
    // pasting back into the same subflow and that subflow does not have a start
    // point, then restore the start point
    // Note that there are several ways it could already have start point:
    //  1. A copy was done not a cut -- I could keep track of this but there is no need
    //  2. They already pasted this before and the first paste restored the start
    //  3. After they cut they made a new start point before doing the paste
    
    if (momento->get_is_start_point()) {
      const char *origParentName = subFlowParentName.c_str();
      if (origParentName != NULL  &&  
          strcmp(origParentName, subFlow->GetFullName()) == 0  &&
          subFlow->GetStartState() < 0)
        subFlow->SetStartState(fn->GetState());
    } 
  }

  // now put in the arcs
  int numNodes = group.size();
  for (int fnIndex = 0; fnIndex < numNodes; fnIndex++) {
    EVO_FlowNode *thisNode = pastedNodes[fnIndex];
    flownode_momento *momento = group[fnIndex];
    for (int p = 0; p < momento->get_num_ports(); p++) {
      int connectionIndex = momento->get_port_connection(p);
      if (connectionIndex >= 0) {
        EVO_FlowNode *connectedToNode = pastedNodes[connectionIndex];
        thisNode->PutNode(p, connectedToNode->GetState());
      }
    }
  }

  return pastedNodes;
}


bool UTL_MomentoGroup::HasStartPoint() const 
{
  for (MomentoVector::const_iterator it = group.begin(); it != group.end(); ++it) {
    const flownode_momento *momento = *it;
    if (momento->get_is_start_point()) 
      return true;
  }

  return false;
}


void UTL_MomentoGroup::Clear()
{
  for (MomentoVector::iterator it = group.begin(); it != group.end(); ++it) {
    flownode_momento *momento = *it;
    delete momento;
  }
  group.clear();
  pastedNodes.clear();
  subFlowParentName.clear();
}


