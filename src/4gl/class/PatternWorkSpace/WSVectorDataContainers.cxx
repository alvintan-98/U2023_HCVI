/*************************************************************************

    Copyright:    (C) LTX 1989-1992. All rights Reserved

    Filename:    WSVectorDataContainers.cxx

    Purpose:
        Classes that are used to store the vector data.

    Debug Bits -
        WSBaseVectorContainer   -PATTERN_WS bit 10
        WSLevelsPinContainer    -PATTERN_WS bit 11
        WSWidNumContainer       -PATTERN_WS bit 12
        WSLabelsContainer       -PATTERN_WS bit 13
        WSCommentsContainer     -PATTERN_WS bit 14
        WSMicroInstContainer    -PATTERN_WS bit 15
        WSHeaderIdContainer     -PATTERN_WS bit 16
        WSPatSelContainer       -PATTERN_WS bit 17
	WSDirNumContainer	-PATTERN_WS bit 18

***************************************************************************/
#include <stdlib.h>
#include <string.h>
#include <memory.h>
#include <WSVectorDataContainers.hxx>
#include <ltxzip_obj.hxx>

#ifdef DO_SEMAPHORE_CHECKS
#define CHECK_SEM tr_check_shm_sem_c CheckSem (__FILE__, __LINE__)
#else
#define CHECK_SEM
#endif

const char* EndOfCommentData = "\1";

/* ------------------------------------- WSLevelsDataBits Class functions --------------------------------- */



    

/* ------------------------------------- WSLevelsPinContainer Class functions --------------------------------- */


    /****************************************************************************/
    /*  WSLevelsPinContainer   : default constructor                             */
    /****************************************************************************/

WSLevelsPinContainer::
WSLevelsPinContainer(int data_size, const ev_ShmDebugInfo &debugInfo): 
  /*shmptr*/ Int16Ptr(data_size, debugInfo) 

{

    ClearAllVectors(data_size/2);
}

    /****************************************************************************/
    /*  WSLevelsPinContainer   : copy constructor                                 */
    /****************************************************************************/

WSLevelsPinContainer::
WSLevelsPinContainer(const WSLevelsPinContainer &obj): 
  /*shmptr*/ Int16Ptr(obj)

{
}

#if defined(STAND_ALONE)
// The following are inlines for STAND_ALONE compile only, Caching is always 
// enabled for stand alone compile, thus we don't have to check to see if
// it is enabled to access the cache data.  This is being done to make the 
// STAND_ALONE compiler be as fast as possible.

int16* WSLevelsPinDataArray::GetPinData(int index) 
	{ return cache_ptrs[index]; }
#else
int16* WSLevelsPinDataArray::GetPinData(int index) 
	{ if (cache_ptrs != NULL) return cache_ptrs[index]; else 
		return (int16*)(WSLevelsPinDataArray::operator[](index)).dref(); }
#endif // defined(STAND_ALONE)

// This method is used as a replacement to GetPinData when speed is not an issue.
// When in random mode the cache is not enabled so this method is necessary.

int16* WSLevelsPinDataArray::GetPinDataDref(int index) 
         { return (int16*)(WSLevelsPinDataArray::operator[](index)).dref(); }


/****************************************************************************/
    /*  WSLevelsPinContainer   : Resize                                 */
/****************************************************************************/

#if !defined(STAND_ALONE)

int WSLevelsPinContainer::
Resize(int vector_index, int step_size,
       const ev_ShmDebugInfo &debugInfo)
#else
int WSLevelsPinContainer::
Resize(int vector_index, int step_size, int osize, 
       const ev_ShmDebugInfo &debugInfo)

#endif // !defined(STAND_ALONE)

{
#if !defined(STAND_ALONE)
  int num_elements = GetNumElements();
#else
  int num_elements = osize/2;
#endif // !defined(STAND_ALONE)
  if (vector_index > num_elements)
    {
      // increment size of container by on 256 element steps
      int new_ne = ((vector_index +1)/(step_size) +1)*step_size;
      realloc(new_ne*2, debugInfo);
      return new_ne;
    }

  return FALSE;
}


    /****************************************************************************/
    /*  WSLevelsPinContainer   :  Destructor                                             */
    /****************************************************************************/

WSLevelsPinContainer::
~WSLevelsPinContainer()

{
}

    /****************************************************************************/

    /****************************************************************************/
    /*  ClearAllVectors   : Clears all Vectors to a value of 0                    */
    /****************************************************************************/

void WSLevelsPinContainer::
ClearAllVectors( int num_elements)

{
    int size = num_elements*2;
    if (size > 0) 
        {
        /*char*/ int16 *pin_data = /*(char*)*/ dref();
        (void)memset(pin_data, '\0', size);
        }
}
    /****************************************************************************/
    /*  GetVectorData     : Returns the int16 that represents the specfied vector*/ 
    /****************************************************************************/

int16 WSLevelsPinContainer::
GetVectorData(int index)

{
    int16 *pin_data = /*(int16*)*/ dref();
    return pin_data[index];
}

	    
    /****************************************************************************/
    /*  SetVectorData     : Sets the data at index to data                      */ 
    /****************************************************************************/

void WSLevelsPinContainer::
SetVectorData(int index, int16 data)

{
    int16 *pin_data = /*(int16*)*/ dref();
    pin_data[index] = data;
}


#if !defined(STAND_ALONE)

    /****************************************************************************/
    /*  DebugDump : Display pin data                                       */ 
    /****************************************************************************/
void WSLevelsPinContainer::
DebugDump (int block_index, FILE *file, int indent) const
    
{
	//TR_DEBUG0(PATTERN_WS,BIT_11,0,"ENTER DebugDump ()");
    char out_line[530];
    char temp[530];
    fprintf (file, "%sPin[%d] =",EV_NS(BaseSharedObject::Indent(indent)), block_index);
    ::strcpy(out_line, "");
    int16 *pin_data = /*(int16*)*/ dref();
    int size = GetNumElements();
    for (int index = 0; index < size; index++)
        {
        int data = pin_data[index];
        snprintf (temp, sizeof(temp), " %08X %s", data, EV_NS(out_line));
        ::strcpy (out_line, temp);
        }
    fprintf (file, "%s\n", EV_NS(out_line));
	//TR_DEBUG0(PATTERN_WS,BIT_11,0,"EXIT DebugDump ()");
}

#endif // !defined(STAND_ALONE)


/* ------------------------------------- WSLevelsPinDataArray Class functions --------------------------------- */

    /****************************************************************************/
    /*  WSLevelsPinDataArray     : constructor                                    */    
    /****************************************************************************/
#if !defined(STAND_ALONE)

WSLevelsPinDataArray::
WSLevelsPinDataArray(const ev_ShmDebugInfo &debugInfo, int step_size, int start_size) : 
  ShmptrArray(debugInfo, step_size, start_size), 
  cache_ptrs(NULL)

#else
WSLevelsPinDataArray::
WSLevelsPinDataArray(const ev_ShmDebugInfo &debugInfo, int step_size, int start_size) : 
  ShmptrArray(debugInfo, step_size, start_size), 
  cache_ptrs(NULL),
  data_sizes(debugInfo, 0, step_size, start_size)

#endif // !defined(STAND_ALONE)

{
}

    /****************************************************************************/
    /*  WSLevelsPinDataArray     : copy constructor                                */
    /****************************************************************************/

#if !defined(STAND_ALONE)

WSLevelsPinDataArray::
WSLevelsPinDataArray(const WSLevelsPinDataArray &obj, const ev_ShmDebugInfo &debugInfo) : 
  ShmptrArray(obj,debugInfo), 
  cache_ptrs(NULL)
#else
WSLevelsPinDataArray::
WSLevelsPinDataArray(const WSLevelsPinDataArray &obj, const ev_ShmDebugInfo &debugInfo) : 
  ShmptrArray(obj,debugInfo), 
  cache_ptrs(NULL),
  data_sizes(debugInfo, 0)

#endif // !defined(STAND_ALONE)
{
}

    /****************************************************************************/
    /*  WSLevelsPinDataArray     : destructor                                    */
    /****************************************************************************/
WSLevelsPinDataArray::
~WSLevelsPinDataArray()

{
    DisableCache();
}

    /****************************************************************************/
    /*  WSLevelsPinDataArray     : ClearContainers                                    */
    /*              free up all the WSLevelsPinContainer memory that this array is pointing to */
    /****************************************************************************/
void WSLevelsPinDataArray::
ClearContainers()
    
{
    int size = GetSize();
    for (int index = 0; index < size; index++) 
       if (!(*this)[index].IsNull())
          (*this)[index].free();  //  this is free from Shared Memory
}

void WSLevelsPinDataArray::
EnableCache()

{
    int size = GetSize();
    if (size == 0) return;

    if (cache_ptrs) delete[] cache_ptrs;
    cache_ptrs = new int16*[size];  
    for (int index = 0; index < size; index++) 
        cache_ptrs[index] = (int16*)(*this)[index].dref();
}

void WSLevelsPinDataArray::
DisableCache()

{
    if (cache_ptrs) delete [] cache_ptrs;
    cache_ptrs = NULL;
}

#if !defined(STAND_ALONE)
    /****************************************************************************/
    /*  DebugDump : Display pin data                                       */ 
    /****************************************************************************/
void WSLevelsPinDataArray::
DebugDump (int block_index, FILE *file, int indent) const
    
{
	//TR_DEBUG0(PATTERN_WS,BIT_11,0,"ENTER DebugDump ()");
    WSLevelsPinContainer levels_container;
    WSLevelsPinDataArray *kludge = (WSLevelsPinDataArray*)this;
    for (int index = 0; index < GetSize(); index++) 
        {
        if (!(*kludge)[index].IsNull()) 
            {
		levels_container = *(WSLevelsPinContainer*)(((*kludge)[index]).dref());
            levels_container.DebugDump(block_index, file, indent);}
		    
        }
	//TR_DEBUG0(PATTERN_WS,BIT_11,0,"EXIT DebugDump ()");
}

#endif // !defined(STAND_ALONE)

    
/* ------------------------------------- WSWidNumDataArray Class functions --------------------------------- */

    /****************************************************************************/
    /*  WSWidNumDataArray   : default constructor                                     */
    /****************************************************************************/

WSWidNumDataArray::
WSWidNumDataArray(const ev_ShmDebugInfo &debugInfo, int default_value, int step_size, int start_size): VectorDataArray(debugInfo, default_value, step_size, start_size)

{
	//TR_DEBUG0(PATTERN_WS,BIT_12,0,"ENTER WSWidNumDataArray()");
	//TR_DEBUG0(PATTERN_WS,BIT_12,0,"EXIT WSWidNumDataArray()");
}

    /****************************************************************************/
    /*  WSWidNumDataArray   : copy constructor                                         */
    /****************************************************************************/

WSWidNumDataArray::
WSWidNumDataArray(const WSWidNumDataArray &obj, const ev_ShmDebugInfo &debugInfo): VectorDataArray(obj,debugInfo)

{
	//TR_DEBUG0(PATTERN_WS,BIT_12,0,"ENTER WSWidNumDataArray()");
	//TR_DEBUG0(PATTERN_WS,BIT_12,0,"EXIT WSWidNumDataArray()");
}

    /****************************************************************************/
    /*  WSWidNumDataArray   :  Destructor                                             */
    /****************************************************************************/

WSWidNumDataArray::
~WSWidNumDataArray()

{
	//TR_DEBUG0(PATTERN_WS,BIT_12,0,"ENTER ~WSWidNumDataArray()");
	//TR_DEBUG0(PATTERN_WS,BIT_12,0,"EXIT ~WSWidNumDataArray()");
}

    /****************************************************************************/
    /*  DebugDump : Display Wid number data                                  */ 
    /****************************************************************************/
void WSWidNumDataArray::
DebugDump (int block_index, FILE *file, int indent) const
    
{
	//TR_DEBUG0(PATTERN_WS,BIT_12,0,"ENTER DebugDump ()");
    fprintf (file, "%sBlock [%d] Wid Number\n", EV_NS(BaseSharedObject::Indent(indent)), block_index);
    WSWidNumDataArray *kludge = (WSWidNumDataArray *)this;
    for (int index = 0; index < GetSize(); index++) 
        {
        fprintf (file, "%sWidNum[%d], WID number = %d\n",
		 EV_NS(BaseSharedObject::Indent(indent)), index, (*kludge)[index]);
        }
	//TR_DEBUG0(PATTERN_WS,BIT_12,0,"EXIT DebugDump ()");
}


    
/* ------------------------------------- WSDirNumDataArray Class functions --------------------------------- */

    /****************************************************************************/
    /*  WSDirNumDataArray   : default constructor                                     */
    /****************************************************************************/

WSDirNumDataArray::
WSDirNumDataArray(const ev_ShmDebugInfo &debugInfo, int default_value, int step_size, int start_size): VectorDataArray(debugInfo, default_value, step_size, start_size)

{
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"ENTER WSDirNumDataArray()");
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"EXIT WSDirNumDataArray()");
}

    /****************************************************************************/
    /*  WSDirNumDataArray   : copy constructor                                         */
    /****************************************************************************/

WSDirNumDataArray::
WSDirNumDataArray(const WSDirNumDataArray &obj, const ev_ShmDebugInfo &debugInfo): VectorDataArray(obj,debugInfo)

{
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"ENTER WSDirNumDataArray()");
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"EXIT WSDirNumDataArray()");
}

    /****************************************************************************/
    /*  WSDirNumDataArray   :  Destructor                                             */
    /****************************************************************************/

WSDirNumDataArray::
~WSDirNumDataArray()

{
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"ENTER ~WSDirNumDataArray()");
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"EXIT ~WSDirNumDataArray()");
}

    /****************************************************************************/
    /*  DebugDump : Display Wid number data                                  */ 
    /****************************************************************************/
void WSDirNumDataArray::
DebugDump (int block_index, FILE *file, int indent) const
    
{
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"ENTER DebugDump ()");
    fprintf (file, "%sBlock [%d] Dir Ids\n", EV_NS(BaseSharedObject::Indent(indent)), block_index);
    WSDirNumDataArray *kludge = (WSDirNumDataArray *)this;
    for (int index = 0; index < GetSize(); index++) 
        {
        fprintf (file, "%sDirNum[%d], Dir number = %d\n",
		 EV_NS(BaseSharedObject::Indent(indent)), index, (*kludge)[index]);
        }
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"EXIT DebugDump ()");
}


/* ------------------------------------- WSLabelsContainer Class functions --------------------------------- */

    /****************************************************************************/
    /*  WSLabelsContainer   : default constructor                                 */
    /****************************************************************************/

WSLabelsContainer::
WSLabelsContainer(const ev_ShmDebugInfo &debugInfo, int initial_value, int step_size, int start_size): IntArray(debugInfo, initial_value, step_size, start_size)

{
	//TR_DEBUG0(PATTERN_WS,BIT_13,0,"ENTER WSLabelsContainer()");
	//TR_DEBUG0(PATTERN_WS,BIT_13,0,"EXIT WSLabelsContainer()");
}

    /****************************************************************************/
    /*  WSLabelsContainer   : copy constructor                                         */
    /****************************************************************************/

WSLabelsContainer::
WSLabelsContainer(const WSLabelsContainer &obj, const ev_ShmDebugInfo &debugInfo): IntArray(obj,debugInfo)

{
	//TR_DEBUG0(PATTERN_WS,BIT_13,0,"ENTER WSLabelsContainer()");
	//TR_DEBUG0(PATTERN_WS,BIT_13,0,"EXIT WSLabelsContainer()");
}

    /****************************************************************************/
    /*  WSLabelsContainer   : copy constructor                                         */
    /****************************************************************************/

WSLabelsContainer::
WSLabelsContainer(const VectorLabelsData &obj, const ev_ShmDebugInfo &debugInfo): IntArray(debugInfo, -1, 1, obj.GetNumLabels())

{
	//TR_DEBUG0(PATTERN_WS,BIT_13,0,"ENTER WSLabelsContainer()");
    int *label_ids = GetArray();
    for (int index = 0; index < obj.GetNumLabels(); index++)
        label_ids[index] = obj[index];
	//TR_DEBUG0(PATTERN_WS,BIT_13,0,"EXIT WSLabelsContainer()");
}
    /****************************************************************************/
    /*  WSLabelsContainer   :  Destructor                                             */
    /****************************************************************************/

WSLabelsContainer::
~WSLabelsContainer()

{
	//TR_DEBUG0(PATTERN_WS,BIT_13,0,"ENTER ~WSLabelsContainer()");
	//TR_DEBUG0(PATTERN_WS,BIT_13,0,"EXIT ~WSLabelsContainer()");
}

    /****************************************************************************/
    /*  WSLabelsContainer   : copy constructor                                         */
    /****************************************************************************/

WSLabelsContainer &WSLabelsContainer::
operator=(const WSLabelsContainer &obj)

{
	//TR_DEBUG0(PATTERN_WS,BIT_13,0,"ENTER operator=()");
    IntArray::operator=(obj);
	//TR_DEBUG0(PATTERN_WS,BIT_13,0,"EXIT operator=()");
    return *this;
}

    /****************************************************************************/
    /*  SetLabelsData   : Set the labels data object                            */
    /****************************************************************************/

void WSLabelsContainer::
SetLabelsData(const VectorLabelsData &label_data)

{
	//TR_DEBUG0(PATTERN_WS,BIT_13,0,"ENTER SetLabelsData()");
    Zap();
    PreSize(label_data.GetNumLabels()-1);
    int *label_ids = GetArray();
    for (int index = 0; index < label_data.GetNumLabels(); index++)
        label_ids[index] = label_data[index];
	//TR_DEBUG0(PATTERN_WS,BIT_13,0,"EXIT SetLabelsData()");
}

    /****************************************************************************/
    /*  GetLabelsData   : Get the labels data object                            */
    /****************************************************************************/

int WSLabelsContainer::
GetLabelsData(VectorLabelsData &labels) const

{
	//TR_DEBUG0(PATTERN_WS,BIT_13,0,"ENTER GetLabelsData()");
    int size = LargestDefined();
    labels.RemoveLabelIds();
    labels.PreSize(size);
    int *label_ids = GetArray();
    for (int index = 0; index < size +1; index++)
        labels.AddLabelId(label_ids[index]);
	//TR_DEBUG0(PATTERN_WS,BIT_13,0,"EXIT GetLabelsData()");
    return (0);
}


    /****************************************************************************/
    /*  DebugDump : Display Labels Index Data                              */ 
    /****************************************************************************/
void WSLabelsContainer::
DebugDump (int block_index, FILE *file, int indent) const
    
{
	//TR_DEBUG0(PATTERN_WS,BIT_13,0,"ENTER DebugDump ()");
    int size = GetSize();
    fprintf (file, "%sBlock [%d] Labels, num_labels = %d\n",EV_NS(BaseSharedObject::Indent(indent)), block_index, size);
    fprintf (file, "%sLabel ids = ", EV_NS(BaseSharedObject::Indent(indent)));
    for (int index = 0; index < size; index++)
        fprintf (file, "%d, ", (*this)[index]);
    fprintf (file, "\n");        
	//TR_DEBUG0(PATTERN_WS,BIT_13,0,"EXIT DebugDump ()");
}



/* ------------------------------------- WSLabelsDataArray Class functions --------------------------------- */

    /****************************************************************************/
    /*  WSLabelsDataArray     : constructor                                    */
    /****************************************************************************/
WSLabelsDataArray::
WSLabelsDataArray(const ev_ShmDebugInfo &debugInfo, int step_size, int start_size) : ShmptrArray(debugInfo, step_size, start_size)

{
	//TR_DEBUG0(PATTERN_WS,BIT_11,0,"ENTER WSLabelsDataArray()");
	//TR_DEBUG0(PATTERN_WS,BIT_11,0,"EXIT WSLabelsDataArray()");
}

    /****************************************************************************/
    /*  WSLabelsDataArray     : copy constructor                                */
    /****************************************************************************/
WSLabelsDataArray::
WSLabelsDataArray(const WSLabelsDataArray &obj, const ev_ShmDebugInfo &debugInfo) : ShmptrArray(obj,debugInfo)

{
	//TR_DEBUG0(PATTERN_WS,BIT_11,0,"ENTER WSLabelsDataArray(WSLabelsDataArray&)");
	//TR_DEBUG0(PATTERN_WS,BIT_11,0,"EXIT WSLabelsDataArray(WSLabelsDataArray&)");
}

    /****************************************************************************/
    /*  WSLabelsDataArray     : destructor                                    */
    /****************************************************************************/
WSLabelsDataArray::
~WSLabelsDataArray()

{
	//TR_DEBUG0(PATTERN_WS,BIT_11,0,"ENTER ~WSLabelsDataArray()");
	//TR_DEBUG0(PATTERN_WS,BIT_11,0,"EXIT ~WSLabelsDataArray()");
}

    /****************************************************************************/
    /*  WSLabelsDataArray     : ClearContainers                                    */
    /*             remove all the WSLabelsContainer memory that this array is pointing to */
    /****************************************************************************/
void WSLabelsDataArray::
ClearContainers()

{
    WSLabelsContainer *label_container = NULL;
    for (int index =0; index < GetSize(); index++) 
        {
        label_container = (WSLabelsContainer*)(*this)[index].dref();
        if (label_container != NULL)
            delete (label_container);
        }
}

    /****************************************************************************/
    /*  DebugDump : Display labels data                                  */ 
    /****************************************************************************/
void WSLabelsDataArray::
DebugDump (int block_index, FILE *file, int indent) const
    
{
	//TR_DEBUG0(PATTERN_WS,BIT_12,0,"ENTER DebugDump ()");
    fprintf (file, "%sBlock [%d] Labels Number\n", EV_NS(BaseSharedObject::Indent(indent)), block_index);
    WSLabelsContainer *label_container=NULL;
    WSLabelsDataArray *kludge = (WSLabelsDataArray*)this;
    for (int index = 0; index < GetSize(); index++) 
        {
        label_container = (WSLabelsContainer*)(*kludge)[index].dref();
        if (label_container != NULL) 
            {
            fprintf (file, "%sLabel[%d], ",
		     EV_NS(BaseSharedObject::Indent(indent)), index);
            label_container->DebugDump(block_index, file, indent);
            }
        }
	//TR_DEBUG0(PATTERN_WS,BIT_12,0,"EXIT DebugDump ()");
}


/* ------------------------------------- WSCommentContainer Class functions --------------------------------- */

    /****************************************************************************/
    /*  WSCommentContainer   : default constructor                                 */
    /****************************************************************************/

WSCommentContainer::
WSCommentContainer()

{
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"ENTER WSCommentContainer()");
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"EXIT WSCommentContainer()");
}
    /****************************************************************************/
    /*  WSCommentContainer   : constructor                                             */
    /****************************************************************************/

#if !defined(STAND_ALONE)
WSCommentContainer::
WSCommentContainer(const char* text, EV_VectorCommentType type,
		   const ev_ShmDebugInfo &debugInfo)
#else
WSCommentContainer::
WSCommentContainer(const char* text, EV_VectorCommentType type,
		   const ev_ShmDebugInfo &debugInfo): memsize(strlen(text)+2)

#endif // !defined(STAND_ALONE)

{
    char buf[CMT_BUF_SIZ];
    boolean malloced=FALSE;
    char *text_buf = buf;
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"ENTER WSCommentContainer()");
 
    if (strlen(text) + 1 >= CMT_BUF_SIZ) //account for the storing of type as well
        {
        text_buf = new char[strlen(text)+2];
        malloced=TRUE;
        }
     
    (void)sprintf(text_buf, "%c%s", (char)type, EV_NS(text));
    FillString(text_buf, debugInfo);

    if (malloced)
        delete[] text_buf;
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"EXIT WSCommentContainer()");
}

    /****************************************************************************/
    /*  WSCommentContainer   : copy constructor                                         */
    /****************************************************************************/

WSCommentContainer::
WSCommentContainer(const WSCommentContainer &obj) : CharPtr(obj) /*shmptr(obj)*/

{
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"ENTER WSCommentContainer()");
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"EXIT WSCommentContainer()");
}

    /****************************************************************************/
    /*  WSCommentContainer   : copy constructor                                         */
    /****************************************************************************/

WSCommentContainer::
WSCommentContainer(const VectorCommentData &obj, const ev_ShmDebugInfo &debugInfo)

{
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"ENTER WSCommentContainer()");
    SetContainerContent(obj, debugInfo);
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"EXIT WSCommentContainer()");
}

    /****************************************************************************/
    /*  WSCommentContainer   :  Destructor                                             */
    /****************************************************************************/

WSCommentContainer::
~WSCommentContainer()

{
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"ENTER ~WSCommentContainer()");
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"EXIT ~WSCommentContainer()");
}


void WSCommentContainer::
FillString(const char *text_buf, const ev_ShmDebugInfo &debugInfo)
{
    int curr_size=0;
    if ((curr_size = get_size()) <= strlen(text_buf)) 
        {
        if (curr_size != 0)
            free();
        malloc(strlen(text_buf) + 1, debugInfo);
        }
    (void)::strcpy((char*)dref(), text_buf);
}
 
void WSCommentContainer::
SetContainerContent(const VectorCommentData &obj, const ev_ShmDebugInfo &debugInfo)
{
    bool new_type_b = false;
    int buf_size = 2;                                          // 1 for comment type and 1 for the \0
    int num_comments = obj.GetNumComments();
    if (obj.GetTypeType() & 0xfffffff0)                        // Type is address ==> new type
        new_type_b = true;

    int index = 0;
    for (index = 0; index < num_comments; index++)         // get the size of the comment buffer
        {
        const char* comment = obj.GetCommentText(index);
        buf_size += strlen(comment) + 1;                       // 1 for the end of comment character
	}
    buf_size++;
    
    char *text_buf = (char*)::malloc(buf_size);
    text_buf[0] = (char)obj.GetCommentType();
    if (new_type_b)
        text_buf[0] |= 0x80;
    text_buf[1] = '\0';

    for (index = 0; index < obj.GetNumComments(); index++)
        {
	const char* comment_text = obj.GetCommentText(index);
	int comment_len = strlen(comment_text);
	::strcat(text_buf, comment_text);
        if (new_type_b) {
           char type[2];
           if (index == (obj.GetNumComments() - 1))
                type[0] = 0x80;
           else {
                type[0] = obj.GetCommentType(index+1);
                type[0] |= 0x80;
           }
           type[1] = '\0';
           ::strcat(text_buf, type);
        }
        else
           ::strcat(text_buf, EndOfCommentData);
        }
    text_buf[buf_size -1] = '\0'; //get rid of the last newline
    FillString(text_buf, debugInfo);
    ::free(text_buf);
}

    /****************************************************************************/
    /*  SetCommentsData   : Set the labels data object                            */
    /****************************************************************************/

void WSCommentContainer::
SetCommentData(const VectorCommentData &comment_data,
	       const ev_ShmDebugInfo &debugInfo)

{
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"ENTER SetCommentData()");
    SetContainerContent(comment_data, debugInfo);
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"EXIT SetCommentData()");
}

    /****************************************************************************/
    /*  GetCommentsData : Fill the VectorCommentData object from the container  */
    /****************************************************************************/

int WSCommentContainer::
GetCommentData(VectorCommentData &comment_data) const 

{
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"ENTER GetCommentData()");
    char *text=(char*)dref();
    if (text == NULL)
        return 0;

    char *comment_text=strdup(text);
    comment_data.RemoveComments();
    bool new_type_b = false;
    if (comment_text[0] & 0x80)
       new_type_b = true;

    if (!new_type_b) {
        comment_data.ChangeCommentType((EV_VectorCommentType)comment_text[0]);
        char *token=NULL;
        char* l;
        if ((token = strtok_r(&comment_text[1], EndOfCommentData, &l)) != NULL)
            {
            comment_data.AddComment(token, TRUE);
            while ((token = strtok_r(NULL, EndOfCommentData, &l)) != NULL)
                comment_data.AddComment(token, TRUE);
            }
    }
    else {
        int index1 = 0;

        char type = comment_text[index1++] & 0x0f;
	char* str = &(comment_text[index1]);
        while (comment_text[index1] != '\0') 
	  {
            if (comment_text[index1] & 0x80) 
	      {
		char new_type_c = comment_text[index1] & 0x0f;
                comment_text[index1] = '\0';
                comment_data.AddComment(str, TRUE, (EV_VectorCommentType)type);
		type = new_type_c;
		str = &(comment_text[index1+1]);
	      }
            index1++;
	  }
    }
    ::free(comment_text);
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"EXIT GetCommentData()");
    return(0);
}

    /****************************************************************************/
    /*  DebugDump : Display Comment Data                              */ 
    /****************************************************************************/
void WSCommentContainer::
DebugDump (int block_index, FILE *file, int indent) const
    
{
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"ENTER DebugDump ()");
    char *text=(char*)dref();
    fprintf (file, "%sBlock[%d]\n",EV_NS(BaseSharedObject::Indent(indent)), block_index);
            
    fprintf (file, "%scomment type = %d, comment = %s.\n", EV_NS(BaseSharedObject::Indent(indent)), (EV_VectorCommentType)text[0], EV_NS(&text[1]));
    fprintf (file, "\n");
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"EXIT DebugDump ()");
}

const char* WSCommentContainer::
GetContent() const 
{ 
  return (char*)dref(); 
}

/* ------------------------------------- WSCommentDataArray Class functions --------------------------------- */

    /****************************************************************************/
    /*  WSCommentDataArray   : constructor                                 */
    /****************************************************************************/

WSCommentDataArray::
WSCommentDataArray(const ev_ShmDebugInfo &debugInfo, int step_size, int start_size): ShmptrArray(debugInfo, step_size, start_size)

{
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"ENTER WSCommentDataArray()");
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"EXIT WSCommentDataArray()");
}

    /****************************************************************************/
    /*  WSCommentDataArray   : copy constructor                                         */
    /****************************************************************************/

WSCommentDataArray::
WSCommentDataArray(const WSCommentDataArray &obj, const ev_ShmDebugInfo &debugInfo): ShmptrArray(obj,debugInfo)

{
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"ENTER WSCommentDataArray()");
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"EXIT WSCommentDataArray()");
}

    /****************************************************************************/
    /*  WSCommentDataArray   :  destructor                                             */
    /****************************************************************************/

WSCommentDataArray::
~WSCommentDataArray()

{
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"ENTER ~WSCommentDataArray()");
	//TR_DEBUG0(PATTERN_WS,BIT_14,0,"EXIT ~WSCommentDataArray()");
}

    /****************************************************************************/
    /*  WSCommentDataArray     : ClearContainers                                    */
    /*             remove all the WSCommentContainer memory that this array is pointing to */
    /****************************************************************************/
void WSCommentDataArray::
ClearContainers()
    
{
    int size = GetSize();
    for (int index = 0; index < size; index++)
        if (!(*this)[index].IsNull())
            (*this)[index].free();
}

    /****************************************************************************/
    /*  DebugDump : Display comment data                                  */ 
    /****************************************************************************/
void WSCommentDataArray::
DebugDump (int block_index, FILE *file, int indent) const
    
{
	//TR_DEBUG0(PATTERN_WS,BIT_12,0,"ENTER DebugDump ()");
    fprintf (file, "%sBlock [%d] Comment\n", EV_NS(BaseSharedObject::Indent(indent)), block_index);
    WSCommentContainer *comment_container = NULL;
    WSCommentDataArray *kludge = (WSCommentDataArray*)this;
    for (int index = 0; index < GetSize(); index++) 
        {
        comment_container = (WSCommentContainer*)((*kludge)[index].dref());
        if (comment_container != NULL) 
            {
            fprintf (file, "%sLabel[%d], ",
		     EV_NS(BaseSharedObject::Indent(indent)), index);
            comment_container->DebugDump(block_index, file, indent);
            }
        }
	//TR_DEBUG0(PATTERN_WS,BIT_12,0,"EXIT DebugDump ()");
}


/* ------------------------------------- WSMicroInstDataArray Class functions --------------------------------- */

    /****************************************************************************/
    /*  WSMicroInstDataArray   : default constructor                                     */
    /****************************************************************************/

WSMicroInstDataArray::
WSMicroInstDataArray(const ev_ShmDebugInfo &debugInfo, int default_id, int step_size, int start_size) : VectorDataArray(debugInfo, default_id, step_size, start_size)
                
{
	//TR_DEBUG0(PATTERN_WS,BIT_15,0,"ENTER WSMicroInstDataArray()");
	//TR_DEBUG0(PATTERN_WS,BIT_15,0,"EXIT WSMicroInstDataArray()");
}


    /****************************************************************************/
    /*  WSMicroInstDataArray   : copy constructor                                         */
    /****************************************************************************/

WSMicroInstDataArray::
WSMicroInstDataArray(const WSMicroInstDataArray &obj, const ev_ShmDebugInfo &debugInfo): VectorDataArray(obj,debugInfo) 

{
	//TR_DEBUG0(PATTERN_WS,BIT_15,0,"ENTER WSMicroInstDataArray()");
	//TR_DEBUG0(PATTERN_WS,BIT_15,0,"EXIT WSMicroInstDataArray()");
}

    /****************************************************************************/
    /*  WSMicroInstDataArray   :  Destructor                                             */
    /****************************************************************************/

WSMicroInstDataArray::
~WSMicroInstDataArray()

{
}

    /****************************************************************************/
    /*  DebugDump : Display Micro Instruction Id Data                              */ 
    /****************************************************************************/
void WSMicroInstDataArray::
DebugDump (int block_index, FILE *file, int indent) const
    
{
	//TR_DEBUG0(PATTERN_WS,BIT_15,0,"ENTER DebugDump ()");
    fprintf (file, "%sBlock [%d] MicroInst Id\n", EV_NS(BaseSharedObject::Indent(indent)), block_index);
    WSMicroInstDataArray *kludge = (WSMicroInstDataArray*)this;
    for (int index = 0; index < GetSize(); index++) 
        {
        fprintf (file, "%sMicroInst[%d], MicroInst Id = %d\n",
		 EV_NS(BaseSharedObject::Indent(indent)), index, (*kludge)[index]);
        }
	//TR_DEBUG0(PATTERN_WS,BIT_15,0,"EXIT DebugDump ()");
}



// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Class   : WSBlockInstrumentDataArray
// Purpose : To manage block specific instrument data array.
// ---------------------------------------------------------------------------

WSBlockInstrumentDataArray::
WSBlockInstrumentDataArray(const ev_ShmDebugInfo &debugInfo) :
    ShmptrArray(debugInfo, 16, 0),
    BlockInstrumentDataArrayAllocated(debugInfo, 0, 16, 0),
    BlockInstrumentDataArraySize(debugInfo, 0, 16, 0),
    BlockInstrumentDataArrayMode(debugInfo, EVf_DefaultWriteMode, 16, 0)
{
    // Intentionally kept blank
}

// ---------------------------------------------------------------------------

WSBlockInstrumentDataArray::
~WSBlockInstrumentDataArray()
{
    ClearContainers();
}

// ---------------------------------------------------------------------------

void WSBlockInstrumentDataArray::
ClearContainers()
{
    // Free memory allocated under BlockInstrumentDataArray (*this)
    int numInstrumentData = (*this).LargestDefined() + 1;
    for (int index = 0; index < numInstrumentData; index++) {
        (*this)[index].free();
        BlockInstrumentDataArrayAllocated[index] = 0;
        BlockInstrumentDataArraySize[index] = 0;
        BlockInstrumentDataArrayMode[index] = EVf_DefaultWriteMode;
    }
    BlockInstrumentDataArrayAllocated.Zap();
    BlockInstrumentDataArraySize.Zap();
    BlockInstrumentDataArrayMode.Zap();
}

// ---------------------------------------------------------------------------

// -------------------------------------------------------------------------
// Set the size bytes of memory for the index BlockInstrumentData.
// It also defines the compression mode (EVf_WriteMode) to use for the BlockInstrumentData.
// If the memory was allocated for the index, it gets resized to the new size.
// Returns the change in size allocated (in case memory got reallocated).
// Note: Use GetInstrumentData(index) to get the data blob.
//       Use GetDataSize(index) to get the size of data blob.
//       Use GetDataBytesAllocated(index) to get the number of bytes allocated for the data blob.
//       Use GetDataMode(index) to get the compression mode of data blob.
// -------------------------------------------------------------------------
int WSBlockInstrumentDataArray::
AllocateInstrumentData(int index, int size, int mode)
{
    int changeInSize = 0;
    if ((index >= 0) && (size > 0)) {
        int blockInstDataSize = BlockInstrumentDataArrayAllocated[index];
        if (blockInstDataSize == 0) {
            // Allocate the memory
            (*this)[index].malloc(size, BASE_SHMINFO);
            BlockInstrumentDataArrayAllocated[index] = size;
            changeInSize = size;
        }
        else if (blockInstDataSize != size) {
            // Presize the memory
            (*this)[index].realloc(size, BASE_SHMINFO);
            BlockInstrumentDataArrayAllocated[index] = size;
            changeInSize = (size - blockInstDataSize);
        }
	BlockInstrumentDataArrayMode[index] = mode;
    }
    return (changeInSize);
}

// ---------------------------------------------------------------------------

// -------------------------------------------------------------------------
// This method return BlockInstrumentData blob for the given data index.
// Caller is responsible for providing large enought buffer to store the block data blob information.
// The compressData flag identifies whether the blob data should be returned in LTXC proprietary zip format or uncompressed.
// Returns the number of data (bytes) returned in the buffer.
// Returns -1 (as error), for invalid block number or data index or buffer_size.
// Note: Normally called after AllocateInstrumentData(index, size, mode).
// -------------------------------------------------------------------------
int WSBlockInstrumentDataArray::
GetInstrumentData(int index, void* buffer, int buffer_size, bool compressData) const
{
    int tsDataSize = 0;
    if ((index >= 0) && (index < GetSize()) && (GetDataBytesAllocated(index) > 0)) {
	WSBlockInstrumentDataArray* non_const_this = (WSBlockInstrumentDataArray*)this;
        void* blockInstrumentDataPtr = (*non_const_this)[index].dref();
        if (blockInstrumentDataPtr != NULL) {
            int blockInstDataSize = BlockInstrumentDataArraySize[index];
            if (compressData == true) {
                static ltxzip ltx_zip;
                int compressed_size = 0;
                ltx_byte *compressed_data = NULL;
                // compress the data
                ltx_zip.make_packet (blockInstDataSize, (ltx_char *)blockInstrumentDataPtr, compressed_size, compressed_data);
                if (compressed_size > buffer_size) {
                    // Error: Input buffer not large enougth to return compressed data
                    return (-1);
                }
                tsDataSize = compressed_size;
                memcpy(buffer, compressed_data, compressed_size);
            }
            else {
                if (blockInstDataSize > buffer_size) {
                    // Error: Input buffer not large enougth to return uncompressed data
                    return (-1);
                }
                tsDataSize = blockInstDataSize;
                memcpy(buffer, blockInstrumentDataPtr, blockInstDataSize);
            }
        }
    }
    return (tsDataSize);
}

// -------------------------------------------------------------------------
// This method copies the data in the buffer into the specified BlockInstrumentData.
// The BlockInstrumentData has to be allocated and be big enough to contain the
// specified buffer. The return status will be true on success and false if there
// is an error.
// -------------------------------------------------------------------------
bool WSBlockInstrumentDataArray::
SetInstrumentData(int index, void* buffer, int buffer_size)
{
    bool status = false;
    if ((index >= 0) && (index < GetSize()) && (GetDataBytesAllocated(index) > 0)) {
	WSBlockInstrumentDataArray* non_const_this = (WSBlockInstrumentDataArray*)this;
        void* blockInstrumentDataPtr = (*non_const_this)[index].dref();
	int blockInstDataAllocated = BlockInstrumentDataArrayAllocated[index];
        if (blockInstrumentDataPtr != NULL && buffer_size <= blockInstDataAllocated) {
	    memcpy(blockInstrumentDataPtr, buffer, buffer_size);
	    status = true;
	    BlockInstrumentDataArraySize[index]= buffer_size;
	}
    }
    return status;
}


// ---------------------------------------------------------------------------

// -------------------------------------------------------------------------
// Return the size of the index BlockInstrumentData.
// Return value is 0, for invalid index and if there is no allocation made.
// -------------------------------------------------------------------------
int WSBlockInstrumentDataArray::
GetDataSize(int index) const
{
    int blockInstDataSize = 0;
    if ((index >= 0) && (index < BlockInstrumentDataArraySize.GetSize())) {
        blockInstDataSize = BlockInstrumentDataArraySize[index];
    }
    return (blockInstDataSize);
}

// -------------------------------------------------------------------------
// Return the number of bytes allocated of the index BlockInstrumentData.
// Return value is 0, for invalid index and if there is no allocation made.
// -------------------------------------------------------------------------
int WSBlockInstrumentDataArray::
GetDataBytesAllocated(int index) const
{
    int blockInstDataSizeAllocated = 0;
    if ((index >= 0) && (index < BlockInstrumentDataArrayAllocated.GetSize())) {
        blockInstDataSizeAllocated = BlockInstrumentDataArrayAllocated[index];
    }
    return (blockInstDataSizeAllocated);
}


// ---------------------------------------------------------------------------

// -------------------------------------------------------------------------
// Return the compression mode of the index BlockInstrumentData.
// Return value 0 = EVf_WriteNormal, 1 = EVf_WriteCompressed (EVf_DefaultWriteMode), 2 = EVf_ltxzipCompressed.
// Return value is 1, for invalid index and if there is no allocation made.
// -------------------------------------------------------------------------
int WSBlockInstrumentDataArray::
GetDataMode(int index) const
{
    int blockCompressionMode = 0;
    if ((index >= 0) && (index < BlockInstrumentDataArrayMode.GetSize())) {
        blockCompressionMode = BlockInstrumentDataArrayMode[index];
    }
    return (blockCompressionMode);
}

// -------------------------------------------------------------------------
// Return the number of elements in BlockInstrumentDataArraySize.
// Used by reading the contents from pattern file.
// -------------------------------------------------------------------------
int WSBlockInstrumentDataArray::
GetNumSizeElements() const
{
    return (BlockInstrumentDataArraySize.LargestDefined() + 1);
}

// ------------------ WSGwidDataArray Class functions -------------//

/****************************************************************************/
/*  WSGwidDataArray   : default constructor                                 */
/****************************************************************************/
WSGwidDataArray::WSGwidDataArray(const ev_ShmDebugInfo &debugInfo, int default_value, int step_size, int start_size) :
    VectorDataArray(debugInfo, default_value, step_size, start_size)
{
    //TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER WSGwidDataArray()");
    //TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT WSGwidDataArray()");
}

/****************************************************************************/
/*  WSGwidDataArray   : copy constructor                                    */
/****************************************************************************/
WSGwidDataArray::WSGwidDataArray(const WSGwidDataArray &obj, const ev_ShmDebugInfo &debugInfo) :
    VectorDataArray(obj,debugInfo)
{
    //TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER WSGwidDataArray(other)");
    //TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT WSGwidDataArray(other)");
}


/****************************************************************************/
/*  WSGwidDataArray   : destructor                                          */
/****************************************************************************/
WSGwidDataArray::~WSGwidDataArray()
{
}


/****************************************************************************/
/*  DebugDump : Display Global Waveform Id Data                             */
/****************************************************************************/
void WSGwidDataArray::DebugDump(int block_index, FILE *file, int indent) const
{
    //TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER DebugDump ()");
    fprintf(file, "%sBlock [%d] PatternSelect Id\n", EV_NS(BaseSharedObject::Indent(indent)), block_index);
    WSGwidDataArray *kludge = (WSGwidDataArray*)this;
    for ( int index = 0; index < GetSize(); index++ ) {
        fprintf(file, "%sGWID[%4d], GWID Id = %d\n", EV_NS(BaseSharedObject::Indent(indent)), index, (*kludge)[index]);
    }
}

// ------------------ WSPatSelDataArray Class functions -------------//

/****************************************************************************/
/*  WSPatSelDataArray   : default constructor                               */
/****************************************************************************/
WSPatSelDataArray::WSPatSelDataArray(const ev_ShmDebugInfo &debugInfo, int default_value, int step_size, int start_size) :
		VectorDataArray(debugInfo, default_value, step_size, start_size)
{
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER WSPatSelDataArray()");
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT WSPatSelDataArray()");
}

/****************************************************************************/
/*  WSPatSelDataArray   : copy constructor                                 */
/****************************************************************************/
WSPatSelDataArray::WSPatSelDataArray(const WSPatSelDataArray &obj, const ev_ShmDebugInfo &debugInfo) :
		VectorDataArray(obj,debugInfo)
{
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER WSPatSelDataArray()");
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT WSPatSelDataArray()");
}


/****************************************************************************/
/*  WSPatSelDataArray   : destructor                                        */
/****************************************************************************/
WSPatSelDataArray::~WSPatSelDataArray()
{
}


/****************************************************************************/
/*  DebugDump : Display Micro Instruction Id Data                              */
/****************************************************************************/
void WSPatSelDataArray::DebugDump(int block_index, FILE *file, int indent) const
{
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER DebugDump ()");
	fprintf(file, "%sBlock [%d] PatternSelect Id\n", EV_NS(BaseSharedObject::Indent(indent)), block_index);
	WSPatSelDataArray *kludge = (WSPatSelDataArray*)this;
	for ( int index = 0; index < GetSize(); index++ ) {
		fprintf(file, "%sPatternSelect[%d], PatternSelect Id = %d\n",
				EV_NS(BaseSharedObject::Indent(indent)), index, (*kludge)[index]);
	}
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// class: WSDomainGwidDataArray
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

WSDomainGwidDataArray::
WSDomainGwidDataArray(const ev_ShmDebugInfo& debugInfo, int default_value, int step_size, int start_size) :
    VectorDataArray(debugInfo, default_value, step_size, start_size)
{
    // TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER WSDomainGwidDataArray()");
    // TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT  WSDomainGwidDataArray()");
}

// ---------------------------------------------------------------------------

WSDomainGwidDataArray::
WSDomainGwidDataArray(const WSDomainGwidDataArray& obj, const ev_ShmDebugInfo& debugInfo) :
    VectorDataArray(obj, debugInfo)
{
    // TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER WSDomainGwidDataArray()");
    // TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT  WSDomainGwidDataArray()");
}

// ---------------------------------------------------------------------------

WSDomainGwidDataArray::
~WSDomainGwidDataArray()
{
    // Intentionally left blank. Nothing special to be done here.
}

// ---------------------------------------------------------------------------

void WSDomainGwidDataArray::
DebugDump(int block_index, FILE *file, int indent) const
{
    // TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER DebugDump()");
    fprintf(file, "%sBlock [%d] Domain GWID\n", EV_NS(BaseSharedObject::Indent(indent)), block_index);
    WSDomainGwidDataArray *non_const_this = (WSDomainGwidDataArray*)this;
    for (int index = 0; index < GetSize(); ++index) {
        fprintf(file, "%s[%d] = %d\n", EV_NS(BaseSharedObject::Indent(indent)), index, (*non_const_this)[index]);
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// class: WSDomainPSelIdDataArray
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

WSDomainPSelIdDataArray::
WSDomainPSelIdDataArray(const ev_ShmDebugInfo& debugInfo, int default_value, int step_size, int start_size) :
    VectorDataArray(debugInfo, default_value, step_size, start_size)
{
    // TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER WSDomainPSelIdDataArray()");
    // TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT  WSDomainPSelIdDataArray()");
}

// ---------------------------------------------------------------------------

WSDomainPSelIdDataArray::
WSDomainPSelIdDataArray(const WSDomainPSelIdDataArray& obj, const ev_ShmDebugInfo& debugInfo) :
    VectorDataArray(obj, debugInfo)
{
    // TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER WSDomainPSelIdDataArray()");
    // TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT  WSDomainPSelIdDataArray()");
}

// ---------------------------------------------------------------------------

WSDomainPSelIdDataArray::
~WSDomainPSelIdDataArray()
{
    // Intentionally left blank. Nothing special to be done here.
}

// ---------------------------------------------------------------------------

void WSDomainPSelIdDataArray::
DebugDump(int block_index, FILE *file, int indent) const
{
    // TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER DebugDump()");
    fprintf(file, "%sBlock [%d] Domain Pattern Select Id\n", EV_NS(BaseSharedObject::Indent(indent)), block_index);
    WSDomainPSelIdDataArray *non_const_this = (WSDomainPSelIdDataArray*)this;
    for (int index = 0; index < GetSize(); ++index) {
        fprintf(file, "%s[%d] = %d\n", EV_NS(BaseSharedObject::Indent(indent)), index, (*non_const_this)[index]);
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// class: WSDomainDirIdDataArray
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

WSDomainDirIdDataArray::
WSDomainDirIdDataArray(const ev_ShmDebugInfo& debugInfo, int default_value, int step_size, int start_size) :
    VectorDataArray(debugInfo, default_value, step_size, start_size)
{
    // TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER WSDomainDirIdDataArray()");
    // TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT  WSDomainDirIdDataArray()");
}

// ---------------------------------------------------------------------------

WSDomainDirIdDataArray::
WSDomainDirIdDataArray(const WSDomainDirIdDataArray& obj, const ev_ShmDebugInfo& debugInfo) :
    VectorDataArray(obj, debugInfo)
{
    // TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER WSDomainDirIdDataArray()");
    // TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT  WSDomainDirIdDataArray()");
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

void WSDomainDirIdDataArray::
DebugDump(int block_index, FILE *file, int indent) const
{
    // TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER DebugDump()");
    fprintf(file, "%sBlock [%d] Domain Direction Id\n", EV_NS(BaseSharedObject::Indent(indent)), block_index);
    WSDomainDirIdDataArray *non_const_this = (WSDomainDirIdDataArray*)this;
    for (int index = 0; index < GetSize(); ++index) {
        fprintf(file, "%s[%d] = %d\n", EV_NS(BaseSharedObject::Indent(indent)), index, (*non_const_this)[index]);
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
