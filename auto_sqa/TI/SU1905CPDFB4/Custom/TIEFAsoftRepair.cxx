//******************************************************************************
//
//  Module : TIEFAsoftRepair.cxx
//  Purpose: Source file for TIEFAsoftRepair
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIEFAsoftRepair.hxx"
#include "TIEFAsoftRepair.mid"
#include <etic/EVe_TestPatterns.hxx>
#include <etic/EVe_PinTypeMix.hxx>
#include <etic/EVe_VoltagePs.hxx>
#include <MFMid.hxx>

#include <etic/EVe_ExecutePatterns.hxx>
#include <evxa/ProgramControl.hxx>
#include <ev_datalog.hxx>
#include <MemoryBitMap.hxx>
#include <VirtArray.hxx>
#include <ev_ns.hxx>

#define BUFSIZE 256
#define LOAD_REF_VEC 0

int32 TIEFAsoftRepair::
Offsetvalue(int Instance, int ThreadToUpdate ){
         int32 *error_flag = NULL;
         boolean result = RunPat(ThreadToUpdate,TRUE,0);

        if (!result) {
        EVm_error("TIEfuseDeviceID::ERROR - Running the Efuse Pattern\n", __FILE__, __LINE__);
        return (tm_rslt)FAIL;
        }
       //Read the Pattern Offset to thread
        int32 MyPatternOffset = tr_read_int(TPA_0, IGSTART, ~Instance, error_flag);

        if (error_flag != NULL) {
        EVm_error("TIEfuseDeviceID::ERROR - Reading Pattern Offset", __FILE__, __LINE__);
        return (tm_rslt)FAIL;
        }
        return(MyPatternOffset);
}

boolean TIEFAsoftRepair::
RunPat( int Pattern_index, boolean Override_fails, int32 Ignore_fail_count) {
//----- Check that A pattern sequence is specified
        if (EVt_NUMBER_OF_PATTERN_STOPS == 0) {
            EVm_error("PatternSeq entry object is not specified.\n\tYou need to put the TIDieIDPAtternSeq Pattern Sequence in the entry object", __FILE__, __LINE__);
            return(FALSE);
        }
//----- Check pattern indexes:
        if (EVm_invalid_pattern_index((int32) Pattern_index, TRUE, __FILE__, __LINE__)) {
            EVm_error("This pattern index is not specified.\n", __FILE__, __LINE__);
            return(FALSE);
        }
       if(!Override_fails){
            ev_multi_boolean  EVt_test_result = test_patterns((int32) Pattern_index, EV_PATT_NORM, EV_EX_PASS,
 Ignore_fail_count, TR_NO_FLOAT, evc_RunTime::GetActiveMicroFlowRow(), __FILE__, __LINE__);
             return(EVt_test_result);

       } else {
            execute_patterns((int32)Pattern_index, TRUE, "Execute", __FILE__, __LINE__);
       }

       return(TRUE);
}


void TIEFAsoftRepair::
split4vecs(int32 *vec, int32 &tmpint) {
        for (int ii = 0; ii < 4; ii++){
                vec[ii] = (tmpint >> ((3-ii)*8)) & 0x000000ff;
                }
}

void TIEFAsoftRepair::
join4vecs(int32 *vec, int32 &tmpint) {
        tmpint = 0;
        for (int ii = 0; ii < 4; ii++) tmpint |= (vec[ii] &0x000000ff) << ((3-ii)*8);
}
void TIEFAsoftRepair::
split8vecs(int32 *vec, int32 &tmpint) {
        for (int ii = 0; ii < 8; ii++) vec[ii] = (tmpint >> (ii*4)) & 0x0000000f;
}
int32 TIEFAsoftRepair::
ReadGlobSpec(char * Flag, int value) {
   char ExprToRecieve[BUFSIZE];
   char tempstorage[BUFSIZE];
   double result;

   if (InstantExpr((const char *)Flag, EXPR_INTEGER, result,  ExprToRecieve, BUFSIZE)) {
       //  strcpy (value, ExprToRecieve);
        return result;
   }
   else return -1.0;
}

boolean  TIEFAsoftRepair::
UpdateVectors(FuseImage &Image, int numpins, int32 Instance, int ThreadToUpdate, int ReferenceVector, int FirstLabel, int32 PatternOffset, EV_Pgid row_pins, int32 selected_vec, int32 Wordcnt ) {

   int32 *error_flag = NULL;
   int32 PatternPointer;
   int32 tmpint1, tmpint2;
   int32 vec[4];

// printf("First Variable dump ReferenceVector = %d Instance = %d FirstLabel =%d PatternOffset =%d \n",  ReferenceVector, Instance, FirstLabel, PatternOffset);
	if ((FirstLabel%4) || (ReferenceVector%4)) {
	  EVm_error("TIEfuseDeviceID::ERROR - FirstLabel and ReferenceVector need to be evenly divisible by four!\n", __FILE__, __LINE__);
	  return FALSE;
	}
		
	//Calculate and write the CPM Pointer to point to Reference vectors 
	tmpint1 = PatternOffset + ((ReferenceVector  / 4) * 4);
	write_int(FACPMA, row_pins, tmpint1);
	//Read it back and make sure we set it properly
        tmpint2 = tr_read_int(TPA_0, FACPMA, ~Instance, error_flag);
        if (error_flag != NULL || tmpint2 != tmpint1) {
// printf("Variable dump ReferenceVector = %d tmpint1= %d tmpint2 = %d Instance = %d FirstLabel =%d PatternOffset =%d \n",  ReferenceVector, tmpint1, tmpint2, Instance, FirstLabel, PatternOffset);
	   EVm_error("TIEFAsoftRepair::ERROR - Writing Address for Reference Vector", __FILE__, __LINE__);
	  return FALSE;
	}

	//Now read the four reference vectors and save LTSA for later
        tmpint1 = tr_read_int(TPA_0, FACPM, ~Instance, error_flag);
        if ((error_flag != NULL || tmpint1 < 0 ) ) {
	   EVm_error("TIEFAsoftRepair::ERROR - Reading reference Vector", __FILE__, __LINE__);
          return FALSE;
        }
	split4vecs(vec,tmpint1);
	int32 zeros_vec = vec[0]; int32 ones_vec = vec[2];

	//Calculate and write the CPM Pointer to point to First Input vectors 
	tmpint1 = PatternOffset + ((FirstLabel /4)*4);
	write_int(FACPMA, row_pins, tmpint1);

	//Read it back and make sure we set it properly.  If it's good, save it.
        PatternPointer = tr_read_int(TPA_0, FACPMA, ~Instance, error_flag);
         if (error_flag != NULL || PatternPointer != tmpint1) {
	   EVm_error("TIEFAsoftRepair::ERROR - Writing Address for First Four Input Vector", __FILE__, __LINE__);          return FALSE;
         }

        int32 ImageToWritePtr =numpins;
	for (int32 imgword = 0  ; imgword < Wordcnt  ; imgword++) { 
	   int32 ImageToWrite = zeros_vec;
//  printf("At this time Image is as follows: %d \n", Image.Word[0]);
	   if (Image.Word[0] & (0x1 << ImageToWritePtr++ )) ImageToWrite = ones_vec;
              if(selected_vec < 4) {
	          for (int ii = 0 ; ii< 4  ; ii++) { 
	            vec[ii] = zeros_vec;
                  }
	         vec[selected_vec] = ImageToWrite;
              }
              else
              {
	          for (int ij = 0 ; ij< 4  ; ij++) { 
	            vec[ij] = ImageToWrite;
                  }
	      }
     	      join4vecs(vec,tmpint1);
              //set the current CPM pointer write the data, and Increment the CPM Pointer
	      write_int(FACPMA, row_pins, PatternPointer);
	      write_int(FACPM, row_pins, tmpint1);
	      PatternPointer += 4;
	   }
}

void TIEFAsoftRepair::
Clear_Cpm(evc_Pgid RowAddressPins, EV_Pgid DataIn, int32 patthrd, int32 offset, int32 start_vec)  {

      FuseImage ZeroImage ;
      int32 Wordcount=32;
      ZeroImage.Word[0]=0;
      int numpins = RowAddressPins.NumPins();
      for (int clearcpm=0; clearcpm < numpins; clearcpm++ ){
            EV_Pgid Pin = RowAddressPins.GetPin(clearcpm);
            int32 Instance = Pin.GetTCNum(1);
            UpdateVectors( ZeroImage, numpins, Instance, patthrd , LOAD_REF_VEC, start_vec, offset, Pin,5,Wordcount);
      } 
      int32 Instance_DataIn = DataIn.GetTCNum(1);
      UpdateVectors( ZeroImage, numpins, Instance_DataIn, patthrd ,LOAD_REF_VEC,
                     start_vec, offset, DataIn, 2, Wordcount);
}


//------------------------------------------------------------------------------
int TIEFAsoftRepair::Execute( void )
{
int32 LOAD_ST_VEC =0;
EV_Pgid Data = DataPins.GetPin(0);
EV_Pgid Pins = AddrPins.GetPin(0);
int32 Instance = Data.GetTCNum(1);
int patoffvalue  = Offsetvalue(Instance,Pattern_Entry);      
FuseImage ImageToWrite[2];
int32 numdatapins = DataPins.NumPins();
int32 Addrspincount = AddrPins.NumPins();
int32 Selected_vec = 5;
int32 WordCount =1;
int32 specvalue=0;
char specdata[BUFSIZE];

Clear_Cpm(AddrPins, Pins, Pattern_Entry, patoffvalue, Prog_Label );
Clear_Cpm(DataPins, Data, Pattern_Entry, patoffvalue, Prog_Label );
printf("\n RUNNING PAT FOR CLEAR CPM FROM TIEFASoftRepair the value for Clear_Cpm Pattern_Enry = %d patoffsetvalue = %d \n \n ", Pattern_Entry, patoffvalue); 
// RunPat(Pattern_Entry,TRUE,0);

          int32 Loopcount = ReadGlobSpec("SolnPerArray", specvalue);
          if (Loopcount > 63) Loopcount=64; 
          for (int jj=0; jj< Loopcount; jj++){
   
                sprintf(specdata,"RRdata%d",jj);
            	ImageToWrite[0].Word[0] = ReadGlobSpec(specdata,specvalue);
          	ImageToWrite[1].Word[0] = 1;
           		// printf("\n FROM TIEFASoftRepair the value for IMageToWrite = "); ImageToWrite[0].Print();
           		// printf("\n FROM TIEFASoftRepair the value for LoopCount =  %d", jj); 
           	for ( int i=0; i < numdatapins; i++){
               		EV_Pgid Pin = DataPins.GetPin(i);
               		Instance = Pin.GetTCNum(1);
               		UpdateVectors(ImageToWrite[0], i, Instance, Pattern_Entry, LOAD_ST_VEC, Prog_Label + jj*4, patoffvalue, 
                             Pin, Selected_vec, WordCount);
           	} 
           	for ( int j=0; j < Addrspincount; j++){
               		EV_Pgid Pin = AddrPins.GetPin(j);
               		Instance = Pin.GetTCNum(1);
               		UpdateVectors(ImageToWrite[1],j, Instance, Pattern_Entry, LOAD_ST_VEC,
			       Prog_Label+jj*4, patoffvalue, Pin, 2, WordCount);
	   	}
         // for debug boolean result = RunPat(Pattern_Entry,TRUE,0);
	}  // for LoopCount

         boolean result = RunPat(Pattern_Entry,FALSE,0);
       if (result) return((int32) 0);
       else  return((int32) 1);
} // TIEFAsoftRepair::Execute */

//------------------------------------------------------------------------------
void TIEFAsoftRepair::StartUp( void )
{
} // TIEFAsoftRepair::StartUp */

//------------------------------------------------------------------------------
boolean TIEFAsoftRepair::ParamCheck( void )
{
   return(( boolean )TRUE );  
} // TIEFAsoftRepair::ParamCheck */

//------------------------------------------------------------------------------
void TIEFAsoftRepair::Reset( void )
{
} // TIEFAsoftRepair::Reset */

//------------------------------------------------------------------------------
const char* TIEFAsoftRepair::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIEFAsoftRepair::CompileDate */

