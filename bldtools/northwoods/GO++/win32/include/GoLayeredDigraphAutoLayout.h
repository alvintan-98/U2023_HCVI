/*
 *  Copyright © Northwoods Software Corporation, 1995-2002. All Rights
 *  Reserved.
 *
 *  Restricted Rights: Use, duplication, or disclosure by the U.S.
 *  Government is subject to restrictions as set forth in subparagraph
 *  (c) (1) (ii) of DFARS 252.227-7013, or in FAR 52.227-19, or in FAR
 *  52.227-14 Alt. III, as applicable.
 *
 *  This software is proprietary to and embodies the confidential
 *  technology of Northwoods Software Corporation. Possession, use, or
 *  copying of this software and media is authorized only pursuant to a
 *  valid written license from Northwoods or an authorized sublicensor.
 */

// GoLayeredDigraphAutoLayout.h: interface for the CGoLayeredDigraphAutoLayout class.
//
//////////////////////////////////////////////////////////////////////

#ifndef _GOLAYEREDDIGRAPHAUTOLAYOUT_H_
#define _GOLAYEREDDIGRAPHAUTOLAYOUT_H_

#include "GoAutoLayout.h"
//#include <fstream.h>

#define LD_DIRECTION_UP    0
#define LD_DIRECTION_DOWN  1
#define LD_DIRECTION_LEFT  2
#define LD_DIRECTION_RIGHT 3

#define LD_CYCLEREMOVE_GREEDY 0
#define LD_CYCLEREMOVE_DFS    1

#define LD_LAYERING_LONGESTPATHSINK   0
#define LD_LAYERING_LONGESTPATHSOURCE 1
#define LD_LAYERING_OPTIMALLINKLENGTH 2

#define LD_INITIALIZE_NAIVE  0
#define LD_INITIALIZE_DFSOUT 1
#define LD_INITIALIZE_DFSIN  2

#define LD_AGGRESSIVE_TRUE  0
#define LD_AGGRESSIVE_FALSE 1


/////////////////////////////////////////////////////////////////////////////
// class CGoLayeredDigraphAutoLayout
//

//:provides an auto-layout for layered drawings of directed graphs.
//CGoLayeredDigraphAutoLayout provides an auto-layout algorithm for
//directed graphs.  The method uses a hierarchical approach for
//creating drawings of digraphs with nodes arranged in layers.
//The layout algorithm consists of four-major steps: Cycle Removal,
//Layer Assignment, Crossing Reduction, and Straightening and Packing.
//
class CGoLayeredDigraphAutoLayout : public CGoAutoLayout
{
public:
	CGoLayeredDigraphAutoLayout();
    //:Constructor
	CGoLayeredDigraphAutoLayout(CGoDocument *pGoDoc, CGoView *pGoView, CGoNetwork *pNetwork,  
								int NlayerSpacing = 75, int NcolumnSpacing = 75,
								int NdirectionOption = LD_DIRECTION_UP,
								int NcycleremoveOption = LD_CYCLEREMOVE_DFS, 
								int NlayeringOption = LD_LAYERING_OPTIMALLINKLENGTH,
								int NinitializeOption = LD_INITIALIZE_DFSOUT, 
								int Niterations = 4, int NaggressiveOption = LD_AGGRESSIVE_FALSE);
	//:Constructor
	//:!param pGoDoc - the CGoDocument containing the CGoObjects to layout
	//:!param pGoView - the CGoView to be updated for animation purposes
	//:!param pNetwork - the CGoNetwork representation of the CGoObjects to layout
	//:!param NlayerSpacing - the default number of logical units between layers; use nodeMinLayerSpace to ensure extra space around large nodes
	//:!param NcolumnSpacing - the default number of logical units between columns; use nodeMinColumnSpace to ensure extra space around large nodes
	//:!param NdirectionOption - the direction that directed links should point: LD_DIRECTION_UP, LD_DIRECTION_DOWN, LD_DIRECTION_LEFT, LD_DIRECTION_RIGHT
	//:!param NcycleremoveOption - the type of cycle removal to be used during layout: LD_CYCLEREMOVE_GREEDY, uses the GreedyCycleRemoval algorithm; LD_CYCLEREMOVE_DFS, uses the DepthFirstSearchCycleRemoval algorithm
	//:!param NlayeringOption - the type of layering to be used during layout: LD_LAYERING_LONGESTPATHSINK, uses the LongestPathSinkLayeringAlgorithm; LD_LAYERING_LONGESTPATHSOURCE, uses the LongestPathSourceLayering algorithm, LD_LAYERING_OPTIMALLINKLENGTH, uses the OptimalLinkLengthLayering algorithm
	//:!param NinitializeOption - the type of initialization of indices and columns to be used during layout: LD_INITIALIZE_NAIVE, uses the NaiveInitializeIndices algorithm; LD_INITIALIZE_DFSOUT, uses the DepthFirstOutInitializeIndices algorithm; LD_INITIALIZE_DFSIN, uses the DepthFirstInInitializeIndices algorithm
	//:!param Niterations - the number of iterations to be used during cycle removal
	//:!param NaggressiveOption - whether or not to use an aggressive (read time-consuming) crossing reduction step: LD_AGGRESSIVE_TRUE, uses the aggressive crossing reduction, LD_AGGRESSIVE_FALSE, does not use the aggressive crossing reduction
	//Experience has shown that the default parameters provide adequate layouts for a wide range of graphs, but special cases may benefit from using different options.
	virtual ~CGoLayeredDigraphAutoLayout();
    //:Destructor

	virtual void PerformLayout();
	//Performs a layered-digraph auto-layout.  This method can be overridden 
	//to customize the layout algorithm, but care should be taken to ensure that 
	//each node and link in the input network are properly initialized and terminated.

	//virtual void PrintNetworkData();

protected:
	virtual int linkMinLength(CGoNetworkLink *pLink);
    //The virtual function linkMinLength returns the minimum length of the
    // link represented by the CGoNetworkLink pLink.
    //The default implementation gives multi-links a minimum length of 2,
    // and all other links a minimum length of 1.
	//This function can be overridden to provide "fine-tuning" of the layout.
	virtual double linkLengthWeight(CGoNetworkLink *pLink);
    //The virtual function linkLengthWeight returns the weight of the link
    // represented by the CGoNetworkLink pLink.  This weight is used by
    // OptimalLinkLengthLayering to minimize weighted link lengths.
    //The default implementation gives all links a length weight of 1.0.
	//This function can be overridden to provide "fine-tuning" of the layout.
	virtual double linkStraightenWeight(CGoNetworkLink *pLink);
    //The virtual function linkStraightenWeight returns the weight of the link
    // represented by the CGoNetworkLink pLink.  This weight is used by
    // the straightening methods to give priority straightening to those links
    // with higher weights.
    //The default implementation gives links between two "real" nodes a weight of 1.0,
    // links between a "real" node and an "artifical" node a weight of 4.0,
    // and links between two "artificial" nodes a weight of 8.0.
    //This function can be overridden to provide "fine-tuning" of the layout.
	virtual int nodeMinLayerSpace(CGoNetworkNode *pNode);
    //The virtual function nodeMinLayerSpace returns the minimum space 
    // reserved above and below this node.
    //The default implementation returns 0 for nodes that do not
    // correspond to top-level GO++ objects.  For nodes that do correspond
    // to top-level GO++ objects, the layer space is determined by the
    // width and height of the object.
    //Note: all sub-classes that override this method should ensure that
    // nodes that do not correspond to top-level GO++ objects have a minimum 
    // layer space of 0.
	virtual int nodeMinColumnSpace(CGoNetworkNode *pNode);
	//The virtual function nodeMinLayerSpace returns the minimum space 
	// reserved to either side of this node.
	//The default implementation returns 0 for nodes that do not
	// correspond to top-level GO++ objects.  For nodes that do correspond
	// to top-level GO++ objects, the column space is determined by the
	// width and height of the object.
	//Note: all sub-classes that override this method should ensure that
	// nodes that do not correspond to top-level GO++ objects have a minimum 
	// column space of 0.
	//This function can be overridden to provide "fine-tuning" of the layout.

	int *SaveLayout();
	//The function SaveLayout stores the layer, column, and index of all
	// nodes in an array of integers.
	//See also RestoreLayout and EqualLayout.
	void RestoreLayout(int *layout);
	// The function RestoreLayout restores the layer, column, and index of all
	//  nodes from an array of integers.
	// See also SaveLayout and EqualLayout.
	BOOL EqualLayout(int *layoutA, int *layoutB);
	// The function EqualLayout compares two layouts and determines if they 
	//  are equal.
	// See also SaveLayout and RestoreLayout.

	int *CrossingMatrix(int unfixedLayer, int direction);
	//Internal method.
	//Computes the crossing matrix between the unfixedLayer and its adjacent layers.
	int CountCrossings();
	//Internal method.
	//Returns the total number of crossings in the network.
	double Bends(int unfixedLayer, int direction, BOOL weighted);
	//Internal method.
	//Returns the total number of bends between the unfixedLayer and its adjacent layers.
	double CountBends(BOOL weighted);
	//Internal method.
	//Returns the total number of bends in the network.
	void Normalize();
	//Internal method.
	//Adjusts the columns of all nodes such that the leftmost column will be
	// column 0 and maxColumn is updated appropriately.

	double *Barycenters(int unfixedLayer, int direction);
	//Internal method.
	//Computes the array of barycenters (average) columns for the nodes in the 
	// unfixedLayer based on the columns of predecessors (direction < 0), 
	// successors (direction > 0), or both predecessors and successors (direction == 0).
	//Elements without a defined barycenter will have an entry of -1.0.
	double *Medians(int unfixedLayer, int direction);
	//Internal method.
	//Computes the array of median columns for the nodes in the 
	// unfixedLayer based on the columns of predecessors (direction < 0), 
	// successors (direction > 0), or both predecessors and successors (direction == 0).
	//Elements without a defined median will have an entry of -1.0.

	void TightComponent(CGoNetworkNode *pNode, int component, BOOL forw, BOOL back);
	//Internal method.
	//Uses a depth first search algorithm to set the component of all nodes in a component.
	//Tight** functions only set the component and recurse on nodes which are "tight",
	// in the sense that the nodes are separated by a link which corresponds to the
	// minumum link length of the link between the two nodes.
	//The forw and back booleans indicate the direction to use for a 
	// directed depth first search from pNode.
	void TightComponentUnset(CGoNetworkNode *pNode, int component, int unset, BOOL forw, BOOL back);
	//Internal method.
	//Uses a depth first search algorithm to set the component of all nodes in a component.
	//Tight** functions only set the component and recurse on nodes which are "tight",
	// in the sense that the nodes are separated by a link which corresponds to the
	// minumum link length of the link between the two nodes.
	//**Unset functions only set the component and recurse on nodes whose component is currently
	// set to the unset value.
	//The forw and back booleans indicate the direction to use for a 
	// directed depth first search from pNode.
	void Component(CGoNetworkNode *pNode, int component, BOOL forw, BOOL back);
	//Internal method.
	//Uses a depth first search algorithm to set the component of all nodes in a component.
	//The forw and back booleans indicate the direction to use for a 
	// directed depth first search from pNode.
	void ComponentUnset(CGoNetworkNode *pNode, int component, int unset, BOOL forw, BOOL back);
	//Internal method.
	//Uses a depth first search algorithm to set the component of all nodes in a component.
	//**Unset functions only set the component and recurse on nodes whose component is currently
	// set to the unset value.
	//The forw and back booleans indicate the direction to use for a 
	// directed depth first search from pNode.

	virtual void CycleRemoval();
	//Removes cycles from the input network by reversing some number of links.
	//This method can be overridden to customize the layout algorithm, but care 
	// should be taken to ensure proper initialization and termination.
	void GreedyCycleRemoval();
	//Removes cycles from the input network using the Greedy-Cycle-Removal algorithm
	// described in _Graph Drawing: Algorithms for the Visualization of Graphs_ (Di Battisa,
	// Eades, Tamassia, Tollis; pp. 296 - 300).  The idea is to induce an order on all nodes
	// in the network (U1, U2, U3, ..., Uk) such that for the majority of links L = (Ui, Uj) 
	// it is true that i < j.  All links L = (Ui, Uj) such that i > j are reversed.
	void DepthFirstSearchCycleRemoval();
	//Removes cycles from the input network using a depth first search.
	//A link not in the depth first forest is reversed if the from-node was discovered
	// and finished by the depth first search after the to-node was discovered but before
	// the to-node was finished.

	virtual void Layering();
	//Assigns every node in the input network to a layer.
	//The layering satisfies the following:
	// if L is a link from node U to node V, 
	// then U->layer > V->layer;
	// further, U->layer - V->layer >= linkMinLength(L).
	//This method can be overridden to customize the layout algorithm, but care 
	// should be taken to ensure proper initialization and termination.
	void LongestPathSinkLayering();
	//Assigns every node in the input network to a layer.
	//In addition to the requirements described in Layering(), 
	// LongestPathSinkLayering ensures that every sink appears in layer 0
	// and every node is as close to a sink as possible.
	int LongestPathSinkLayeringLength(CGoNetworkNode *pNode);
	//Internal method used by LongestPathSinkLayering.
	void LongestPathSourceLayering();
	//Assigns every node in the input network to a layer.
	//In addition to the requirements described in Layering(), 
	// LongestPathSourceLayering ensures that every source appears in layer maxLayer
	// and every node is as close to a source as possible.
	int LongestPathSourceLayeringLength(CGoNetworkNode *pNode);
	//Internal method used by LongestPathSourceLayering.
	void OptimalLinkLengthLayering();
	//Assigns every node in the input network to a layer.
	//In addition to the requirements described in Layering(), 
	// OptimalLinkLengthLayering ensures that nodes are set in layers
	// to minimize the total weighted link length.
	//Hence, OptimalLinkLengthLayering minimizes the sum
	//  (U->layer - V->layer) * linkLengthWeight(L)
	// over all links L = (U,V).
	//See also linkMinLength and linkLengthWeight.
	void OptimalLinkLengthLayeringDepthFirstSearch(CGoNetworkNode *pNode);
	//Internal method used by OptimalLinkLengthLayering.
	void OptimalLinkLengthLayeringPull(CGoNetworkNode *pNode);
	//Internal method used by OptimalLinkLengthLayering.
	void OptimalLinkLengthLayeringPush(CGoNetworkNode *pNode);
	//Internal method used by OptimalLinkLengthLayering.

	virtual void MakeProper();
	//Converts the input network into a proper digraph; i.e., artificial nodes and links
	// are introduced into the network such that ever link is between nodes in adjacent
	// layers.  This has the effect of breaking up long links into a sequence of artificial
	// nodes.
	//This method can be overridden to customize the layout algorithm, but care 
	// should be taken to ensure proper initialization and termination.

	virtual void InitializeIndices();
	//Assigns every node in the input network an index number,
	// such that nodes in the same layer will be labeled with 
	// consecutive indices in left to right order.
	//All consecutive layout operations will preserve or update 
	// the indices.
	//This method can be overridden to customize the layout algorithm, but care 
	// should be taken to ensure proper initialization and termination.
	void NaiveInitializeIndices();
	//Assigns every node in the input network an index number,
	// such that nodes in the same layer will be labeled with 
	// consecutive indices in left to right order.
	//Uses a naive implementation that assigns indices to nodes as they
	// are encountered in a sweep of the network.  Because of the way
	// networks are stored, this has the effect of initialy placing all 
	// "artificial" nodes to the right of all "real" nodes.
	void DepthFirstOutInitializeIndices();
	//Assigns every node in the input network an index number,
	// such that nodes in the same layer will be labeled with 
	// consecutive indices in left to right order.
	//Uses a depth first "outward" (i.e., following links from "from-node" to "to-node")
	// traversal of the network, assigning indices to nodes as they are discovered.
	void DepthFirstOutInitializeIndicesVisit(CGoNetworkNode *pNode);
	//Internal method used by DepthFirstOutInitializeIndices.
	void DepthFirstInInitializeIndices();
	//Assigns every node in the input network an index number,
	// such that nodes in the same layer will be labeled with 
	// consecutive indices in left to right order.
	//Uses a depth first "inward" (i.e., following links from "to-node" to "from-node")
	// traversal of the network, assigning indices to nodes as they are discovered.
	void DepthFirstInInitializeIndicesVisit(CGoNetworkNode *pNode);
	//Internal method used by DepthFirstInInitializeIndices.

	virtual void InitializeColumns();
	//Assigns every node in the input network a column number,
	// such that nodes in the same layer will be labeled with 
	// increasing indices in left to right order.
	//In addition, a node U is assigned to a column such that 
	// 2 * minColumnSpace(U) + 1 columns are "allocated" to node U,
	// and no two nodes have overlapping "allocations" of columns.
	//All consecutive layout operations will preserve or update 
	//  the columns.
	//This method can be overridden to customize the layout algorithm, but care 
	// should be taken to ensure proper initialization and termination.

	virtual void CrossingReduction();
	//Reorders nodes within layers to reduce the total number of link 
	// crossings in the network.
	//There are many, many possible implementations of this function.
	// Basically, some iteration of MedianBarycenterCrossingReduction
	// and AdjacentExchangeCrossingReductionBendStraighten
	// sweeping back and forth over the layers is needed.
	//The default implementation has performed favorably on a large number
	// of networks, but other options are available.
	//This method can be overridden to customize the layout algorithm, but care 
	// should be taken to ensure proper initialization and termination.
	BOOL MedianBarycenterCrossingReduction(int unfixedLayer, int direction);
	//:!param unfixedLayer - the layer to be reordered
	//:!param direction - indicates which adjacent layers should be taken into consideration when calculating the medians and barycenters
	//Reorders nodes within the unfixedLayer to reduce the number of link crossings between
	// the unfixedLayer and its adjacent layers.  The direction argument indicates which of the
	// adjacent layers should be taken into consideration when reducing the number of crossings.
	//The idea is to calculate the median and barycenter for each node in the unfixedLayer,
	// and to sort the nodes in the unfixedLayer by their median and barycenter values.
	//Return TRUE if some change was made to the layer.

	BOOL AdjacentExchangeCrossingReductionBendStraighten(int unfixedLayer, int directionCR, BOOL straighten, int directionBS);
	//:!param unfixedLayer - the layer to be reordered
	//:!param directionCR - indicates which adjacent layers should be taken into consideration when calculating the crossing matrix
	//:!param straighten - indicates whether or not to reorder to nodes to straighten links
	//:!param directionBS - indicates which adjacent layers should be taken into consideration when calculating the bends of a link
	//Adjusts the columns of nodes within the unfixedLayer to simultaneously reduce the 
	// number of link crossings and the number of "bends" between the unfixedLayer and its 
	// adjacent layers between the unfixedLayer and its adjacent layers.  
	//The idea is to use a bubble-sort technique to exchange adjacent nodes whenever
	// doing so reduces the number of link crossings or the number of bends.
	//This function is used in both crossing reduction and bend straightening.
	//Return TRUE if some change was made to the layer.

	virtual void StraightenAndPack();
	//Adjusts the columns of nodes in the network to produce a layout which reduces
	// the number of bends and is tightly packed.
	//This method can be overridden to customize the layout algorithm, but care 
	// should be taken to ensure proper initialization and termination.
	BOOL BendStraighten(int unfixedLayer, int direction);
	//Internal method.
	//Adjusts the columns of nodes within the unfixedLayer to reduce the number of "bends"
	// between the unfixedLayer and its adjacent layers.  The direction argument indicates 
	// which of the adjacent layers should be taken into consideration when reducing the number 
	// of bends.
	BOOL ShiftBendStraighten(int unfixedLayer, int direction);
	//Adjusts the columns of nodes within the unfixedLayer to reduce the number of "bends"
	// between the unfixedLayer and its adjacent layers.  The direction argument indicates 
	// which of the adjacent layers should be taken into consideration when reducing the number 
	// of bends.
	//The idea is shift nodes to the left and to the right to reduce the bends 
	// ensuring that no two nodes have overlapping "allocations" of columns.
	//Return TRUE if some change was made to the layer.
	BOOL MedianStraighten(int unfixedLayer, int direction);
	//Adjusts the columns of nodes within the unfixedLayer in order to move nodes towards
	// their median columns.  The direction argument indicates which of the adjacent layers 
	// should be taken into consideration when computing the median column.
	//The idea is shift nodes to the left and to the right to move nodes towards their 
	// median columns, ensuring that no two nodes have overlapping "allocations" of columns.
	//Return TRUE if some change was made to the layer.
	void Pack();
	//Adjusts the columns of nodes in the network to produce a layout which is tightly packed.
	//The idea is that columns which are "un-allocated" through all layers can be eliminated
	// and the nodes can be shifted into that space.
	BOOL PackAux(int xpos, int direction);
	//Internal method used by Pack.
	void TightPack();
	//Adjusts the columns of nodes in the network to produce a layout which is tightly packed.
	//The idea is that two adjacent columns can be "merged" if each layer has at most one of 
	// the two columns "allocated" to a node.
	BOOL TightPackAux(int xpos, int direction);
	//Internal method used by TightPack.
	void ComponentPack(int direction);
	//Adjusts the columns of nodes in the network to produce a layout which is tightly packed.
	//The idea is that the network can be fragmented from a given column in the following way:
	// all nodes "behind" the column are placed into a single component, and the remainder of
	// the network is divided into connected components.  Each of these new components can be
	// examined, and those that can be merged with the given column do so.
	BOOL ComponentPackAux(int xpos, int direction);
	//Internal method used by ComponentPack.

	// Layout Nodes and Links
	virtual void LayoutNodesAndLinks();
	//Updates the physical location of "real" nodes and links to reflect
	// the layout.
	//This method can be overridden to customize the layout algorithm, but care
	// should be taken to ensure proper initialization and termination.
	//One reason to override this method would be to take advantage of 
	// added functionality of sub-classes of CGoLink, for example, a sub-class 
	// that tracked bend points and allowed them to be repositioned 
	// by the application.

	int layerSpacing;
	//the default number of logical units between layers; use nodeMinLayerSpace to ensure extra space around large nodes
	int columnSpacing;
	//the default number of logical units between columns; use nodeMinColumnSpace to ensure extra space around large nodes
	int directionOption;
	//the direction that directed links should point: LD_DIRECTION_UP, LD_DIRECTION_DOWN, LD_DIRECTION_LEFT, LD_DIRECTION_RIGHT
	int cycleremoveOption; 
	//the type of cycle removal to be used during layout: LD_CYCLEREMOVE_GREEDY, uses the GreedyCycleRemoval algorithm; LD_CYCLEREMOVE_DFS, uses the DepthFirstSearchCycleRemoval algorithm
	int layeringOption;
	//the type of layering to be used during layout: LD_LAYERING_LONGESTPATHSINK, uses the LongestPathSinkLayeringAlgorithm; LD_LAYERING_LONGESTPATHSOURCE, uses the LongestPathSourceLayering algorithm, LD_LAYERING_OPTIMALLINKLENGTH, uses the OptimalLinkLengthLayering algorithm
	int initializeOption;
	//the type of initialization of indices and columns to be used during layout: LD_INITIALIZE_NAIVE, uses the NaiveInitializeIndices algorithm; LD_INITIALIZE_DFSOUT, uses the DepthFirstOutInitializeIndices algorithm; LD_INITIALIZE_DFSIN, uses the DepthFirstInInitializeIndices algorithm
	int iterations;
	//the number of iterations to be used during cycle removal
	int aggressiveOption;
	//NaggressiveOption - whether or not to use an aggressive (read time-consuming) crossing reduction step: LD_AGGRESSIVE_TRUE, uses the aggressive crossing reduction, LD_AGGRESSIVE_FALSE, does not use the aggressive crossing reduction

	int maxLayer;
	//Internal variable.
	//After layering, for all nodes U, U->layer <= maxLayer, with equality in at least one case.
	int maxIndex;
	//Internal variable.
	//After initializing indices, for all nodes U, U->index <= maxIndex, with equality in at least one case.
	int maxColumn;
	//Internal variable.
	//After initializing columns, for all nodes U, U->column <= maxColumn, with equality in at least one case.
	int minIndexLayer;
	//Internal variable.
	//After initializing indices, minIndexLayer indicates the layer whcih has a minimal number of nodes.
    int maxIndexLayer;
	//Internal variable.
	//After initializing indices, maxIndexLayer indicates the layer which has a maximal number of nodes.
	int *indices;
	//Internal variable.
	//After initializing indices, indices[layer] indicates the number of nodes in the layer.
	
	//ofstream *out;
};

/////////////////////////////////////////////////////////////////////////////
// struct CGoLayeredDigraphAutoLayoutNodeData
//
struct CGoLayeredDigraphAutoLayoutNodeData 
{
	CGoLayeredDigraphAutoLayoutNodeData()
	{
		layer = 0;
		column = 0;
		index = 0;
		valid = FALSE;
		discover = 0;
		finish = 0;
		component = 0;
	}
	int layer;
	int column;
	int index;
	BOOL valid;
	int discover;
	int finish;
	int component;
};
//Layered-digraph auto-layout specific data associated with each node in the network.
//:!param layer - the layer to which the node is assigned; see Layering() for details
//:!param column - the column to which the node is assigned; see InitializeColumns() for details
//:!param index - the index to which the node is assigned; see InitializeIndices() for details
//:!param valid - a flag; used in GreedyCycleRemoval()
//:!param discover - time of discovery in depth first search; used in DepthFirstSearchCycleRemoval()
//:!param finish - time of finishing in depth first search; used in DepthFirstSearchCycleRemoval()
//:!param component - the connected component to which the node is assigned; used by OptimalLinkLengthLayering() and ComponentPack()


/////////////////////////////////////////////////////////////////////////////
// struct CGoLayeredDigraphAutoLayoutLinkData
//
struct CGoLayeredDigraphAutoLayoutLinkData 
{
	CGoLayeredDigraphAutoLayoutLinkData()
	{
		valid = FALSE;
		rev =  FALSE;
		forest = FALSE;
		portFromPos = 0;
		portToPos = 0;
		portFromColOffset = 0;
		portToColOffset = 0;
	}
	BOOL valid;
	BOOL rev;
	BOOL forest;
	int portFromPos;
	int portToPos;
	int portFromColOffset;
	int portToColOffset;
};
//Layered-digraph auto-layout specific data associated with each link in the network.
//:!param valid - TRUE if the link is part of the proper digraph; see MakeProper() for details
//:!param rev - TRUE if the link was reversed during cycle removal
//:!param forest - TRUE if the link is part of depth first forest; used in DepthFirstSearchCycleRemoval()
//:!param portFromPos - location of the port at the from node of the link; allows the crossing matrix to correctly calculate the crossings for nodes with multiple ports
//:!param portToPos - location of the port at the to node of the link; allows the crossing matrix to correctly calculate the crossings for nodes with multiple ports
//:!param portFromColOffset - approximate column offset of the from port of the link from the from node column used in straightening
//:!param portToColOffset - approximate column offset of the to port of the link from the to node column used in straightening

#endif // _GOLAYEREDDIGRAPHAUTOLAYOUT_H_
