/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: gen_reg_info.cxx

    Created:  Mark Deome,  Date 11-9-89

    Purpose: Generate software include files for enVision hardware drivers. 
	include:
		reg_info.c		HWP data structure.	
		ss_reg_info.c		HWP data structure for stored states.

    Coding and Maintenance Information:

    History:
        11-07-96 .vas. Added ADDRESS to BOARD keywords (SPR LTXtr08546)
        11-27-96  vas  Added register name alias DEFINE: keyword (SPR LTXtr08879)
        12-13-96  vas  Removed short register primitive declarations for Delta Series (SPR LTXtr08407)
        04-01-97  vas  Corrected FMTA32 'shift_count' member (SPR LTXtr08407)
        06-12-97  vas  Added all-pin-write/all-reg-write mods (SPR LTXtr11584)
        06-25-97  vas  Deleted 'EXCEPTION: SR' from generating reg exception routine call (SPR LTXtr11584)
        06-30-97  vas  Deleted 'EXCEPTION: Sx' from generating reg exception routine call (SPR LTXtr11584)

   ***************************************************************************** */
#include <stdio.h>
#include <string.h>
#include <reg_dat.h>

/* ***************************************************************************** */
/* File wide Globals */
/* ***************************************************************************** */

extern char conf_enum[];
extern char conf_enum_elem[];
extern char old_conf_enum[];
extern char old_conf_enum_elem[];
extern char sim_char;
extern char hw_ex_char;
extern char param_name[];            /* limits parameter name */

extern int enum_count;
extern int use_cal;
extern int sim_counter;
extern int catch_offset;
extern int last_catch_value;
extern int dynamic_config_ex;
extern int reg_counter,special_limits,use_catch,catch_mul;
extern  int range_count,twos_complement;
extern unsigned32 msb_bit_value, flt_mask;
extern unsigned int  write_mask;       /* keep write mask for "test_reg" */
extern unsigned int  read_mask;                /* keep read mask for "test_reg" */
extern int  rw_flag;                   /* when set, bit 0: read, bit 1: write */
extern unsigned int  wr_mask_bits;     /* write mask bit word */
extern control_process proc_mode;      /* control process mode */
extern boolean short_regs;             /* enable short data register read/write primitives */

extern int line_no;
extern char *data_file_name;
extern char reg_name[];

extern struct range_struct ranges[];


//#define STORED_STATE_SUFFIX	"_SS"
#define ROUTINE_ARGS		"()"


/* Since all reg_info.c requires is to know that these symbols are there, actual */
/* prototypes is not needed for C. However this will not work for C++ */

//static char *std_SS_proto_sl[] = {	/* those that required Stored states */
//	"void tr_write",
//	"void tr_write_s",
//	"void wr_catch_std",
//	"void wr_catch_std_s",
//	"void wr_catch_wpb",
//	"void wr_catch_wpb_s",
//	(char *) NULL
//};

//static char *std_noSS_proto_sl[] = { /* those routines that do not require stored states */
//	"int32 wr_std_cal(reg_names, int32, float, int32);",
//	"tr_float_t rd_std_cal(reg_names, int32, int32, int32);",
//	"int32 tr_read(reg_names, int32);",
//	"int32 tr_read_s(reg_names, int32);",
//	"int32 rd_catch_std(reg_names, int32);",
//	"int32 rd_catch_std_s(reg_names, int32);",
//	(char *) NULL
//};

//static char *std_SS_proto[] = {	/* those that required Stored states */
//	"void tr_write",
//	"void wr_catch_std",
//	"void wr_catch_wpb",
//	(char *) NULL
//};

//static char *std_noSS_proto[] = { /* those routines that do not require stored states */
//	"int32 wr_std_cal(reg_names, int32, float, int32);",
//	"tr_float_t rd_std_cal(reg_names, int32, int32, int32);",
//	"int32 tr_read(reg_names, int32);",
//	"int32 rd_catch_std(reg_names, int32);",
//	(char *) NULL
//};

static const char *std_reg_info_proto[] = { /* generic routines */
	"int32 wr_std_cal(reg_names, int32, float, int32);",
	"tr_float_t rd_std_cal(reg_names, int32, int32, int32);",
	"void ev_DefHWPConfig(reg_names);",
	(char *) NULL
};

/* *****************************************************************************
   Routine: print_except_proto
   Purpose: Per register write / read exception routine declarations for catch.
   *****************************************************************************
 */

void print_except_proto( FILE *fp)
{
  if(strcmp(reg_array[clone_index].tester,current_tester) == 0)
  {
  if (hw_ex_char != 'x')
  {
    if( reg_array[clone_index].reg_def )
        fprintf(fp,"void config_%s (reg_names);\n", EV_NS(def_reg_array[clone_index].base_reg));
    else
        fprintf(fp,"void config_%s (reg_names);\n", EV_NS(reg_array[clone_index].reg_id));
  }

  if (use_cal) {
    fprintf(fp,"int32 wr_cal_%s (reg_names, int32, tr_float_t, int32);\n", EV_NS(reg_array[clone_index].reg_id));
    fprintf(fp,"tr_float_t rd_cal_%s (reg_names, int32, int32, int32);\n", EV_NS(reg_array[clone_index].reg_id));
    fprintf(fp,"int32 ld_cal_%s (ev_cal_table_t *, int32, int32);\n", EV_NS(reg_array[clone_index].reg_id));
  }
  }
}


static void
print_proto( FILE *fp )
{
  int cnt = 0;

  fprintf(fp, "int32 stored_state_error();	/* called if read is called during a stored state */\n");

  //  if (short_regs) {  /* do the version with short & long data registers */
  //     while(std_noSS_proto_sl[cnt] != (char *) NULL) {
  //        fprintf(fp,"%s\n", std_noSS_proto_sl[cnt]);
  //        cnt++;
  //     }
//     cnt = 0;
//     while(std_SS_proto_sl[cnt] != (char *) NULL) {
//        fprintf(fp,"%s(reg_names, int32, int32);\n", std_SS_proto_sl[cnt]);
//        fprintf(fp,"%s%s(reg_names, int32, int32);\n", std_SS_proto_sl[cnt], STORED_STATE_SUFFIX);
//        cnt++;
//     }
  //  } else {  /* do the version with only long data registers */
     while(std_reg_info_proto[cnt] != (char *) NULL) {
        fprintf(fp,"%s\n", EV_NS(std_reg_info_proto[cnt]));
        cnt++;
     }
//     cnt = 0;
//     while(std_SS_proto[cnt] != (char *) NULL) {
//        fprintf(fp,"%s(reg_names, int32, int32);\n", std_SS_proto[cnt]);
//        fprintf(fp,"%s%s(reg_names, int32, int32);\n", std_SS_proto[cnt], STORED_STATE_SUFFIX);
//        cnt++;
//     }
     //  }

  sequencer(print_except_proto,fp);			/* get declarations of exception routines */

}



/* *****************************************************************************
   Routine: print_reg_info_entry
   Purpose: Per register HWP c_struct generator for reg_info.c
   ***************************************************************************** */

void print_reg_info_entry( FILE *fp2 )
{

  int ii,zz,str_size,temp_num;
  int sign_bit;
  int sign_extend;
  char config_buff[MED_BUFF];
  int temp_catch_off;
  
  boolean valid_reg = ( strcmp(reg_array[clone_index].tester,current_tester) == 0);
  if (use_catch) 
  {			/* if CATCH keyword used */
      catch_offset += last_catch_value;
      temp_catch_off = catch_offset;
  } 
  else 
  {
    if (!strcmp(reg_array[clone_index].reg_id, "LAST_REG"))
      temp_catch_off = catch_offset;            /* LAST_REG holds last offset to catch memory */
    else
      temp_catch_off = 0;            /* if not CATCH, set offset to 0 */
  }

  boolean valid_tester = ((strcmp(reg_array[clone_index].reg_id,"LAST_REG") == 0) || (strcmp( reg_array[clone_index].tester,current_tester) == 0));  // for current tester only -or LAST_REG

  // generate the register/board base address
  if(valid_tester) // for current tester only
  {
  if ((reg_array[clone_index].addr_type == FMTA32) || (reg_array[clone_index].addr_type == SWFA32)) 
  {
     temp_num = reg_array[clone_index].bd_base_add | reg_array[clone_index].offset;
  }
  else 
  {
     temp_num = reg_array[clone_index].reg_number;
     if ((temp_num & PSEUDO_ADDR) == PSEUDO_ADDR)
     {
        temp_num = (temp_num & 0x0000FFFF) | 0xD2000000;	/* want vsb address in table */
     }
     else if (!(temp_num & ABSOLUTE_ADDR_MASK))
     { /* if not an absolute address */
        if ((temp_num & (LTX_BUS_MASK | 0x00008000)) == (LTX_BUS_MASK | 0x00008000)) // TPA format register
           temp_num |= TPA_TRILLIUM_BUS;
        else if ((temp_num & TESTER_BUS_ID_MASK) == LTX_BUS_MASK)
        {
           temp_num |= TPA_LTX_BUS;
        }
        else
        {
           temp_num |= TPA_TRILLIUM_BUS;
        }
     }
  }
  }
  else temp_num = 0;

  if (range_count) range_count--;	/* decrement count to get amount of entries */

  for (ii = 0; ii <= reg_array[clone_index].max_range_count; ii++)
    {
      fprintf(fp2," { \"%s\",", EV_NS(reg_array[clone_index].reg_id));		/* print char string of name */
      str_size = strlen (reg_array[clone_index].reg_id);
      str_size =  20 - str_size;
      for (zz = 0; zz < str_size; zz++)					/* align spacing in file */
        fprintf(fp2," ");

      if( ii > range_count || !valid_tester )
      	fprintf(fp2," 0,");
      else
        fprintf(fp2," %d,", get_map_flag(reg_array[clone_index].addr_type)); 	/* mapped flag */

      if( ii > range_count || !valid_tester)
        fprintf(fp2," 0x%X, 0x%X, %d, %d, 0x%X,",0,0,0,0,0);
      else
        fprintf(fp2," 0x%08X, 0x%08X, %3d, %3d, 0x%08X,", temp_catch_off,wr_mask_bits, encodeFormat( reg_array[clone_index].addr_type),
              get_max_items(reg_array[clone_index].addr_type),write_mask);
      
      if (use_cal)							/* calibration routine needed */
	if( ii > range_count || !valid_tester)
            fprintf(fp2," %s, %s, %s, 0 ,", EV_NS("wr_std_cal"),EV_NS("rd_std_cal"),EV_NS("NULL"));
	else
          fprintf(fp2," wr_cal_%-10s, rd_cal_%-10s, ld_cal_%-10s, 0 ,", 
		EV_NS(reg_array[clone_index].reg_id),EV_NS(reg_array[clone_index].reg_id),EV_NS(reg_array[clone_index].reg_id));
      else
          fprintf(fp2," %-17s, %-17s, %-17s, 0 ,", EV_NS("wr_std_cal"),EV_NS("rd_std_cal"),EV_NS("NULL"));

      if( ii > range_count || !valid_tester)
        fprintf(fp2," { %e, %e }, { %e, %e },", (double)0,(double)0,(double)0,(double)0);
      else
        fprintf(fp2," { %16.12e, %16.12e }, { %16.12e, %16.12e },", 
              		1/::ranges[ii].lsb,
			::ranges[ii].offset + (::ranges[ii].lsb*::ranges[ii].half_lsb),
			::ranges[ii].offset, ::ranges[ii].lsb);

      if( ii > range_count || !valid_tester)
        fprintf(fp2," 0x%X, 0x%X, %d, %d,",0,0,0,0);
      else
       fprintf(fp2," 0x%08X, 0x%08X, %2d, %6d,",
              temp_num, reg_array[clone_index].size,
              get_shift_count(reg_array[clone_index].addr_type, reg_array[clone_index].board_name),
              get_addr_mask(reg_array[clone_index].addr_type, reg_array[clone_index].board_name));

 if (twos_complement)			/* if TWOSCOMP keyword used */
      {
	  sign_bit = msb_bit_value;					/* get msb */
	  sign_extend = (~sign_bit) - (sign_bit - 1);	/* and sign extension */
      }
  else 
      {
	  sign_bit = 0;
	  if ((strcmp(current_tester,"DNT") == 0) || (strcmp(current_tester,"VX4") == 0) || (strcmp(current_tester,"VX500") == 0))
	    sign_extend = flt_mask;
	  else
	  sign_extend = ::ranges[ii].flt_mask;
      }

      if( ii > range_count || !valid_tester)
        fprintf(fp2," 0x%X, 0x%X, %d, 0x0,",0,0,0);
      else
        fprintf(fp2," 0x%08X, 0x%08X, %d, 0x0,",sign_bit,sign_extend,secure_reg);

      if( ii > range_count || !valid_tester )
        fprintf(fp2," %e, %e, %e, %d,",(double)0,(double)0,(double)0,(int)0);  //SPR 161389
      else
        fprintf(fp2," %16.12e, %16.12e, %e, %2d,",::ranges[ii].limit_lo,
                   ::ranges[ii].limit_hi,::ranges[ii].half_lsb,get_catch_divide(reg_array[clone_index].addr_type));

      if( ii <= range_count && valid_tester && hw_ex_char != 'x')
      {
      /* hw_ex_char is forced to 'W' (or 'B") for the all-reg-write exception register */
	      if( reg_array[clone_index].reg_def )
		sprintf(config_buff,"config_%s,", EV_NS(def_reg_array[clone_index].base_reg));
	      else
		sprintf(config_buff,"config_%s,", EV_NS(reg_array[clone_index].reg_id));
      }
      else {
	if (strlen(reg_array[0].hwp_def) > 0)
	  sprintf(config_buff,"%s,",reg_array[0].hwp_def);
        else
	  sprintf(config_buff,"ev_DefHWPConfig,");
      }

      fprintf(fp2," %14s", EV_NS(config_buff)); 			/* configuration routine names */
      if(!valid_reg)
	fprintf(fp2,"EVt_INVALID_REG,");
      else
	fprintf(fp2," %s ,",get_format(reg_array[clone_index].addr_type) ); 	/*format of register*/
      
      if(strcmp(reg_array[clone_index].reg_id,"LAST_REG") == 0){
	fprintf(fp2," %-20s,", EV_NS(reg_array[clone_index].reg_id));
	sprintf(config_buff,"FIRST_REG");
	fprintf(fp2," %s ",EV_NS(config_buff));

      }
      else
      {
	
	if (!ii){				/* if first time through */
	  if(valid_reg)
	    fprintf(fp2," %-20s,", EV_NS(reg_array[clone_index].reg_id));
	  else
	    fprintf(fp2," X_%-20s,", EV_NS(reg_array[clone_index].reg_id));
	}
      
	else{			/* insure unique names */
	  if(valid_reg)
	    fprintf(fp2," R%02d%-17s,", ii,EV_NS(reg_array[clone_index].reg_id));
	  else
	    fprintf(fp2," X_R%02d%-17s,", ii,EV_NS(reg_array[clone_index].reg_id));
	}
	fprintf(fp2," %s ",EV_NS(reg_array[clone_index].group_reg));
      }
     

	  
      
      fprintf(fp2," },\n");
    }

  if (use_catch)
    last_catch_value = get_max_items(reg_array[clone_index].addr_type) * catch_mul;	/* offset into catch memory array */
}
	

/* *****************************************************************************
   Routine: reg_info_include
   Purpose: generation of reg_info.c
   ***************************************************************************** */

void reg_info_include( FILE *fp, const char *file )
{
  if( fp == NULL ) return;
  fprintf(fp,"#if defined(TPA)\n");
  file_header(fp, file);
  cgen_header(fp, file);
  fprintf(fp,"#include <reg_arrays.h>\n\n");

  print_proto(fp);

  fprintf(fp,"\n\nstruct reg_info_t reg_info[] = {\n");

  fprintf(fp," FIRST_REG_ENTRY, \n ");

  // allocate space for the range cache
  cached_rr_list = new LinkedList<cached_register_ranges>();

  sequencer (cache_register_ranges,fp);			/* get c-struct data */

  fill_in_defined_register_data();

  output_cached_data(print_reg_info_entry,fp );
						/* process footer */
  clone_index++;
  sprintf(reg_array[clone_index].reg_id,"%s",EV_NS(DEF_LAST_REG));
  print_reg_info_entry( fp );

  fprintf(fp,"};\n");

  fprintf(fp,"#endif  /* TPA */\n");
  fclose(fp); fp = 0;
}
