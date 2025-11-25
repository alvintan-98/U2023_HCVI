//
// Copyright:      (C) Trillium, A Division of LTX 1992. All rights Reserved
//
// Filename:       TestId.cxx
// Created:     Don Organ April 17, 1992
//
// Purpose: Implement the TestId class. See the enVision 3GL
//      Datalogging design document.
//
// History:
//  11/28/06   Diana   Added mutex protection as needed because this class is
//                     accessed from the datalogging thread (see spr110614).
//                     Removed all the TR_DEBUG statements because we don't use them
//                     anymore and this will make up the time lost from adding the
//                     mutex. Also, removed the EV_ASSERT from GetTestId -- we are
//                     trying to stop using these asserts in favor of better
//                     defensive programming wherever possible and this will fully
//                     eliminate the problem in the spr.
//
//  1/9/07     Diana   I missed mutex protecting the shared memory allocations being
//                     done in the constructor. But now that I converted them to be
//                     fixed size buffers I don't think it is necessary to add the
//                     mutex to the constructor because no one else is going to
//                     access a newly constructed id until it is finished.
//
//                     This is why I converted the sm_chrptrs to fixed size buffers:
//
//                     In spr111884, the test program revealed a memory leak in
//                     TestId because it was allocating the MajorIdDefaultGenerator
//                     and ConcatString shared memory strings but not freeing them in
//                     its destructor.  The Major/Minor IdStrings are seldom used,
//                     but would have the same issue if they were used. I also
//                     discovered code in mtplib/tc_wrappers.cxx that stores a
//                     pointer to a TestId in a void* so when it is deleted the
//                     TestId destructor is not getting called anyway. This code is
//                     also copying the test ids using memcpy - which was ok as long
//                     as the sm_chrptrs were never freed, but if I free them then
//                     the memcpy is very bad. Since I don't know how to track down
//                     other places that might also be memcpy'ing the TestIds, I
//                     couldn't fix the memory leak by updating the destructor, so
//                     after consulting with Mark D. about this, I replaced the
//                     shared memory strings with fixed size buffers. He says that
//                     if string Ids are being used it is either a mistake or out of
//                     ignorance and truncating them if they are longer than our
//                     fixed size is ok. The other strings, i.e. the default format
//                     and the concat strings, can be modified by users through
//                     TestProgData, but I doubt if anyone is actually doing that.
//


#include <TestId.hxx>
#include <BaseSharedObject.hxx>
#include <rtm.hxx>

#define ConcatName      "Concatenate"
#define AddName         "Add"
#define IsIntegerName   "IsInteger"
#define IsStringName    "IsString"
#define UnknownName     "Unknown"
#define QUOTE_CHAR      "'"
#define MAJOR_ID_INC    1000000

#include <mutex>

static std::recursive_mutex mutex;
typedef std::unique_lock<std::recursive_mutex> lock_type;

ev_TestId::
ev_TestId()
   : MajorIdString (),
     MajorIdInt (0),
     MajorIdType (IsInteger),
     MinorIdString (),
     MinorIdInt (0),
     MinorIdType (IsInteger),
     MajorIdDefaultGenerator (),
     MajorIdDefaultInt (MAJOR_ID_INC),
     ConcatString (),
     Mode (Concat),
     FieldChangeStatus(DEFAULT_VALUE)
{
  MajorIdString[0] = '\0';
  MinorIdString[0] = '\0';
  strcpy(MajorIdDefaultGenerator, "%d");
  strcpy(ConcatString, ":");
}

ev_TestId::
~ev_TestId()
{
}


ev_TestId::DataType ev_TestId::
GetMajorIdType () const
{
   return MajorIdType;
}

ev_TestId::DataType ev_TestId::
GetMinorIdType () const
{
   return MinorIdType;
}

const char *ev_TestId::
GetTestId () const
{
   static char buffer[200];

   lock_type mutex_lock(mutex);
   
   if ((MajorIdType == IsInteger) && (MinorIdType == IsInteger) && (Mode == Add))
      sprintf (buffer, "%d", MajorIdInt + MinorIdInt);
   else if ((MajorIdType == IsInteger) && (MinorIdType == IsInteger))
      sprintf (buffer, "%d%s%d", MajorIdInt, ConcatString, MinorIdInt);
   else if ((MajorIdType == IsInteger) && (MinorIdType == IsString))
      sprintf (buffer, "%d%s%s", MajorIdInt, ConcatString, MinorIdString);
   else if ((MajorIdType == IsString) && (MinorIdType == IsInteger))
      sprintf (buffer, "%s%s%d", MajorIdString, ConcatString, MinorIdInt);
   else if ((MajorIdType == IsString) && (MinorIdType == IsString))
      sprintf (buffer, "%s%s%s", MajorIdString, ConcatString, MinorIdString);
   else
     // diana, spr 110614 - replaced assert that was here with an empty string
     // yes this is some sort of internal error but we don't need to throw that in
     // the user's face.
     buffer[0] = '\0';

   return buffer;
}

int ev_TestId::
GetTestIdInt () const
{
   lock_type mutex_lock(mutex);
   
   int return_value = ((MajorIdType == IsInteger) && (MinorIdType == IsInteger)) ? MajorIdInt + MinorIdInt : 0;

   return return_value;
}

const char *ev_TestId::
GetMajorId () const
{
   lock_type mutex_lock(mutex);
   
   static char buffer[20];
   if (MajorIdType == IsString)
      return MajorIdString;
   else
      sprintf (buffer, "%d", MajorIdInt);

   return buffer;
}

int ev_TestId::
GetMajorIdInt () const
{
   lock_type mutex_lock(mutex);
   
   int return_value = (MajorIdType == IsInteger) ? MajorIdInt : 0;

   return return_value;
}

const char *ev_TestId::
GetMinorId () const
{
   lock_type mutex_lock(mutex);
   
   static char buffer[20];
   if (MinorIdType == IsString)
      return MinorIdString;
   else
      sprintf (buffer, "%d", MinorIdInt);

   return buffer;
}

int ev_TestId::
GetMinorIdInt () const
{
   lock_type mutex_lock(mutex);
   
   int return_value = (MinorIdType == IsInteger) ? MinorIdInt : 0;

   return return_value;
}

void ev_TestId::
SetMajorId (const char *str)
{
   lock_type mutex_lock(mutex);
   
   MajorIdType = IsString;

   if (str == NULL) {
     // if the string is null set us back to the empty string
     MajorIdString[0] = '\0';
   }
   else {
     // copy the string, truncating it if it is longer than our buffer
     strncpy (MajorIdString, str, MAX_STRING_ID_LEN);

     // strncpy will add NULL characters to the end if str is less than MAX_STRING_ID_LEN
     // but it won't if it is exactly MAX_STRING_ID_LEN, so take care of it
     MajorIdString[MAX_STRING_ID_LEN] = '\0';
   }
   
   MinorIdType = IsInteger;
   MinorIdInt = 0;
}

void ev_TestId::
SetMajorId (int ii)
{
   lock_type mutex_lock(mutex);
   
   MajorIdType = IsInteger;
   MajorIdInt = ii;
   MinorIdType = IsInteger;
   MinorIdInt = 0;
}

void ev_TestId::
SetMinorId (const char *str)
{
   lock_type mutex_lock(mutex);
   
   MinorIdType = IsString;
   
   if (str == NULL) {
     // if the string is null set us back to the empty string
     MinorIdString[0] = '\0';
   }
   else {
     // copy the string, truncating it if it is longer than our buffer
     strncpy (MinorIdString, str, MAX_STRING_ID_LEN);

     // strncpy will add NULL characters to the end if str is less than MAX_STRING_ID_LEN
     // but it won't if it is exactly MAX_STRING_ID_LEN, so take care of it
     MinorIdString[MAX_STRING_ID_LEN] = '\0';
   }
}

void ev_TestId::
SetMinorId (int ii)
{
   lock_type mutex_lock(mutex);
   
   if (MinorIdType != IsInteger)
   {
      MinorIdType = IsInteger;
      MinorIdInt = 0;
   }
   if (ii < 0)
      MinorIdInt = ~ii;
   else
      MinorIdInt = ii;
}


void ev_TestId::
SetConcatString (const char *str)
{
   lock_type mutex_lock(mutex);

   if (str == NULL) {
     // if the string is null set us back to the empty string
     ConcatString[0] = '\0';
   }
   else {
     // copy the string, truncating it if it is longer than our buffer
     strncpy (ConcatString, str, MAX_CONCAT_STR_LEN);

     // strncpy adds NULL characters to the end if str is less than MAX_CONCAT_STR_LEN
     // but it won't if it is exactly MAX_CONCAT_STR_LEN, so take care of it
     ConcatString[MAX_CONCAT_STR_LEN] = '\0';
   }
   
   FieldChangeStatus =  (TestIdChanges(FieldChangeStatus | (TestIdChanges) CONCAT_STRING));
}

const char *ev_TestId::
GetConcatString () const
{
   return ConcatString;
}

void ev_TestId::
SetMode (IntegerMode new_mode)
{
   lock_type mutex_lock(mutex);
   
   Mode = new_mode;
   FieldChangeStatus =  (TestIdChanges(FieldChangeStatus | (TestIdChanges) MODE));
}

ev_TestId::IntegerMode ev_TestId::
GetMode () const
{
   return Mode;
}

void ev_TestId::
SetGeneratorString (const char *new_str)
{
    // LTXtr09196 When creating a new Test object, always get an error message. 1-8-97 VG
    // Check the default generator string, it must contain a single %d variant.
    // Acceptable combinations : signed decimal = %d, %ld, %0nd
    //                           unsigned decimal = %u, %lu, %0nu
    //                           unsigned hexadecimal %x, %X, %lx, %lX,  %0nx, %0nX
    //                           unsigned octal = %o
    
    int len=0, num_pcs=0, count=0, subcount = 0;
    char nextc = ' ';
    
    if ( new_str )
    {
        len = strlen( new_str );

        // if the new string is bigger than our buffer, just don't do anything
        // we can't copy in part of a format string - I could make this a little
        // better by checking for whitespace, but I really think that is overkill
        if (len > MAX_DEF_GEN_LEN)
          return;
        
        for ( count = 0; count < len; count ++) // count percent signs, must be only one
            if ( new_str[count] == '%' ) num_pcs++; // or generate an error, and put in a default.
        if ( num_pcs != 1 ) // we hit an error condition, reject change, do nothing.
        {
            return;
        }
        for ( count = 0; count < len; count ++) // find the percent sign, we know there is one there... 
            if ( new_str[count] == '%' )        // evaluate the next couple of characters
            {
                nextc = new_str[count+1]; 
                if ( nextc == 'l' || ( nextc >= '0' && nextc < '9')  ) { ; } // keep going
                else if ( nextc == 'd' || nextc == 'o' || nextc == 'u' || nextc == 'x' || nextc == 'X' ) 
                { // the control string is ok, allow the change.
                    lock_type mutex_lock(mutex);
                    strncpy(MajorIdDefaultGenerator, new_str, MAX_DEF_GEN_LEN);
                    MajorIdDefaultGenerator[MAX_DEF_GEN_LEN] = '\0';
                    FieldChangeStatus = (TestIdChanges(FieldChangeStatus | (TestIdChanges) DEF_GENERATOR));
                    return;
                }
                else // its an error, do nothing.
                {
                    return;
                }
                subcount = count + 2; // continue scanning
                while ( subcount < len )
                {
                    nextc = new_str[subcount];
                    if ( nextc >= '0' && nextc < '9' ){ ; } // continue, its a number
                    else if (  nextc == 'd' || nextc == 'o' || nextc == 'u' || nextc == 'x' || nextc == 'X' )
                    { // we've got a reaonably formed control string, allow the change.
                        lock_type mutex_lock(mutex);
   
                        strncpy(MajorIdDefaultGenerator, new_str, MAX_DEF_GEN_LEN);
                        MajorIdDefaultGenerator[MAX_DEF_GEN_LEN] = '\0';
                        FieldChangeStatus = (TestIdChanges(FieldChangeStatus | (TestIdChanges) DEF_GENERATOR));
                        return;
                    }
                    else // we've failed scanning, do nothing in return.
                    {
                        return;
                    }
                    subcount++; // the next number of chars can be '0'-'9' or terminate, error
                }
            }
    }
    // we've failed all tests, do nothing
}

const char *ev_TestId::
GetGeneratorString () const
{
   return MajorIdDefaultGenerator;
}

int ev_TestId::
GetNextMajorIdDefault ()
{
   lock_type mutex_lock(mutex);
   
   int return_value = MajorIdDefaultInt;
   MajorIdDefaultInt += MAJOR_ID_INC;

   return return_value;
}

int ev_TestId::
GetMajorIdDefault () const
{
   return MajorIdDefaultInt;
}

void ev_TestId::
SetNextMajorIdDefault (int new_value)
{
   lock_type mutex_lock(mutex);
   
   MajorIdDefaultInt = new_value;
   FieldChangeStatus = (TestIdChanges(FieldChangeStatus | (TestIdChanges) DEF_INT));
}

void ev_TestId::
FormatNextMajorIdDefault(char* buf, int buflen)
{
   lock_type mutex_lock(mutex);
   
   if ((buf != NULL) && (buflen > 0))
   {
      buf[0] = '\0'; // initialize the buffer
      // LTXtr09196 When creating a new Test object, always get an error message. 1-8-97 VG
      static char temp_generator_string [130];
      char temp_temp_string[128];
      
      // create the base string, based on default gen format.
      sprintf( temp_temp_string, MajorIdDefaultGenerator, GetNextMajorIdDefault());
      // process the string so it can be plugged into an expression.
      //sprintf( temp_generator_string, "%s%s%s", EV_NS(QUOTE_CHAR), EV_NS(temp_temp_string), EV_NS(QUOTE_CHAR ));
      sprintf( temp_generator_string, "%s", EV_NS(temp_temp_string)); // LTXun06520 12-3-99 jcp
      // and fill the buffer, feel the joy.
      strncat( buf, temp_generator_string, buflen);
   }
}

const char *ev_TestId::
Name (DataType type)
{
   switch (type)
   {
      case IsInteger:return IsIntegerName;
      case IsString:
      return IsStringName;
      
      default:
      return UnknownName;
   }
}

const char *ev_TestId::
Name (IntegerMode mode)
{
   switch (mode)
   {
      case Concat:return ConcatName;
      case Add:
      return AddName;
      default:
      return UnknownName;
   }
}

ev_TestId::IntegerMode ev_TestId::
NameToIntegerMode (const char *name)
{
   if (name == NULL)
      return IllegalIntegerMode;
   if (strcmp (name, ConcatName) == 0)
      return Concat;
   if (strcmp (name, AddName) == 0)
      return Add;
   return IllegalIntegerMode;
}

static const char *
Indent (int indent)
{
   return BaseSharedObject::Indent (indent);
}

void ev_TestId::
DebugDump (FILE * fout, int indent) const
{
   fprintf (fout, "%sDebugDump of ev_TestId. this=%0*tx\n", EV_NS(Indent (indent)), int(sizeof(ev_TestId*) << 1), (uintptr_t)this); // 32_to_64_porting

   fprintf (fout, "%sMajorIdType=%s\tMajorId=%s\n", EV_NS(Indent (indent + 1)), EV_NS(Name (MajorIdType)), EV_NS(GetMajorId ()));
   fprintf (fout, "%sMinorIdType=%s\tMinorId=%s\n", EV_NS(Indent (indent + 1)), EV_NS(Name (MinorIdType)), EV_NS(GetMinorId ()));
   fprintf (fout, "%sMajorIdDefaultGenerator=%s\n", EV_NS(Indent (indent + 1)), MajorIdDefaultGenerator);
   fprintf (fout, "%sMajorIdDefaultInt=%d\n", EV_NS(Indent (indent + 1)), MajorIdDefaultInt);
   fprintf (fout, "%sConcatString=%s\n", EV_NS(Indent (indent + 1)), ConcatString);
   fprintf (fout, "%sMode=%s\n", EV_NS(Indent (indent + 1)), EV_NS(Name (Mode)));

   fprintf (fout, "%sEnd of DebugDump of ev_TestId.\n", EV_NS(Indent (indent)));
}
