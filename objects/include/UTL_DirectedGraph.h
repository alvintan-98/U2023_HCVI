#pragma once
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UTL_DirectedGraph.h
// Created: Jun 20, 2013
// Description:
//
#include <unordered_set>
#include <PrimitiveArrays.hxx>

class UTL_DirectedGraph 
{
public:
  UTL_DirectedGraph()
    : numNodes(0), connectedTo(BASE_SHMINFO)
  { }

  UTL_DirectedGraph(int nNodes) 
    : numNodes(nNodes), connectedTo(BASE_SHMINFO, 0, 1, nNodes, 1, nNodes)
  { }

  ~UTL_DirectedGraph() { }


  bool operator==(const UTL_DirectedGraph&) const;

  // note that AddEdge can be called for nodes greater than present number of nodes
  // in the graph and it will add the node and add the edge
  void AddEdge(int from, int to);

  void RemoveEdge(int from, int to);
  void RemoveNodeConnections(int node);
  bool HasPathTo(int from, int to) const;
  void DebugDump() const;

  bool IsValidNode(int node) const { return (node >= 0 && node < numNodes); }
  std::unordered_set<int> HasPathTo(int from, const std::unordered_set<int>& to, bool check = true) const;

private:

  int numNodes;
  Int2dArray connectedTo;

  bool IsEdgeOk(int from, int to) const;
};
