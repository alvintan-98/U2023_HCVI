//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UTL_DirectedGraph.cpp
// Created: Jun 20, 2013
// Description:
//

#include <UTL_DirectedGraph.h>
#include <list>
#include <vector>
#include <algorithm>

bool UTL_DirectedGraph::operator==(const UTL_DirectedGraph &other) const
{
  if (numNodes != other.numNodes)
    return false;

  int arr1Size = connectedTo.LargestDefined() + 1;
  int arr2Size = other.connectedTo.LargestDefined() + 1;
  if (arr1Size != arr2Size)
    return false;

  for (int i = 0; i < arr1Size; i++) {
    if (connectedTo.IsNull(i) && !other.connectedTo.IsNull(i))
        return false;
    if (!connectedTo.IsNull(i) && other.connectedTo.IsNull(i))
        return false;
    if (!connectedTo.IsNull(i) && !other.connectedTo.IsNull(i)) {
      const IntArray &arr1 = connectedTo[i];
      const IntArray &arr2 = other.connectedTo[i];
      if (arr1 != arr2)
        return false;
    }
  }

  return true;
}


bool UTL_DirectedGraph::IsEdgeOk(int from, int to) const
{
  if (from < 0 || from >= numNodes || to < 0 || to >= numNodes)
    return false;

  return true;
}


void UTL_DirectedGraph::AddEdge(int from, int to)
{
  if (from < 0  ||  to < 0) return;

  // if "from" or "to" are bigger than numNodes, then treat this like adding a node
  // it is possible to have spaces in the table for nodes that don't really exist,
  // but that is ok because that is essentially the same as nodes that exist but have
  // no connections
  if (from >= numNodes)
    numNodes = from + 1;
  if (to >= numNodes)
    numNodes = to + 1;

  connectedTo[from][to] = 1;
}


void UTL_DirectedGraph::RemoveEdge(int from, int to)
{
  if (!IsEdgeOk(from, to)) return;

  connectedTo[from][to] = 0;
}


void UTL_DirectedGraph::RemoveNodeConnections(int node)
{
  if (node >= 0  &&  node < numNodes) {
    for (int n = 0; n < numNodes; n++) {
      if (!connectedTo.IsNull(n))
          connectedTo[n][node] = 0;
      connectedTo[node][n] = 0;
    }
  }
}


bool UTL_DirectedGraph::HasPathTo(int from, int to) const
{
  std::unordered_set<int>val {to};
  return (!HasPathTo(from, val).empty());
}

std::unordered_set<int> UTL_DirectedGraph::HasPathTo(int from, const std::unordered_set<int>& toNodes, bool check) const
{
  std::unordered_set<int> ret;
  std::unordered_set<int> to;

  if (check)
  {
      if (!IsValidNode(from))
          return ret;

      for (auto itr = toNodes.begin(); itr != toNodes.end(); ++itr)
      {
          if (IsValidNode(*itr))
              to.insert(*itr);
      }
  }
  else
      to = toNodes;
  if (to.empty())
      return ret;

  // Keep track of which nodes we've visited
  std::vector<bool> visited(numNodes, false);

  // Create a queue for a Breadth First Search of the graph
  std::list<int> queue;

  // Start with the from node, mark it as visited and put it in the queue
  visited[from] = true;
  queue.push_back(from); 

  // largest used row index
  int maxRowIdx = connectedTo.LargestDefined();

  // Continue queueing up adjacent nodes until we find the "to" node 
  // or there are no more nodes left to visit
  while (!queue.empty()) {

    // Pop first element from queue
    int currentNode = queue.front();
    queue.pop_front();   

    if (currentNode > maxRowIdx || connectedTo.IsNull(currentNode))
        continue;

    auto& row = connectedTo[currentNode];
    auto  arr = row.GetArray();

    // min of the highest index whose value is not equal to default (0) and numNodes
    int numCols = std::min(row.LargestDefined() + 1, numNodes);

    // Look at all adjacent nodes of the current node
    for (int adjNode = 0; adjNode < numCols; adjNode++) {
      if (arr[adjNode]) { // has connection
        // If this adjacent node is the destination node, then return true
        if (to.count(adjNode) > 0)
        {
          ret.insert(adjNode);
          to.erase(adjNode);
          if (to.empty()) // found all
              return ret;
        }

        // If this adjacent node has not been visited, then mark it visited and queue it
        if (!visited[adjNode]) {
          visited[adjNode] = true;
          queue.push_back(adjNode);
        }
      }
    }
  }

  return ret; 
}


void UTL_DirectedGraph::DebugDump() const
{
  printf("UTL_DirectedGraph::DebugDump\n");
  printf("     numNodes = %d\n", numNodes);


  int len1 = connectedTo.LargestDefined() + 1;
  printf("     connectedTo.LargestDefined() = %d\n", len1);

  if (len1 > 0)
    printf("     connections:\n");
    
  for (int i = 0; i < len1; i++) {
    if (connectedTo.IsNull(i))
    {
      printf("        %d is null\n", i);
      continue;
    }
    int len2 = connectedTo[i].LargestDefined() + 1;
    for (int j = 0; j < len2; j++) {
      if (connectedTo[i][j])
        printf("        %d -> %d\n", i, j);
    }
  }
}

