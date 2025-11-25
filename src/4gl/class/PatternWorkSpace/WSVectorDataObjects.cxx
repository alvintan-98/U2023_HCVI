
/*************************************************************************

	Copyright:	(C) LTX 1989-1992. All rights Reserved

	Filename:	WSVectorDataObjects.cxx

	Purpose:
		Classes that are used to store the vector data.

	Debug Bits:
		VectorLevelsData 		- PATTERN_WS bit 17
		VectorLabelsData 		- PATTERN_WS bit 18
		VectorCommentData 		- PATTERN_WS bit 19
		VectorMicroInstData		- PATTERN_WS bit 20

***************************************************************************/
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <memory.h>
#include <PatternLV.hxx>

#ifdef DO_SEMAPHORE_CHECKS
#define CHECK_SEM tr_check_shm_sem_c CheckSem (__FILE__, __LINE__)
#else
#define CHECK_SEM
#endif


/* ------------------------------------- VectorLevelsData Class functions --------------------------------- */

    /****************************************************************************/
    /*  VectorLevelsData   : default constructor 				*/
    /****************************************************************************/

VectorLevelsData::
VectorLevelsData()

{
    levels.num_pins = 0;
    levels.data = NULL;
}


    /****************************************************************************/
    /*  VectorLevelsData   : constructor 					*/
    /****************************************************************************/

VectorLevelsData::
VectorLevelsData(int num_pins, int16 default_value)

{
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER VectorLevelsData()");
    levels.num_pins = num_pins;
    levels.data = new int16[num_pins];
    for (int index = 0; index < num_pins; index++)
	levels.data[index] = default_value;
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT VectorLevelsData()");
}

    /****************************************************************************/
    /*  VectorLevelsData   : constructor 					*/
    /****************************************************************************/

VectorLevelsData::
VectorLevelsData(int num_pins, int16* levels_data)


{
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER VectorLevelsData()");
    levels.num_pins = num_pins;
    levels.data = levels_data;
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT VectorLevelsData()");
}

    /****************************************************************************/
    /*  VectorLevelsData   :  Destructor 											*/
    /****************************************************************************/

VectorLevelsData::
~VectorLevelsData()

{
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"ENTER ~VectorLabelsData()");
    if (levels.data) delete[] levels.data;
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"EXIT ~VectorLabelsData()");
}
    /****************************************************************************/
    /*  VectorLevelsData   : copy constructor 										*/
    /****************************************************************************/

VectorLevelsData::
VectorLevelsData(const VectorLevelsData &obj)

{
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER VectorLevelsData()");
    levels.num_pins = obj.GetNumPins();
    levels.data = new int16[obj.GetNumPins()];
    for (int index = 0; index < levels.num_pins; index++)
	levels.data[index] = obj[index];
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT VectorLevelsData()");
}
    /****************************************************************************/
    /*  VectorLevelsData   : operator =						*/
    /****************************************************************************/

VectorLevelsData &VectorLevelsData::
operator=(const VectorLevelsData &obj)

{
	if (this==&obj) return *this;
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER VectorLevelsData()");
    delete levels.data;
    levels.num_pins = obj.GetNumPins();
    int16* other_data = obj.GetArray();
    levels.data = new int16[obj.GetNumPins()];
    for (int index = 0; index < levels.num_pins; index++)
	levels.data[index] = other_data[index];
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT VectorLevelsData()");
    return *this;
}

    /****************************************************************************/
    /*  VectorLevelsData   : equality operator									*/
    /****************************************************************************/

int VectorLevelsData::
operator==(const VectorLevelsData &obj)

{
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER VectorLevelsData()");
    int equal = FALSE;
    if (obj.GetNumPins() == GetNumPins())
	{
	int count = 0;
	for (count = 0; count < GetNumPins() && obj[count] == (*this)[count]; count++);
	if (count == GetNumPins())
	    equal = TRUE;	
	}
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT VectorLevelsData()");
    return equal;
}

    /****************************************************************************/
    /*  VectorLevelsData   : operator[] 										*/
    /****************************************************************************/
int16 &VectorLevelsData::
operator[](int pin_number)

{
    EV_ASSERT1(pin_number >= 0 && pin_number < levels.num_pins,"VectorLevelsData[] illegal index %d", pin_number);
    return levels.data[pin_number];
}

    /****************************************************************************/
    /*  VectorLevelsData   : operator[] 										*/
    /****************************************************************************/
int16 VectorLevelsData::
operator[](int pin_number) const

{
    EV_ASSERT1(pin_number >= 0 && pin_number < levels.num_pins,"VectorLevelsData[] illegal index %d", pin_number);
    return levels.data[pin_number];
}

    /****************************************************************************/
    /*  GetPin     : Returns the value of one pin 								*/ 
    /****************************************************************************/

int VectorLevelsData::
GetPinData(int number) const

{
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER GetPin()");
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT GetPin()");
    return levels.data[number];
}

    /****************************************************************************/
    /*  GetObjectDumpText : Returns Debug Dump string      						*/ 
    /****************************************************************************/
const char* VectorLevelsData::
GetObjectDumpText() const

{
  //TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER GetObjectDumpText()");
  char out_line[EV_MAX_POSSIBLE_TESTER_PINS + EV_MAX_POSSIBLE_TESTER_PINS/8 +10];
  char temp[EV_MAX_POSSIBLE_TESTER_PINS + EV_MAX_POSSIBLE_TESTER_PINS/8 +10];
  strcpy(out_line, " |");

  // create a string of the Cellids seperated by a space for each pin
  
  for (int index = 0; index < levels.num_pins; index++)  {
      snprintf (temp, sizeof(temp), "| %d %s", levels.data[index], EV_NS(out_line));
      strcpy (out_line, temp);
      if ((index +1) % 10 == 0)
	{
	  snprintf (temp, sizeof(temp), " %s", EV_NS(out_line));
	  strcpy (out_line, temp);
	}
    }
  //TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT GetObjectDumpText()");
  return EV_Buffer::Submit(out_line);
}

    /****************************************************************************/
    /*  DebugDump : Display pin data               						*/ 
    /****************************************************************************/
void VectorLevelsData::
DebugDump (FILE *file, int indent) const
	
{
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER DebugDump ()");
    fprintf (file, "Vector = %s, index = %d \n", EV_NS(GetObjectDumpText()), indent);
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT DebugDump ()");
}


/* ------------------------------------- VectorLabelsData Class functions --------------------------------- */

    /****************************************************************************/
    /*  VectorLabelsData   : constructor 										*/
    /****************************************************************************/

VectorLabelsData::
VectorLabelsData()

{
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"ENTER VectorLabelsData()");
    labels.data = NULL;
    labels.size = 0;
    labels.num_labels = 0;
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"EXIT VectorLabelsData()");
}

    /****************************************************************************/
    /*  VectorLabelsData   : constructor 										*/
    /****************************************************************************/

VectorLabelsData::
VectorLabelsData(int label_id)

{
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"ENTER VectorLabelsData()");
    labels.data = new int;
    labels.size = 1;
    labels.num_labels = 1;
    labels.data[0] = label_id;	
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"EXIT VectorLabelsData()");
}

    /****************************************************************************/
    /*  VectorLabelsData   : copy constructor 										*/
    /****************************************************************************/

VectorLabelsData::
VectorLabelsData(const VectorLabelsData &obj)

{
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"ENTER VectorLabelsData()");
    labels.num_labels = obj.GetNumLabels();
    labels.data = new int[obj.GetNumLabels()];
    labels.size = labels.num_labels;
    for (int index = 0; index < labels.num_labels; index++)
	labels.data[index] = obj[index];
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"EXIT VectorLabelsData()");
}

    /****************************************************************************/
    /*  VectorLabelsData   :  Destructor 											*/
    /****************************************************************************/

VectorLabelsData::
~VectorLabelsData()

{
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"ENTER ~VectorLabelsData()");
    delete[] labels.data;
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"EXIT ~VectorLabelsData()");
}

    /****************************************************************************/
    /*  VectorLabelsData   : copy constructor 										*/
    /****************************************************************************/

VectorLabelsData &VectorLabelsData::
operator=(const VectorLabelsData &obj)

{
	if (this==&obj) return *this;
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"ENTER VectorLabelsData()");
    delete labels.data;
    labels.num_labels = obj.GetNumLabels();
    labels.data = new int[obj.GetNumLabels()];
    labels.size = labels.num_labels;
    for (int index = 0; index < labels.num_labels; index++)
	labels.data[index] = obj[index];
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"EXIT VectorLabelsData()");
    return *this;
}

    /****************************************************************************/
    /*  VectorLabelsData   : equality operator									*/
    /****************************************************************************/

int VectorLabelsData::
operator==(const VectorLabelsData &obj)

{
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"ENTER VectorLabelsData()");
    int equal = FALSE;
    if (obj.GetNumLabels() == GetNumLabels())
	{
	int count = 0;
	for (count = 0; count < GetNumLabels() && obj[count] == (*this)[count]; count++);
	if (count == GetNumLabels())
	    equal = TRUE;	
	}
	//TR_DEBUG0(PATTERN_WS,BIT_17,0,"EXIT VectorLabelsData()");
    return equal;
}

    /****************************************************************************/
    /*  VectorLabelsData   : operator[] 										*/
    /****************************************************************************/
int &VectorLabelsData::
operator[](int index)

{
    EV_ASSERT1(index >= 0 && index < labels.num_labels,"VectorLabelsData[] illegal index %d", index);
    return labels.data[index];
}

    /****************************************************************************/
    /*  VectorLabelsData   : operator[] 										*/
    /****************************************************************************/
int VectorLabelsData::
operator[](int index) const

{
    EV_ASSERT1(index >= 0 && index < labels.num_labels,"VectorLabelsData[] illegal index %d", index);
    return labels.data[index];
}
    /****************************************************************************/
    /*  AddLabelIndex   : Adds a label index to the list of label indexes		*/
    /****************************************************************************/

void VectorLabelsData::
AddLabelId(int id)

{
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"ENTER AddLabelId()");
    if (labels.size > labels.num_labels)	
	{
	labels.data[labels.num_labels] = id;
	labels.num_labels++;
	}
    else
	{
	int* ptr = new int[labels.size +1];
	for (int index = 0; index < labels.size; index++)
	    ptr[index] = labels.data[index];
	ptr[labels.size] = id;
	labels.size++;
	labels.num_labels++;
	delete[] labels.data;
	labels.data = ptr;
	}
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"EXIT AddLabelId()");
}

    /****************************************************************************/
    /*  RemoveLabelIndex   : Remove label index from the vector, label deleted	*/
    /****************************************************************************/

void VectorLabelsData::
RemoveLabelId(int id)

{
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"ENTER RemoveLabelId()");
    if (labels.data == NULL) return;
    int label_index=0;
    for (label_index = 0; label_index < labels.size; label_index++)
	if (labels.data[label_index] == id) break;
    EV_ASSERT0 (label_index >= 0 && label_index < labels.size, "Trying to remove an non existant label");
    for (int index = label_index; index < labels.size -1; index++)
	labels.data[index] = labels.data[index +1];
    labels.num_labels -= 1;	
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"EXIT RemoveLabelId()");
}

    /****************************************************************************/
    /*  RemoveLabelIds   : Remove all labels ids for this vector.               */
    /****************************************************************************/

void VectorLabelsData::
RemoveLabelIds()

{
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"ENTER RemoveLabelIds()");
    delete labels.data;
    labels.data = NULL;
    labels.size = 0;
    labels.num_labels = 0;
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"EXIT RemoveLabelIds()");
}

    /****************************************************************************/
    /*  PreSize   : creates an array to store the specified number of label ids */
    /****************************************************************************/

void VectorLabelsData::
PreSize(int index)

{
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"ENTER PreSize()");
    EV_ASSERT0 (labels.data == NULL, "PreSizing array with existing label ids");
    labels.data = new int[index+1];
    labels.size = index+1;
    labels.num_labels = 0;
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"EXIT PreSize()");
}
    /****************************************************************************/
    /*  GetLabelIndex     : Returns the index at loc in the label_indexes array	*/
    /****************************************************************************/

int VectorLabelsData::
GetLabelId(int loc) const

{
    return labels.data[loc]; 
}
    /****************************************************************************/
    /*  GetObejctDumpText : Returns debug dump string for this object			*/
    /****************************************************************************/
const char* VectorLabelsData::
GetObjectDumpText () const
	
{
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"ENTER GetObjectDumpText ()");
    char buffer[512];
    char temp[512];
    strcpy (buffer,"");
    for (int index = 0; index < labels.num_labels; index++)
	{
	snprintf (temp, sizeof(temp), "%d, %s",labels.data[index], EV_NS(buffer));
	strcpy (buffer, temp);
	}
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"EXIT GetObjectDumpText ()");
    return EV_Buffer::Submit(buffer);
}

    /****************************************************************************/
    /*  DebugDump      : Display Labels Index Data      						*/ 
    /****************************************************************************/
void VectorLabelsData::
DebugDump (FILE *file, int indent) const
	
{
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"ENTER DebugDump ()");
    fprintf (file, "	label_indexes = %s, indent = %d \n", EV_NS(GetObjectDumpText()), indent);
	//TR_DEBUG0(PATTERN_WS,BIT_18,0,"EXIT DebugDump ()");
}

/* ------------------------------------- VectorCommentData Class functions --------------------------------- */

VectorCommentData::
VectorCommentData()
	
{
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"ENTER VectorCommentData()");
    comments.size = 0;
    comments.num_comments = 0;
    comments.num_before_comments = 0;
    comments.num_after_comments = 0;
    comments.num_at_comments = 0;
    comments.data = NULL;
    comments.comment_type = NULL;
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"EXIT VectorCommentData()");
}

VectorCommentData::
VectorCommentData(const char* text, EV_VectorCommentType pos)
	
{
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"ENTER VectorCommentData()");
    comments.size = 0;
    comments.num_comments = 0;
    comments.num_before_comments = 0;
    comments.num_after_comments = 0;
    comments.num_at_comments = 0;
    comments.comment_type = NULL;
    comments.data = NULL;
    AddComment(text, FALSE, pos);
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"EXIT VectorCommentData()");
}

VectorCommentData::
~VectorCommentData()

{
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"ENTER ~VectorCommentData()");
    RemoveComments();
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"EXIT ~VectorCommentData()");
}

VectorCommentData::
VectorCommentData(const VectorCommentData &obj)
	
{
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"ENTER VectorCommentData()");
    comments.num_comments = obj.GetNumComments();
    comments.size = comments.num_comments;
    comments.num_before_comments = obj.GetTypNumComment(EV_COMMENT_BEFORE_VECTOR);
    comments.num_after_comments = obj.GetTypNumComment(EV_COMMENT_AFTER_VECTOR);
    comments.num_at_comments = obj.GetTypNumComment(EV_COMMENT_AT_VECTOR);
    comments.data = new char*[comments.num_comments];
    comments.comment_type = new EV_VectorCommentType[comments.num_comments];
    for (int index = 0; index < comments.num_comments; index++)
	{
	comments.data[index] = new char[strlen(obj.GetCommentText(index))+1];
	strcpy (comments.data[index], obj.GetCommentText(index));
        comments.comment_type[index] = obj.GetCommentType(index);
	}
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"EXIT VectorCommentData()");
}

void VectorCommentData::
UpdateNumTypeComment(EV_VectorCommentType type, int increment)
{
        switch (type) {
            case EV_COMMENT_BEFORE_VECTOR : comments.num_before_comments += increment;
                                            break;
            case EV_COMMENT_AT_VECTOR     : comments.num_at_comments += increment;
                                            break;
            case EV_COMMENT_AFTER_VECTOR  : comments.num_after_comments += increment;
                                            break;
            default                       : break;
        }
}

int VectorCommentData::
GetTypNumComment(EV_VectorCommentType type) const
{
        switch (type) {
            case EV_COMMENT_BEFORE_VECTOR : return comments.num_before_comments;
            case EV_COMMENT_AT_VECTOR     : return comments.num_at_comments;
            case EV_COMMENT_AFTER_VECTOR  : return comments.num_after_comments;
            default                       : return 0;
        }
}

VectorCommentData &VectorCommentData::
operator=( const VectorCommentData &obj)

{
	if (this==&obj) return *this;
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"ENTER operator=()");
    comments.num_comments = obj.GetNumComments();
    comments.size = comments.num_comments;
    comments.data = new char*[comments.num_comments];
    comments.num_before_comments = obj.GetTypNumComment(EV_COMMENT_BEFORE_VECTOR);
    comments.num_after_comments = obj.GetTypNumComment(EV_COMMENT_AFTER_VECTOR);
    comments.num_at_comments = obj.GetTypNumComment(EV_COMMENT_AT_VECTOR);
    if (comments.comment_type != 0)
        delete comments.comment_type;
    comments.comment_type = new EV_VectorCommentType[comments.num_comments];
    for (int index = 0; index < comments.num_comments; index++)
	{
	comments.data[index] = new char[strlen(obj.GetCommentText(index))+1];
	strcpy (comments.data[index], obj.GetCommentText(index));
        comments.comment_type[index] = obj.GetCommentType(index);
	}
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"EXIT operator=()");
    return *this;
}

EV_VectorCommentType VectorCommentData::
GetCommentType (int index) const
{
    EV_ASSERT0 (index <= GetNumComments(), "Trying to access an non existant comment");
    return comments.comment_type[index];
}

uintptr_t VectorCommentData::
GetTypeType () const
{
    return (uintptr_t)comments.comment_type;
}

const char* VectorCommentData::
GetCommentText (int index) const

{
    EV_ASSERT0 (index <= GetNumComments(), "Trying to access an non existant comment");
    return comments.data[index];
}

void VectorCommentData::
AddText(const char* comment_text, EV_VectorCommentType type)
{
    if (comments.size > comments.num_comments )
	{
	comments.data[comments.num_comments] = new char[strlen(comment_text)+1];
	strcpy(comments.data[comments.num_comments], comment_text);
        comments.comment_type[comments.num_comments] = type;
	comments.num_comments++;
	}
    else
	{
	char** ptr = new char*[comments.num_comments+1];
        EV_VectorCommentType *typep = new EV_VectorCommentType[comments.num_comments+1];
	for (int index = 0; index < comments.num_comments; index++)
	{
	    ptr[index] = comments.data[index];
            typep[index] = comments.comment_type[index];
        }
	
	ptr[comments.num_comments] = new char[strlen(comment_text)+1];
	strcpy(ptr[comments.num_comments], comment_text);
        typep[comments.num_comments] = type;
	comments.num_comments++;
	comments.size = comments.num_comments;
	delete[] comments.data;
	comments.data = ptr;
        delete[] comments.comment_type;
        comments.comment_type = typep;
	}
	UpdateNumTypeComment(type, 1);
}

void VectorCommentData::
AddComment (const char* comment_text, int single_line, EV_VectorCommentType type)

{
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"ENTER AddComment ()");

	// this method will parse the text string passed in and add a commnet line
	// for each line in the text string. 

    // do not add a blank comment if this is a normal pattern comment, if the 
    // EV_COMMENT_NEW_VEC_BIT is on and the comment text is '\0', add the comment
    // this comment is used by the EVP_VectorGroup object to tell when the source
    // vector changed.
    if (comment_text[0] == '\0' && ((type & EV_COMMENT_NEW_VEC_BIT)==0))
        return;

    if (single_line)  // the comment_text is only one line, there are no \n inbeded in it.
	{
        if (type == EV_COMMENT_FOR_DUMMY_VECTOR) {
                if ((uintptr_t)comments.comment_type & ~uintptr_t(0xff))
                        type = comments.comment_type[0];
                else
			// FIXME  -ick
                        type = (EV_VectorCommentType)uintptr_t(comments.comment_type);
        }
        AddText(comment_text, type);
	return;
	}

	// the comment_text may have imbeded \n, parse the comment text and create a
	// seperate line for each \n.
    
    char *text=strdup(comment_text);
    int text_len = strlen(comment_text);
    
    char* search_string = NULL;
    search_string = &text[0];
    int text_index = 0;

    int end_found = FALSE;
    while (text_index < text_len)
	{
	int index=0;
	for (index = 0; search_string[index] != '\n' && search_string[index] != '\0'; index++)
	    text_index++;
	if (search_string[index] == '\n')
	    search_string[index] = '\0';
	else
	    end_found = TRUE;
        if (type == EV_COMMENT_FOR_DUMMY_VECTOR) {
                if ((uintptr_t)comments.comment_type & ~uintptr_t(0xff))
                        type = comments.comment_type[0];
                else    // FIXME -ick
                        type = (EV_VectorCommentType)uintptr_t(comments.comment_type);
        }

        AddText(search_string, type);
	if (!end_found)
	    search_string = &text[++text_index];
	else
	    break;
	}

    free (text);  // free up the duplicated comment text.
    
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"EXIT AddComment ()");
}

void VectorCommentData::
ChangeCommentText (const char* comment_text, int index, EV_VectorCommentType type)

{
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"ENTER ChangeCommentText ()");
    EV_ASSERT0 (index <= GetNumComments(), "Trying to Change an non existant comment");
    int i = 0;
    int num_comments = GetNumComments();
    int current_idx = -1;
    for (i = 0; i < num_comments; i++) {
        if (comments.comment_type[i] == type)
            current_idx++;
        if (current_idx == index)
            break;
    }

    if (comments.data[i])
       delete[] comments.data[i];
    else
	comments.data = new char*;
    comments.data[i] = new char [strlen(comment_text) +1];
    strcpy (comments.data[i], comment_text);
    if (type == EV_COMMENT_FOR_DUMMY_VECTOR) {
            if ((uintptr_t)comments.comment_type & ~uintptr_t(0xff))
                    type = comments.comment_type[0];
	    else     // FIXME -ick
                    type = (EV_VectorCommentType)uintptr_t(comments.comment_type);
    }

    if (comments.comment_type[i] != type) {
        UpdateNumTypeComment(comments.comment_type[i], -1);
        UpdateNumTypeComment(type, 1);
        comments.comment_type[i] = type;
    }
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"EXIT ChangeCommentText ()");
}

void VectorCommentData::
ChangeCommentType (EV_VectorCommentType type, int index)

{
    int block_error = (type == EV_COMMENT_AT_VECTOR && GetNumComments() > 1);

    if (comments.comment_type == 0) {
        comments.comment_type = new EV_VectorCommentType[1];
        comments.comment_type[index] = type;
        UpdateNumTypeComment(type, 1);
        return;
    }
    if (comments.comment_type[index] != type) {
        UpdateNumTypeComment(comments.comment_type[index], -1);
        UpdateNumTypeComment(type, 1);
        comments.comment_type[index] = type;
    }
}

void VectorCommentData::
RemoveComment (int index , EV_VectorCommentType type)

{
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"ENTER RemoveComment ()");
    switch (type) {
        case EV_COMMENT_BEFORE_VECTOR :
            EV_ASSERT0 (index <= comments.num_before_comments, "Trying to Remove an non existant comment");
            break;
        case EV_COMMENT_AT_VECTOR :
            EV_ASSERT0 (index <= comments.num_at_comments, "Trying to Remove an non existant comment");
            break;
        case EV_COMMENT_AFTER_VECTOR :
            EV_ASSERT0 (index <= comments.num_after_comments, "Trying to Remove an non existant comment");
            break;
        default : break;
    }
    int j = -1;
    int i = 0;
    for (i = 0; i < comments.num_comments; i++) {
        if (comments.comment_type[i] == type)
            j++;
        if (j == index)
            break;
    }
    if (j != index)
        i = comments.num_comments -1;
    for (int array_index = i; array_index < comments.num_comments -1; array_index++)
    {   comments.data[array_index] = comments.data[array_index+1];
        comments.comment_type[array_index] = comments.comment_type[array_index+1];
    }
    comments.num_comments -= 1;
    UpdateNumTypeComment(type, -1);
    comments.data[comments.num_comments] = NULL;
    comments.comment_type[comments.num_comments] = EV_COMMENT_FOR_DUMMY_VECTOR;
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"EXIT RemoveComment ()");
}

void VectorCommentData::
RemoveComments ()

{
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"ENTER RemoveComments ()");
    for (int index = 0; index < comments.num_comments; index++)
       delete[] comments.data[index];
    delete[] comments.data;
    delete [] comments.comment_type;
    comments.comment_type = NULL;
    comments.data = NULL;
    comments.num_comments = 0;
    comments.num_before_comments = 0;
    comments.num_after_comments = 0;
    comments.num_at_comments = 0;
    comments.size =0;
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"EXIT RemoveComments ()");
}
    /****************************************************************************/
    /*  OutputCommentText: Display Comment Text to the file						*/
    /****************************************************************************/
void VectorCommentData::
OutputCommentText (FILE *file) const
	
{
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"ENTER DebugDump ()");
    char c = ' ';
    for (int index = 0; index < comments.num_comments; index++) {
        switch (comments.comment_type[index]) {
                case EV_COMMENT_FOR_DUMMY_VECTOR:
                         c = ' ';
                         break;
                case EV_COMMENT_BEFORE_VECTOR :
                         c = '-';
                         break;
                case EV_COMMENT_AT_VECTOR :
                         c = ' ';
                         break;
                case EV_COMMENT_AFTER_VECTOR :
                         c = '+';
                         break;
        }
        fprintf (file, "        %c/* %s */\n", c, EV_NS(comments.data[index]));
    }
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"EXIT DebugDump ()");
}
    /****************************************************************************/
    /*  DebugDump      : Display Labels Index Data      						*/ 
    /****************************************************************************/
void VectorCommentData::
DebugDump (FILE *file, int indent) const
	
{
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"ENTER DebugDump ()");
    fprintf (file, "DebugDump of VectorCommentData, type = %zd, indent = %d \n", (uintptr_t)comments.comment_type, indent);
    OutputCommentText(file);
    fprintf (file, "\n");		
	//TR_DEBUG0(PATTERN_WS,BIT_19,0,"EXIT DebugDump ()");
}

