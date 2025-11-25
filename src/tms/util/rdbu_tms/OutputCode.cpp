//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Part of rdbu_tms which generates the actual code after the
//    database has been read in.
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************

#include "OutputCode.hxx"
#include <mtplib/ev_iostream.hxx>

#define GAIN(lsb)    (lsb)
#define INVGAIN(lsb) (1.0/lsb)

String mask_and_shift(const char *thing, unsigned int mask, int shift);
String board_id_func(const char*, const char*, Array<DataParam>&);

// Basic argument configurations
const char *reg_rarg =  "const evTestCh &inst";
const char *reg_rarg_no_var =  "const evTestCh &";
const char *reg_warg =  "const evTestCh &inst, const unsigned int data";
const char *reg_warg_no_var =  "const evTestCh &, const unsigned int ";
const char *reg_fwarg = "const evTestCh &inst, const float data";
const char *reg_rinst = "inst";
const char *reg_winst = "inst, data";
const char *mem_rarg  = "const evTestCh &inst, const unsigned int offset";
const char *mem_warg  = "const evTestCh &inst, const unsigned int offset, const unsigned int data";
const char *mem_fwarg = "const evTestCh &inst, const unsigned int offset, const float data";
const char *mem_rinst = "inst, offset";
const char *mem_winst = "inst, offset, data";

old_bool Board::OutputCode(void) {
	FILE *hxx_file = stdout, *cxx_file = stdout;
	String filename_cxx = Name() + ".cxx";
	String filename_hxx = Name() + ".hxx";
	String definehxx = Name().upper_case() + "_HXX";
	int iter = 0, iter2 = 0, iter3 = 0;

	// Variables for register handling
	Register *reg  = NULL;
	Memory   *mem  = NULL;
	Data     *data = NULL;
	unsigned int mask_value1 = 0, mask_value2 = 0;
	String format;
	StringArray types, reg_addr_funcs, mem_addr_funcs;
	old_bool exc_needed_flag = FALSE;
	unsigned int comp_addr_bus_width = 0, comp_data_bus_width = 0;
	
	// We write both files at the same time, this is a little harder to follow but it
	// makes the code much easier and has much less redundancy.

	hxx_file = fopen( (const char*) filename_hxx, "w" );
	cxx_file = fopen( (const char*) filename_cxx, "w" );

	// ifndef/def
	fprintf(hxx_file, "#ifndef %s\n#define %s\n\n", (const char*) definehxx, (const char*) definehxx );

	// Comments
	{
		StringArray elems = notes.explode('\n');
		String cnotes = elems.join("\n//\t    ");

		fprintf(hxx_file, "//\n//\t*** THIS FILE IS AUTO GENERATED FROM RDBU, DO NOT EDIT ***\n"
			"//\n"
			"//\t%-12s : %s\n"
			"//\t%-12s : %s\n"
			"//\t%-12s : (Last Mod: %s)\n"
			"//\t    %s\n"
			"//\n\n",
			"Name", (const char*) Name(),
			"Description", (const char*) cnotes,
			"History", (const char*) ( last_mod.unix_time == -1 ?
				history[-1].date.DateString() : last_mod.DateString() ),
			"" );
		fprintf(cxx_file, "//\n//\t*** THIS FILE IS AUTO GENERATED FROM RDBU, DO NOT EDIT ***\n"
			"//\n"
			"//\t%-12s : %s\n"
			"//\t%-12s : %s\n"
			"//\t%-12s : (Last Mod: %s)\n"
			"//\t    %s\n"
			"//\n\n",
			"Name", (const char*) Name(),
			"Description", (const char*) cnotes,
			"History", (const char*) ( last_mod.unix_time == -1 ?
				history[-1].date.DateString() : last_mod.DateString() ),
			"" );
	}

	// Determine if and what the exceptions are for this file.
	reg_addr_funcs.clear();
	if( address_type.addr_calc_func.length() ) {
		reg_addr_funcs += address_type.addr_calc_func;
		exc_needed_flag = TRUE;
	}
	for(iter = 0; iter < registers.length(); iter++ ) {
		if( registers[iter].address_type.addr_calc_func.length() ) {
			if( reg_addr_funcs.member( registers[iter].address_type.addr_calc_func ) == -1 ) {
				reg_addr_funcs += registers[iter].address_type.addr_calc_func;
			}
			exc_needed_flag = TRUE;
		} else if( registers[iter].exception.is_exception( Exception::ET_READ_HW ) ||
				registers[iter].exception.is_exception( Exception::ET_WRITE_HW ) ) {
			exc_needed_flag = TRUE;
		}

		// Build the composite address type for later use
		registers[iter].address_type.CompositeWith( address_type );
	}
	for(iter = 0; iter < memories.length(); iter++ ) {
		if( memories[iter].address_type.addr_calc_func.length() ) {
			if( mem_addr_funcs.member( memories[iter].address_type.addr_calc_func ) == -1 ) {
				mem_addr_funcs += memories[iter].address_type.addr_calc_func;
			}
			exc_needed_flag = TRUE;
		}

		// Build the composite address type for later use
		memories[iter].address_type.CompositeWith( address_type );
	}

	// Includes
	fprintf(hxx_file, "#include <tms/TMSBoards.hxx>\n\n" );

	// Includes (in cxx)
	fprintf(cxx_file, "#include \"%s\"\n\n", (const char*) filename_hxx );
	if( exc_needed_flag ) {
		fprintf(cxx_file,
			"// Hand generated exception code\n"
			"#undef EVC_%s_CXX\n"
			"#include \"evc%s.cxx\"\n"
			"#ifndef EVC_%s_CXX\n"
			"#error Exception code is required for this to compile fully.\n"
			"#endif\n"
			"\n",
			(const char*) Name().upper_case(), (const char*) Name(), (const char*) Name().upper_case() );
	}

	// Generate the variable list in the cxx file
	for(iter = 0; iter < registers.length(); iter++ ) {
		fprintf(cxx_file, "%-20s %s;\n", (const char*) ( registers[iter].Name() + "_Reg" ),
				(const char*) registers[iter].Name() );
	}
	for(iter = 0; iter < memories.length(); iter++ ) {
		fprintf(cxx_file, "%-20s %s;\n", (const char*) ( memories[iter].Name() + "_Mem" ),
				(const char*) memories[iter].Name() );
	}
	if( Name().length() ) {
		fprintf(cxx_file, "%-20s %s;\n", (const char*) ( Name() + "_Brd" ),
				(const char*) Name() );
	}
	fprintf(cxx_file, "\n");

	// TPA section
	fprintf(hxx_file, "#if defined(TMS)\n\n" );

	// Do all the extern functions for Address exceptions
	if( reg_addr_funcs.length() ) {
		fprintf(hxx_file, "//\n// External functions for mapping the address\n//\n\n" );
	}
	for(iter = 0; iter < reg_addr_funcs.length(); iter++ ) {
		fprintf(hxx_file,
			"extern unsigned int *%s(int, unsigned int, unsigned int, int, int);\n",
			(const char*) reg_addr_funcs[iter] );
	}
	for(iter = 0; iter < mem_addr_funcs.length(); iter++ ) {
		fprintf(hxx_file,
			"extern unsigned int *%s(int, unsigned int, unsigned int, unsigned int, int, int);\n",
			(const char*) mem_addr_funcs[iter] );
	}
	if( reg_addr_funcs.length() ) {
		fprintf(hxx_file, "\n");
	}
	
	// Do all registers
	for(iter = 0;iter < registers.length(); iter++ ) {
		// Make things easier to get at
		reg = &registers[iter];

		// NOTE: We're only currently handling the FIRST data section, (this handles most cases)
		data = &reg->data[0];

		// Build the composite busses
		comp_addr_bus_width = ( reg->bus_addr_size ? reg->bus_addr_size :
			( bus_addr_size ? bus_addr_size : 32 ) );
		comp_data_bus_width = ( reg->bus_data_size ? reg->bus_data_size :
			( bus_data_size ? bus_data_size : 32 ) );

		// Build the masks
		if( reg->address_type.instances < 1 ) {
			reg->address_type.instances = 1;
			mask_value1 = 0;
		} else {
			for( iter2 = 1, mask_value1 = 0; iter2 < reg->address_type.instances; iter2 *= 2 ) 
			   mask_value1 |= iter2;
		}

		// Print the comment
		fprintf(hxx_file, "//\n// %-15s %s ", (const char*) reg->Name(),
				(const char*) ReadWrite_to_str(reg->base_address.read_write) );
		if( reg->base_address.hs_mode == BaseAddress::HS_SOFTWARE ) {
			fprintf(hxx_file, "*SOFTWARE*" );
		} else {
			fprintf(hxx_file, "0x%08X", reg->base_address.relative_address + base_address );
		}
		fprintf(hxx_file, " - %s\n//\n\n", (const char*) reg->title );

		// Do all defines for Data Params blocks
		for( iter2=0 ; iter2<data->data_params.length() ; iter2++ ) {

			// If it's writable, we need a way to set the value
			if( data->data_params[iter2].data_behavior & DB_WRITE ) {
				if( data->data_params[iter2].protect_bit != -1 ) {
					fprintf(hxx_file, "#define %s_%s_Set(MY_VAL) ( %s | 0x%X )\n",
						(const char*) reg->Name(),
						(const char*) data->data_params[iter2].Name(),
						(const char*) mask_and_shift( mask_and_shift( "(MY_VAL)", 0xFFFFFFFF,
							( data->data_params[iter2].shift() ) ),
							data->data_params[iter2].mask(), 0 ),
						1 << data->data_params[iter2].protect_bit );
				} else {
					fprintf(hxx_file, "#define %s_%s_Set(MY_VAL) %s\n",
						(const char*) reg->Name(),
						(const char*) data->data_params[iter2].Name(),
						(const char*) mask_and_shift( "(MY_VAL)", data->data_params[iter2].mask(),
							-( data->data_params[iter2].shift() ) ) );
				}
			}

			// If it's readable, we need a way to get the value
			if( data->data_params[iter2].data_behavior & DB_READ ) {
				fprintf(hxx_file, "#define %s_%s_Get(MY_VAL) %s\n",
					(const char*) reg->Name(),
					(const char*) data->data_params[iter2].Name(),
					(const char*) mask_and_shift( "(MY_VAL)", data->data_params[iter2].mask(),
						-( data->data_params[iter2].shift() ) ) );
			}

			// If either one is here, we need the enum
			if( ( data->data_params[iter2].data_behavior & DB_BOTH ) &&
					data->data_params[iter2].control_elems.length() ) {
				fprintf(hxx_file, "\nenum %s_%s_%s_%s {\n",
					(const char*) reg->Name(),
					(const char*) data->data_params[iter2].Name(),
					(const char*) data->data_params[iter2].control_elems[iter3].sel_name,
					"STUFF" );
				for( iter3=0 ; iter3<data->data_params[iter2].control_elems.length() ;
						iter3++ ) {
					fprintf(hxx_file, "\t %s_%s_%s = %d%s",
						(const char*) reg->Name(),
						(const char*) data->data_params[iter2].Name(),
						(const char*) data->data_params[iter2].control_elems[iter3].sel_name,
						data->data_params[iter2].control_elems[iter3].bit_setting,
						iter3 == data->data_params[iter2].control_elems.length()-1 ?
							"\n};\n" : ",\n"
						);
				}
			}

			// If we got anything, we output a blank line
			if( ( data->data_params[iter2].data_behavior & DB_BOTH ) ) {
				fprintf(hxx_file, "\n");
			}
		}
		
		// Begin the class
		fprintf(hxx_file, "class %s_Reg : public evRegister {\n", (const char*) reg->Name() );

		// We need some registers to simulate reads
		if( ! reg->exception.is_exception( Exception::ET_READ_HW ) && 
			( reg->base_address.read_write & RW_READ ) == 0 &&
			reg->base_address.read_write & RW_WRITE ) {
			fprintf(hxx_file,
				"\t\tunsigned int read_exception[%d]; // Read Exceptions\n",
				reg->address_type.instances );
		}

		// Variables for calibration exception
		if( reg->exception.is_exception( Exception::ET_CALIBRATION ) ) {
			fprintf(hxx_file,
				"\t\tunsigned int cal_offset[%d];     // Floating Point Calibration Offset\n"
				"\t\tunsigned int cal_gain[%d];       // Floating Point Calibration Gain\n",
				reg->address_type.instances, reg->address_type.instances );
		}

		// public and constructior
		if( reg->exception.is_exception( Exception::ET_CALIBRATION ) ||
				( !reg->exception.is_exception( Exception::ET_READ_HW ) && 
				( reg->base_address.read_write & RW_READ ) == 0 &&
				reg->base_address.read_write & RW_WRITE ) ) {

			fprintf(hxx_file, "\tpublic:\n\t\t%s_Reg();\n\n",
				(const char*) reg->Name() );

			// We need to make code in the cxx file
			fprintf(cxx_file,
				"%s_Reg::"
				"\n%s_Reg() : evRegister(\"%s.%s\") {\n",
				(const char*) reg->Name(), (const char*) reg->Name(), (const char*) Name(),
				(const char*) reg->Name());

			if( reg->exception.is_exception( Exception::ET_CALIBRATION ) ) {
				fprintf(cxx_file, "\tResetCal();\n" );
			}

			if( ! reg->exception.is_exception( Exception::ET_READ_HW ) && 
					( reg->base_address.read_write & RW_READ ) == 0 &&
					reg->base_address.read_write & RW_WRITE ) {
				fprintf(cxx_file,
					"\tfor(int cnt = 0; cnt < %u; cnt++) {\n"
					"\t\tread_exception[cnt] = 0;\n"
					"\t}\n",
					mask_value1 + 1 ); // 32_to_64_porting
			}

			fprintf(cxx_file, "}\n\n" );
		} else {
			fprintf(hxx_file, "\tpublic:\n\t\t%s_Reg() : evRegister(\"%s.%s\") { }\n\n",
				(const char*) reg->Name(), (const char*) Name(), (const char*) reg->Name() );
		}

		// Do the address computation function
                // This method does not use pass-in variable, therefor reg_rarg_no_var is used
 		// instead of reg_rarg
		if( reg->base_address.hs_mode == BaseAddress::HS_SOFTWARE ) {
			// Address exception method
			fprintf(hxx_file,
				"\t\tunsigned int *Address(%s) {\n"
				"\t\t\treturn &(Storage);\n"
				"\t\t}\n\n",
				(const char*) reg_rarg_no_var );
		} else if( reg->address_type.addr_calc_func.length() ) {
			// User defined address function method
			fprintf(hxx_file,
				"\t\tunsigned int *Address(%s) {\n"
				"\t\t\t// Call the user defined address function\n"
				"\t\t\treturn %s(%s, 0x%08X, 0x%08uX, %d, %d);\n"
				"\t\t}\n\n",
				(const char*) reg_rarg, (const char*) reg->address_type.addr_calc_func,
				(const char*) reg_rinst, reg->base_address.relative_address + base_address,
				mask_value1, reg->address_type.instances, reg->address_type.shift ); // 32_to_64_porting
		} else {
			if( reg->address_type.instances > 1 ) {
				// Normal method with masking and shifting
				String str = mask_and_shift( "inst", mask_value1, reg->address_type.shift );
				fprintf(hxx_file,
					"\t\tunsigned int *Address(%s) {\n"
					"\t\t\treturn ( (unsigned int*) ( 0x%08X + %s ) );\n"
					"\t\t}\n\n",
					(const char*) reg_rarg, reg->base_address.relative_address + base_address,
					(const char*) str);
			} else {
				// Normal address method
				fprintf(hxx_file,
					"\t\tunsigned int *Address(%s) {\n"
					"\t\t\treturn ( (unsigned int*) 0x%08X );\n"
					"\t\t}\n\n",
					(const char*) reg_rarg_no_var, reg->base_address.relative_address + base_address );
			}
		}

		// Do the Read function
    		// This method does not use pass-in variable, therefor reg_rarg_no_var is used
		//instead of reg_rarg.
		if( reg->exception.is_exception( Exception::ET_READ_HW ) ) {
			// User written read method
			fprintf(hxx_file,
				"\t\t// %s_Reg::Read(%s) must be hand written\n"
				"\t\tconst unsigned int Read(%s);\n\n",
				(const char*) reg->Name(), (const char*) reg_rarg, (const char*) reg_rarg );
		} else if( reg->base_address.read_write & RW_READ ) {
			// Normal read method
			fprintf(hxx_file,
				"\t\tconst unsigned int Read(%s) {\n"
				"\t\t\treturn %s;\n"
				"\t\t}\n\n",
				(const char*) reg_rarg,
				(const char*) mask_and_shift( "lRead( Address(inst) )",
					make_mask( comp_data_bus_width - 1, 0 ), 0 )
				);
		} else if( reg->base_address.read_write & RW_WRITE ) {
			// Stored value exception method
			fprintf(hxx_file,
				"\t\tconst unsigned int Read(%s) {\n"
				"\t\t\treturn read_exception[ %s ];\n"
				"\t\t}\n\n",
				(const char*) reg_rarg, (const char*) mask_and_shift(
					(const char*) reg_rinst , mask_value1, 0 ) );
		} else {
			// No read or write defined (probably and error)
			fprintf(hxx_file,
				"\t\t// WARNING: This register seems to have no use!!!\n"
				"\t\tconst unsigned int Read(%s) {\n"
				"\t\t\treturn 0;\n"
				"\t\t}\n\n",
				(const char*) reg_rarg_no_var );
		}


		// Do the Write function
		if( reg->exception.is_exception( Exception::ET_WRITE_HW ) ) {
			// Hand written write method
			fprintf(hxx_file,
				"\t\t// %s_Reg::Write(%s) must be hand written\n"
				"\t\tunsigned int Write(%s);\n\n",
				(const char*) reg->Name(), (const char*) reg_warg, (const char*) reg_warg );
		} else if( reg->base_address.read_write & RW_WRITE ) {
			if( reg->exception.is_exception( Exception::ET_READ_HW ) ||
					reg->base_address.read_write & RW_READ ) {
				// Normal write method
				fprintf(hxx_file,
					"\t\tunsigned int Write(%s) {\n"
					"\t\t\treturn lWrite( Address(%s), data );\n"
					"\t\t}\n\n",
					(const char*) reg_warg, (const char*) reg_rinst );
			} else {
				// Normal write method with readback cache
				fprintf(hxx_file,
					"\t\tunsigned int Write(%s) {\n"
					"\t\t\tread_exception[ %s ] = data;\n"
					"\t\t\treturn lWrite( Address(%s), data );\n"
					"\t\t}\n\n",
					(const char*) reg_warg, (const char*) mask_and_shift(
						(const char*) reg_rinst, mask_value1, 0 ),
					(const char*) reg_rinst );
			}
		} else {
			// Read-only method
			// This method does not use pass-in variable, therefor reg_rarg_no_var is used
			// instead of reg_rarg.
			fprintf(hxx_file,
				"\t\t// Read-only register\n"
				"\t\tunsigned int Write(%s) {\n"
				"\t\t\treturn 0;\n"
				"\t\t}\n\n",
				(const char*) reg_warg_no_var );
		}

		// Do the floating point Read/Write
		if( reg->data[0].range_elems.length() != 0 ) {
			fprintf(hxx_file,
				"\t\tfloat ReadF(%s);\n"
				"\t\tfloat WriteF(%s);\n\n",
				(const char*) reg_rarg, (const char*) reg_fwarg );

			// Write the ReadF/WriteF routines (cxx)
			if( reg->exception.is_exception( Exception::ET_CALIBRATION ) ) {
				String msk_val = ( mask_and_shift( (const char*) reg_rinst, mask_value1, 0 ) )(2,-3);

				// ReadF with Cal exceptions
				fprintf(cxx_file,
					"float %s_Reg::\n"
					"ReadF(%s) {\n"
					"\treturn ( ( (float) Read(%s) * cal_gain[%s] ) + cal_offset[%s] );\n"
					"}\n\n",
					(const char*) reg->Name(), (const char*) reg_rarg, (const char*) reg_rinst,
					(const char*) msk_val, (const char*) msk_val );

				// WriteF with Cal exceptions
				fprintf(cxx_file,
					"float %s_Reg::\n"
					"WriteF(%s) {\n"
					"\treturn ( ( (float) Write(%s) - cal_offset[%s] ) / cal_gain[%s] );\n"
					"}\n\n",
					(const char*) reg->Name(), (const char*) reg_fwarg, (const char*) reg_winst,
					(const char*) msk_val, (const char*) msk_val );

			} else {
				// ReadF with no exceptions
				fprintf(cxx_file,
					"float %s_Reg::\n"
					"ReadF(%s) {\n"
					"\treturn ( ( (float) Read(%s) * %.12le ) + %.12le );\n"
					"}\n\n",
					(const char*) reg->Name(), (const char*) reg_rarg, (const char*) reg_rinst,
					GAIN(reg->data[0].range_elems[0].lsb),
					reg->data[0].range_elems[0].base_offset );

				// WriteF with no exceptions
				fprintf(cxx_file,
					"float %s_Reg::\n"
					"WriteF(%s) {\n"
					"\treturn ( ( (float) Write(%s) - %.12le ) * %.12le );\n"
					"}\n\n",
					(const char*) reg->Name(), (const char*) reg_fwarg, (const char*) reg_winst,
					reg->data[0].range_elems[0].base_offset,
					INVGAIN(reg->data[0].range_elems[0].lsb) );

			}
		}

		// Do the CalReset
		if( reg->exception.is_exception( Exception::ET_CALIBRATION ) ) {
			fprintf(hxx_file, "\t\tvoid ResetCal();\n\n" );
			fprintf(cxx_file,
				"void %s_Reg::\n"
				"ResetCal() {\n"
				"\tfor(int cnt = 0; cnt < %u; cnt++) {\n"
				"\t\tcal_offset[cnt] = %.12le;\n"
				"\t\tcal_gain[cnt] = %.12le;\n"
				"\t}\n"
				"}\n\n",
				(const char*) reg->Name(), mask_value1 + 1,
				reg->data[0].range_elems.length() ?
					reg->data[0].range_elems[0].base_offset : 0,
				reg->data[0].range_elems.length() ?
					GAIN(reg->data[0].range_elems[0].lsb) : 0 ); // 32_to_64_porting
		}

		// Do the Instances
		fprintf(hxx_file, "\t\tconst unsigned int Instances() { return %d; }\n\n",
				reg->address_type.tot_instances );

		// Do register type
		types.clear();
		types += "REGISTER_TYPE";
		if( reg->base_address.read_write == RW_BOTH ) {
			types += "READ_WRITE";
		} else if( reg->base_address.read_write == RW_READ ) {
			types += "READ_ONLY";
		} else if( reg->base_address.read_write == RW_WRITE ) {
			types += "WRITE_ONLY";
		}
		if( reg->base_address.hs_mode == BaseAddress::HS_SOFTWARE ) {
			types += "SOFTWARE_ONLY";
		}
		if( reg->data[0].range_elems.length() != 0 ) {
			types += "FLOATING_POINT";
		}
		fprintf(hxx_file, "\t\tconst evRegType Type() { return evRegType( %s ); }\n",
				(const char*) types.join(" | ") );

		// End out the class
		fprintf(hxx_file, "};\n\n" );

	}

	// Do all Memory elements
	for(iter = 0;iter < memories.length(); iter++ ) {
		// Make things easier to get at
		mem = &memories[iter];

		// Build the composite busses
		comp_addr_bus_width = ( mem->bus_addr_size ? mem->bus_addr_size :
			( bus_addr_size ? bus_addr_size : 32 ) );
		comp_data_bus_width = ( mem->bus_data_size ? mem->bus_data_size :
			( bus_data_size ? bus_data_size : 32 ) );

		// Build the masks
		if( mem->address_type.instances < 1 ) {
			mem->address_type.instances = 1;
			mask_value1 = 0;
		} else {
			for( iter2 = 1, mask_value1 = 0; iter2 < mem->address_type.instances; iter2 *= 2 ) 
			   mask_value1 |= iter2;
		}
		if( mem->address_type.size < 1 ) {
			mem->address_type.size = 0;
			mask_value2 = 0xFFFFFFFF;
		} else {
			mask_value2 = 0;
			for (size_t iter2 = 1; iter2 < mem->address_type.size; iter2 *= 2) 
			   mask_value2 |= iter2;
		}


		
		// Print the comment
		fprintf(hxx_file, "//\n// %-15s %s ", (const char*) mem->Name(),
				(const char*) ReadWrite_to_str(mem->base_address.read_write) );
		if( mem->base_address.hs_mode == BaseAddress::HS_SOFTWARE ) {
			fprintf(hxx_file, "*SOFTWARE*" );
		} else {
			fprintf(hxx_file, "0x%08X", mem->base_address.relative_address + base_address );
		}
		fprintf(hxx_file, " - %s\n//\n\n", (const char*) mem->title );

		// Begin the class
		fprintf(hxx_file, "class %s_Mem : public evMemory {\n", (const char*) mem->Name() );

		// We need some registers to simulate reads
		if( ! mem->exception.is_exception( Exception::ET_READ_HW ) && 
			( mem->base_address.read_write & RW_READ ) == 0 &&
			mem->base_address.read_write & RW_WRITE ) {
			fprintf(hxx_file,
				"\t\tunsigned int read_exception[%u]; // Read Exceptions\n",
				mem->address_type.size * mem->address_type.instances ); // 32_to_64_porting
		}

		// public and constructor
		fprintf(hxx_file, "\tpublic:\n\t\t%s_Mem() : evMemory(\"%s.%s\") { }\n\n",
			(const char*) mem->Name(), (const char*) Name(), (const char*) mem->Name() );

		// Do the Address function
		if( reg->base_address.hs_mode == BaseAddress::HS_SOFTWARE ) {
			// Address exception method
			fprintf(hxx_file,
				"\t\tunsigned int *Address(%s) {\n"
				"\t\t\treturn &(Storage);\n"
				"\t\t}\n\n",
				(const char*) mem_rarg );
		} else if( reg->address_type.addr_calc_func.length() ) {
			// User defined address function method
			fprintf(hxx_file,
				"\t\tunsigned int *Address(%s) {\n"
				"\t\t\t// Call the user defined address function\n"
				"\t\t\treturn %s(%s, 0x%08X, 0x%08uX, %d, %d);\n"
				"\t\t}\n\n",
				(const char*) mem_rarg, (const char*) mem->address_type.addr_calc_func,
				(const char*) mem_rinst, mem->base_address.relative_address + base_address,
				mask_value1, mem->address_type.instances, mem->address_type.shift ); // 32_to_64_porting
		} else {
			String str1 = mask_and_shift( "offset", mask_value2,
				( comp_addr_bus_width == 32 ? 2 : ( comp_addr_bus_width == 16 ? 1 : 0 ) )  );
			if( mem->address_type.instances > 1 ) {
				// Normal method with masking and shifting
				String str2 = mask_and_shift( "inst", mask_value1, mem->address_type.shift );
				fprintf(hxx_file,
					"\t\tunsigned int *Address(%s) {\n"
					"\t\t\treturn ( (unsigned int*) ( 0x%08X + %s + %s ) );\n"
					"\t\t}\n\n",
					(const char*) mem_rarg, mem->base_address.relative_address + base_address,
					(const char*) str1, (const char*) str2 );
			} else {
				// Normal address method
				fprintf(hxx_file,
					"\t\tunsigned int *Address(%s) {\n"
					"\t\t\treturn ( (unsigned int*) 0x%08X + %s );\n"
					"\t\t}\n\n",
					(const char*) mem_rarg, mem->base_address.relative_address + base_address,
					(const char*) str1 );
			}
		}

		// Do the Read function
		if( reg->exception.is_exception( Exception::ET_READ_HW ) ) {
			// User written read method
			fprintf(hxx_file,
				"\t\t// %s_Mem::Read(%s) must be hand written\n"
				"\t\tconst unsigned int Read(%s);\n\n",
				(const char*) mem->Name(), (const char*) mem_rarg, (const char*) mem_rarg );
		} else if( mem->base_address.read_write & RW_READ ) {
			// Normal read method
			fprintf(hxx_file,
				"\t\tconst unsigned int Read(%s) {\n"
				"\t\t\treturn %s;\n"
				"\t\t}\n\n",
				(const char*) mem_rarg,
				(const char*) mask_and_shift( "lRead( Address(inst, offset) )",
					make_mask( comp_data_bus_width - 1, 0 ), 0 )
				);
		} else if( reg->base_address.read_write & RW_WRITE ) {
			// Stored value exception method
			fprintf(hxx_file,
				"\t\tconst unsigned int Read(%s) {\n"
				"\t\t\treturn read_exception[ inst * offset ];\n"
				"\t\t}\n\n",
				(const char*) mem_rarg );
		} else {
			// No read or write defined (probably and error)
			fprintf(hxx_file,
				"\t\t// WARNING: This register seems to have no use!!!\n"
				"\t\tconst unsigned int Read(%s) {\n"
				"\t\t\treturn 0;\n"
				"\t\t}\n\n",
				(const char*) mem_rarg );
		}

		// Do the Write function
		if( mem->exception.is_exception( Exception::ET_WRITE_HW ) ) {
			// Hand written write method
			fprintf(hxx_file,
				"\t\t// %s_Mem::Write(%s) must be hand written\n"
				"\t\tunsigned int Write(%s);\n\n",
				(const char*) mem->Name(), (const char*) mem_warg, (const char*) mem_warg );
		} else if( mem->base_address.read_write & RW_WRITE ) {
			if( mem->exception.is_exception( Exception::ET_READ_HW ) ||
					mem->base_address.read_write & RW_READ ) {
				// Normal write method
				fprintf(hxx_file,
					"\t\tunsigned int Write(%s) {\n"
					"\t\t\treturn lWrite( Address(%s), data );\n"
					"\t\t}\n\n",
					(const char*) mem_warg, (const char*) mem_rinst );
			} else {
				// Normal write method with readback cache
				fprintf(hxx_file,
					"\t\tunsigned int Write(%s) {\n"
					"\t\t\tread_exception[ inst * offset ] = data;\n"
					"\t\t\treturn lWrite( Address(%s), data );\n"
					"\t\t}\n\n",
					(const char*) mem_warg, (const char*) mem_rinst );
			}
		} else {
			// Read-only method
			fprintf(hxx_file,
				"\t\t// Read-only Memory\n"
				"\t\tunsigned int Write(%s) {\n"
				"\t\t\treturn 0;\n"
				"\t\t}\n\n",
				(const char*) mem_warg );
		}

		// Do the Instances
		fprintf(hxx_file, "\t\tconst unsigned int Instances() { return %d; }\n\n",
				mem->address_type.tot_instances );

		// Do the Memory Size
		fprintf(hxx_file, "\t\tconst unsigned int MemorySize() { return 0x%08uX; }\n\n",
				mem->address_type.size ); // 32_to_64_porting

		// Do register type
		types.clear();
		types += "MEMORY_TYPE";
		if( mem->base_address.read_write == RW_BOTH ) {
			types += "READ_WRITE";
		} else if( mem->base_address.read_write == RW_READ ) {
			types += "READ_ONLY";
		} else if( mem->base_address.read_write == RW_WRITE ) {
			types += "WRITE_ONLY";
		}
		if( mem->base_address.hs_mode == BaseAddress::HS_SOFTWARE ) {
			types += "SOFTWARE_ONLY";
		}
		// **NOTE : We're not handling floating point memory spaces
		//if( mem->data[0].range_elems.length() != 0 ) {
		//	types += "FLOATING_POINT";
		//}
		if( mem->address_type.def_pointer_port_address ^ mem->address_type.def_pointer_address) {
			// **NOTE: We should do some sort of runtime warning here also.
			fprintf(hxx_file, "\t\t// WARNING: Incomplete pointer-port definition!\n" );
			mem->address_type.def_pointer_address      = 1;
			mem->address_type.def_pointer_port_address = 1;
		}
		if( mem->address_type.def_pointer_port_address ) {
			types += "POINTER_PORT";
			if( mem->address_type.def_auto_increment_address ) {
				types += "AUTOINCREMENT";
			}
		} else {
			types += "MEMORY_MAPPED";
		}
		fprintf(hxx_file, "\t\tconst evRegType Type() { return evRegType( %s ); }\n",
				(const char*) types.join(" | ") );
		//Add protected  functions to eliminate warnings hiding base class functions
		  fprintf(hxx_file,"\tprotected:\n");
 			 
		  fprintf(hxx_file,"\n\t\tunsigned int *Address(const evTestCh &inst) {\n"
			  "\t\t\treturn Address(inst, 0);\n"
			  "\t\t};\n");
		  fprintf(hxx_file, "\n\t\tconst unsigned int Read(const evTestCh &inst) {\n"
			  "\t\t\treturn Read(inst, 0);\n"
			  "\t\t};\n");
		  fprintf(hxx_file, "\n\t\tunsigned int Write(const evTestCh &inst, const unsigned int data) {\n"
			  "\t\t\treturn Write(inst, 0, data);\n"
			  "\t\t};\n");
		// End out the class
		fprintf(hxx_file, "};\n\n" );
	}

	// Make externs for all the registers
	for(iter = 0;iter < registers.length(); iter++ ) {
		fprintf(hxx_file, "extern %-20s %s;\n", (const char*) ( registers[iter].Name() + "_Reg" ),
				(const char*) registers[iter].Name() );
	}
	for(iter = 0;iter < memories.length(); iter++ ) {
		fprintf(hxx_file, "extern %-20s %s;\n", (const char*) ( memories[iter].Name() + "_Mem" ),
				(const char*) memories[iter].Name() );
	}
	fprintf(hxx_file, "\n// ****************************************************************\n\n" );

	// Write the board definition
	fprintf(hxx_file,
			"class %s_Brd : public evBoard {\n"
			"\tpublic:\n"
			"\t\t%s_Brd() : evBoard(\"%s\") { }\n\n",
            (const char*) Name(), (const char*) Name(), (const char*) Name() );

	if( board_id_reg_num == -1 ) {
		fprintf(hxx_file, "\t\t// No register is defined as board ID\n" );
	} else {

		// Write the basic board ID function
		fprintf(hxx_file,
			"\t\tunsigned int BoardIDValue(const evTestCh &inst = 0) {\n"
			"\t\t\treturn %s.Read(%s);\n\t\t}\n\n",
			(const char*) registers[board_id_reg_num].Name(), (const char*) reg_rinst );

		// Do the parameter based segments of the board id
		fprintf(hxx_file,
			"%s\n%s\n%s\n",
			(const char*) board_id_func("BoardID", "BOARD_ID",
								  registers[board_id_reg_num].data[0].data_params ),
			(const char*) board_id_func("BoardRev", "DASH",
								  registers[board_id_reg_num].data[0].data_params ),
			(const char*) board_id_func("BoardSerialNumber", "SER_NUM",
								  registers[board_id_reg_num].data[0].data_params )
			);
	
		// Write the installed test
		fprintf(hxx_file,
			"\t\tint IsInstalled(const evTestCh &inst = 0) {\n"
			"\t\t\treturn ( BoardID(inst) == 0x%X ? 1 : 0 );\n"
			"\t\t}\n\n",
			board_id );
	
		// Write the updated test
		if( revision ) {
			fprintf(hxx_file,
				"\t\tint IsUpdated(const evTestCh &inst = 0) {\n"
				"\t\t\treturn ( ( IsInstalled(inst) && BoardRev(inst) >= %d ) ? 1 : 0 );\n"
				"\t\t}\n\n",
				revision );
		} else {
			fprintf(hxx_file,
				"\t\tint IsUpdated(const evTestCh &inst = 0) {\n"
				"\t\t\treturn IsInstalled(inst);\n"
				"\t\t}\n\n" );
		}
	}

	// Finish the class and Write the board extern
	fprintf(hxx_file, "};\n\nextern %s_Brd %s;\n\n", (const char*) Name(), (const char*) Name() );

	// End TMS section
	fprintf(hxx_file, "#endif /* TMS */\n\n" );

	// endif
	fprintf(hxx_file, "#endif /* %s */\n", (const char*) definehxx );

	fclose(hxx_file);
	fclose(cxx_file);

	return TRUE;	
}

String mask_and_shift(const char *thing, unsigned int mask, int shift) {
	char mask_buf[256]; 
	String expr = shift && mask ? "( " : "";

	if( mask != 0xFFFFFFFF ) {
		sprintf(mask_buf, "( %s & 0x%X )", thing, mask);
		expr += mask_buf;
	} else if( mask != 0 ) {
		expr += thing;
	}

	if( shift > 0 && mask != 0 ) {
		sprintf(mask_buf, " << %d )", shift);
		expr += mask_buf;
	} else if(shift < 0 && mask != 0 ) {
		sprintf(mask_buf, " >> %d )", -shift);
		expr += mask_buf;
	}

	return expr;
}

String board_id_func(const char *func_name, const char *param_name, Array<DataParam> &params) {
	int iter;
	static DataParam tmp_param;
	tmp_param.Name() = param_name;

	String func = "\t\tunsigned int ";
	func += func_name;
	func += "(const evTestCh &inst = 0) {\n";

    iter = params.member(tmp_param);

	if( iter != -1 && params[iter].mask() != 0 ) {
		func += "\t\t\treturn ";
		func += mask_and_shift("BoardIDValue(inst)", params[iter].mask(),
							   -params[iter].shift() );
		func += ";\n\t\t}\n";
	} else if( params[iter].mask() == 0 ) {
		func += "\t\t\treturn 0;\n\t\t}\n";
	} else {
		func += "\t\t\t// Not defined!\n\t\t\treturn 0;\n\t\t}\n";
	}

	return func;
}

