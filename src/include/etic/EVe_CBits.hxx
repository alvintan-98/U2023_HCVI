//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_CBits.hxx
// Created: Dec 15, 1994
// Description:
//
// History:
//    12-23-94  vas  Initial version
//     1-10-95  vas  RTLS function parameter changes
//     1-16-95  vas  RTLS "get_cbits" function parameter changes
//     5-17-95  JFA  Added Callback function declaration.
//     6-30-95  JWY  Added ParamCheck()
//    10-20-95  vas  Revised for D100 multiple TPAs
//    04-08-97  RST  Added AutoProfiler.
//     8-19-04  glm  Add validate functions

#ifndef EVE_CBITS_HXX
#define EVE_CBITS_HXX

#include <etic/BaseEtic.hxx>

#include <Profiler/Region_Timer.hxx>
typedef unsigned short word; // copied this typedef from extm_wrapper_auto.h


class CBitValue		// Use this to pass the cbits to the etic.
{
  public:
    enum CBitLocalConstants
    {
	NUM_BITS  = 128,
	NUM_WORDS = (NUM_BITS / sizeof(int)) 
    };


    CBitValue(int = 0, int = 0, int = 0, int = 0);
    CBitValue(const CBitValue&);
    CBitValue(int foo[NUM_WORDS]);
    ~CBitValue();


    const CBitValue& operator=(const CBitValue&);
    int& operator[](int index);
    const int& operator[](int index) const;
    operator int() const;
			// Only provided for compatibility

    int *GetArray ();
    
    CBitValue operator&(const CBitValue&) const;
    CBitValue operator|(const CBitValue&) const;
    CBitValue operator~() const;
    const CBitValue& operator&=(const CBitValue&);
    const CBitValue& operator|=(const CBitValue&);
  private:
    int Value[NUM_WORDS];
};

class EVe_CBits
  : public EVe_BaseEtic
{
  public:
    enum Action_E	// Indicates whether or not this instantiation of
    {		        // EVe_CBits is a get or set operation.
	GET,
	SET,
        GET_MS,         // multisite get
        OPEN_MS,
        CLOSE_MS,
        SET_PIN_MS,
        SET_SET_MS
    };

    EVe_CBits(Action_E action,
	      const EV_Pgid& pin_def,
	      const CBitValue&,
	      const ev_MinorId& minor_id,
	      const char *file,
	      unsigned32 line);

    EVe_CBits(Action_E action,
	      const EV_Pgid& pin_def,
	      const ev_MinorId& minor_id,
	      const char *file,
	      unsigned32 line);

    EVe_CBits(Action_E action,
	      const EV_Pgid& pin_def,
	      const EV_Pgid& pin_def_extra,
	      const ev_MinorId& minor_id,
	      const char *file,
	      unsigned32 line);

    EVe_CBits(Action_E action,
              const EV_Pgid& pin_def,
              const word* set,
              const int setLength,
              const ev_MinorId& minor_id,
              const char *file,
              unsigned32 line);

    const CBitValue& Get();
    
    virtual void FormatBreakBefore(char *, int) const;
    virtual boolean ParamCheck() const;
    
  private:
    Action_E Action;
    EV_Pgid PinDef;
    EV_Pgid PinDefExtra; // used for second pin parameter
    CBitValue BitPattern;
    ev_tpa_num TpaIds;        // all TPAs for pgid
    static const int ARRAY_SIZE = 1024;
    ev_multi_boolean BoolValue[ARRAY_SIZE]; // used to store cbit values
    word CloseList[ARRAY_SIZE]; // used to pass in indexes of set/list to close
    int CloseListLength;         // number of valid elements in CloseList

    ETIC_DECLARATIONS(EVe_CBits);
};

#if !TPA

const CBitValue&
get_cbits(const EV_Pgid& pin_def,
	  const ev_MinorId& minor_id = ev_MinorId::NIL,
	  const char *source_file = NULL,
	  unsigned32 line_num = 0);  //moved to EVe_CBits.cxx

//------------------------------------------------------------------------------
// MULTISITE SUPPORT FUNCTIONS
//------------------------------------------------------------------------------






#endif//#if !TPA

#endif
