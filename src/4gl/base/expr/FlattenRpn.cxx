/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: FlattenRPN.cxx -  ASCII flatten of RPN list used for recognition
		of expressions that will track. Used for Waveform timing resolve.

	Created: Don Organ  May 22, 1989

	History:
		6-24-92	.MED.	Pulled out of Expr.cxx and put here.

 ***************************************************************************/
#include <rpn_list.hxx>
#include <func_table.hxx>
#include <UFMid_internal.hxx>
#include <UTL_TMBaseExec.h>

static
int
str_adjust (char *buf,
            int FOR_ASSERT( buf_size ),
            const char *str_to_add,
            unsigned int &ck_sum)
{
    int size = strlen (str_to_add);
    EV_ASSERT4 (size < buf_size, "Expr::FlattenRPN() : in str_adjust(%d,%s), buffer is only %d long. Need %d.",
                buf_size, str_to_add, buf_size, size);
    strcpy (buf, str_to_add);
    for (int ii = 0; ii < size; ii++)
        ck_sum += (int) buf[ii];

    return size;
};

/*-------------------------------------------
        Expr::FlattenRPN()
  -------------------------------------------*/
int Expr::
FlattenRPN (char *buffer, int buffer_size, unsigned int &check_sum)
const
{
    check_sum = 0;
    if (IsStatusFlagSet (JAMMED))
    {

        buffer[0] = '\0';
        ev_SiteNumber site_buffer[2];

        for (const ev_SiteNumber * site_list = GetSiteList (ev_AllSites, site_buffer); *site_list != ev_NoSite; site_list++)
        {
            char local_buffer[40];
             sprintf (local_buffer, ",%g", GetInternalValue (*site_list).GetValue() );
             strcat (buffer, local_buffer);
        }

        int num_chars = strlen (buffer);
        for (int ii = 0; ii < num_chars; ii++)
            check_sum += (int) buffer[ii];
	return num_chars;
    }  /*  if JAMMED  */

    if (IsStatusFlagSet (SELECTED_SPEC_EXPR))
    {
        sprintf (buffer, ",%s", EV_NS(to_cmd_line ()));
        int num_chars = strlen (buffer);
        for (int ii = 0; ii < num_chars; ii++)
            check_sum += (int) buffer[ii];
        return num_chars;
    }

    if ((input_str.IsNull()) || (*(char *) input_str == '\0'))
    {
        *buffer = '\0';
        return 0;
    }

    RpnNode *rpn_list = rpnList.GetListPtr();
    if (rpn_list == NULL)
    {
        *buffer = '\0';
        return 0;
    }
    int num_chars = 0;
    for (int ii = 0; rpn_list[ii].GetTokenType() != END_OF_RPN; ii++)
    {
        const int temp_buffer_size = 80;
        char temp_buffer[temp_buffer_size];
        switch (rpn_list[ii].GetTokenType())
        {
          case F_CONST:
              sprintf (temp_buffer, ",%g", rpn_list[ii].GetValue() );
              num_chars += str_adjust (buffer + num_chars, buffer_size - num_chars, temp_buffer, check_sum);
              break;
          case B_CONST:
          case ENUM_CONST:
              sprintf (temp_buffer, ",%d", rpn_list[ii].GetEnumValue() );
              num_chars += str_adjust (buffer + num_chars, buffer_size - num_chars, temp_buffer, check_sum);
              break;
          case FLOAT_REFERENCE:
              sprintf (temp_buffer, ",&%g", rpn_list[ii].GetValue() );
              num_chars += str_adjust (buffer + num_chars, buffer_size - num_chars, temp_buffer, check_sum);
              break;
          case STRING_REFERENCE:
	    {
	      char *my_buffer = temp_buffer;
	      const char *theString = (const char *) rpn_list[ii].GetStrPtr();
	      if (theString && ((strlen(theString) + 1) > temp_buffer_size))
		my_buffer = new char[strlen(theString) + 1];
              sprintf (my_buffer, ",&<%s>", EV_NS(theString));
              num_chars += str_adjust (buffer + num_chars, buffer_size - num_chars, my_buffer, check_sum);
	      if (my_buffer != temp_buffer)
		delete [] my_buffer;
              break;
	    }
          case OBJECT_REFERENCE:
            {
              Expr *ee = rpn_list[ii].GetExprPtr();
              sprintf (temp_buffer, "ObjectReference: %s,",
                       ee ? ee->to_cmd_line() : "NULL");
              num_chars += str_adjust (buffer + num_chars, buffer_size - num_chars, temp_buffer, check_sum);
              break;
            }
          case STR_CONST:
	    {
	      char *my_buffer = temp_buffer;
	      const char *theString = (const char *) rpn_list[ii].GetStrPtr();
	      if (theString && ((strlen(theString) + 1) > temp_buffer_size))
		my_buffer = new char[strlen(theString) + 1];
              sprintf (my_buffer, ",STR:%s", EV_NS(theString));
              num_chars += str_adjust (buffer + num_chars, buffer_size - num_chars, my_buffer, check_sum);
	      if (my_buffer != temp_buffer)
		delete [] my_buffer;
              break;
	    }
          case SHARED_MEM_PTR:
              sprintf (temp_buffer, ",SHM:%s", EV_NS(rpn_list[ii].GetShmptr().to_cmd_line ()));
              num_chars += str_adjust (buffer + num_chars, buffer_size - num_chars, temp_buffer, check_sum);
              break;
          case OBJECT_REF:
            {
              sprintf (temp_buffer, ",ObjRef Expr:%s", EV_NS(rpn_list[ii].GetExprPtr()->to_cmd_line ()));
              break;
            }
          case TEST_NUMBER_REF:
            {
              sprintf (temp_buffer, ",TestNumRef Expr:%s", EV_NS(rpn_list[ii].GetExprPtr()->to_cmd_line ()));
              break;
            }
          case NAME_NO_DOT:
          case NAME:
          case EXPR_PTR:
              {
                  unsigned int temp_ck_sum = 0;
                  num_chars += rpn_list[ii].GetExprPtr()->FlattenRPN( buffer + num_chars, buffer_size - num_chars, temp_ck_sum );
                  check_sum += temp_ck_sum;
                  break;
              };
          case FUNCTION:
              sprintf (temp_buffer, ",%s():%d", EV_NS(tr_func_table[rpn_list[ii].GetFunctionIndex()].name), rpn_list[ii].GetFunctionParamCount() );
              num_chars += str_adjust (buffer + num_chars, buffer_size - num_chars, temp_buffer, check_sum);
              break;
          case USER_FUNCTION:
              {
                  EVO_UFMid *ufmid_ptr = (EVO_UFMid*) rpn_list[ii].GetMidPtr()->GetMidPtr().dref();
                  sprintf (temp_buffer, ",%s():%d", EV_NS(ufmid_ptr->GetFullName ()), ufmid_ptr->GetNumOfArgs ());
                  num_chars += str_adjust (buffer + num_chars, buffer_size - num_chars, temp_buffer, check_sum);
              }
              break;
          case UTL_USER_FUNCTION:
              {
                  UTL_FuncCallExec *funcExec = rpn_list[ii].GetUtlMidPtr();
                  sprintf (temp_buffer, ",%s():%d", funcExec->GetName(), funcExec->GetNumParams());
                  num_chars += str_adjust (buffer + num_chars, buffer_size - num_chars, temp_buffer, check_sum);
                  break;
              }
          default:
              buffer[num_chars++] = char ('!' + (int) rpn_list[ii].GetTokenType() );
              check_sum += (int) rpn_list[ii].GetTokenType();
              break;
        }
        tr_assert (buffer_size > num_chars);
    }
    buffer[num_chars] = '\0';
    return num_chars;
}
