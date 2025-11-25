//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UTL_MomentoGroup.hxx
// Created: Apr 05, 2013
// Description:
//   Created UTL_MomentoGroup to hold a group of FlowNode momentos that are being
//   cut/copied/pasted together.  In addition to storing the momentos for the group
//   of FlowNodes, the UTL_MomentoGroup also needs to store/restore any arc
//   connections within this group of FlowNodes.
//
//   The flownode_momento class itself already existed but was moved here 
//   from NewFlow.hxx.
//

#pragma once

#include <string>
#include <vector>
#include <mtplib/ev_type.h>
#include <mtplib/mtp_boolean.h>

// The next three classes are used to capture the state of the flownode in a container
// ( memento pattern ). These containers only need contain the essential data to apply 
// to a created flownode to make it appear to be like the cut/copied flownode. A lot
// of what is in a (shared)flownode is specific to that instance of the subflow/flownode, 
// so creating a new flownode allows the subflow and flownode establish that information,
//  then, overlaying the captured data on top of that will create a functional
// duplicate of the other flownode.  Allowances can be made to preserve, cross reference,
// then re-establish the connections within a group of cut nodes.  LTXtr11508 6-6-97 VG

class specpair_holder  // keeper of the spec pair info
{
  public:
    specpair_holder()
    {
        spec_name = NULL;
        cat_name = NULL;
    }
    ~specpair_holder()
    {
        if ( spec_name ) delete [] spec_name;
        if ( cat_name ) delete [] cat_name;
    }
    void set_spec_name ( const char *spec );
    void set_cat_name ( const char *cat );
    char *get_spec_name() { return (spec_name); }
    char *get_cat_name() { return (cat_name); }
  private:
    char *spec_name;		// spec name
    char *cat_name;	       	// selected category name
};

class port_holder  // keeper of flownode port information
{
  public:
    port_holder()
    {
        uif_number = -1;
        to_momento = -1;
        action_expr = NULL;
    }
    ~port_holder()
    {
        if ( action_expr )
            delete[] action_expr;
        action_expr = NULL;
    }
    void set_uif ( int value ) { uif_number= value; }
    void set_connection ( int value ) { to_momento = value; }
    void set_action ( const char *value );
    int get_uif()  { return ( uif_number ); }
    int get_connection() { return ( to_momento ); }
    char *get_action() { return (action_expr); }
  private:
    int uif_number;	  // where it lives on the flownode	
    int to_momento;       // the index in the momento group that it needs to connect to
    char *action_expr;	  // the action expression
};

class BaseSymbol;
class EVO_Test;
class EVO_FlowNode;
class EVO_SubFlow;
class flownode_momento  // keeper of subflow independent information
{ 
  public:
    flownode_momento();
    ~flownode_momento();
    void Print();
    void set_state( int value ) { former_state = value; }
    void set_uif ( int value ) { uif_number = value; }
    void set_x ( int value ) { was_x = value; }
    void set_y ( int value ) { was_y = value; }
    void set_port_number  ( int value ) { port_number = value; }
    void set_is_sync ( int value ) { is_sync = value; }
    void set_is_align ( int value ) { is_align = value; }
    void set_exec_name ( const char *value );
    void set_suspend_name ( const char *value );
    void set_port_select ( const char *value );
    void set_cal_name ( const char *value );
    void set_port_name (const  char *value );
    void set_calsel_name ( const char *value );
    void make_ports( int number_of_ports );
    void make_specs( int number_of_specs );
    void set_port ( int number, int uif, const char *action );
    void set_port_connection(int number, int connection);
    void set_spec ( int number, const char *spec, const char *cat );
    void set_test_id(const char *value);
    void set_is_start_point(bool isStart) { is_start_point = isStart; }

    int get_state() { return (former_state ); }
    int get_uif() { return (uif_number ); }
    int get_x() { return (was_x ); }
    int get_y() { return (was_y ); }
    int get_port_number() { return (port_number ); }
    int get_is_sync () { return (is_sync ); }
    int get_is_align () { return (is_align ); }
    int get_port_uif (int number ); 
    int get_port_connection (int number);
    int get_num_ports() { return (num_ports); }
    int get_num_specs() { return (num_specs); }
    char *get_exec_name () { return (exec_name ); }
    char *get_suspend_name () { return (suspend_name ); }
    char *get_port_select () { return (port_select); }
    char *get_cal_name () { return (cal_name ); }
    char *get_port_action (int number);
    char *get_spec_name ( int specpair );
    char *get_cat_name ( int specpair );
    std::string &get_test_id() { return test_id; }
    int get_num_test_ids() const { return num_ids; }
    bool get_is_start_point() const { return is_start_point; } 

    void zap_test_id();

    void        setName(const char *nm)  { name = nm; }
    BaseSymbol *getCopy() const          { return copy; }
    void        setCopy(BaseSymbol *obj) { copy = obj; }
    void        setSubflow(bool val)     { subflow = val; }
    const char *getNewName(bool allowSubflow = false);
    const char *getNewName(int index);
    void        copyTest(ev_type testType, EVO_Test *obj);
    void               addFlowNodeName(const char *nm);

    const std::string &getNewName(int index) const;
    EVO_FlowNode *createFlowNodeCopy(bool cloneExec);

    void setExtRefName(const char *nm)  { extRefName = nm; }
    const char *getExtRefName() const;

    static const char *getTempNamePrefix();
  
  private:
    int former_state; 		// the state number it was in its former life.
    int uif_number;	       	// its ui number ( where it inport is )
    int was_x, was_y;		// its old ui position in screen
    int port_number;		// it's port number ( used mainly if empty )
    int is_sync;	       	// was it a sync point ?
    int is_align;	       	// was it a alignment anchor ?
    char *exec_name;		// exec object, add option to clone ?
    char *suspend_name;		// suspend object
    char *cal_name;	       	// calibration object
    char *port_select;		// port select expression string
    int num_ports;	       	// how many ports we are carrying
    port_holder *ports;		// array of port definitions ( flat array )
    int num_specs;	       	// how many specpairs we are carrying
    specpair_holder *specs;	// array of spec pairs ( flat array )
    std::string test_id;        // the current test id
    int num_ids;
    bool is_start_point;        // true if node was the start node in its subflow

    // these are applicable only when flow node is TestGroup or SubFlow type
    std::string  name;    // shared flow node or sub flow name when cut/copy
    int          nameCnt; // count used for new name creation
    BaseSymbol  *copy;    // utest, ctest, or subflow copy
    bool         subflow; // true if subflow type, false otherwise
    std::vector<std::string> flownodeNames; // to save flow node names for SubFlow

    std::string extRefName; // name of ExternalRef that contains the cut/copied node
                                // when node is a subflows

    const char *getNewName(const std::string &org, bool allowSubflow = false);
}; 



class UTL_MomentoGroup {
public:
  typedef std::vector<flownode_momento*> MomentoVector;
  typedef std::vector<EVO_FlowNode*> FlowNodeVector;

  UTL_MomentoGroup();
  ~UTL_MomentoGroup();

  void AddGroup(FlowNodeVector& fnList, bool groupIsBeingCut);
  const FlowNodeVector& PasteGroup(EVO_SubFlow *subFlow);

  bool HasStartPoint() const;

  void Clear();

private:
  MomentoVector group;
  FlowNodeVector pastedNodes;
  std::string subFlowParentName;
};
