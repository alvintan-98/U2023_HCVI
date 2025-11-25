//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 3/06/03 9:21p $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: CSCFormatLogic.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2006
//
//   Version:       1.0
//
//   Date:          Jan, 27, 2006
//
//   Author:        Hanna Cai
//
//   Description:   CSCFormatLogic class represents a specific per-edge format 
//                  logic.  These format logics are loaded into the per channel 
//                  format logic RAM to format the output of the omni to the  
//                  pin electronics.  The client can use this classes to create
//                  a format logic, to modify the contents of it and read it 
//                  back
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   01/27/06 1.0	   hcai	   Created
//
//=============================================================================

#ifndef __CSCFORMATLOGIC_H__
#define __CSCFORMATLOGIC_H__

#include <string>
#include <vector>
#include <map> 
#include <iostream>
#include "CSCBasicTypes.h"

//#if 0
//#define L 0
//#define H (unsigned)1
//#define AD_M 2
//#define AD_N 3
//#define DG_M 4
//#define DG_N 5
//#define DG_O 6
//#define DG_P 7
//#define LV_M 8
//#define LV_N 9
//#define LV_O 10
//#define LV_P 11
//#define SRC1 12
//#define SRC2 13
//#define FMUX 14 /*use same cycle fail as data for format */
//#define PREV 15 /*use previous cycle data to format current cycle*/

/* invert data listed above */
//#define INV 0x10
//#define LC_INV 0x1

/*effect data listed above to a particular data mux, use as shift count into */
/*  logic ram 0 */
//#define DD	0
//#define MSC	5
//#define HZ	10
//#define HC	15
//#define LC	20

/*effect above data to a particular data mux, use as shift count into */
/* logic ram 1 */
//#define OW	1
//#define CW	(OW+5)
//#define FF	(CW+5)
//#define IGNF (FF+5)
//#define SCAL (IGNF+5)
//#define FMX	(SCAL+5)
//#define DE	31
//#endif

//#if 0
//class CSCMUXSelData{
//public:
//The different locations of each MUX within a
//format logic 
//enum eFmtMUX{
//  MUX_BEGIN = 0,
//  DD   = MUX_BEGIN,
//  MSC  = (DD+5),
//  HZ   = (MSC+5),
////  HC   = (HZ+5),
//  LC   = (HC+5),
//  OW   = 1,
//  CW   = (OW+5),
//  FF   = (CW+5),
//  IGNF = (FF+5),
//  SCAL = (IGNF+5),
//  FMX  = (SCAL+5),
//  DE   = 31
//};

//The selection values for each MUX
//enum eFmtMUXSel{
//  Sel_Begin = 0,
//  Sel_L = Sel_Begin,
//  Sel_H,
//  Sel_AD_M,
//  Sel_AD_N,
//  Sel_DG_M,
//  Sel_DG_N,
//  Sel_DG_O,
//  Sel_DG_P,
//  Sel_LV_M,
//  Sel_LV_N,
//  Sel_LV_O,
//  Sel_LV_P,
 // Sel_SRC1,
////  Sel_SRC2,
 // Sel_FMUX,
 // Sel_PREV,
//  //Sel_Mask_wo_INV = Sel_PREV,
//  Sel_Mask = Sel_PREV,
//  Sel_End = Sel_PREV
//};

//eFmtMUX mux;
//eFmtMUXSel sel;
//bool invert;

//CSCMUXSelData(eFmtMUX muxVal,
 //             eFmtMUXSel selVal,
//              bool invertVal){    
//  mux = muxVal;
//  sel = selVal;
//  invert = invertVal;
//}
//bool operator==(CSCMUXSelData& theOther){
//    return( (mux == theOther.mux) &&
//            (sel == theOther.sel) &&
//            (invert == theOther.invert));
//}
//};
//#endif
// 
const static std::string M_Port = "_M";
const static std::string M_Port_ = "_M_";
const static std::string N_Port = "_N";
const static std::string N_Port_ = "_N_";
const static std::string O_Port = "_O";
const static std::string O_Port_ = "_O_";
 
class CSCFormatLogic {
public:
  typedef std::map < char, std::vector <char> > EVENTTOVBITSMAP;
  //const static std::string OBJECT_TAG_NAME = "CSCFormatLogic";
  
  //The selection values for each MUX
  enum FmtMUXSel {
    Sel_Begin = 0,       // 0
    Sel_L = Sel_Begin,   // 0
    Sel_H,               // 1
    Sel_AD_M,            // 2
    Sel_AD_N,            // 3
    Sel_DG_M,            // 4
    Sel_DG_N,            // 5
    Sel_DG_O,            // 6
    Sel_DG_P,            // 7
    Sel_LV_M,            // 8
    Sel_LV_N,            // 9
    Sel_LV_O,            //10
    Sel_LV_P,            //11
    Sel_SRC1,            //12
    Sel_SRC2,            //13
    Sel_FMUX,            //14
    Sel_PREV,            //15
    //Sel_Mask_wo_INV = Sel_PREV,
    Sel_Mask = Sel_PREV,    
    Sel_End = Sel_PREV,
    //The following selections for the muxes are not valid selection in the
    //hardware but they are placeholders for data bits
    Sel_D0,              //16
    Sel_D1,              //17
    Sel_D2 ,             //18
    Sel_NoChange         //19
  };

  typedef std::vector < std::pair< CSCFormatLogic::FmtMUXSel, bool > > UPDATEPORTDATA;
 
  //The different locations of each MUX within a
  //format logic
  
  enum FmtMUX {
    MUX_BEGIN = 0,
    DD   = MUX_BEGIN,     // 0
    MSC  = (DD+5),        // 5
    HZ   = (MSC+5),       //10
    HC   = (HZ+5),        //15
    LC   = (HC+5),        //20
    OW   = 1,             // 1
    CW   = (OW+5),        // 6
    FF   = (CW+5),        //11
    IGNF = (FF+5),        //16
    SCAL = (IGNF+5),      //21
    FMX  = (SCAL+5),      //26
    DE   = 31             //31;
  };
  


enum CalValueType{
    //Drive Low
    C_DL = 0,
    //Drive High
    C_DH,
    //Drive High low adverage
    C_DL_DH,
    //Drive Enable
    C_DZ,
    //Expect Low
    C_EL,
    //Expect Low or Expect Tristate
    C_EL_ET,
    //Expect Low or Expect Valid
    C_EL_EV,
    //Expect high
    C_EH,
    //Expect high or Expect Tristate
    C_EH_ET,
    //Expect high or Expect Valid
    C_EH_EV,
   //Open Window
    C_OW,
    //Expect Valid
    C_EV,
    //Expect Midband
    C_ET,
    //Not Specified, Not used for the format
    C_NA,

    NumOf_CalValueType, // keep this the last entry.
    };

  struct FmtSelData{
    FmtMUX mux;
    FmtMUXSel sel;
    bool invert;
  };
  typedef std::vector< FmtSelData > MUXSelDataList;
 
  const static unsigned int INV = 0x10;
  //This is the most significant bit of the 8 
  //bit per-edge format
  //all strobe edges need to set this bit
  const static unsigned int TG_EXP_BIT = 0x80;
  //This is the 2nd most significant bit of the 8
  //bit per-edge format, setting this bit would disable
  //this edge
  const static unsigned int TG_DIS_EDGE_BIT = 0x40;
  //bits for a selection of the field
  const static unsigned int FIELDBITS = 5;
  const static unsigned int NUMFIELDINRAM0 = 5;
  const static unsigned int NUMFIELDINRAM1 = 6;
  //number of bits that we can use in this version
  const static unsigned int NUMDATAPORTS = 3;

  //The data port names that are appended to the event string 
  //const static std::string M_Port = "_M";
  //const static std::string M_Port_ = "_M_";
  //const static std::string N_Port = "_N";
  //const static std::string N_Port_ = "_N_";
  //const static std::string O_Port = "_O";
  //const static std::string O_Port_ = "_O_";
  /*  const static char* M_Port = "_M";
      const static char* M_Port_ = "_M_";
      const static char* N_Port = "_N";
      const static char* N_Port_ = "_N_";
      const static char* O_Port = "_O";
      const static char* O_Port_ = "_O_";
  */
  //  typedef struct MUXSelection{
  //  eFmtMUX mux;
  //  eFmtMUXSel sel;
  //  bool invert;
  //}MuxSelData; 

  //default constructor
  CSCFormatLogic();
  
  CSCFormatLogic(const CSCFormatLogic& theOther);
  
  CSCFormatLogic(const std::string& name,
                 //the list of muxes and their setting
                 const MUXSelDataList list,
                 //number of the vector bits needed
                 unsigned int bitsUsed,
                 //true if this is a drive format
                 //else will be treated as strobe
                 bool isDrive,
                 //true if this is a disenabled 
                 //format
                 bool isDisEdge,
                 //calvalue for hi
                 CalValueType hi,
                 //calvalue for lo
                 CalValueType lo);


  inline void setName(const std::string& name){
    m_sName = name;
  }

  inline std::string getName() const {
    return m_sName;
  }
  
  inline csc::UINT32 getRAM0(){
    return m_ram0.data;
  }
  
  inline csc::UINT32 getRAM1(){
    return m_ram1.data;
  }

  inline void getRam0Ram1(csc::UINT32& ram0, csc::UINT32& ram1 )
  {
	  ram0 = m_ram0.data;
	  ram1 = m_ram1.data;
  }

  
  void setIndex(unsigned int index);
  
  inline unsigned int getIndex(){
    return m_ulIndexInRAM;
  }
  
  inline csc::UINT08 getFormat(){
    return m_uiFormatId;
  }
  
  inline void setCalValType(CalValueType high, 
                            CalValueType low){
    m_eHigh = high;
    m_eLow = low;
  }
  
  inline void getCalValType(CalValueType& high, 
                            CalValueType& low){
    high = m_eHigh;
    low = m_eLow;
  }
  
  const std::string& getHiCalValTypeName( ) {
      return getCalValTypeName ( m_eHigh );
  }

  const std::string& getLowCalValTypeName( ) {
          return getCalValTypeName ( m_eLow );
  }

  const std::string& getCalValTypeName( CalValueType calValueType);


  //check up to see if the format logic is settled
  //meaning that there is no abstract data bit, each data
  //bit is associated to an actual port
  inline bool isSettled(){
    return m_bSettled;
  }

  
  //adding the event character and its translated bits
  void addVectorBits(char event,
                     const std::vector<char>& bitCharacters);

  inline unsigned int getBitsUsed(){
    return m_iBits;
  }
  
  
  //The Selecton list is taken in the order of the Data bits
  //for example, Selection[0] will replace Sel_D0 in the format
  //logic, Selection[1] will replace Sel_D1...etc..
  //Will throw exception if the list is not sufficient to replace
  //all the data port requests.
  void fixDataPorts(const UPDATEPORTDATA& Selection);
#if 0
  void fixDataPorts(FmtMUXSel D0, 
                    bool invertD0, 
                    FmtMUXSel D1, 
                    bool invertD1,
                    FmtMUXSel D2,
                    bool invertD2);
#endif
 

  //NOTE: The strobe and the DIS EDGE bit cannot be 
  //both set.
  //setting strobe bit of the 8-bit per-edge format
  //set this format to be a strobe format
  //this means 2 things
  //1) setting strobe bit of the 8-bit per-edge format
  //2) clearing the top bit of ram1 data D/E
  void setStrobe();


  //set thif format to be a drive format
  //this means 2 things
  //1) clearing the strobe bit of the 8-bit per-edge format
  //2) setting the top bit of ram1 data D/E
  void setDrive();

  //setting disable edge bit of the 8-bit per-edge format
  void setDisEdge();

  //set a particular selection to a MUX,
  //if invert = true, the sel value will be inverted
  void setLogicMUX(const FmtMUX mux, 
                   const FmtMUXSel sel, 
                   const bool invert);


  //setting a list of MUX selections
  void setLogicMUXList(const MUXSelDataList& dataList);


  //check to see if the contents of 2 format logics are the same
  bool operator==(const CSCFormatLogic& theOther) const;

  //for displaying the content of the format logic
  friend std::ostream& operator<<(std::ostream& os, 
                                  const CSCFormatLogic& mySelf);


private:

  //Name of the format logic
  //The name should be descriptive of the logic represented
  std::string m_sName;

  //The location in the fmt logic ram
  unsigned int m_ulIndexInRAM;

  //This is 8-bit format id that is written to each edge of
  //the format memeory
  //This ID include the 6 bit format logic ram position
  //as well as 1 bit of TG_DISABLE and 1 bit of drive/strobe
  csc::UINT08 m_uiFormatId;
  
  //number of vector bits used by this format logic 
  unsigned int m_iBits;

  //Calram high value
  CalValueType m_eHigh;

  //Calram low value
  CalValueType m_eLow;

  //The list of data ports assigned
  UPDATEPORTDATA m_DataPortAssignment;

  //The list of MUXes and their corresponding values
  MUXSelDataList m_MUXDataList;

  //flag to show if all the abstract databits has been 
  //mapped to 
  bool m_bSettled;

  //the look up of vector bits mapped to the event character 
  EVENTTOVBITSMAP m_tmapVBitLookup;
  
  //#if 0
  union FmtLogicRAM0Reg{
    struct FmtLogicRAM0Bits{
      csc::UINT32 DD  : 5;
      csc::UINT32 MSC : 5;
      csc::UINT32 HZ  : 5;
      csc::UINT32 HC  : 5;
      csc::UINT32 LC  : 4;
      csc::UINT32 unused : 8;
    };
    FmtLogicRAM0Bits bits;
    csc::UINT32 data;
  };

  union FmtLogicRAM1Reg{
    struct FmtLogicRAM1Bits{
      csc::UINT32 LC_INV : 1;
      csc::UINT32 OW : 5;
      csc::UINT32 CW : 5;
      csc::UINT32 FF : 5;
      csc::UINT32 IGNF : 5;
      csc::UINT32 CALS : 5;
      csc::UINT32 FMX : 5;
      csc::UINT32 DE : 1;
    };
    FmtLogicRAM1Bits bits;
    csc::UINT32 data;
  };
  //The content of RAM0, 24 bits, DRV, MISC, HIZ, EXP HI and EXP LO  
  FmtLogicRAM0Reg m_ram0;
  //The content of RAM1, 32 bits, OW, CW, FF, IGNF, CALS, FMX, D/E
  FmtLogicRAM1Reg m_ram1;
  //#endif

  //initialization of data 
  void initialize();

  //appending the port name to the format name as data ports
  //are assigned to a specific format
  void fixDataPortName(FmtMUXSel portName, bool invert);
};

#endif
