//******************************************************************************
//
//  Module : TIEfuseDeviceID.hxx
//  Purpose: Header file for TIEfuseDeviceID
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIEFUSEDEVICEID_HXX_)
#define _TIEFUSEDEVICEID_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>
#include <MFMid.hxx>
#include "RedundancySupport.hxx"

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************
#define MAXNUMBITS 64 //Change if NOT 64 bit Die ID register; Also change class TI
#define MAXWORDS MAXNUMBITS/32 
#define MAXNUMFABS 8  //Change if adding another fab to enum TIFabs;
#define CHECKSUMWIDTH 8  //Number of bits used for checksum
#define CHECKSUMASK 0x000000FF  //Mask to match number of bits of checksum


//Change if adding another fab to enum TIFabs;
const char AFB1FABCODE  = 'AK'; 
const char KFABFABCODE  = 'D';
const char DMOS4FABCODE = 'E';
const char DMOS5FABCODE = 'C';
const char DMOS6FABCODE = '4';
const char MIHO6FABCODE = 'H'; 


enum TIFabs {
    OPEN1 = 0,
	AFB1  = 1,
  	OPEN2 = 2,
	KFAB  = 3,
	DMOS4 = 4,
    DMOS5 = 5, 
	DMOS6 = 6,
	MIHO6 = 7
};

class TIDieIDbyfield {

          /**************************************************
         *      DieID Register Format:  Q63-Q0	            *
         *                                     	            *
         *      Name         	   Q       i   # Values    *
         *      ------------- 	  ----- ----- -- ---------- *
         *      checksum      	  63:56        8 0-255      *
         *      Reserved      	  55           1 0-1        *
         *      Mem_repairable    54           1 0-1        *
         *      Mem_unrepairable  53           1 0-1        *
         *      DesignRev         52:49        4 0-15       *
         *      Fab           	  48:46        3 0-7        *
         *      Lot Number    	  45:22       24 0-16777215 *
         *      Wafer Number  	  21:16        6 0-63       *
         *      Y-Coordinate  	  15:8         8 0-255      *
         *      X-Coordinate  	   7:0         8 0-255      *
         ***************************************************/

        // total number of bits here SHOULD be < MAXNUMBITS
	// If you add a field, add the appropriate methods to read and write to those fields

	private:
          int32  checksum               : 8;
          int32  dummy                  : 1;
          int32  memrepairable          : 1;
          int32  memunrepairable        : 1;
          int32  designrev              : 4;
          int32  fabcode                : 3;
          int32  lotnumber1             : 14;
          int32  lotnumber2             : 10;
          int32  wafernumber            : 6;
          int32  ycoord                 : 8;
          int32  xcoord                 : 8;
          int32  lotnumber;
	public:

	  //Note These functions don't take up memory in a variable decared as TIDieIDbyfield.
	  //The number of bytes associated with a variable of type TIDieIDbyfield is the 
	  //sum of the field lengths in the private section of this class 
	  //(IE 3+24+6+8+8 = 49 bits = two int32 words.
	  //This is why the enum below works.
 
	  void  SetDummyNumber(int32 setval) {if (setval>0 && setval<=9999999) dummy = setval;} 
	  void  SetRepairableMem(int32 setval) {if (setval>0 && setval<=2) memrepairable = setval;} 
	  void  SetNotRepairableMem(int32 setval) {if (setval>0 && setval<=2) memunrepairable = setval;} 
	  void  SetDesignRev(int32 setval) {if (setval>0 && setval<=9999999) designrev = setval;} 
	  int32 GetLotNumber() {return lotnumber;}
	  void  SetLotNumber(int32 setval) {
                   if (setval>0 && setval<=99999999) {
                         lotnumber2 = setval & 0x03ff;
                         lotnumber1 = (setval >> 10) & 0x3fff;
                   }       
          }

	  
	  void  SetWafNumber(int32 setval) {if (setval>0 && setval<=999) wafernumber = setval;} 
	  int32 GetYcoord() {return ycoord;}
	  void  SetYcoord(int32 setval) {if (setval>0 && setval<256) ycoord = setval;}
	  int32 GetXcoord() {return xcoord;}
	  void  SetXcoord(int32 setval) {if (setval>0 && setval<256) xcoord = setval;}
	  char  GetFabcode() 
	   { switch (fabcode) 
		{
		  case AFB1  : return AFB1FABCODE; // break;
	 	  case KFAB  : return KFABFABCODE; // break;
		  case DMOS4 : return DMOS4FABCODE; // break;
          case DMOS5 : return DMOS5FABCODE; // break;
          case DMOS6 : return DMOS6FABCODE; // break;
          case MIHO6 : return MIHO6FABCODE; // break;
		} //end switch
	   }
	  void  SetFabcode(int32 fabtoset) { if (fabtoset <= MAXNUMFABS) fabcode = fabtoset;}
	  void  SetFabcode(char codetowrite) 
	   { switch (codetowrite) 
		{
                  case AFB1FABCODE  : fabcode = AFB1; break;
                  case KFABFABCODE  : fabcode = KFAB; break;
                  case DMOS4FABCODE : fabcode = DMOS4; break;
                  case DMOS5FABCODE : fabcode = DMOS5; break;
                  case DMOS6FABCODE : fabcode = DMOS6; break;
                  case MIHO6FABCODE : fabcode = MIHO6; break;
		} //end switch
	   }
          void AddChecksum (int32 chksum) { checksum = chksum; }
          int32 GetChecksum () { return checksum; }
};
	

union DieIDImage {

	//this union Allows access to our DieIDImage either by fields 
	//(TIDieIDfields),or bulk - by reading and writing whole 32 bit words.

	int32 Word[MAXWORDS];
	TIDieIDbyfield DieID;

        //Methods to get data into and out of a DieIDImage 
	//in Bulk (using complete words, not by fields)

        //Constructor  - clears itself
	DieIDImage () {
	  for (int ii=0;ii<MAXWORDS;ii++) Word[ii]=0;
	}

        int32 NumberOfFuse() {
           int32 NumberOfFusesProgramed =0;
           for (int ii=0;ii<MAXWORDS;ii++) {
             for (int jj= 0; jj < 32; jj++){
                 if(Word[ii] >> (31-jj) & 0x00000001 == 1){NumberOfFusesProgramed++;}
             }
           }
        return NumberOfFusesProgramed;
        }

	void Write(int32 *intarray, int32 numwords) {
	  if (numwords <= MAXWORDS)
	   for (int ii=0;ii<numwords;ii++)
	     Word[ii]=intarray[ii];
	}
	void Read(int32 *intarray, int32 numwords) {
	  if (numwords <= MAXWORDS)
	   for (int ii=0;ii<numwords;ii++)
	     intarray[ii]=Word[ii];
	}
        void Set(int32 intarray) {
           for (int ii=0;ii<MAXWORDS;ii++)
             Word[ii]=intarray;
        }
	void Print() {
	   for (int ii=0;ii<MAXWORDS;ii++) {
	     for (int jj=0;jj<32;jj++) 
		fprintf(stdout,"%1.1x", ((Word[ii] >> (31-jj)) & 0x0000000000000001));
	     fprintf(stdout,"|");
	   }
	   fprintf(stdout,"\n");
	}

        void PrintToHexStr(char * str) {
           char buff[4];
           sprintf(buff,"%x", Word[0]);
           strcpy(str, buff);
           strcat(str,"-");
           for (int ii=1;ii<MAXWORDS;ii++) {
                sprintf(buff,"%x", Word[ii]);
                strcat(str,buff);
                if(ii< MAXWORDS -1) {strcat(str,"-");}
             }
        }

	void PrintToStr(char * str) {
	   char buff[4];
	   sprintf(str,"\'");
	   for (int ii=0;ii<MAXWORDS;ii++) {
	     for (int jj=0;jj<32;jj++) {
		sprintf(buff,"%1.1x", ((Word[ii] >> (31-jj)) & 0x0000000000000001));
		strcat(str,buff);
	     }
	     strcat(str,"-");
	   }
	   strcat(str,"\'");
	}
        void Flip() {
           int32 other[MAXWORDS];
	   int ii=0;
           for (ii=0;ii<MAXWORDS;ii++) {
           other[MAXWORDS-ii-1]=0;
             for (int jj=0;jj<32;jj++)
                other[MAXWORDS-ii-1] |= ((Word[ii] & (0x80000000 >> jj)) << (31-jj));
           }
           for (ii=0;ii<MAXWORDS;ii++)
             Word[ii]=other[ii];
        }
        int32 CalcChecksum() {
           int32 d[MAXNUMBITS];
           int32 chkbits[MAXNUMBITS];
           int32 mask = 0x00000001;
           for (int jj=0;jj< MAXWORDS ;jj++) {
             for (int ii=0;ii< 32;ii++) {
                int32 tmp = (mask << (ii%32)) & Word[MAXWORDS-1-jj];
                if (tmp) d[(jj*32)+ii] = mask;
                else d[(jj*32)+ii] = 0;
             }
           }

	   chkbits[0] = 0^d[21]^d[22]^d[23]^d[24]^d[25]^d[26]^d[27]^d[28]^d[29]^d[30]^d[31]^d[32]^d[33]^d[34]^d[35]^d[36]^d[37]^d[38]^d[39]^d[40]^d[41]^d[42]^d[43]^d[44]^d[45]^d[46]^d[47]^d[48]^d[49]^d[50]^d[51]^d[52]^d[53]^d[54]^d[55];
  	  chkbits[1] = 0^d[ 6]^d[ 7]^d[ 8]^d[ 9]^d[10]^d[11]^d[12]^d[13]^d[14]^d[15]^d[16]^d[17]^d[18]^d[19]^d[20]^d[36]^d[37]^d[38]^d[39]^d[40]^d[41]^d[42]^d[43]^d[44]^d[45]^d[46]^d[47]^d[48]^d[49]^d[50]^d[51]^d[52]^d[53]^d[54]^d[55];
 	   chkbits[2] = 0^d[ 1]^d[ 2]^d[ 3]^d[ 4]^d[ 5]^d[11]^d[12]^d[13]^d[14]^d[15]^d[16]^d[17]^d[18]^d[19]^d[20]^d[26]^d[27]^d[28]^d[29]^d[30]^d[31]^d[32]^d[33]^d[34]^d[35]^d[46]^d[47]^d[48]^d[49]^d[50]^d[51]^d[52]^d[53]^d[54]^d[55];
  	   chkbits[3] = 0^d[ 0]^d[ 2]^d[ 3]^d[ 4]^d[ 5]^d[ 7]^d[ 8]^d[ 9]^d[10]^d[15]^d[16]^d[17]^d[18]^d[19]^d[20]^d[22]^d[23]^d[24]^d[25]^d[30]^d[31]^d[32]^d[33]^d[34]^d[35]^d[40]^d[41]^d[42]^d[43]^d[44]^d[45]^d[52]^d[53]^d[54]^d[55];
  	   chkbits[4] = 0^d[ 0]^d[ 1]^d[ 3]^d[ 4]^d[ 5]^d[ 6]^d[ 8]^d[ 9]^d[10]^d[12]^d[13]^d[14]^d[18]^d[19]^d[20]^d[21]^d[23]^d[24]^d[25]^d[27]^d[28]^d[29]^d[33]^d[34]^d[35]^d[37]^d[38]^d[39]^d[43]^d[44]^d[45]^d[49]^d[50]^d[51]^d[55];
  	   chkbits[5] = 1^d[ 0]^d[ 1]^d[ 2]^d[ 4]^d[ 5]^d[ 6]^d[ 7]^d[ 9]^d[10]^d[11]^d[13]^d[14]^d[16]^d[17]^d[20]^d[21]^d[22]^d[24]^d[25]^d[26]^d[28]^d[29]^d[31]^d[32]^d[35]^d[36]^d[38]^d[39]^d[41]^d[42]^d[45]^d[47]^d[48]^d[51]^d[54];
  	   chkbits[6] = 1^d[ 0]^d[ 1]^d[ 2]^d[ 3]^d[ 5]^d[ 6]^d[ 7]^d[ 8]^d[10]^d[11]^d[12]^d[14]^d[15]^d[17]^d[19]^d[21]^d[22]^d[23]^d[25]^d[26]^d[27]^d[29]^d[30]^d[32]^d[34]^d[36]^d[37]^d[39]^d[40]^d[42]^d[44]^d[46]^d[48]^d[50]^d[53];
  	   chkbits[7] = 1^d[ 0]^d[ 1]^d[ 2]^d[ 3]^d[ 4]^d[ 6]^d[ 7]^d[ 8]^d[ 9]^d[11]^d[12]^d[13]^d[15]^d[16]^d[18]^d[21]^d[22]^d[23]^d[24]^d[26]^d[27]^d[28]^d[30]^d[31]^d[33]^d[36]^d[37]^d[38]^d[40]^d[41]^d[43]^d[46]^d[47]^d[49]^d[52];

           int32 chksum = 0;
           for (int ii=0;ii< CHECKSUMWIDTH ;ii++) 
		chksum |= (chkbits[ii] & mask) << ii;

	   return (chksum);
	} //end calcshecksum

};
	

class TIEfuseDeviceID : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      tm_rslt                 Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIEfuseDeviceID( void );
      ~TIEfuseDeviceID( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );
      virtual boolean CadenceLoadFields( IPC_MSG& the_stack );
      virtual boolean CadenceUnLoadFields( IPC_MSG& the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the MicroFlow.  The MicroFlow
      // programmer should use these.
      char*                           WaferId;
      int                             Probe_X;
      int                             Probe_Y;
      evc_Pgid                        InPin;
      evc_Pgid                        OutPin;
      evc_Pgid                        VddPin;
      evc_Pgid                        VppPin;
      tr_float_t                      MReadV;
      tr_float_t                      NReadVHigh;
      tr_float_t                      NReadVLow;
      tr_float_t                      LoadVdd;
      tr_float_t                      LoadVpp;
      tr_float_t                      ProgVdd;
      tr_float_t                      ProgVpp;
      tr_float_t                      PS_delay;
      int                             READ_ST_VEC;
      int                             LOAD_ST_VEC;
      boolean                         Read_Only;
      boolean                         Data_Log;
      int                             NUM_ATTEMPTS;
}; // class TIEfuseDeviceID */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIEfuseDeviceID_ARGUMENT_ARRAYS \

#endif // _TIEFUSEDEVICEID_HXX_
