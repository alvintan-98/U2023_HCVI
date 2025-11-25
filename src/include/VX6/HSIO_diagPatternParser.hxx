//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//


#ifndef HSIO_diagPatternParser_hxx
#define HSIO_diagPatternParser_hxx

#include "diagPatternParser.hxx"
#include <stdio.h>
/*
struct HsioLanes : public Node 
{
	enum HsioLaneType {
		TX,
		RX
	};
	       
  HsioLanes();
  ~HsioLanes();

 	void SetLane(int lane);
  
  int GetLanesCount(){ return laneCount; }
  Node* clone() { return 0; }
               
           
  NewString*  grpName;                       
	unsigned8* laneList;
	HsioLaneType type;
	int laneCount;

};
*/
//=======================================================================================
// Hsio Pattern Group class
//=======================================================================================
#define MAX_PAT_LINES 8

struct HsioPattern : public Node 
{
	enum HsioType { sTx, sRx, dTx, dRx  };
             
             
	DiagPatternParser& parser;
	NewString*         name;
	HsioType					 type;
	int                loadAddr;
	int                dupPins;
	//double 						 frequency;
	List               rowList;                     
  int              	 rowCount;                                             
	
	
	int lines[MAX_PAT_LINES];
	int lineCount;                 
	                 
  HsioPattern(DiagPatternParser& Parser);
  ~HsioPattern() {delete name;}
 
  bool SetLines(int line);
  Node* clone() {return 0;}
 
};

//=======================================================================================
// Hsio Pattern Row Data class
//=======================================================================================

class HsioPatternRow : public Node 
{
public:
  //-------------------------------------------------------
  // Constructor, n specifies the maximum number of
  // lain that can be in this vector.
  
  int        lineCount; 
  
  HsioPatternRow(int n);
  ~HsioPatternRow();

  //-------------------------------------------------------
  // Sets, Gets the vector data for the specified lain
  //-------------------------------------------------------

  bool SetVectorData(int data);
  
  int32 GetVectorData(int num) const;
  
  int GetVectorCount() { return patLenght; }
  
  
  Node* clone() {return 0;}
  
private:	                            
                                                
	int       patLenght;                           // Actual no of entries in VectorData
                       
	int32* patData;

	PatLabel   label;
};
  
class HsioPatRowListIterator : public ListIterator 
{
public:

  HsioPatRowListIterator(List& l) : ListIterator(l) {}

  HsioPatternRow* startLoop()     {return (HsioPatternRow*) ListIterator::startLoop();}
                          
  HsioPatternRow* nextNode()      {return (HsioPatternRow*) ListIterator::nextNode();}

  HsioPatternRow* removeCurNode() {return (HsioPatternRow*) ListIterator::removeCurNode();}
};
  
class HsioPatternListIterator : public ListIterator 
{
public:

  HsioPatternListIterator(List& l) : ListIterator(l) {}

  HsioPattern* startLoop()     {return (HsioPattern*) ListIterator::startLoop();}
                          
  HsioPattern* nextNode()      {return (HsioPattern*) ListIterator::nextNode();}

  HsioPattern* removeCurNode() {return (HsioPattern*) ListIterator::removeCurNode();}
};

/*
class HsioLanesListIterator : public ListIterator 
{
public:

  HsioLanesListIterator(List& l) : ListIterator(l) {}

  HsioLanes* startLoop()     {return (HsioLanes*) ListIterator::startLoop();}
                          
  HsioLanes* nextNode()      {return (HsioLanes*) ListIterator::nextNode();}

  HsioLanes* removeCurNode() {return (HsioLanes*) ListIterator::removeCurNode();}
};
*/
#endif 



