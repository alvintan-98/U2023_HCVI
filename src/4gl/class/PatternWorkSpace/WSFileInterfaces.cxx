
/*************************************************************************

	Copyright:	(C) LTX 1989-1992. All rights Reserved

	Filename:	WSFileInterfaces.cxx

	Purpose:
		Classes that are used to Read and Write data from the Flex file

	Debug Bits -
                WSFileGlobalInstumentData       using environment variable
                WSFileGlobalInstumentDataBlob   using environment variable
                WSFileBlockInstrumentData       using environment variable
                WSFileBlockInstrumentDataBlob   using environment variable
                WSFileGwidBlock                 using environment variable
                WSFilePSelBlock                 using environment variable
                WSFileDirBlock                  using environment variable
                WSFileDomainGwidBlock           using environment variable
                WSFileDomainPSelIdBlock         using environment variable
                WSFileDomainDirIdBlock          using environment variable

***************************************************************************/
#include <stdlib.h>
#include <string.h>
#include <memory.h>
#include <alloca.h>
#include <WSVectorDataStorage.hxx>
#include <WSVectorDataContainers.hxx>
#include <EV_Buf.hxx>
#include <EVP_IdLookup.hxx>
#include <PatternGroup.hxx>
#include <PatternLV.hxx>
#include <WSFileInterfaces.hxx>
#include <PatternFileInterfaces.hxx>

#ifdef DO_SEMAPHORE_CHECKS
#define CHECK_SEM tr_check_shm_sem_c CheckSem (__FILE__, __LINE__)
#else
#define CHECK_SEM
#endif

// uncomment line to include debug dumps in build code, not needed for release builds.
// #define BuildDebugDump

#if !defined(PATTERN_READER)
// ---------------------------------------------------------------------------

#if defined(BuildDebugDump)
static const char *Indent(int indent)
{
    switch(indent) {
        case 1: return "    ";
        case 2: return "        ";
        case 3: return "            ";
        case 4: return "                ";
        case 5: return "                    ";
    }
    return "";
}
#endif // defined(BuildDebugDump)

#endif


#if !defined(PATTERN_READER)

/* ------------------------------------- WSFileVdsSetupData Class functions --------------------------------- */

    /****************************************************************************/
    /*  WSFileVdsSetupData   : constructor for write                             */
    /****************************************************************************/

WSFileVdsSetupData::
WSFileVdsSetupData(int number_blocks, VectorOffsetArray *sizes, const char *ver): 
  EVf_Section(EVf_WSSetup_ID), num_blocks(number_blocks), 
  vector_offsets(sizes)

{

  tr_assert(strlen(ver) < VERSION_LEN);
  (void)strcpy(version, ver);
}

/****************************************************************************/
/*  WSFileVdsSetupData   : constructor for read                             */
/****************************************************************************/

WSFileVdsSetupData::
WSFileVdsSetupData(VectorOffsetArray *sizes, int vectors_per_block): 
  EVf_Section(EVf_WSSetup_ID), vector_offsets(sizes), VectorsPerBlock(vectors_per_block)

{
}

/****************************************************************************/
/*  WSFileVdsSetupData   :  Destructor                                             */
/****************************************************************************/

WSFileVdsSetupData::
~WSFileVdsSetupData()

{
}


/****************************************************************************/
/*  FlexRead: Read data from the file into the class members                    */
/****************************************************************************/

int WSFileVdsSetupData::
FlexRead()

{
  int bytes_read =0;
  
  EVf_Section::FlexRead();                                    // read flex file section header
  
  char* version_str = version;
  bytes_read += FLReadString(version_str, VERSION_LEN);      // read the version string for the VDS data
  bytes_read += FLReadInt32(num_blocks);                     // read num blocks from the file

  int *sizes = new int[num_blocks];
  bytes_read += FLReadInt32Array(sizes, num_blocks);    // read block sizes from the file
  vector_offsets->PreSize(num_blocks-1);                // presize the vector offset array 

  int l_offset = 0;
  for (int index = 0; index < num_blocks; index++)
    {
#if !defined(STAND_ALONE)
      (*vector_offsets)[index] = new(BASE_SHMINFO) VectorOffsetData(VectorsPerBlock, l_offset, sizes[index]);
#else
      (*vector_offsets)[index] = new VectorOffsetData(VectorsPerBlock, l_offset, sizes[index]);
#endif // !defined(STAND_ALONE)
      l_offset += sizes[index];
    }

  delete[] sizes;
  return TRUE;
}

/****************************************************************************/
/*  FlexWrite: Write Data from the class members into the file                */
/****************************************************************************/

int WSFileVdsSetupData::
FlexWrite() 

{

  int bytes_written = 0;
  EVf_Section::FlexWrite();                                // write the section header
  
  char *local_version = version;
  int len = strlen(version);
  bytes_written += FLWriteInt32(len);      // write the size of the string
  bytes_written += FLWriteInt8Array((int8*)local_version, len);     // write version information

  bytes_written += FLWriteInt32(num_blocks);                 // write the number of blocks

  int *sizes = new int[num_blocks];
  for (int index = 0; index < num_blocks; index++) {
    sizes[index] = (*vector_offsets)[index]->get_vo_size();
  }
  
  bytes_written += FLWriteInt32Array(sizes, num_blocks);
  
  delete[] sizes;
  return bytes_written;
}


/****************************************************************************/
/*  DebugDump : Display pin data                                       */ 
/****************************************************************************/
void WSFileVdsSetupData::
#if !defined(STAND_ALONE)
DebugDump (FILE *file, unsigned int indent) const
#else
DebugDump (FILE *, unsigned int) const
#endif // !defined(STAND_ALONE)
    
{
#if defined(BuildDebugDump)
    indent = indent;
#if !defined(STAND_ALONE)
  fprintf (file, "WSFileVdsSetupData debug dump, num_blocks = %d\n", num_blocks);
  fprintf (file, "Dump of vector_offset_data: \n");
  int size = vector_offsets->GetSize();
  for (int ii = 0; ii < size; ii++) 
    {
      (*vector_offsets)[ii]->DebugDump(file, indent);
      fprintf (file, "\n");
    }
#endif // !defined(STAND_ALONE)
#endif
}

/****************************************************************************/
/*  Id : Returns Name of the object                                            */
/****************************************************************************/
const char* WSFileVdsSetupData::
Id () const
    
{
  return "WSFileVdsSetupData";
}


/* ------------------------------------- WSFileScanBlockData Class functions --------------------------------- */

    /****************************************************************************/
    /*  WSFileScanBlockData   : constructor for write                             */
    /****************************************************************************/

WSFileScanBlockData::
WSFileScanBlockData(int number_blocks, VectorOffsetArray *sizes, bool containsScanOffsets): 
  EVf_Section(EVf_WSScanBlockData_ID), 
  num_blocks(number_blocks), 
  vector_offsets(sizes),
  ContainsScanOffsets(containsScanOffsets)

{
}

/****************************************************************************/
/*  WSFileScanBlockData   : constructor for read                             */
/****************************************************************************/

WSFileScanBlockData::
WSFileScanBlockData(VectorOffsetArray *sizes, bool containsScanOffsets): 
  EVf_Section(EVf_WSScanBlockData_ID), 
  num_blocks(0),
  vector_offsets(sizes),
  ContainsScanOffsets(containsScanOffsets)

{
}

/****************************************************************************/
/*  WSFileScanBlockData   :  Destructor                                             */
/****************************************************************************/

WSFileScanBlockData::
~WSFileScanBlockData()

{
}


/****************************************************************************/
/*  FlexRead: Read data from the file into the class members                    */
/****************************************************************************/

int WSFileScanBlockData::
FlexRead()

{
  int bytes_read =0;
  
  EVf_Section::FlexRead();                                // read flex file section header
  int version = EVf_Section::GetValue1();
  bytes_read += FLReadInt32(num_blocks);                  // read num blocks from the file


  // update the scan block offsets and sizes in the VectorBlockData object
  // for each block. NOTE: this method depends of the execution of the 
  //  WSFileVdsSetupData::FlexRead() to pre size the scan offsets.

  for (int index = 0; index < num_blocks; index++)
    {

        if (ContainsScanOffsets) {
	    VectorOffsetData* block_offsets = (*vector_offsets)[index].dref();
	    int bsize =  block_offsets->get_vo_size();

	    // scan offsets array has not be allocated yet, allocated it
	    // then initialize it to a one to one mapping (no scan vectors 
	    // in this block).
	    (*vector_offsets)[index]->AllocateScanOffsets();
	    int64* scan_offsets = block_offsets->GetScanOffsets();
	    bytes_read += FLReadInt64Array (scan_offsets, bsize);
	}

      // Read the ScanSupport data
      int word_size = 0;
      int num_elements = 0;
      bytes_read += FLReadInt32(num_elements);
      if (num_elements > 0) {
	  bytes_read += FLReadInt32(word_size);
	  FlatArray& ScanBlockData = (*vector_offsets)[index]->GetScanBlockData();
	  ScanBlockData.PreSize(num_elements);
	  int* scan_support_data  = (int*)ScanBlockData.GetArray();
	  bytes_read += FLReadInt32Array (scan_support_data, num_elements*word_size);
      }
    }

  return TRUE;
}

/****************************************************************************/
/*  FlexWrite: Write Data from the class members into the file                */
/****************************************************************************/

int WSFileScanBlockData::
FlexWrite() 

{

  int bytes_written = 0;
  EVf_Section::SetValue1 (1);
  EVf_Section::FlexWrite();                                // write the section header
  
  bytes_written += FLWriteInt32(num_blocks);               // write the number of blocks

  for (int index = 0; index < num_blocks; index++)
    {

	if (ContainsScanOffsets) {
	    VectorOffsetData* block_offsets = (*vector_offsets)[index].dref();
	    int64* scan_offsets = (*vector_offsets)[index]->GetScanOffsets();
	    int bsize =  block_offsets->get_vo_size();

	    // write the scan offsets for this block
	    bytes_written += FLWriteInt64Array(scan_offsets, bsize);
	}

      // write out the ScanSupport data
      FlatArray& ScanBlockData = (*vector_offsets)[index]->GetScanBlockData();
      int num_elements =  ScanBlockData.LargestDefined() +1;
      int word_size = ScanBlockData.GetDataWordSize();
      int* scan_support_data  = (int*)ScanBlockData.GetArray();
      bytes_written += FLWriteInt32(num_elements);
      if (num_elements > 0) {
	  bytes_written += FLWriteInt32(word_size);
	  bytes_written += FLWriteInt32Array(scan_support_data, num_elements*word_size);
      }
      

    }

  return bytes_written;
}


/****************************************************************************/
/*  DebugDump : Display pin data                                       */ 
/****************************************************************************/
void WSFileScanBlockData::
#if !defined(STAND_ALONE)
DebugDump (FILE *file, unsigned int indent) const
#else
DebugDump (FILE *, unsigned int) const
#endif // !defined(STAND_ALONE)
    
{
#if defined(BuildDebugDump)
    indent = indent;
#if !defined(STAND_ALONE)
  fprintf (file, "WSFileScanBlockData debug dump, num_blocks = %d\n", num_blocks);
  fprintf (file, "Dump of vector_offset_data: \n");
  int size = vector_offsets->GetSize();
  for (int ii = 0; ii < size; ii++) 
    {
      (*vector_offsets)[ii]->DebugDump(file, indent);
      fprintf (file, "\n");
    }
#endif // !defined(STAND_ALONE)
#endif // defined(BuildDebugDump)
}

/****************************************************************************/
/*  Id : Returns Name of the object                                            */
/****************************************************************************/
const char* WSFileScanBlockData::
Id () const
    
{
  return "WSFileScanBlockData";
}


/* -------------- WSFileLevelsBlock Class functions are in WSLevelsFileInterface.cxx------------------------ */

/* ------------------------------------- WSFileLabelsBlock Class functions --------------------------------- */


    /****************************************************************************/
    /*  WSFileLabelsBlock   : constructor for write                             */
    /****************************************************************************/

WSFileLabelsBlock::
WSFileLabelsBlock(int number_vectors, WSLabelsDataArray* array_data, const TSLabelData* labels): 
  EVf_Section(EVf_Label_ID), num_vectors(number_vectors), vda(array_data), 
  label_table((TSLabelData*)labels), num_labels_in_block(0)

{

}

/****************************************************************************/
/*  WSFileLabelsBlock   : constructor for read                             */
/****************************************************************************/

WSFileLabelsBlock::
WSFileLabelsBlock(WSLabelsDataArray* array_data): EVf_Section(EVf_Label_ID), vda(array_data), num_labels_in_block(0)

{
}


/****************************************************************************/
/*  FlexRead: Read data from the file into the class members                    */
/****************************************************************************/

int WSFileLabelsBlock::
FlexRead()

{
  int l_num_labels_in_block = 0; 
  int bytes_read =0;
  EVf_Section::FlexRead();                      // read flex file section header
  bytes_read += FLReadInt32(num_vectors);    	// read num vectors from the file

  for (int index = 0; index < num_vectors; index++)
    {
#if !defined(STAND_ALONE)
      WSLabelsContainer *label_ids = new(BASE_SHMINFO) WSLabelsContainer(BASE_SHMINFO); // get a pointer to the label array object
#else
      WSLabelsContainer *label_ids = new WSLabelsContainer(BASE_SHMINFO); // get a pointer to the label array object
#endif // !defined(STAND_ALONE)

      int vector_index = 0, num_labels = 0;
      bytes_read += FLReadInt32(vector_index); // read vector index
      bytes_read += FLReadInt32(num_labels);    // read number labels
      l_num_labels_in_block += num_labels;
      label_ids->PreSize(num_labels -1);    // pre size the label array;

      int *label_data = label_ids->GetArray();
      bytes_read += FLReadInt32Array(label_data, num_labels);    // read label data

      WSLabelsContainer *lc = 0;
      if ((lc = (WSLabelsContainer*)(*vda)[vector_index].dref()) != NULL)
	delete(lc);                    // destruct the old labels for this vector

      (*vda)[vector_index] = *label_ids;                            // set the pointer in the workspace for this vector
    }
  return TRUE;
}

/****************************************************************************/
/*  FlexWrite: Write Data from the class members into the file                */
/****************************************************************************/

int WSFileLabelsBlock::
FlexWrite()

{
  int bytes_written = 0;

  EVf_Section::FlexWrite();                                    // write the section header
  int label_vectors =0;
  int vda_size = vda->LargestDefined();

  shmptr* local_vda =  vda->GetArray();
  for (int count = 0; count < vda_size +1; count++)
    {
       WSLabelsContainerPtr* container =  (WSLabelsContainerPtr*)&local_vda[count];
       if( !container->IsNull() )
	   label_vectors++;
    }

  bytes_written += FLWriteInt32(label_vectors);                    // write the number of vectors

  int num_labels = 0;
  WSLabelsContainer *label_ids = NULL;
  for (int index = 0; num_labels < label_vectors; index++)
    {
      if ((label_ids = (WSLabelsContainer*)(*vda)[index].dref()) != NULL)
	{
	  num_labels++;
	  bytes_written += FLWriteInt32(index);                    // write the vector index

	  int label_cnt = label_ids->LargestDefined() +1;                
	  bytes_written += FLWriteInt32(label_cnt);                // write the number of labels
            
	  for (int label_number = 0; label_number < label_cnt; label_number++)
	    {
	      EVP_StringId label_id((*label_ids)[label_number]);
	      int label_num = (int)label_id;
	      bytes_written += FLWriteInt32(label_num);           // write the label data
	    }
	}
    }
  return bytes_written;
}


/****************************************************************************/
/*  DebugDump : Display pin data                                       */ 
/****************************************************************************/
void WSFileLabelsBlock::
#if !defined(STAND_ALONE)
DebugDump (FILE *file, unsigned int indent) const
#else
DebugDump (FILE *, unsigned int) const
#endif // !defined(STAND_ALONE)
    
{
#if defined(BuildDebugDump)
    indent = indent;
#if !defined(STAND_ALONE)
  fprintf (file, "WSFileLabelsBlock debug dump, num_vectors = %d\n",num_vectors);
  fprintf (file, "Dump of pin vector data: \n");
  vda->DebugDump(file, indent);
  fprintf (file, "\n");
#endif // !defined(STAND_ALONE)
#endif // defined(BuildDebugDump)
}

/****************************************************************************/
/*  Id : Returns Name of the object                                            */
/****************************************************************************/
const char* WSFileLabelsBlock::
Id () const
    
{
  return "WSFileLabelsBlock";
}



#else

// --------------------------------------------------------------------------------------------------
// The following APIs are used only for the pattern_reader, they are the equivalent
// of the APIs the are above the #else statement but only read a subset of the data.
// --------------------------------------------------------------------------------------------------


/* ------------------------------------- WSFileVdsSetupData Class functions --------------------------------- */
/****************************************************************************/
/*  WSFileVdsSetupData   : constructor for read                             */
/****************************************************************************/

WSFileVdsSetupData::
WSFileVdsSetupData(std::vector<int>* block_sizes):
  EVf_Section(EVf_WSSetup_ID),
  blockSizes(block_sizes)

{
}


/****************************************************************************/
/*  FlexRead: Read data from the file into the class members                    */
/****************************************************************************/

int WSFileVdsSetupData::
FlexRead()

{
  int bytes_read =0;
  
  EVf_Section::FlexRead();                                    // read flex file section header
  
  char* version_str = NULL;
  int num_blocks;
  bytes_read += FLReadStringCB(version_str, 0);      // read the version string for the VDS data
  bytes_read += FLReadInt32(num_blocks);                     // read num blocks from the file

  blockSizes->resize(num_blocks);
  int *sizes = blockSizes->data();
  bytes_read += FLReadInt32Array(sizes, num_blocks);    // read block sizes from the file

  delete[] version_str;
  return TRUE;
}


/* -------------- WSFileLevelsBlock Class functions are in WSLevelsFileInterface.cxx------------------------ */

/* ------------------------------------- WSFileLabelsBlock Class functions --------------------------------- */


/****************************************************************************/
/*  WSFileLabelsBlock   : constructor for read                             */
/****************************************************************************/

WSFileLabelsBlock::
WSFileLabelsBlock(int* obj_cksum): EVf_Section(EVf_Label_ID), objCksum(obj_cksum)

{
}


/****************************************************************************/
/*  FlexRead: Read data from the file into the class members                    */
/****************************************************************************/

int WSFileLabelsBlock::
FlexRead()

{
  int l_num_labels_in_block = 0; 
  int bytes_read =0;
  EVf_Section::FlexRead();                      // read flex file section header
  int num_vectors;
  bytes_read += FLReadInt32(num_vectors);    	// read num vectors from the file
  std::vector<ltx_byte> objData;
  serializeInt(objData, num_vectors);

  for (int index = 0; index < num_vectors; index++)
    {

      int vector_index = 0, num_labels = 0;
      bytes_read += FLReadInt32(vector_index); // read vector index
      serializeInt(objData, vector_index);

      bytes_read += FLReadInt32(num_labels);    // read number labels

      std::vector<int> label_ids;
      label_ids.resize(num_labels);
      int *label_data = label_ids.data();
      bytes_read += FLReadInt32Array(label_data, num_labels);    // read label data
      for (int index = 0; index <num_labels; index++)
	  serializeInt(objData, label_data[index]);

    }

  *objCksum = crc32_calc(objData.data(), 0, objData.size());


  return TRUE;
}


#endif


#if !defined(PATTERN_READER)

#if defined(BuildDebugDump)

static void DumpVectorDataArray(FILE *file, unsigned int indent, int num_vecs, const VectorDataArray *vda, bool hex = false)
{
    if ((vda == NULL) || (file == NULL)) return;
    int* vda_data = vda->GetArray();
    for (int ii = 0; ii < num_vecs; ++ii) {
        if ((ii % 32) == 0)
            fprintf(file, "\n%s[%4d]: ", Indent(indent+1), ii);
        if (hex) {
            fprintf(file, "%08x ", vda_data[ii]);
        }
        else {
            fprintf(file, "%4d ", vda_data[ii]);
        }
    }
    fprintf(file, "\n");
}

static void DumpIntDataArray(FILE *file, unsigned int indent, int data_size, const int *data, bool hex = false)
{
    if ((data == NULL) || (file == NULL)) return;
    for (int ii = 0; ii < data_size; ++ii) {
        if ((ii % 32) == 0)
            fprintf(file, "\n%s[%4d]: ", Indent(indent+1), ii);
        if (hex) {
            fprintf(file, "%08x ", data[ii]);
        }
        else {
            fprintf(file, "%8d ", data[ii]);
        }
    }
    fprintf(file, "\n");
}

static void DumpByteDataArray(FILE *file, unsigned int indent, int data_size, const int8* data, bool hex = false)
{
    if ((data == NULL) || (file == NULL)) return;
    for (int ii = 0; ii < data_size; ++ii) {
        if ((ii % 32) == 0)
            fprintf(file, "\n%s[%4d]: ", Indent(indent+1), ii);
        if (hex) {
            fprintf(file, "%02x ", data[ii]);
        }
        else {
            fprintf(file, "%3d ", data[ii]);
        }
    }
    fprintf(file, "\n");
}

#endif // defined(BuildDebugDump)

/* ------------------------------------- WSFileCommentBlock Class functions --------------------------------- */

    /****************************************************************************/
    /*  WSFileCommentBlock   : constructor for write                             */
    /****************************************************************************/

WSFileCommentBlock::
WSFileCommentBlock(int number_vectors, WSCommentDataArray* array_data)
   : EVf_Section(EVf_VecComment_ID),
     num_vectors(number_vectors),
     vda(array_data),
     total_comment_size( 0 )
{}

/****************************************************************************/
/*  WSFileCommentBlock   : constructor for read                             */
/****************************************************************************/

WSFileCommentBlock::
WSFileCommentBlock(WSCommentDataArray* array_data)
   : EVf_Section(EVf_VecComment_ID),
     num_vectors( 0 ),
     vda(array_data),
     total_comment_size( 0 )
{}

/****************************************************************************/
/*  WSFileCommentBlock   :  Destructor                                             */
/****************************************************************************/

WSFileCommentBlock::
~WSFileCommentBlock()

{
}


/****************************************************************************/
/*  FlexRead : Read data from the file into the class members                    */
/****************************************************************************/

int WSFileCommentBlock::
FlexRead()

{
  int bytes_read = 0;
  total_comment_size = 0;
  EVf_Section::FlexRead();                   // read flex file section header
  bytes_read += FLReadInt32(num_vectors);    // read number of comment vectors

  char     *content = NULL;
  int     vector_index = 0;

  shmptr *local_vda = vda->GetArray();
  for (int index = 0; index < num_vectors; index++)
    {
      bytes_read += FLReadInt32(vector_index);    // read vector index
      int comment_size = FLReadStringCB(content, 0);            // read comment text
      bytes_read += comment_size;
      total_comment_size += comment_size;

      WSCommentContainerPtr* container = (WSCommentContainerPtr*)&(local_vda[vector_index]);
      if( !container->IsNull() )
	  container->free();   // destruct the old comment for this vector
 
      *container = WSCommentContainer(&content[1], (EV_VectorCommentType)content[0],BASE_SHMINFO);
      // set the pointer in the workspace for this vector
      delete[] content;
    }
  return TRUE;
}

/****************************************************************************/
/*  FlexWrite: Write Data from the class members into the file                */
/****************************************************************************/

int WSFileCommentBlock::
FlexWrite()

{
  int bytes_written = 0;
  EVf_Section::FlexWrite();                                    // write the section header

  int comment_vectors =0;
  int vda_size = vda->LargestDefined();
  shmptr *local_vda = vda->GetArray();
  WSCommentContainer *comment = NULL;
  for (int count = 0; count < vda_size +1; count++)
    {
      comment = (WSCommentContainer*)&local_vda[count];
      if (!(*comment).IsNull())
	comment_vectors++;
    }
  
  bytes_written += FLWriteInt32 (comment_vectors);    // write number of comment vectors
  
  int l_num_vectors = 0;
  for (int index = 0; l_num_vectors < comment_vectors; index++)
    {
      comment = (WSCommentContainer*)&local_vda[index];
      if (!(*comment).IsNull())
	{
	  l_num_vectors++;
	  bytes_written += FLWriteInt32 (index);      // write the vector index to the file
	  char *content = (char*)comment->GetContent();
	  int content_size = strlen(content);
	  bytes_written += FLWriteInt32(content_size); // write the size of the string
	  bytes_written += FLWriteInt8Array((int8*)content, content_size);    // write the comment type and comments out to file, comment type is  encoded as the first character
	}
    }
  
  return bytes_written;
}


/****************************************************************************/
/*  DebugDump : Display comment data                                      */ 
/****************************************************************************/
void WSFileCommentBlock::
#if !defined(STAND_ALONE)
DebugDump (FILE *file, unsigned int indent) const
#else
DebugDump (FILE *, unsigned int) const
#endif // !defined(STAND_ALONE)
    
{
#if defined(BuildDebugDump)
    indent = indent;
#if !defined(STAND_ALONE)
  fprintf (file, "WSFileCommentBlock debug dump, num_vectors = %d\n",num_vectors);
  fprintf (file, "Dump of pin vector data: \n");
  vda->DebugDump(file, indent);
  fprintf (file, "\n");
#endif // !defined(STAND_ALONE)
#endif // defined(BuildDebugDump)
}

/****************************************************************************/
/*  Id : Returns Name of the object                                            */
/****************************************************************************/
const char* WSFileCommentBlock::
Id () const
    
{
  return "WSFileCommentBlock";
}
/* ------------------------------------- WSFileMicroInstBlock Class functions --------------------------------- */

    /****************************************************************************/
    /*  WSFileMicroInstBlock   : constructor for write                             */
    /****************************************************************************/

WSFileMicroInstBlock::
WSFileMicroInstBlock(int number_vectors, VectorDataArray* array_data): 
  EVf_Section(EVf_VecMicroCode_ID), num_vectors(number_vectors), vda(array_data)

{

}

/****************************************************************************/
/*  WSFileMicroInstBlock   : constructor for read                             */
/****************************************************************************/

WSFileMicroInstBlock::
WSFileMicroInstBlock(VectorDataArray* array_data): EVf_Section(EVf_VecMicroCode_ID), vda(array_data)

{

}

/****************************************************************************/
/*  WSFileMicroInstBlock   :  Destructor                                             */
/****************************************************************************/

WSFileMicroInstBlock::
~WSFileMicroInstBlock()

{
}


/****************************************************************************/
/*  FlexRead : Read data from the file into the class members                    */
/****************************************************************************/

int WSFileMicroInstBlock::
FlexRead()

{
  int bytes_read = 0;
  EVf_Section::FlexRead();                                    // read flex file section header
  bytes_read += FLReadInt32(num_vectors);    // read number of vectors
  IntArray *int_vda = (IntArray*)vda;
  int_vda->PreSize(num_vectors-1);
  int *micro_ary = int_vda->GetArray();
  
  bytes_read += FLReadInt32Array(micro_ary, num_vectors);        // read micro instruction ids
  return TRUE;
}

/****************************************************************************/
/*  FlexWrite: Write Data from the class members into the file                */
/****************************************************************************/

int WSFileMicroInstBlock::
FlexWrite()

{
  int bytes_written = 0;
  EVf_Section::FlexWrite();                                    // write the section header
  
  bytes_written += FLWriteInt32(num_vectors);                                // write the number of vectors
  
  IntArray *int_vda = (IntArray*)vda;
  int *micro_ary = int_vda->GetArray();

  bytes_written += FLWriteInt32Array(micro_ary, num_vectors);
  return bytes_written;
}


/****************************************************************************/
/*  DebugDump__vtl : Display pin data                                       */ 
/****************************************************************************/
void WSFileMicroInstBlock::
#if !defined(STAND_ALONE)
DebugDump (FILE *file, unsigned int indent) const
#else
DebugDump (FILE *, unsigned int) const
#endif // !defined(STAND_ALONE)
    
{
#if defined(BuildDebugDump)
    indent = indent;
#if !defined(STAND_ALONE)
  fprintf (file, "WSFileMicroInstBlock debug dump, num_vectors = %d\n",num_vectors);
  fprintf (file, "Dump of pin vector data: \n");
  vda->DebugDump(file, indent);
  fprintf (file, "\n");
#endif // !defined(STAND_ALONE)
#endif // defined(BuildDebugDump)
}
/****************************************************************************/
/*  Id : Returns Name of the object                                            */
/****************************************************************************/
const char* WSFileMicroInstBlock::
Id () const
    
{
  return "WSFileMicroInstBlock";
}

/* ------------------------------------- WSFileWidNumBlock Class functions --------------------------------- */
int WSFileWidNumBlock::debug = -1;

// ------------------------------------------------------------------------
// Constructor to write the Id numbers (vectorids) to the .flex file.
// The pattern group object is used to convert between global vectorids and
// local vectorids. The file contains local vectorids and the workspace 
// contains global  vectorids.
// ------------------------------------------------------------------------
WSFileWidNumBlock::
WSFileWidNumBlock(int number_vectors, const VectorDataArray *array_data) :
    EVf_Section(EVf_VecWid_ID), 
    num_vectors(number_vectors), 
    vda((VectorDataArray*)array_data),
    lvectorid_to_gvectorid(NULL)
{
    // Intentionally left blank
    if (WSFileWidNumBlock::debug == -1) {
        char *envVar = getenv("WSFileWidNumBlock");
        WSFileWidNumBlock::debug = (envVar != NULL) ? 1 : 0;
    }
}

// ------------------------------------------------------------------------
// Constructor to read the Id numbers (vectorids) from the .flex or .epf file.
// The lvectorid_to_vectorid will be NULL when reading to the .flex file
// or a .efp file from the StandAlone Compiler. If the lvectorid_to_vectorid
// is not null it will contain a local to global lookup for the vector ids.
// The file contains local vectorids and the workspace contains global 
// vectorids.
// ------------------------------------------------------------------------
WSFileWidNumBlock::
WSFileWidNumBlock (VectorDataArray *array_data, const IntArray* lvectorid_to_vectorid) :
    EVf_Section(EVf_VecWid_ID), 
    vda(array_data),
    lvectorid_to_gvectorid(lvectorid_to_vectorid)
{
    // Intentionally left blank
    if (WSFileWidNumBlock::debug == -1) {
        char *envVar = getenv("WSFileWidNumBlock");
        WSFileWidNumBlock::debug = (envVar != NULL) ? 1 : 0;
    }
}

/****************************************************************************/
/*  WSFileWidNumBlock   :  Destructor                                       */
/****************************************************************************/
WSFileWidNumBlock::
~WSFileWidNumBlock()
{
    // Intentionally left blank
}

/****************************************************************************/
/*  FlexRead : Read data from the file into the class members               */
/****************************************************************************/
int WSFileWidNumBlock::
FlexRead()
{
    int bytes_read = 0;
    EVf_Section::FlexRead();                                    // read flex file section header
    IntArray *int_vda = (IntArray*)vda;
    bytes_read += FLReadInt32(num_vectors); // read number of vectors
    int_vda->PreSize(num_vectors-1);
    int *wid_ary=int_vda->GetArray();

    bytes_read += FLReadInt32Array(wid_ary, num_vectors);  // read wid num from the file
    if (WSFileWidNumBlock::debug) DebugDump(stdout, 1);
    return TRUE;
}

/****************************************************************************/
/*  FlexWrite: Write Data from the class members into the file              */
/****************************************************************************/
int WSFileWidNumBlock::
FlexWrite() 
{
    int bytes_written = 0;
    EVf_Section::FlexWrite();                                    // write the section header
    if (WSFileWidNumBlock::debug) DebugDump(stdout, 2);
  
    bytes_written += FLWriteInt32(num_vectors);                  // write the number of vectors
    IntArray *int_vda = (IntArray*)vda;
    int* wid_ary = int_vda->GetArray();
    int* lvectorids = wid_ary;

    // write the local vectorids to the file
    bytes_written += FLWriteInt32Array(lvectorids, num_vectors);

    return bytes_written;
}

/****************************************************************************/
/*  DebugDump : Display pin data                                            */ 
/****************************************************************************/
void WSFileWidNumBlock::
DebugDump (FILE *file, unsigned int indent) const
{
#if defined(BuildDebugDump)
    indent = indent;
    if (file != NULL) {
        fprintf (file, "%sWSFileWidNumBlock debug dump, num_vectors = %d\n", Indent(indent), num_vectors);
        fprintf (file, "%sDump of wid vector data:", Indent(indent));
        DumpVectorDataArray(file, indent+1, num_vectors, vda);
        fprintf (file, "\n");
    }
#endif // defined(BuildDebugDump)
}

/****************************************************************************/
/*  Id : Returns Name of the object                                         */
/****************************************************************************/
const char* WSFileWidNumBlock::
Id () const
{
    return "WSFileWidNumBlock";
}


/* ------------------------------------- WSFileDirBlock Class functions --------------------------------- */
int WSFileDirBlock::debug = -1;

// ------------------------------------------------------------------------
// Constructor to read the Id numbers (direction ids) from the .flex file.
// All direction ids in the workspace are local and they are written as 
// local ids.
// ------------------------------------------------------------------------
WSFileDirBlock::
WSFileDirBlock(const WSVectorDataStorage* parent, VectorDataArray *array_data) :
    EVf_Section(EVf_VecDir_ID),
    num_vectors(0),
    vda(array_data),
    Parent(parent)
{
    // Intentionally left blank
    if (WSFileDirBlock::debug == -1) {
        char *envVar = getenv("WSFileDirBlock");
        WSFileDirBlock::debug = (envVar != NULL) ? 1 : 0;
    }
}

// ------------------------------------------------------------------------
// Constructor to write the Id numbers (direction ids) to the .flex file.
// All direction ids in the workspace are local and they are written as 
// local ids.
// ------------------------------------------------------------------------
WSFileDirBlock::
WSFileDirBlock(const WSVectorDataStorage* parent, int number_vectors, VectorDataArray *array_data) :
    EVf_Section(EVf_VecDir_ID),
    num_vectors(number_vectors),
    vda(array_data),
    Parent(parent)
{
    // Intentionally left blank
    if (WSFileDirBlock::debug == -1) {
        char *envVar = getenv("WSFileDirBlock");
        WSFileDirBlock::debug = (envVar != NULL) ? 1 : 0;
    }
}

/****************************************************************************/
/*  WSFileDirBlock   :  Destructor                                             */
/****************************************************************************/

WSFileDirBlock::
~WSFileDirBlock()
{
    // Intentionally left blank
}

/****************************************************************************/
/*  FlexRead : Read data from the file into the class members                    */
/****************************************************************************/

int WSFileDirBlock::
FlexRead()
{
    int bytes_read = 0;
    bool containsDirs = false;
    EVf_Section::FlexRead();                   // read flex file section header
    containsDirs = EVf_Section::GetValue1();
    if (containsDirs == false) {
        return TRUE;
    }
    IntArray *dirIds = (IntArray*)vda;
    bytes_read += FLReadInt32(num_vectors);   // read number of vectors
    dirIds->PreSize(num_vectors-1);
    int *dir_array=dirIds->GetArray();

    bytes_read += FLReadInt32Array(dir_array, num_vectors);  // read direction ids from file
    if (WSFileDirBlock::debug) DebugDump(stdout, 1);
    return TRUE;
}

/****************************************************************************/
/*  FlexWrite: Write Data from the class members into the file                */
/****************************************************************************/

int WSFileDirBlock::
FlexWrite() 
{
    int bytes_written = 0;
    bool containsDirs = true;
    EVf_Section::SetValue1(containsDirs);
    EVf_Section::FlexWrite();                                    // write the section header
    if (WSFileDirBlock::debug) DebugDump(stdout, 2);
  
    bytes_written += FLWriteInt32(num_vectors);                  // write the number of vectors
    IntArray *dirIds = (IntArray*)vda;
    int* dir_array = dirIds->GetArray();

    // write the local direction ids to the file
    bytes_written += FLWriteInt32Array(dir_array, num_vectors);

    return bytes_written;
}

/****************************************************************************/
/*  DebugDump : Display pin data                                       */ 
/****************************************************************************/
void WSFileDirBlock::
DebugDump (FILE *file, unsigned int indent) const
{
#if defined(BuildDebugDump)
    indent = indent;
    if (file != NULL) {
        fprintf (file, "%sWSFileDirBlock debug dump, num_vectors = %d, Parent = %p, Parent.DataRatio = %d\n", Indent(indent), num_vectors, Parent, (Parent != NULL) ? Parent->GetDataRatio() : -1);
        fprintf (file, "%sDump of direction vector data:", Indent(indent));
        DumpVectorDataArray(file, indent+1, num_vectors, vda);
        fprintf (file, "\n");
    }
#endif // defined(BuildDebugDump)
}

/****************************************************************************/
/*  Id : Returns Name of the object                                         */
/****************************************************************************/
const char * WSFileDirBlock::
Id () const
{
    return "WSFileDirBlock";
}

/****************************************************************************/





/* ------------------------------------- WSFileIndirectVectorDataBlock Class functions --------------------------------- */

    /****************************************************************************/
    /*  WSFileIndirectVectorDataBlock   : constructor for write                             */
    /****************************************************************************/

WSFileIndirectVectorDataBlock::
WSFileIndirectVectorDataBlock(int number_vectors, VectorDataArray* array_data): 
  EVf_Section(EVf_VecIndirectData_ID), num_vectors(number_vectors), vda(array_data)

{

}

/****************************************************************************/
/*  WSFileIndirectVectorDataBlock   : constructor for read                             */
/****************************************************************************/

WSFileIndirectVectorDataBlock::
WSFileIndirectVectorDataBlock(VectorDataArray* array_data): EVf_Section(EVf_VecIndirectData_ID), vda(array_data)

{

}

/****************************************************************************/
/*  WSFileIndirectVectorDataBlock   :  Destructor                                             */
/****************************************************************************/

WSFileIndirectVectorDataBlock::
~WSFileIndirectVectorDataBlock()

{
}


/****************************************************************************/
/*  FlexRead : Read data from the file into the class members                    */
/****************************************************************************/

int WSFileIndirectVectorDataBlock::
FlexRead()

{
  int bytes_read = 0;
  EVf_Section::FlexRead();                                    // read flex file section header
  num_vectors = EVf_Section::GetValue2();
  IntArray *int_vda = (IntArray*)vda;
  int_vda->PreSize(num_vectors-1);
  int *wid_ary=int_vda->GetArray();
  bytes_read += FLReadInt32Array(wid_ary, num_vectors);  // read wid num from the file
  return TRUE;
}

/****************************************************************************/
/*  FlexWrite: Write Data from the class members into the file                */
/****************************************************************************/

int WSFileIndirectVectorDataBlock::
FlexWrite() 

{
  int bytes_written = 0;
  int version = INDIRECT_DATA_CURRENT_VERSION;                 
  EVf_Section::SetValue1 (version);
  EVf_Section::SetValue2 (num_vectors);
  EVf_Section::FlexWrite();                                    // write the section header
  
  IntArray *int_vda = (IntArray*)vda;
  int *wid_ary = int_vda->GetArray();
  bytes_written += FLWriteInt32Array(wid_ary, num_vectors);
  return bytes_written;
}



/****************************************************************************/
/*  DebugDump : Display pin data                                       */ 
/****************************************************************************/
void WSFileIndirectVectorDataBlock::
#if !defined(STAND_ALONE)
DebugDump (FILE *file, unsigned int indent) const
#else
DebugDump (FILE *, unsigned int) const
#endif // !defined(STAND_ALONE)
    
{
#if defined(BuildDebugDump)
    indent = indent;
#if !defined(STAND_ALONE)
  fprintf (file, "WSFileIndirectVectorDataBlock debug dump, num_vectors = %d\n",num_vectors);
  fprintf (file, "Dump of IndirectVectorData (vector number in source pattern): \n");
  vda->DebugDump(file, indent);
  fprintf (file, "\n");
#endif // !defined(STAND_ALONE)
#endif // defined(BuildDebugDump)
}

/****************************************************************************/
/*  Id : Returns Name of the object                                            */
/****************************************************************************/
const char* WSFileIndirectVectorDataBlock::
Id () const
    
{
  return "WSFileIndirectVectorDataBlock";
}

    struct _parts_{
      int16 wftrefid;
      int16 lvectorid;
    } ;

struct vx250Id {
  union {
    int all;
    _parts_ parts;
  };
};





// ---------------------------------------------------------------------------
// Class   : WSFileGlobalInstumentData
// Purpose : To read and write global instrument data created by the instrument pattern.
// ---------------------------------------------------------------------------
int WSFileGlobalInstumentData::debug = -1;

//-------------------------------------------------------------------------------------------
// Constructor for writing the Global Instrument Data to the pattern binary file.
//-------------------------------------------------------------------------------------------
WSFileGlobalInstumentData::
WSFileGlobalInstumentData(EVf_Section_ID /* id */, const IntArray* GlobalInstrumentDataArraySizePtr, const IntArray* GlobalInstrumentDataArrayModePtr) :
    EVf_Section(EVf_IdGlobalInstrData_ID),
    global_instr_data_array_size_ptr((IntArray*)GlobalInstrumentDataArraySizePtr),
    global_instr_data_array_mode_ptr((IntArray*)GlobalInstrumentDataArrayModePtr)
{
    // Intentionally kept blank
    if (WSFileGlobalInstumentData::debug == -1) {
        char *envVar = getenv("WSFileGlobalInstumentData");
        WSFileGlobalInstumentData::debug = (envVar != NULL) ? 1 : 0;
    }
}

//-------------------------------------------------------------------------------------------
// Constructor for reading the Global Instrument Data from the pattern binary file.
//-------------------------------------------------------------------------------------------
WSFileGlobalInstumentData::
WSFileGlobalInstumentData(EVf_Section_ID /* id */, IntArray* GlobalInstrumentDataArraySizePtr, IntArray* GlobalInstrumentDataArrayModePtr) :
    EVf_Section(EVf_IdGlobalInstrData_ID),
    global_instr_data_array_size_ptr(GlobalInstrumentDataArraySizePtr),
    global_instr_data_array_mode_ptr(GlobalInstrumentDataArrayModePtr)
{
    // Intentionally kept blank
    if (WSFileGlobalInstumentData::debug == -1) {
        char *envVar = getenv("WSFileGlobalInstumentData");
        WSFileGlobalInstumentData::debug = (envVar != NULL) ? 1 : 0;
    }
}

// ---------------------------------------------------------------------------

WSFileGlobalInstumentData::
~WSFileGlobalInstumentData()
{
    // Intentionally kept blank
}

// ---------------------------------------------------------------------------

int WSFileGlobalInstumentData::
FlexRead()
{
    int bytes_read = 0;
    EVf_Section::FlexRead();    // read flex file section header
    int num_data_blobs = EVf_Section::GetValue1();
    if (num_data_blobs > 0) {
        global_instr_data_array_size_ptr->PreSize(num_data_blobs - 1);
        int *size_array = global_instr_data_array_size_ptr->GetArray();
        bytes_read += FLReadInt32Array(size_array, num_data_blobs);    // read the size array from file

        global_instr_data_array_mode_ptr->PreSize(num_data_blobs - 1);
        int *mode_array = global_instr_data_array_mode_ptr->GetArray();
        bytes_read += FLReadInt32Array(mode_array, num_data_blobs);    // read the compression mode array from file

    }
    if (WSFileGlobalInstumentData::debug) DebugDump(stdout, 1);
    return (bytes_read);
}

// ---------------------------------------------------------------------------

int WSFileGlobalInstumentData::
FlexWrite()
{
    int bytes_written = 0;

    int num_data_blobs = global_instr_data_array_size_ptr->LargestDefined() + 1;
    EVf_Section::SetValue1 (num_data_blobs);
    EVf_Section::FlexWrite();    // write the section header
    if (WSFileGlobalInstumentData::debug) DebugDump(stdout, 2);

    int *size_array = global_instr_data_array_size_ptr->GetArray();
    bytes_written += FLWriteInt32Array(size_array, num_data_blobs);    // write the size array to file

    int *mode_array = global_instr_data_array_mode_ptr->GetArray();
    bytes_written += FLWriteInt32Array(mode_array, num_data_blobs);    // write the compression mode array to file

    return (bytes_written);
}

// ---------------------------------------------------------------------------

void WSFileGlobalInstumentData::
DebugDump(FILE* file, unsigned int indent) const
{
#if defined(BuildDebugDump)
    indent = indent;
    // PENDING: Not implemented yet
    if (file != NULL) {
        int num_data_blobs = global_instr_data_array_size_ptr->LargestDefined() + 1;
        fprintf (file, "%sWSFileGlobalInstumentData debug dump, num_data_blobs = %d\n", Indent(indent), num_data_blobs);
        int *size_array = global_instr_data_array_size_ptr->GetArray();
        fprintf (file, "%sSize Array:\n", Indent(indent));
        DumpIntDataArray(file, indent+1, num_data_blobs, size_array);
        int *mode_array = global_instr_data_array_mode_ptr->GetArray();
        fprintf (file, "%sMode Array:\n", Indent(indent));
        DumpIntDataArray(file, indent+1, num_data_blobs, mode_array);
        fprintf (file, "\n");
    }
#endif // defined(BuildDebugDump)
}

// ---------------------------------------------------------------------------

const char* WSFileGlobalInstumentData::
Id() const
{
  return "WSFileGlobalInstumentData";
}

// ---------------------------------------------------------------------------
// Class   : WSFileGlobalInstumentDataBlob
// Purpose : To read and write global instrument data blob created by the instrument pattern.
// ---------------------------------------------------------------------------
int WSFileGlobalInstumentDataBlob::debug = -1;

//-------------------------------------------------------------------------------------------
// Constructor for writing the Global Instrument Data Blob to the pattern binary file.
//-------------------------------------------------------------------------------------------
WSFileGlobalInstumentDataBlob::
WSFileGlobalInstumentDataBlob(EVf_Section_ID /* id */, EVf_WriteMode wrmode, const shmptr* GlobalInstrumentDataBlobPtr, int BlobSize) :
    EVf_Section(EVf_IdGlobalInstrDataBlob_ID, wrmode),
    global_instr_data_blob_ptr((shmptr*)GlobalInstrumentDataBlobPtr),
    blob_data_size(BlobSize)
{
    // Intentionally kept blank
    if (WSFileGlobalInstumentDataBlob::debug == -1) {
        char *envVar = getenv("WSFileGlobalInstumentDataBlob");
        WSFileGlobalInstumentDataBlob::debug = (envVar != NULL) ? 1 : 0;
    }
}

//-------------------------------------------------------------------------------------------
// Constructor for reading the Global Instrument Data Blob from the pattern binary file.
//-------------------------------------------------------------------------------------------
WSFileGlobalInstumentDataBlob::
WSFileGlobalInstumentDataBlob(EVf_Section_ID /* id */, EVf_WriteMode wrmode, shmptr* GlobalInstrumentDataBlobPtr, int BlobSize) :
    EVf_Section(EVf_IdGlobalInstrDataBlob_ID, wrmode),
    global_instr_data_blob_ptr(GlobalInstrumentDataBlobPtr),
    blob_data_size(BlobSize)
{
    // Intentionally kept blank
    if (WSFileGlobalInstumentDataBlob::debug == -1) {
        char *envVar = getenv("WSFileGlobalInstumentDataBlob");
        WSFileGlobalInstumentDataBlob::debug = (envVar != NULL) ? 1 : 0;
    }
}

// ---------------------------------------------------------------------------

WSFileGlobalInstumentDataBlob::
~WSFileGlobalInstumentDataBlob()
{
    // Intentionally kept blank
}

// ---------------------------------------------------------------------------

int WSFileGlobalInstumentDataBlob::
FlexRead()
{
    int bytes_read = 0;
    EVf_Section::FlexRead();    // read flex file section header
    if (blob_data_size > 0) {
        (*global_instr_data_blob_ptr).malloc(blob_data_size, BASE_SHMINFO);
        int8* blob_data = (int8*)((*global_instr_data_blob_ptr).dref());
        bytes_read += FLReadInt8Array(blob_data, blob_data_size);    // read the block data from file
    }
    if (WSFileGlobalInstumentDataBlob::debug) DebugDump(stdout, 1);
    return (bytes_read);
}

// ---------------------------------------------------------------------------

int WSFileGlobalInstumentDataBlob::
FlexWrite()
{
    int bytes_written = 0;
    EVf_Section::FlexWrite();    // write flex file section header
    if (WSFileGlobalInstumentDataBlob::debug) DebugDump(stdout, 2);
    if (blob_data_size > 0) {
        int8* blob_data = (int8*)((*global_instr_data_blob_ptr).dref());
        bytes_written += FLWriteInt8Array(blob_data, blob_data_size);    // write the block data to file
    }
    return (bytes_written);
}

// ---------------------------------------------------------------------------

void WSFileGlobalInstumentDataBlob::
DebugDump(FILE* file, unsigned int indent) const
{
#if defined(BuildDebugDump)
    indent = indent;
    // PENDING: Not implemented yet
    if (file != NULL) {
        fprintf (file, "%sWSFileGlobalInstumentDataBlob debug dump, blob_data_size = %d\n", Indent(indent), blob_data_size);
        int8* blob_data = (int8*)((*global_instr_data_blob_ptr).dref());
        DumpByteDataArray(file, indent+1, blob_data_size, blob_data, true);
        fprintf (file, "\n");
    }
#endif // defined(BuildDebugDump)
}

// ---------------------------------------------------------------------------

const char* WSFileGlobalInstumentDataBlob::
Id() const
{
  return "WSFileGlobalInstumentDataBlob";
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Class   : WSFileBlockInstrumentData
// Purpose : To read and write block instrument data created by the instrument pattern.
// ---------------------------------------------------------------------------
int WSFileBlockInstrumentData::debug = -1;

//-------------------------------------------------------------------------------------------
// Constructor for writing the Block Instrument Data to the pattern binary file.
//-------------------------------------------------------------------------------------------
WSFileBlockInstrumentData::
WSFileBlockInstrumentData(EVf_Section_ID /* id */, const WSBlockInstrumentDataArray* BlockInstrumentDataArrayPtr) :
    EVf_Section(EVf_IdBlockInstrData_ID),
    block_instr_data_array_ptr((WSBlockInstrumentDataArray*)BlockInstrumentDataArrayPtr),
    TotalBlockSize(0)
{
    // Intentionally kept blank
    if (WSFileBlockInstrumentData::debug == -1) {
        char *envVar = getenv("WSFileBlockInstrumentData");
        WSFileBlockInstrumentData::debug = (envVar != NULL) ? 1 : 0;
    }
}

//-------------------------------------------------------------------------------------------
// Constructor for reading the Block Instrument Data from the pattern binary file.
//-------------------------------------------------------------------------------------------
WSFileBlockInstrumentData::
WSFileBlockInstrumentData(EVf_Section_ID /* id */, WSBlockInstrumentDataArray* BlockInstrumentDataArrayPtr) :
    EVf_Section(EVf_IdBlockInstrData_ID),
    block_instr_data_array_ptr(BlockInstrumentDataArrayPtr),
    TotalBlockSize(0)
{
    // Intentionally kept blank
    if (WSFileBlockInstrumentData::debug == -1) {
        char *envVar = getenv("WSFileBlockInstrumentData");
        WSFileBlockInstrumentData::debug = (envVar != NULL) ? 1 : 0;
    }
}

// ---------------------------------------------------------------------------

WSFileBlockInstrumentData::
~WSFileBlockInstrumentData()
{
    // Intentionally kept blank
}

// ---------------------------------------------------------------------------

int WSFileBlockInstrumentData::
FlexRead()
{
    int bytes_read = 0;
    EVf_Section::FlexRead();    // read flex file section header
    int num_data_blobs = EVf_Section::GetValue1();
    if (num_data_blobs > 0) {
        block_instr_data_array_ptr->BlockInstrumentDataArraySize.PreSize(num_data_blobs - 1);
        int *size_array = block_instr_data_array_ptr->BlockInstrumentDataArraySize.GetArray();
        bytes_read += FLReadInt32Array(size_array, num_data_blobs);    // read the size array from file

        block_instr_data_array_ptr->BlockInstrumentDataArrayAllocated.PreSize(num_data_blobs - 1);
        for (int ii = 0; ii < num_data_blobs; ii++) {
            block_instr_data_array_ptr->BlockInstrumentDataArrayAllocated[ii] = size_array[ii];
        }

        block_instr_data_array_ptr->BlockInstrumentDataArrayMode.PreSize(num_data_blobs - 1);
        int *mode_array = block_instr_data_array_ptr->BlockInstrumentDataArrayMode.GetArray();
        bytes_read += FLReadInt32Array(mode_array, num_data_blobs);    // read the mode array from file
    }
    TotalBlockSize = bytes_read;
    if (WSFileBlockInstrumentData::debug) DebugDump(stdout, 1);
    return (bytes_read);
}

// ---------------------------------------------------------------------------

int WSFileBlockInstrumentData::
FlexWrite()
{
    int bytes_written = 0;

    int num_data_blobs = block_instr_data_array_ptr->LargestDefined() + 1;
    EVf_Section::SetValue1 (num_data_blobs);
    EVf_Section::FlexWrite();    // write the section header
    if (WSFileBlockInstrumentData::debug) DebugDump(stdout, 2);

    int *size_array = block_instr_data_array_ptr->BlockInstrumentDataArraySize.GetArray();
    bytes_written += FLWriteInt32Array(size_array, num_data_blobs);    // write the size array to file

    int *mode_array = block_instr_data_array_ptr->BlockInstrumentDataArrayMode.GetArray();
    bytes_written += FLWriteInt32Array(mode_array, num_data_blobs);    // write the mode array to file

//     for (int ii = 0; ii < num_data_blobs; ii++) {
//         int blob_data_size = (*block_instr_data_array_ptr).GetDataSize(ii);
//         if (blob_data_size > 0) {
//             int8* blob_data = (int8*)((*block_instr_data_array_ptr)[ii].dref());
//             bytes_written += FLWriteInt8Array(blob_data, blob_data_size);    // write the block data to file
//         }
//     }
    return (bytes_written);
}

// ---------------------------------------------------------------------------

int WSFileBlockInstrumentData::
GetTotalBlockSize()
{
    return (TotalBlockSize);
}

// ---------------------------------------------------------------------------

void WSFileBlockInstrumentData::
DebugDump(FILE* file, unsigned int indent) const
{
#if defined(BuildDebugDump)
    indent = indent;
    // PENDING: Not implemented yet
    if (file != NULL) {
        int num_data_blobs = block_instr_data_array_ptr->LargestDefined() + 1;
        fprintf (file, "%sWSFileBlockInstrumentData debug dump, num_data_blobs = %d, TotalBlockSize = %d\n", Indent(indent), num_data_blobs, TotalBlockSize);
        int *size_array = block_instr_data_array_ptr->BlockInstrumentDataArraySize.GetArray();
        fprintf (file, "%sSize Array:\n", Indent(indent));
        DumpIntDataArray(file, indent, num_data_blobs, size_array);
        int *mode_array = block_instr_data_array_ptr->BlockInstrumentDataArrayMode.GetArray();
        fprintf (file, "%sMode Array:\n", Indent(indent));
        DumpIntDataArray(file, indent, num_data_blobs, mode_array);
        fprintf (file, "\n");
    }
#endif // defined(BuildDebugDump)
}

// ---------------------------------------------------------------------------

const char* WSFileBlockInstrumentData::
Id() const
{
    return "WSFileBlockInstrumentData";
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Class   : WSFileBlockInstrumentDataBlob
// Purpose : To read and write block instrument data blob created by the instrument pattern.
// ---------------------------------------------------------------------------
int WSFileBlockInstrumentDataBlob::debug = -1;

//-------------------------------------------------------------------------------------------
// Constructor for writing the Block Instrument Data to the pattern binary file.
//-------------------------------------------------------------------------------------------
WSFileBlockInstrumentDataBlob::
WSFileBlockInstrumentDataBlob(EVf_Section_ID /* id */, EVf_WriteMode wrmode, const WSBlockInstrumentDataArray* BlockInstrumentDataArrayPtr, int index) :
    EVf_Section(EVf_IdBlockInstrDataBlob_ID, wrmode),
    block_instr_data_array_ptr((WSBlockInstrumentDataArray*)BlockInstrumentDataArrayPtr),
    blob_index(index)
{
    // Intentionally kept blank
    if (WSFileBlockInstrumentDataBlob::debug == -1) {
        char *envVar = getenv("WSFileBlockInstrumentDataBlob");
        WSFileBlockInstrumentDataBlob::debug = (envVar != NULL) ? 1 : 0;
    }
}

//-------------------------------------------------------------------------------------------
// Constructor for reading the Block Instrument Data from the pattern binary file.
//-------------------------------------------------------------------------------------------
WSFileBlockInstrumentDataBlob::
WSFileBlockInstrumentDataBlob(EVf_Section_ID /* id */, EVf_WriteMode wrmode, WSBlockInstrumentDataArray* BlockInstrumentDataArrayPtr, int index) :
    EVf_Section(EVf_IdBlockInstrDataBlob_ID, wrmode),
    block_instr_data_array_ptr(BlockInstrumentDataArrayPtr),
    blob_index(index)
{
    // Intentionally kept blank
    if (WSFileBlockInstrumentDataBlob::debug == -1) {
        char *envVar = getenv("WSFileBlockInstrumentDataBlob");
        WSFileBlockInstrumentDataBlob::debug = (envVar != NULL) ? 1 : 0;
    }
}

// ---------------------------------------------------------------------------

WSFileBlockInstrumentDataBlob::
~WSFileBlockInstrumentDataBlob()
{
    // Intentionally kept blank
}

// ---------------------------------------------------------------------------

int WSFileBlockInstrumentDataBlob::
FlexRead()
{
    int bytes_read = 0;
    EVf_Section::FlexRead();    // read flex file section header
    if (blob_index >= 0) {
        int blob_data_size = (*block_instr_data_array_ptr).GetDataSize(blob_index);
        if (blob_data_size > 0) {
            (*block_instr_data_array_ptr)[blob_index].malloc(blob_data_size, BASE_SHMINFO);
            int8* blob_data = (int8*)((*block_instr_data_array_ptr)[blob_index].dref());
            bytes_read += FLReadInt8Array(blob_data, blob_data_size);    // read the block data from file
        }
    }
    if (WSFileBlockInstrumentDataBlob::debug) DebugDump(stdout, 1);
    return (bytes_read);
}

// ---------------------------------------------------------------------------

int WSFileBlockInstrumentDataBlob::
FlexWrite()
{
    int bytes_written = 0;
    int blob_data_size = (*block_instr_data_array_ptr).GetDataSize(blob_index);
    EVf_WriteMode wr_mode = GetWriteMode();
    EVf_Section::SetValue1 (wr_mode);
    EVf_Section::SetValue2 (blob_data_size);
    EVf_Section::FlexWrite();    // write the section header
    if (WSFileBlockInstrumentDataBlob::debug) DebugDump(stdout, 2);

    if (blob_data_size > 0) {
        int8* blob_data = (int8*)((*block_instr_data_array_ptr)[blob_index].dref());
        bytes_written += FLWriteInt8Array(blob_data, blob_data_size);    // write the block data to file
    }
    return (bytes_written);
}

// ---------------------------------------------------------------------------

void WSFileBlockInstrumentDataBlob::
DebugDump(FILE* file, unsigned int indent) const
{
#if defined(BuildDebugDump)
    indent = indent;
    if (file != NULL) {
        int blob_data_size = (*block_instr_data_array_ptr).GetDataSize(blob_index);
        fprintf (file, "%sWSFileBlockInstrumentDataBlob debug dump, blob_index = %d, blob_size = %d\n", Indent(indent), blob_index, blob_data_size);
        int8* blob_data = (int8*)((*block_instr_data_array_ptr)[blob_index].dref());
        DumpByteDataArray(file, indent+1, blob_data_size, blob_data, true);
        fprintf (file, "\n");
    }
#endif // defined(BuildDebugDump)
}

// ---------------------------------------------------------------------------

const char* WSFileBlockInstrumentDataBlob::
Id() const
{
    return "WSFileBlockInstrumentDataBlob";
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

/* ------------------------------------- WSFileGwidBlock Class functions --------------------------------- */

int WSFileGwidBlock::debug = -1;

// ------------------------------------------------------------------------
// Constructor to write the GWID numbers to the .flex file.
// The pattern group object is used to convert between global GWIDs and
// local GWIDs. The file contains local GWIDs and the workspace
// contains local GWIDs.
// ------------------------------------------------------------------------
WSFileGwidBlock::WSFileGwidBlock(const WSVectorDataStorage* parent, int number_vectors, VectorDataArray *array_data) :
    EVf_Section(EVf_Vec_GWID),
    num_vectors(number_vectors),
    vda(array_data),
    Parent(parent)
{
    // Intentionally left blank
    if (WSFileGwidBlock::debug == -1) {
        char *envVar = getenv("WSFileGwidBlock");
        WSFileGwidBlock::debug = (envVar != NULL) ? 1 : 0;
    }
}

// ------------------------------------------------------------------------
// Constructor to read the GWID numbers from the .flex or .epf file.
// The file contains local GWIDs and the workspace contains local
// GWIDs.
// ------------------------------------------------------------------------
WSFileGwidBlock::WSFileGwidBlock(const WSVectorDataStorage* parent, VectorDataArray *array_data) :
    EVf_Section(EVf_Vec_GWID),
    vda(array_data),
    Parent(parent)
{
    // Intentionally left blank
    if (WSFileGwidBlock::debug == -1) {
        char *envVar = getenv("WSFileGwidBlock");
        WSFileGwidBlock::debug = (envVar != NULL) ? 1 : 0;
    }
}

/****************************************************************************/
/*  WSFileGwidBlock   :  Destructor                                         */
/****************************************************************************/
WSFileGwidBlock::~WSFileGwidBlock()
{
    // Intentionally left blank
}

/****************************************************************************/
/*  FlexRead : Read data from the file into the class members               */
/****************************************************************************/
int WSFileGwidBlock::FlexRead()
{
    int bytes_read = 0;
    EVf_Section::FlexRead();                                    // read flex file section header

    IntArray *int_vda = (IntArray*)vda;
    bytes_read += FLReadInt32(num_vectors);                     // read number of vectors
    int_vda->PreSize(num_vectors-1);
    int *wid_ary=int_vda->GetArray();
    bytes_read += FLReadInt32Array(wid_ary, num_vectors);       // read wid num from the file

    if (WSFileGwidBlock::debug) DebugDump(stdout, 1);
    return (bytes_read);
}

/****************************************************************************/
/*  FlexWrite: Write Data from the class members into the file                */
/****************************************************************************/

int WSFileGwidBlock::FlexWrite()
{
    int bytes_written = 0;
    EVf_Section::FlexWrite();                                    // write the section header
    if (WSFileGwidBlock::debug) DebugDump(stdout, 2);

    bytes_written += FLWriteInt32(num_vectors);                  // write the number of vectors
    IntArray *int_vda = (IntArray*)vda;
    int* wid_ary = int_vda->GetArray();
    int* lvectorids = wid_ary;

    // write the local vectorids to the file
    bytes_written += FLWriteInt32Array(lvectorids, num_vectors);

    return bytes_written;
}

/****************************************************************************/
/*  DebugDump : Display pin data                                            */
/****************************************************************************/
void WSFileGwidBlock::DebugDump(FILE *file, unsigned int indent) const
{
#if defined(BuildDebugDump)
    indent = indent;
    if (file != NULL) {
        fprintf (file, "%sWSFileGwidBlock debug dump, num_vectors = %d, Parent = %p, Parent.DataRatio = %d\n", Indent(indent), num_vectors, Parent, (Parent != NULL) ? Parent->GetDataRatio() : -1);
        fprintf (file, "%sDump of GWID vector data:", Indent(indent));
        DumpVectorDataArray(file, indent+1, num_vectors, vda);
        fprintf (file, "\n");
    }
#endif // defined(BuildDebugDump)
}

/****************************************************************************/
/*  Id : Returns Name of the object                                         */
/****************************************************************************/
const char* WSFileGwidBlock::Id() const
{
    return "WSFileGwidBlock";
}

/* ------------------------------------- WSFilePSelBlock Class functions --------------------------------- */

int WSFilePSelBlock::debug = -1;

// ------------------------------------------------------------------------
// Constructor to write the PSELId numbers to the .flex file.
// The pattern group object is used to convert between global PSELIds and
// local PSELIds. The file contains local PSELIds and the workspace
// contains local PSELIds.
// ------------------------------------------------------------------------
WSFilePSelBlock::WSFilePSelBlock(const WSVectorDataStorage* parent, int number_vectors, VectorDataArray *array_data) :
    EVf_Section(EVf_VecPSel_ID),
    num_vectors(number_vectors),
    vda(array_data),
    Parent(parent)
{
    // Intentionally left blank
    if (WSFilePSelBlock::debug == -1) {
        char *envVar = getenv("WSFilePSelBlock");
        WSFilePSelBlock::debug = (envVar != NULL) ? 1 : 0;
    }
}

// ------------------------------------------------------------------------
// Constructor to read the PSELIds numbers from the .flex or .epf file.
// The lpselid_to_pselid will be NULL when reading to the .flex file
// or a .efp file from the StandAlone Compiler. If the lpselid_to_pselid
// is not null it will contain a local to global lookup for the PSEL ids.
// The file contains local PSELIds and the workspace contains local
// PSELIds.
// ------------------------------------------------------------------------
WSFilePSelBlock::WSFilePSelBlock(const WSVectorDataStorage* parent, VectorDataArray *array_data) :
    EVf_Section(EVf_VecPSel_ID),
    vda(array_data),
    Parent(parent)
{
    // Intentionally left blank
    if (WSFilePSelBlock::debug == -1) {
        char *envVar = getenv("WSFilePSelBlock");
        WSFilePSelBlock::debug = (envVar != NULL) ? 1 : 0;
    }
}

/****************************************************************************/
/*  WSFilePSelBlock   :  Destructor                                         */
/****************************************************************************/
WSFilePSelBlock::~WSFilePSelBlock()
{
    // Intentionally left blank
}

/****************************************************************************/
/*  FlexRead : Read data from the file into the class members               */
/****************************************************************************/
int WSFilePSelBlock::FlexRead()
{
    int bytes_read = 0;
    EVf_Section::FlexRead();                                    // read flex file section header

    IntArray *int_vda = (IntArray*)vda;
    bytes_read += FLReadInt32(num_vectors);                     // read number of vectors
    int_vda->PreSize(num_vectors-1);
    int *wid_ary=int_vda->GetArray();
    bytes_read += FLReadInt32Array(wid_ary, num_vectors);       // read wid num from the file

    if (WSFilePSelBlock::debug) DebugDump(stdout, 1);
    return (bytes_read);
}

/****************************************************************************/
/*  FlexWrite: Write Data from the class members into the file                */
/****************************************************************************/

int WSFilePSelBlock::FlexWrite()
{
    int bytes_written = 0;
    EVf_Section::FlexWrite();                                    // write the section header
    if (WSFilePSelBlock::debug) DebugDump(stdout, 2);

    bytes_written += FLWriteInt32(num_vectors);                  // write the number of vectors
    IntArray *int_vda = (IntArray*)vda;
    int* wid_ary = int_vda->GetArray();
    int* lvectorids = wid_ary;

    // write the local vectorids to the file
    bytes_written += FLWriteInt32Array(lvectorids, num_vectors);

    return bytes_written;
}

/****************************************************************************/
/*  DebugDump : Display pin data                                            */
/****************************************************************************/
void WSFilePSelBlock::DebugDump (FILE *file, unsigned int indent) const
{
#if defined(BuildDebugDump)
    indent = indent;
    if (file != NULL) {
        fprintf (file, "%sWSFilePSelBlock debug dump, num_vectors = %d, Parent = %p, Parent.DataRatio = %d\n", Indent(indent), num_vectors, Parent, (Parent != NULL) ? Parent->GetDataRatio() : -1);
        fprintf (file, "%sDump of pattern select vector data:", Indent(indent));
        DumpVectorDataArray(file, indent+1, num_vectors, vda);
        fprintf (file, "\n");
    }
#endif // defined(BuildDebugDump)
}

/****************************************************************************/
/*  Id : Returns Name of the object                                            */
/****************************************************************************/
const char* WSFilePSelBlock::Id () const
{
    return "WSFilePSelBlock";
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// class WSFileDomainGwidBlock
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
int WSFileDomainGwidBlock::debug = -1;

WSFileDomainGwidBlock::WSFileDomainGwidBlock(const WSVectorDataStorage* parent, VectorDataArray *array_data) :
    EVf_Section(EVf_Domain_GWID),
    num_vectors(0),
    vda(array_data),
    Parent(parent)
{
    // Intentionally left blank
    if (WSFileDomainGwidBlock::debug == -1) {
        char *envVar = getenv("WSFileDomainGwidBlock");
        WSFileDomainGwidBlock::debug = (envVar != NULL) ? 1 : 0;
    }
}

// ---------------------------------------------------------------------------

WSFileDomainGwidBlock::WSFileDomainGwidBlock(const WSVectorDataStorage* parent, int nvectors, VectorDataArray *array_data) :
    EVf_Section(EVf_Domain_GWID),
    num_vectors(nvectors),
    vda(array_data),
    Parent(parent)
{
    // Intentionally left blank
    if (WSFileDomainGwidBlock::debug == -1) {
        char *envVar = getenv("WSFileDomainGwidBlock");
        WSFileDomainGwidBlock::debug = (envVar != NULL) ? 1 : 0;
    }
}

// ---------------------------------------------------------------------------

WSFileDomainGwidBlock::~WSFileDomainGwidBlock()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

int WSFileDomainGwidBlock::FlexRead()
{
    int bytes_read = 0;
    EVf_Section::FlexRead();  // read flex file section header
    IntArray *int_vda = (IntArray*)vda;
    bytes_read += FLReadInt32(num_vectors);  // read number of domain gwid
    int_vda->PreSize(num_vectors);
    int* int_array = int_vda->GetArray();
    bytes_read += FLReadInt32Array(int_array, num_vectors);  // read num domain gwid from the file
    if (WSFileDomainGwidBlock::debug) DebugDump(stdout, 1);
    return (TRUE);
}

// ---------------------------------------------------------------------------

int WSFileDomainGwidBlock::FlexWrite()
{
    int bytes_written = 0;
    EVf_Section::FlexWrite();  // write flex file section header
    if (WSFileDomainGwidBlock::debug) DebugDump(stdout, 2);
    bytes_written += FLWriteInt32(num_vectors);  // write the number of domain gwid
    IntArray *int_vda = (IntArray*)vda;
    int* int_array = int_vda->GetArray();
    bytes_written += FLWriteInt32Array(int_array, num_vectors);  // write num domain gwid to the file
    return (bytes_written);
}

// ---------------------------------------------------------------------------

void WSFileDomainGwidBlock::DebugDump(FILE *file, unsigned int indent) const
{
#if defined(BuildDebugDump)
    indent = indent;
    if (file != NULL) {
        fprintf (file, "%sWSFileDomainGwidBlock debug dump, num_vectors = %d, Parent = %p, Parent.DataRatio = %d\n", Indent(indent), num_vectors, Parent, (Parent != NULL) ? Parent->GetDataRatio() : -1);
        fprintf (file, "%sDump of domain gwid vector data:", Indent(indent));
        DumpVectorDataArray(file, indent+1, num_vectors, vda);
        fprintf (file, "\n");
    }
#endif // defined(BuildDebugDump)
}

// ---------------------------------------------------------------------------

const char* WSFileDomainGwidBlock::Id() const
{
    return "WSFileDomainGwidBlock";
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// class WSFileDomainPSelIdBlock
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
int WSFileDomainPSelIdBlock::debug = -1;

WSFileDomainPSelIdBlock::WSFileDomainPSelIdBlock(const WSVectorDataStorage* parent, VectorDataArray *array_data) :
    EVf_Section(EVf_Domain_PSel_ID),
    num_vectors(0),
    vda(array_data),
    Parent(parent)
{
    // Intentionally left blank
    if (WSFileDomainPSelIdBlock::debug == -1) {
        char *envVar = getenv("WSFileDomainPSelIdBlock");
        WSFileDomainPSelIdBlock::debug = (envVar != NULL) ? 1 : 0;
    }
}

// ---------------------------------------------------------------------------

WSFileDomainPSelIdBlock::WSFileDomainPSelIdBlock(const WSVectorDataStorage* parent, int nvectors, VectorDataArray *array_data) :
    EVf_Section(EVf_Domain_PSel_ID),
    num_vectors(nvectors),
    vda(array_data),
    Parent(parent)
{
    // Intentionally left blank
    if (WSFileDomainPSelIdBlock::debug == -1) {
        char *envVar = getenv("WSFileDomainPSelIdBlock");
        WSFileDomainPSelIdBlock::debug = (envVar != NULL) ? 1 : 0;
    }
}

// ---------------------------------------------------------------------------

WSFileDomainPSelIdBlock::~WSFileDomainPSelIdBlock()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

int WSFileDomainPSelIdBlock::FlexRead()
{
    int bytes_read = 0;
    EVf_Section::FlexRead();  // read flex file section header
    IntArray *int_vda = (IntArray*)vda;
    bytes_read += FLReadInt32(num_vectors);  // read number of domain pattern select ids
    int_vda->PreSize(num_vectors);
    int* int_array = int_vda->GetArray();
    bytes_read += FLReadInt32Array(int_array, num_vectors);  // read num domain pattern select ids from the file
    if (WSFileDomainPSelIdBlock::debug) DebugDump(stdout, 1);
    return (TRUE);
}

// ---------------------------------------------------------------------------

int WSFileDomainPSelIdBlock::FlexWrite()
{
    int bytes_written = 0;
    EVf_Section::FlexWrite();  // write flex file section header
    if (WSFileDomainPSelIdBlock::debug) DebugDump(stdout, 2);
    bytes_written += FLWriteInt32(num_vectors);  // write the number of domain pattern ids
    IntArray *int_vda = (IntArray*)vda;
    int* int_array = int_vda->GetArray();
    bytes_written += FLWriteInt32Array(int_array, num_vectors);  // write num domain pattern ids to the file
    return (bytes_written);
}

// ---------------------------------------------------------------------------

void WSFileDomainPSelIdBlock::DebugDump(FILE *file, unsigned int indent) const
{
#if defined(BuildDebugDump)
    indent = indent;
    if (file != NULL) {
        fprintf (file, "%sWSFileDomainPSelIdBlock debug dump, num_vectors = %d, Parent = %p, Parent.DataRatio = %d\n", Indent(indent), num_vectors, Parent, (Parent != NULL) ? Parent->GetDataRatio() : -1);//32_to_64 porting
        fprintf (file, "%sDump of domain pattern select vector data:", Indent(indent));
        DumpVectorDataArray(file, indent+1, num_vectors, vda);
        fprintf (file, "\n");
    }
#endif // defined(BuildDebugDump)
}

// ---------------------------------------------------------------------------

const char* WSFileDomainPSelIdBlock::Id() const
{
    return "WSFileDomainPSelIdBlock";
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// class WSFileDomainDirIdBlock
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
int WSFileDomainDirIdBlock::debug = -1;

WSFileDomainDirIdBlock::WSFileDomainDirIdBlock(const WSVectorDataStorage* parent, VectorDataArray *array_data) :
    EVf_Section(EVf_Domain_Dir_ID),
    num_vectors(0),
    vda(array_data),
    Parent(parent)
{
    // Intentionally left blank
    if (WSFileDomainDirIdBlock::debug == -1) {
        char *envVar = getenv("WSFileDomainDirIdBlock");
        WSFileDomainDirIdBlock::debug = (envVar != NULL) ? 1 : 0;
    }
}

// ---------------------------------------------------------------------------

WSFileDomainDirIdBlock::WSFileDomainDirIdBlock(const WSVectorDataStorage* parent, int nvectors, VectorDataArray *array_data) :
    EVf_Section(EVf_Domain_Dir_ID),
    num_vectors(nvectors),
    vda(array_data),
    Parent(parent)
{
    // Intentionally left blank
    if (WSFileDomainDirIdBlock::debug == -1) {
        char *envVar = getenv("WSFileDomainDirIdBlock");
        WSFileDomainDirIdBlock::debug = (envVar != NULL) ? 1 : 0;
    }
}

// ---------------------------------------------------------------------------

WSFileDomainDirIdBlock::~WSFileDomainDirIdBlock()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

int WSFileDomainDirIdBlock::FlexRead()
{
    int bytes_read = 0;
    EVf_Section::FlexRead();  // read flex file section header
    IntArray *int_vda = (IntArray*)vda;
    bytes_read += FLReadInt32(num_vectors);  // read number of domain direction ids
    int_vda->PreSize(num_vectors);
    int* int_array = int_vda->GetArray();
    bytes_read += FLReadInt32Array(int_array, num_vectors);  // read num domain direction ids from the file
    if (WSFileDomainDirIdBlock::debug) DebugDump(stdout, 1);
    return (TRUE);
}

// ---------------------------------------------------------------------------

int WSFileDomainDirIdBlock::FlexWrite()
{
    int bytes_written = 0;
    EVf_Section::FlexWrite();  // write flex file section header
    if (WSFileDomainDirIdBlock::debug) DebugDump(stdout, 2);
    bytes_written += FLWriteInt32(num_vectors);  // write the number of domain direction ids
    IntArray *int_vda = (IntArray*)vda;
    int* int_array = int_vda->GetArray();
    bytes_written += FLWriteInt32Array(int_array, num_vectors);  // write num domain direction ids to the file
    return (bytes_written);
}

// ---------------------------------------------------------------------------

void WSFileDomainDirIdBlock::DebugDump(FILE *file, unsigned int indent) const
{
#if defined(BuildDebugDump)
    indent = indent;
    if (file != NULL) {
        fprintf (file, "%sWSFileDomainDirIdBlock debug dump, num_vectors = %d, Parent = %p, Parent.DataRatio = %d\n", Indent(indent), num_vectors, Parent, (Parent != NULL) ? Parent->GetDataRatio() : -1);
        fprintf (file, "%sDump of domain direction vector data:", Indent(indent));
        DumpVectorDataArray(file, indent+1, num_vectors, vda);
        fprintf (file, "\n");
    }
#endif // defined(BuildDebugDump)
}

// ---------------------------------------------------------------------------

const char* WSFileDomainDirIdBlock::Id() const
{
    return "WSFileDomainDirIdBlock";
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

#endif //!defined(PATTERN_READER)
