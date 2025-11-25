
/*************************************************************************

	Copyright:	(C) LTX 1989-1992. All rights Reserved

	Filename:	WSLevelsFileInterface.cxx

	Purpose:
		Classe used to Read and Write levels data from the Flex file 
	Debug Bits - 
		WSFileLevelsPinData 	-PATTERN_WS bit 11

		
        GLT - 6/10/97 - update to use new flex file interface which automatically
                        compresses the data. The pattern loader will use the flex
                        read method to decompress the data.
         
***************************************************************************/
#include <stdlib.h>
#include <string.h>
#include <memory.h>
#include <alloca.h>
#include <WSFileInterfaces.hxx>

#ifdef DO_SEMAPHORE_CHECKS
#define CHECK_SEM tr_check_shm_sem_c CheckSem (__FILE__, __LINE__)
#else
#define CHECK_SEM
#endif

  // ------------------------------------- WSFileNTLevelsPinBlockClass functions --------------------------------- 
  // 
  //  Writes vector data (cellids) for a pin to the flex file.
  //
  // -------------------------------------------------------------------------------------------------------------



//-------------------------------------------------------------------------------------------
// Constructor for writing the DNT (Vx250) levels data to the .flex file from envsion
// or to the .epf file from the StandAlone Pattern Compiler.
//-------------------------------------------------------------------------------------------
WSFileNTLevelsPinBlock::
WSFileNTLevelsPinBlock(EVf_Section_ID id, EVf_WriteMode wrmode, int number_vectors, WSLevelsPinContainer& vec_data,
		       const IntArray* lcelltocell):
  EVf_Section(id, wrmode), 
  num_vectors(number_vectors), 
  vector_data(vec_data),
  lcellid_to_cellid(lcelltocell)
{
}

//-------------------------------------------------------------------------------------------
// Constructor for reading the DNT (Vx250) levels data from the .flex file or .epf file
// If lcelltocell is NULL, the method will read from the .flex file (cellids in the workspace
// are pattern group cell ids). If the lcelltocell is not null, it will contain the lookup
// to convert between local cells (cellsid relative to the pattern) and pattern group cellids.
// The .epf files contain local cellids, the work space will contain pattern group cellids.
//-------------------------------------------------------------------------------------------
WSFileNTLevelsPinBlock::
WSFileNTLevelsPinBlock (EVf_Section_ID id, EVf_WriteMode wrmode, WSLevelsPinContainer& vec_data, const IntArray* lcelltocell):
  EVf_Section(id, wrmode), 
  vector_data(vec_data),
  lcellid_to_cellid(lcelltocell)


{
}

// ****************************************************************************
// *  WSFileNTLevelsPinBlock  :  Destructor 				      *
// ****************************************************************************

WSFileNTLevelsPinBlock::
~WSFileNTLevelsPinBlock()

{
}


// ****************************************************************************
// *   FlexRead : Read data from the file into the class members              *
// ****************************************************************************

int WSFileNTLevelsPinBlock::
FlexRead()
{
  int bytes_read = 0;

    //TR_DEBUG0(PATTERN_WS,BIT_11,0,"ENTER FlexRead()");

  EVf_Section::FlexRead();			// read flex file section header
  int section_size = EVf_Section::GetValue2();

#if !defined(STAND_ALONE)
  vector_data.Resize(section_size, section_size+2, BASE_SHMINFO);
#else
  vector_data.Resize(section_size, section_size+2, GetVectorBlockSize(), BASE_SHMINFO);
#endif // !defined(STAND_ALONE)
  int16* vdata = (int16*)vector_data.dref();
  bytes_read += FLreadInt16Array_Native(vdata, section_size); // read pin section data
  
  // if lookup is not NULL we are reading the .epf file and the workspace data
  // needs to be converted to pattern group cell ids.
  if (lcellid_to_cellid != NULL)
    { 
      
      int* lcell_to_cell = lcellid_to_cellid->GetArray();
      for (int vec = 0; vec < section_size; vec++)
	vdata[vec] = lcell_to_cell[vdata[vec]];
    }
  
  return bytes_read;
}

// ****************************************************************************
// *  FlexWrite   : Write Data from the class members into the file. The
// *                FlexSizeof method sets up all the static variables which
// *                contain the data to be written to the file.
// ****************************************************************************

int WSFileNTLevelsPinBlock::
FlexWrite ()
{


  int bytes_written = 0;
  EVf_Section::SetValue2 (num_vectors);
  EVf_Section::FlexWrite();  // write the section header

  int16* vdata = (int16*)vector_data.dref();

  // if lookup is not NULL we are writing to the .epf file and the workspace data
  // first needs to be converted to local cell ids.
  int16* lvdata = vdata;
  if (lcellid_to_cellid != NULL)
    {
      lvdata = new int16[num_vectors];
      for (int vec = 0; vec < num_vectors; vec++)
	  lvdata[vec] = lcellid_to_cellid->FindValue(vdata[vec]);
    }

  // write the vector data to the file.
  bytes_written = FLWriteInt16Array_Native(lvdata, num_vectors);  // write the data for this pin

  if (lcellid_to_cellid != NULL)
    delete[] lvdata;

  return bytes_written;
}


    
// ****************************************************************************
// *  DebugDump__vtl : Display pin data               			      *
// ****************************************************************************
void WSFileNTLevelsPinBlock::
DebugDump (FILE *file, int unsigned) const
	
{
    //TR_DEBUG0(PATTERN_WS,BIT_11,0,"ENTER DebugDump()");
    fprintf (file, "WSFileNTLevelsPinBlock debug dump, num_vectors = %d\n",num_vectors);
    fprintf (file, "Dump of pin vector data: \n");
    fprintf (file, "\n");
    //TR_DEBUG0(PATTERN_WS,BIT_11,0,"EXIT DebugDump()");
}

// ****************************************************************************
// *  Id : Returns Name of the object					      *
// ****************************************************************************
const char* WSFileNTLevelsPinBlock::
Id () const
	
{
    //TR_DEBUG0(PATTERN_WS,BIT_11,0,"EXIT Id()");
    return "WSFileNTLevelsBlock";
}






