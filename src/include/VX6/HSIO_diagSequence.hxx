// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//

#ifndef HSIO_diagSequence_hxx
#define HSIO_diagSequence_hxx

#include "list.hxx"
#include "include/strm.hxx"
#include "newString.hxx"
#include <stddef.h>

#define MAX_LINE_COUNT 8
//=======================================================================================
// Hsio Sequence class
//=======================================================================================
struct HsioSequence : public Node 
{
	enum Direction { Input, Output };
	NewString*		name;
	int				loadAddress;
	int				hsioMatch0A, hsioMatch0B, hsioMaskMatch0A,	hsioMaskMatch0B ,
					hsioMatch1A, hsioMatch1B, hsioMaskMatch1A,	hsioMaskMatch1B ,
					hsioMatch2A, hsioMatch2B, hsioMaskMatch2A,	hsioMaskMatch2B ,
					hsioMatch3A, hsioMatch3B, hsioMaskMatch3A,	hsioMaskMatch3B ;
	Direction		direction;
	bool 			disparity;
	bool 			NoClockRestart;
	double 			frequency;
	int				lines[MAX_LINE_COUNT];
	int				lineCount;
	unsigned int	prbsSeed ;
	unsigned int	prbs ;
	unsigned int	idleSymbol ;
	List			hsioPatSegment;
	int				syncSym ; //sync symbol for positive disparity
	int				nSyncSym ; //sync symbol for negative disparity
	bool			syncBoth; //enable both sync symbols
	unsigned int	matchTO ;
	unsigned int	acquireSize ;
	unsigned int	acquireStartAddr ;


	HsioSequence();
	~HsioSequence();
	void SetTimingValue(double freq);
	bool SetLines(int line);
	Node* clone() {return 0;}
};
 
//=======================================================================================
// Hsio Pattern Segment class
//=======================================================================================
struct HsioPatternSegment : public Node 
{
	
	unsigned int startAddress;
	unsigned int length;
	List hsioPatAttr;
  
	HsioPatternSegment();
	~HsioPatternSegment();

	Node* clone() {return 0;}
};

//=======================================================================================
// Hsio Pattern Attributes class
//=======================================================================================
 
struct HsioPatAttributes : public Node 
{

	enum Sel {
						SR,			//select small (SRAM) memory as source / destination (default)
						DM,			//select deep memory as source / destination                  
						P7,			//select PRBS7 counter as source / destination                
						P15,		//select PRBS15 counter as source / destination               
						P23,		//select PRBS23 counter as source / destination               
						P31,		//select PRBS31 counter as source / destination               
						TGL,		//select toggle as source / destination                       
						A1,			//select all ones as source / destination                     
						A0,			//select all zeros as source / destination                    
						ID 			//select idle symbol (Home KA)                                

	};
	enum newTrack {
		Freeze = 0x0,
		LoadOffset = 0x1,
		TrackSelf = 0x2,
		TrackMaster = 0x3,
		TrackSelfMaster = 0x4,
		KeepCurTrack = 0x5,
	};

	enum CMode { ACQ, CMP, NOCMPACQ };
	
	Sel						sel;		//SEL
	newTrack				nTrack ;
	int						repeat; 		//RPT
	int						subPeriod; 	//SUB
	bool					outOfBand; 	//OOB
	bool					plog ;
	bool					track;			//TRACK
	bool					jitterInj ;		//JITINJ
	bool					eyeMask ;		//EYEMASK
	CMode 					cmode;			//CMODE
	int						match; 			//MATCH
	bool					syncSeg;		//SYNC
	
	
  HsioPatAttributes();
  ~HsioPatAttributes();
  
  Node* clone() {return 0;}
  
}; 


class HsioSequenceListIterator : public ListIterator 
{
	public:

  	HsioSequenceListIterator(List& l) : ListIterator(l) {}
  	
  	HsioSequence* startLoop()     {return (HsioSequence*) ListIterator::startLoop();}
  	                        
  	HsioSequence* nextNode()      {return (HsioSequence*) ListIterator::nextNode();}
  	
  	HsioSequence* removeCurNode() {return (HsioSequence*) ListIterator::removeCurNode();}
};

class HsioPatSegmentListIterator : public ListIterator 
{

	public:

  	HsioPatSegmentListIterator(List& l) : ListIterator(l) {}
  	
  	HsioPatternSegment* startLoop()     {return (HsioPatternSegment*) ListIterator::startLoop();}
  	                        
  	HsioPatternSegment* nextNode()      {return (HsioPatternSegment*) ListIterator::nextNode();}
  	
  	HsioPatternSegment* removeCurNode() {return (HsioPatternSegment*) ListIterator::removeCurNode();}
};


class HsioPatAttributesIterator : public ListIterator 
{

	public:

  	HsioPatAttributesIterator(List& l) : ListIterator(l) {}
  	
  	HsioPatAttributes* startLoop()     {return (HsioPatAttributes*) ListIterator::startLoop();}
  	                        
  	HsioPatAttributes* nextNode()      {return (HsioPatAttributes*) ListIterator::nextNode();}
  	
  	HsioPatAttributes* removeCurNode() {return (HsioPatAttributes*) ListIterator::removeCurNode();}
};

#endif
