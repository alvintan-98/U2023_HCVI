//**************************************************************************
//
//              Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Main body code for TMS RDBU parsing.
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************

#include "RDBUParse.hxx"
#include <stdlib.h>

StringArray Board::fields = String(BOARD_FIELDS).explode(',');
StringArray Register::fields = String(REGISTER_FIELDS).explode(',');
StringArray Memory::fields = String(MEMORY_FIELDS).explode(',');
StringArray Data::fields = String(DATA_FIELDS).explode(',');
StringArray DataParam::fields = String(DATA_PARAM_FIELDS).explode(',');
StringArray RegAddrType::fields = String(REG_ADDR_TYPE_FIELDS).explode(',');
StringArray MemAddrType::fields = String(MEM_ADDR_TYPE_FIELDS).explode(',');
StringArray Exception::ex_fields = String(EXCEPTIONS).explode(',');

ReadWrite str_to_ReadWrite(const char *type) {
	while( *type == ' ' || *type == '\t' ) type++;

	switch( *type ) {
		case 'r':
		case 'R':
			return( RW_READ );
		case 'w':
		case 'W':
			return( RW_WRITE );
		case 'b':
		case 'B':
			return( RW_BOTH );
		case '\0':
			return( RW_NONE );
		default:
			return( RW_UNKNOWN );
	}
}

const char *ReadWrite_to_str(ReadWrite type) {
	switch( type ) {
		case RW_READ:
			return "R";
		case RW_WRITE:
			return "W";
		case RW_BOTH:
			return "B";
		case RW_NONE:
			return "-";
		default:
			return "X";
	}
}

DataBehavior str_to_DataBehavior(const char *type) {
	DataBehavior rval = DB_NONE;

	while( *type == ' ' || *type == '\t' ) type++;

	switch( *type++ ) {
		case 'r':
		case 'R':
			rval = DB_READ;
			break;
		case 'w':
		case 'W':
			rval = DB_WRITE;
			break;
		case 'b':
		case 'B':
			rval = DB_BOTH;
			break;
		case 'p':
		case 'P':
			rval = DB_PROTECT;
			break;
		case '-':
			rval = DB_NONE;
			break;
		default:
			return( DB_UNKNOWN );
	}

	while( *type != '\0' ) {
		switch( *type++ ) {
			case 'u':
			case 'U':
				rval = DB_POWERUP_CLEAR;
				break;
			case 's':
			case 'S':
				rval = DB_SYS_RESET_CLEAR;
				break;
			case 'i':
			case 'I':
				rval = DB_INIT_CLEAR;
				break;
			case 'b':
			case 'B':
				rval = DB_BUSY_CLEAR;
				break;
			case '-':
			case ' ':
				break;
			default:
				return( DB_UNKNOWN );
		}
	}
	return DataBehavior(rval);
}


int Board::parse(String &field, String &value, String &file, int line) {
	BoardField field_num = FieldToEnum(field);
	
	RDBUElem::parse(field, value, file, line);
        const char* BDID = "BDID";
	if( field_num == BF_REG ) {
		registers.resize( registers.length() + 1 );
		internal_state = IS_REGISTER;
	} else if( field_num == BF_MEM ) {
		memories.resize( memories.length() + 1 );
		internal_state = IS_MEMORY;
	} else if( field_num == BF_ADDRESS && internal_state == IS_BOARD ) {
		internal_state = IS_ADDRESS;
	} else if( field_num != BF_UNKNOWN && internal_state == IS_ADDRESS ) {
		internal_state = IS_BOARD;
	} else if( field_num == BF_UNKNOWN && internal_state == IS_BOARD ) {
		error("Undefined field \"%s\" in board definition space.", (const char*) field);
		RETURN_ERROR(1);
	} else if( field == BDID && internal_state == IS_REGISTER ) {
		if( value.length() == 0 ) {
			error("Misformatted %s field.", (const char*) field);
			RETURN_ERROR(1);
		}
		board_id = strtol( (const char*) value , NULL, 0);
		board_id_reg_num = registers.length() - 1;
	}

	switch( internal_state ) {
		case IS_BOARD: {
			switch( field_num ) {
				case BF_BOARD: {
					StringArray elems = value.explode(' ');
					if( elems.length() > 1 ) {
						board_aliases = elems(1,-1);
					}
					Name() = elems[0];
   					break;
				}
				case BF_BUS: {
					StringArray elems = value.explode(' ');
					if( elems.length() != 2 ) {
						error("Misformatted %s field.", (const char*) field);
						RETURN_ERROR(1);
					}
					bus_addr_size = strtol( (const char*) elems[0] , NULL, 0);
					bus_data_size = strtol( (const char*) elems[1] , NULL, 0); 
					if( bus_data_size != 32 && bus_data_size != 16 && bus_data_size != 8 ) {
						error("Unsupported data bus width (%s), expected 32, 16, or 8.",
							(const char*) value );
						RETURN_ERROR(1);
					}
					break;
				}
				case BF_REGCOUNT:
					if( value.length() == 0 ) {
						error("Misformatted %s field.", (const char*) field);
						RETURN_ERROR(1);
					}
					reg_count = strtol( (const char*) value , NULL, 0);
					break;
				case BF_REVISION:
					if( value.length() == 0 ) {
						error("Misformatted %s field.", (const char*) field);
						RETURN_ERROR(1);
					}
					revision = strtol( (const char*) value , NULL, 0);
					break;
				case BF_INHERIT:
					// ** NOTE: We need to do the actual inherit of all the underlying data
					// at the end of gathering for the board.
					inherit_board = value;
					break;
				case BF_PERTPA: {
					StringArray elems = value.explode(' ');
					if( elems.length() >= 1 &&  elems.length() <= 2 ) {
						boards_per_tpa = strtol( (const char*) elems[0] , NULL, 0);
						if( elems.length() == 2 ) {
							per_tpa_name = elems[1];
						}
					} else {
						error("Misformatted %s field.", (const char*) field);
						RETURN_ERROR(1);
					}
					break;
				}
				case BF_GRAPHICS:
					graphics_file = value;
					break;
				case BF_BUSTYPE: {
					// ** NOTE: There are more defined names but I can't find info on 
					// their defined values.

					value = value.upper_case();
					
					const char* ANALOG_DS = "ANALOG_DS";
					const char* DIGITAL_DS = "DIGITAL_DS";
					const char* POWER_DS = "POWER_DS";
					const char* TPA_DS = "TPA_DS";
					const char* TPA_TEST_DS = "TPA_TEST_DS";
					const char* FUSION_DIGITAL = "FUSION_DIGITAL";

					if( value == ANALOG_DS ) {
						base_address = 0xD8000000;
					} else if( value == DIGITAL_DS ) {
						base_address = 0xD0000000;
					} else if( value == POWER_DS ) {
						base_address = 0x02000000;
					} else if( value == TPA_DS ) {
						base_address = 0xD1000000;
					} else if( value == TPA_TEST_DS ) {
						base_address = 0x04000000;
					} else if( value == FUSION_DIGITAL ) {
						base_address = 0xE0000000;
					} else {
						error("Unknown BUSTYPE (%s).", (const char*) value);
						RETURN_ERROR(1);
					}
					break;
				}
				case BF_NOTES:
					notes += value;
					break;
				case BF_HISTORY: {
					StringArray elems = value.explode('\n');
					int iter;
					
					// Do not pass this one back, it's perfectly okay if we don't find it
					last_mod.parse(field, elems[0], file, line);
	
					for(iter = 1; iter<elems.length(); iter++ ) {
						history.resize( history.length() + 1 );
						PASS_PARSE(history[-1], field, elems[iter], file, line + iter);
					}
					break;
				}
				case BF_NOINC:
					no_include = TRUE;
					break;
				case BF_NODISP:
					no_display = TRUE;
					break;
				case BF_BITCLEAR:
					bit_clear = TRUE;
					break;
				case BF_DEFINE:
					// ** Note: Need to add defined register aliases.
					break;
				default:
					warning("Unsupported field \"%s\" in board description.", (const char*) field );
					RETURN_WARN(1);
			}
			break;
		}
		case IS_ADDRESS: {
			if( field_num == BF_ADDRESS && value.length() != 0 ) {
				base_address = strtoul( (const char*) value, NULL, 16 );
			}
			PASS_PARSE(address_type, field, value, file, line);
			break;
		}
		case IS_REGISTER: {
			PASS_PARSE(registers[-1], field, value, file, line);
			break;
		}
		case IS_MEMORY: {
			PASS_PARSE(memories[-1], field, value, file, line);
			break;
		}
		default:
			error("Invalid internal state!");
			RETURN_ERROR(255);
	}
	RETURN_PASS();
}

int Register::parse(String &field, String &value, String &file, int line) {
	RegisterField field_num = FieldToEnum(field);

	RDBUElem::parse(field, value, file, line);

	if( field_num == RF_DATA ) {
		data.resize( data.length() + 1 );
		internal_state = IS_DATA;
	} else if( field_num == RF_ADDRESS ) {
		internal_state = IS_ADDRESS;
	} else if( field_num != RF_UNKNOWN && internal_state != IS_REGISTER ) {
		internal_state = IS_REGISTER;
	} else if( field_num == RF_UNKNOWN && internal_state == IS_REGISTER ) {
		error("Undefined field \"%s\" in register definition space.", (const char*) field);
		RETURN_ERROR(1);
	}

	switch( internal_state ) {
		case IS_REGISTER:
			switch( field_num ) {
				case RF_REG: {
					StringArray elems = value.split(' ');
					if( elems.length() < 1 ) {
						error("Misformatted %s field.", (const char*) field);
						RETURN_ERROR(1);
					}
					Name() = elems[0];
					PASS_PARSE(base_address, field, elems[1], file, line);
					break;
				}
				case RF_ALIAS:
					aliases.resize( aliases.length() + 1 );
					PASS_PARSE(aliases[-1], field, value, file, line);
					break;
				case RF_NAME:
					title = value;
					break;
				case RF_FFON:
				case RF_FFOFF:
				case RF_DPON:
				case RF_DPOFF:
					// ** NOTE: These seem to be useless for now so we won't bother with them.
					break;
				case RF_NOTES:
					notes += value;
					break;
				case RF_HISTORY: {
					StringArray elems = value.explode('\n');
					int iter;
					
					// Do not pass this one back, it's perfectly okay if we don't find it
					last_mod.parse(field, elems[0], file, line);
		
					for(iter = 1; iter<elems.length(); iter++ ) {
						history.resize( history.length() + 1 );
						PASS_PARSE(history[-1], field, elems[iter], file, line + iter);
					}
					break;
				}
				case RF_BUS: {
					StringArray elems = value.explode(' ');
					if( elems.length() != 2 ) {
						error("Misformatted %s field.", (const char*) field);
						RETURN_ERROR(1);
					}
					bus_addr_size = strtol( (const char*) elems[0] , NULL, 0);
					bus_data_size = strtol( (const char*) elems[1] , NULL, 0); 
					if( bus_data_size != 32 && bus_data_size != 16 && bus_data_size != 8 ) {
						error("Unsupported data bus width (%s), expected 32, 16, or 8.",
							(const char*) value );
						RETURN_ERROR(1);
					}
					break;
				}
				case RF_EXCEPTION:
					PASS_PARSE(exception, field, value, file, line);
					break;
				case RF_BDID:
					bdid_flag = TRUE;
					break;
				default:
					warning("Unsupported field \"%s\" in register description.", (const char*) field );
					RETURN_WARN(1);
			}
			break;
		case IS_ADDRESS:
			PASS_PARSE(address_type, field, value, file, line);
			break;
		case IS_DATA:
			PASS_PARSE(data[-1], field, value, file, line);
			break;
		default:
			error("Invalid internal state!");
			RETURN_ERROR(255);
	}
	RETURN_PASS();
}

Register & Register::operator =( const Register &other)
{
	if (this==&other) return *this;
	NamedRDBUElem::operator=(other);
	base_address = other.base_address;
	aliases = other.aliases;
	title = other.title;
	address_type = other.address_type;
	notes = other.notes;
	history = other.history;
	last_mod = other.last_mod;
	bus_addr_size = other.bus_addr_size;
	bus_data_size = other.bus_data_size;
	data = other.data;
	exception = other.exception;
	bdid_flag = other.bdid_flag;
	
	return *this;
}

int Memory::parse(String &field, String &value, String &file, int line) {
	MemoryField field_num = FieldToEnum(field);

	RDBUElem::parse(field, value, file, line);

	if( field_num == MF_ADDRESS ) {
		internal_state = IS_ADDRESS;
	} else if( field_num != MF_UNKNOWN && internal_state != IS_MEMORY ) {
		internal_state = IS_MEMORY;
	} else if( field_num == MF_UNKNOWN && internal_state == IS_MEMORY ) {
		error("Undefined field \"%s\" in register definition space.", (const char*) field);
		RETURN_ERROR(1);
	}

	switch( internal_state ) {
		case IS_MEMORY:
			switch( field_num ) {
				case MF_MEM: {
					StringArray elems = value.split(' ');
					if( elems.length() < 1 ) {
						error("Misformatted %s field.", (const char*) field);
						RETURN_ERROR(1);
					}
					Name() = elems[0];
					PASS_PARSE(base_address, field, elems[1], file, line);
					break;
				}
				case MF_ALIAS:
					aliases.resize( aliases.length() + 1 );
					PASS_PARSE(aliases[-1], field, value, file, line);
					break;
				case MF_NAME:
					title = value;
					break;
				case MF_NOTES:
					notes += value;
					break;
				case MF_HISTORY: {
					StringArray elems = value.explode('\n');
					int iter;
					
					// Do not pass this one back, it's perfectly okay if we don't find it
					last_mod.parse(field, elems[0], file, line);
		
					for(iter = 1; iter<elems.length(); iter++ ) {
						history.resize( history.length() + 1 );
						PASS_PARSE(history[-1], field, elems[iter], file, line + iter);
					}
					break;
				}
				case MF_BUS: {
					StringArray elems = value.explode(' ');
					if( elems.length() != 2 ) {
						error("Misformatted %s field.", (const char*) field);
						RETURN_ERROR(1);
					}
					bus_addr_size = strtol( (const char*) elems[0] , NULL, 0);
					bus_data_size = strtol( (const char*) elems[1] , NULL, 0); 
					if( bus_data_size != 32 && bus_data_size != 16 && bus_data_size != 8 ) {
						error("Unsupported data bus width (%s), expected 32, 16, or 8.",
							(const char*) value );
						RETURN_ERROR(1);
					}
					break;
				}
				case MF_EXCEPTION:
					PASS_PARSE(exception, field, value, file, line);
					break;
				default:
					warning("Unsupported field \"%s\" in register description.", (const char*) field );
					RETURN_WARN(1);
			}
			break;
		case IS_ADDRESS:
			PASS_PARSE(address_type, field, value, file, line);
			break;
		default:
			error("Invalid internal state!");
			RETURN_ERROR(255);
	}
	RETURN_PASS();
}

Memory & Memory::operator=(const Memory &other)
{ 
	if (this==&other) return *this;
	NamedRDBUElem::operator=(other);
	base_address = other.base_address;
	aliases = other.aliases;
	title = other.title;
	address_type = other.address_type;
	notes = other.notes;
	history = other.history;
	last_mod = other.last_mod;
	exception = other.exception;
	bus_addr_size = other.bus_addr_size;
	bus_data_size = other.bus_data_size;
	
	internal_state = other.internal_state;
	
	return *this;
}

int Exception::parse(String &field, String &value, String &file, int line) {
	RDBUElem::parse(field, value, file, line);
	StringArray elems = value.explode(' ');
	ExceptionType exc;
	int iter;

	for(iter = 0; iter<elems.length(); iter++) {
		exc = ExceptionToEnum( elems[iter] );
		switch( exc ) {
			case ET_BOTH_SIM:
				exceptions |= 1 << ET_READ_SIM;
				exceptions |= 1 << ET_WRITE_SIM;
				break;
			case ET_BOTH_HW:
				exceptions |= 1 << ET_READ_HW;
				exceptions |= 1 << ET_WRITE_HW;
				break;
			case ET_UNKNOWN:
				warning("Unknown exception type (%s).", (const char*) elems[iter] );
				RETURN_WARN(1);
			default:
				exceptions |= 1 << exc;
		}
	}
	RETURN_PASS();
}

int History::parse(String &field, String &value, String &file, int line) {
	RDBUElem::parse(field, value, file, line);

	StringArray elems = value.regexp(
		"^[ \t]*([0-9 ]{1,2}[/-][0-9 ]{1,2}[/-][0-9 ]{1,2})"  // Date
		"[ \t]{1,}([^ \t]*)"                                  // Author
		"[ \t]{1,}(.*)[ \t]*$" );                             // Description

	if( elems.length() != 3 || date.parse( field, elems[0], file, line) ) {
		warning("Inproper HISTORY format (%s).", (const char*) value);
		RETURN_WARN(1);
	}

	author = elems[1];
	entry = elems[2];
	RETURN_PASS();
}

History & History::operator =(const History &other)
{
	RDBUElem::operator=(other);
	date = other.date;
	author = other.author;
	entry = other.entry;
	
	return *this;
}

// This is used by Data to hold onto the protect bit fields
int last_protect_bit;

int Data::parse(String &field, String &value, String &file, int line) {
	DataField field_num = FieldToEnum(field);
	
	RDBUElem::parse(field, value, file, line);

	if( field_num == DF_UNKNOWN ) {
		error("Error: Undefined field \"%s\" in data definition space.", (const char*) field);
		RETURN_ERROR(1);
	}

	switch( field_num ) {
		case DF_DATA: {
			StringArray elems = value.explode('\n');
			int iter;

			last_protect_bit = -1;

			title = elems[0];
			for( iter = 1; iter < elems.length(); iter++ ) {
				data_params.resize( data_params.length() + 1 );
				PASS_PARSE(data_params[-1], field, elems[iter], file, line + iter);
			}
			break;
		}
		case DF_LSB: {
			StringArray elems = value.explode(' ');
			int iter;

			if(	elems.length() < 5 ) {
				error("Misformatted %s field.", (const char*) field);
				RETURN_ERROR(1);
			}

			lsb_field_name = elems[0];
			lsb_start = strtol( (const char*) elems[1] , NULL, 0);
			lsb_stop =  strtol( (const char*) elems[2] , NULL, 0);

			for(iter=3; iter<elems.length(); iter+=2) {
				lsb_elems.resize( lsb_elems.length() + 1 );
				String tstr = elems[iter] + " " + elems[iter+1];
				PASS_PARSE(lsb_elems[-1], field, tstr, file, line);
			}
			break;
		}
		case DF_CONTROL: {
			StringArray elems = value.split(' ');
			int iter;

			// Find the matching data parameter
			for( iter=0 ; iter < data_params.length() ; iter++ ) {
				if( data_params[iter].Name() == elems[0] ) {
					PASS_PARSE(data_params[iter], field, elems[1], file, line);
					break;
				}
			}

			// If we didn't find one, make an error
			if( iter == data_params.length() ) {
				error("Couldn't locate data parameter \"%s\".", (const char*) elems[0]);
				RETURN_ERROR(1);
			}
			break;
		}
		case DF_SIM: {
			ReadWrite rw = str_to_ReadWrite( (const char*) value );

			if( rw == RW_UNKNOWN ) {
				error("Invalid SIM designation (%s).", (const char*) value );
				RETURN_ERROR(1);
			}

			sim_rw = rw;
			break;
		}
		case DF_TWOSCOMP:
			twoscomp = TRUE;
			break;
		case DF_RANGE:
			range_elems.resize( range_elems.length() + 1 );
			PASS_PARSE(range_elems[-1], field, value, file, line);
			break;
		case DF_SECURE:
			secure = TRUE;
			break;
		case DF_RESETREG: {
			StringArray elems = value.explode(' ');
			if( elems.length() != 2 ) {
				error("Misformatted %s field.", (const char*) field);
				RETURN_ERROR(1);
			}
			rr_enum_name = elems[0];
			rr_elem_name = elems[1];
			break;
		}
		case DF_CATCH: {
			catch_flag = TRUE;
			if( value.length() ) {
				catch_multiplier = strtol( (const char*) value , NULL, 0);
			} else {
				catch_multiplier = 1;
			}
			break;
		}
		default:
			warning("Unsupported field \"%s\" in data description.", (const char*) field );
			RETURN_WARN(1);
	}
	RETURN_PASS();
}

Data & Data::operator =(const Data &other)
{
	if (this==&other) return *this;
	RDBUElem::operator =(other);
        title = other.title;
	data_params = other.data_params;
	lsb_field_name = other.lsb_field_name;
	lsb_start = other.lsb_start;
	lsb_stop = other.lsb_stop;
	lsb_elems = other.lsb_elems;
	sim_rw = other.sim_rw; 
	twoscomp = other.twoscomp;
	range_elems = other.range_elems;
	secure = other.secure;
	rr_enum_name = other.rr_enum_name;
	rr_elem_name = other.rr_elem_name;
	catch_flag = other.catch_flag;
	catch_multiplier = other.catch_multiplier;
	
	return *this;
}

int DataParam::parse(String &field, String &value, String &file, int line) {
	DataParamField field_num = FieldToEnum(field);

	RDBUElem::parse(field, value, file, line);

	if( field_num == DPF_UNKNOWN ) {
		error("Error: Undefined field \"%s\" in data definition space.", (const char*) field);
		RETURN_ERROR(1);
	}

	switch( field_num ) {
		case DPF_DATA: {
			StringArray elems = value.regexp(
				"^[ \t]*([-rRwWbBpP][-uUsSbBiI]*)"    // Data field type
				"[ \t]{1,}([0-9]{1,})"                // Data field MSB
				"[ \t]{1,}([0-9]{1,})"                // Data field LSB
				"[ \t]*([^ \t]*)"                     // Data field name
				"[ \t]*(.*)[ \t]*$" );                // Data field description
		
			if( elems.length() != 5 ) {
				error("Misformatted data field (%s).", (const char*) value);
				RETURN_ERROR(1);
			}
		
			// Find the appropriate data behavior
			data_behavior = str_to_DataBehavior( (const char*) elems[0] );
		
		
			if( data_behavior == DB_UNKNOWN ) {
				error("Unknown data behavior abbreviation (%s) in data field.\n", (const char*) elems[0] );
				RETURN_ERROR(1);
			}
		
			// Stuff the rest of the data
			high_bit      = strtol( (const char*) elems[1] , NULL, 0);
			low_bit       = strtol( (const char*) elems[2] , NULL, 0);
			Name()        = elems[3];
			param_title	  = elems[4];
		
			// If we're a protect bit, queue us, if not, use the last protect bit in this field
			if( data_behavior == DB_PROTECT ) {
				last_protect_bit = high_bit;
			} else if( last_protect_bit != -1 ) {
				protect_bit = last_protect_bit;
				last_protect_bit = -1;
			}
			break;		
		}
		case DPF_CONTROL:
			control_elems.resize( control_elems.length() + 1 );
			PASS_PARSE(control_elems[-1], field, value, file, line);
			break;
		default:
			warning("Unsupported field \"%s\" in data description.", (const char*) field );
			RETURN_WARN(1);
	}
	RETURN_PASS();
}

DataParam & DataParam::operator =(const DataParam &other)
{
	if (this==&other) return *this;
	NamedRDBUElem::operator =(other);
	data_behavior = other.data_behavior;
	low_bit = other.low_bit;
	high_bit = other.high_bit;
	protect_bit = other.protect_bit;
	param_title = other.param_title;
	control_elems = other.control_elems;
	
	return *this;
}

int RegAddrType::parse(String &field, String &value, String &file, int line) {
	RegAddrField field_num = FieldToEnum(field);
	
	RDBUElem::parse(field, value, file, line);

	if( field_num == RAF_UNKNOWN ) {
		error("Error: Undefined field \"%s\" in address definition space.", (const char*) field);
		RETURN_ERROR(1);
	}

	switch( field_num ) {
		case RAF_ADDRESS:
			break;
		case RAF_NUMINSTANCES: {
			if( value.length() == 0 ) {
				instances = 1;
			} else {
				instances = strtol( (const char*) value, NULL, 0 );
			}
			def_instances = 1;
			for(unsigned int bit = 1; bit; bit <<= 1) {
				if( ( instances & bit ) && ( instances & ~bit ) ) {
					warning("Masking will not protect instances since it is not a binary size.");
					RETURN_WARN(1);
				}
			}
			break;
		}
		case RAF_TOTINSTANCES:
			if( value.length() == 0 ) {
				tot_instances = 1;
			} else {
				tot_instances = strtol( (const char*) value, NULL, 0 );
			}
			def_tot_instances = 1;
			break;
		case RAF_SHIFT:
			if( value.length() == 0 ) {
				shift = 0;
			} else {
				shift = strtol( (const char*) value, NULL, 0 );
			}
			def_shift = 1;
			break;
		case RAF_ADDRCALC:
			addr_calc_func = value;
			def_addr_calc_func = 1;
			break;
		default:
			error("Unsupported field \"%s\" in address description.", (const char*) field );
			RETURN_ERROR(1);
	}
	RETURN_PASS();
}

int MemAddrType::parse(String &field, String &value, String &file, int line) {
	MemAddrField field_num = FieldToEnum(field);
	
	RDBUElem::parse(field, value, file, line);

	if( field_num == MAF_UNKNOWN ) {
		return RegAddrType::parse(field, value, file, line);
	}

	switch( field_num ) {
		case MAF_POINTERPORT:
			if( value.length() == 0 ) {
				pointer_port_address = 0;
			} else {
				pointer_port_address = strtoul( (const char*) value, NULL, 0 );
			}
			def_pointer_port_address = 1;
			break;
		case MAF_POINTERADDRESS:
			if( value.length() == 0 ) {
				pointer_address = 0;
			} else {
				pointer_address = strtoul( (const char*) value, NULL, 0 );
			}
			def_pointer_address = 1;
			break;
		case MAF_AUTOINCREMENT:
			if( value.length() == 0 ) {
				auto_increment_address = 0;
			} else {
				auto_increment_address = strtoul( (const char*) value, NULL, 0 );
			}
			def_auto_increment_address = 1;
			break;
		case MAF_SIZE: {
			size = strtol( (const char*) value, NULL, 0 );
			def_size = 1;
			for(unsigned int bit = 1; bit; bit <<= 1) {
				if( ( size & bit ) && ( size & ~bit ) ) {
					warning("Masking will not protect this size of memory since it is not a binary size.");
					RETURN_WARN(1);
				}
			}
			break;
		}
		default:
			error("Unsupported field \"%s\" in address description.", (const char*) field );
			RETURN_ERROR(1);
	}
	RETURN_PASS();
}

void RegAddrType::CompositeWith(RegAddrType &addr_type) {
	if( !def_instances ) {
		if( addr_type.def_instances ) {
			instances = addr_type.instances;
		} else {
			instances = 1;
		}
	}
	if( !def_tot_instances ) {
		tot_instances = instances;
	}
	if( !def_shift ) {
		if( addr_type.def_shift ) {
			shift = addr_type.shift;
		} else {
			shift = 0;
		}
	}
	if( !def_addr_calc_func ) {
		if( addr_type.def_addr_calc_func ) {
			addr_calc_func = addr_type.addr_calc_func;
		} else {
			addr_calc_func.clear();
		}
	}
}

void MemAddrType::CompositeWith(RegAddrType &addr_type) {
	RegAddrType::CompositeWith(addr_type);
	if( !def_pointer_address ) {
		pointer_address = 0;
	}
	if( !def_pointer_port_address ) {
		pointer_port_address = 0;
	}
	if( !def_auto_increment_address ) {
		auto_increment_address = 0;
	}
	if( !def_size ) {
		size = 0;
	}
}
int LSBElem::parse(String &field, String &value, String &file, int line) {
	RDBUElem::parse(field, value, file, line);

	StringArray elems = value.split(' ');

	lsb = atof( (const char*) elems[0] );
	lsb_unit = elems[1];
	RETURN_PASS();
}

int ControlElem::parse(String &field, String &value, String &file, int line) {
	RDBUElem::parse(field, value, file, line);

	// Parse out the fields
	StringArray elems = value.regexp(		 // Associated data field was processed by Data
		"^[ \t]*([0-9]{1,})"                 // Value
		"[ \t]{1,}([^ ]{1,})"				 // Name
		"[ \t]{1,}(.{1,})$" );				 // Description

	// Make sure we're good
	if( elems.length() < 3 ) {
		error("Misformatted %s field.", (const char*) field);
		RETURN_ERROR(1);
	}

	// Set all the fields
	bit_setting = strtoul( (const char*) elems[0], NULL, 0 );
	sel_name = elems[1];
	description = elems[2];

	RETURN_PASS();
}

int RangeElem::parse(String &field, String &value, String &file, int line) {
	RDBUElem::parse(field, value, file, line);
	
	StringArray elems = value.explode(' ');

	switch( elems.length() ) {
		case 10:
			exception_function = elems[9];
		case 9:
			parameter_name = elems[8];
		case 8:
			unit_name = elems[7];
		case 7:
			lower_limit = atof( (const char*) elems[5] );
			upper_limit = atof( (const char*) elems[6] );
		case 5:
			Name()      = elems[0];
			high_bit    = strtol( (const char*) elems[1], NULL, 0 );
			low_bit     =  strtol( (const char*) elems[2], NULL, 0 );
			lsb         = atof( (const char*) elems[3] );
			base_offset = atof( (const char*) elems[4] );
			break;
		default:
			error("Misformatted %s field.", (const char*) field);
			RETURN_ERROR(1);
	}
	RETURN_PASS();
}

RangeElem & RangeElem::operator =(const RangeElem &other)
{
	NamedRDBUElem::operator =(other);
	high_bit = other.high_bit;
	low_bit = other.low_bit;
	lsb = other.lsb;
	base_offset = other.base_offset;
	lower_limit = other.lower_limit;
	upper_limit = other.upper_limit;
	unit_name = other.unit_name;
	parameter_name = other.parameter_name;
	exception_function = other.exception_function;
	
	return *this;
}

int RegisterAlias::parse(String &field, String &value, String &file, int line) {
	RDBUElem::parse(field, value, file, line);
	StringArray elems = value.explode(' ');

	if( elems.length() != 3 ) {
		error("Misformatted %s field.", (const char*) field);
		RETURN_ERROR(1);
	}

	Name() = elems[0];
	PASS_PARSE(base_address, field, elems[1], file, line);
	board_name = elems[2];
	RETURN_PASS();
}

RegisterAlias& RegisterAlias::operator =(const RegisterAlias& other)
{
	NamedRDBUElem::operator =(other);
	base_address = other.base_address;
	board_name = other.board_name;
	
	return *this;
}
	

int BaseAddress::parse(String &field, String &value, String &file, int line) {
	RDBUElem::parse(field, value, file, line);
	StringArray elems = value.explode(' ');
	ReadWrite temp_rw = str_to_ReadWrite( (const char*) elems[-1] );

	if( temp_rw == RW_UNKNOWN ) {
		error("Invalid read/write character (%s) in base address element.",
			  (const char*) elems[-1] );
		RETURN_ERROR(1);
	}

	if( value.length() == 0 || ( elems.length() == 1 && temp_rw != RW_UNKNOWN ) ) {
		relative_address = 0;
		hs_mode = HS_SOFTWARE;
		read_write = ( temp_rw == RW_NONE ? RW_BOTH : temp_rw );
	} else if( elems.length() == 1 ) {
		relative_address = (unsigned int) strtoul( (const char*) elems[0], NULL, 0 );
		hs_mode = HS_HARDWARE;
		read_write = RW_BOTH;
	} else if( elems.length() == 2 ) {
		if( temp_rw == RW_UNKNOWN ) {
			error("Unknown read/write mode (%s).", (const char*) elems[-1]);
		}
		relative_address = (unsigned int) strtoul( (const char*) elems[0], NULL, 0 );
		hs_mode = HS_HARDWARE;
		read_write = temp_rw;
	} else {
		error("Misformatted base address element (%s).", (const char*) value );
		RETURN_ERROR(1);
	}
	
	RETURN_PASS();
}

int Date::parse(String &field, String &value, String &file, int line) {
	RDBUElem::parse(field, value, file, line);
	StringArray elems = value.regexp("([0-9 ]{1,2})[/-]([0-9 ]{1,2})"
		"[/-]([0-9 ]{1,2})");

	if( elems.length() != 3 ) {
		unix_time = -1;
		RETURN_WARN(1);
	}

	int yr = atoi( (const char*) elems[2] );
	
	struct tm my_time;   memset( &my_time, 0, sizeof( my_time ));
	my_time.tm_sec =  0;
	my_time.tm_min =  0;
	my_time.tm_hour = 0;
	my_time.tm_mday = atoi( (const char*) elems[1] );
	my_time.tm_mon =  atoi( (const char*) elems[0] ) - 1;
	my_time.tm_year = yr < 70 ? yr + 100 : yr;

	unix_time = mktime( &my_time );
	RETURN_PASS();
}

String Date::DateString(void) {
    tm t;
	struct tm *my_time = &t;
	String tmp(8);

	my_time = localtime_r( &unix_time, my_time );
	sprintf( (char*) tmp, "%02d/%02d/%02d", my_time->tm_mon + 1, my_time->tm_mday,
			 my_time->tm_year % 100 );

	return tmp;
//	RETURN_PASS();     //statment after return???
}

Register::~Register()
{}

Memory::~Memory()
{}

MemAddrType::MemAddrType() : RegAddrType(),
           def_pointer_address( 0 ),
           def_pointer_port_address( 0 ),
           def_auto_increment_address( 0 ),
           def_size( 0 ),
           pointer_address(0), pointer_port_address(0),
           auto_increment_address(0), size(0)
{
}

Board::Board() : NamedRDBUElem("Board"),
           board_aliases(),
           bus_addr_size(-1),
           bus_data_size(-1),
           revision(0),
           base_address(0),
           address_type(),
           reg_count(0),
           inherit_board(),
           boards_per_tpa(0),
           per_tpa_name(),
           graphics_file(),
           notes(),
           no_include(FALSE),
           no_display(FALSE),
           bit_clear(FALSE),
           registers(),
           memories(),
           board_id_reg_num(-1),
           board_id(0),
           reg_aliases(),
           history(),
           last_mod(),
           internal_state(IS_BOARD)
{ }

Board::~Board()
{ }
