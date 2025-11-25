/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

        Module: tr_get_eng_value - convert a string version of an engineering
                        value into a double.

        Created: Don Organ - June 13, 1989

        Purpose: Used in parsing expressions. Converts a character string
                into a double (floating point) value. (This is the inverse
                of the feng() library routine).

        Example: <show how it is used>

        Bugs:

        Limitations & Side effects:

        Coding and Maintenance Information:
        
        History:
        
        3/11/04   rrvt  Changed the interface of tr_get_eng_value from a string and a 
                        reference to a pointer to a token_type.  The token contains the 
                        string and the place where the type is to be changed.  this allows
                        the token to be passed to the SetType function which may need it to
                        report errors.

 ***************************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <TestProg.hxx>
#include "token_type.h"

static struct {				/* Defines the engineering suffixes. Convention is that
					   suffixes corresponding to exponents greater that 1 are
					   upper case, and the others are lower case. These suffixes
					   must be coordinated with the engineering units so that no
					   ambiguities are introduced (i.e. if an engineering unit
					   'M' was chosen to mean meters, than 10MV could mean either
					   10MegaVolts or 10MeterVolts). Also, this must correspond
					   to ENG_SUFFIX in the lex file. */
    char suffix;
    double factor;
    EvEngPrefix prefixEnum;
} suffix_table[] = {
    {'E', 1e18, EV_EXA_PREFIX},
    {'P', 1e15, EV_PETA_PREFIX},
    {'T', 1e12, EV_TERA_PREFIX},
    {'G', 1e9, EV_GIGA_PREFIX},
    {'M', 1e6, EV_MEGA_PREFIX},
    {'k', 1e3, EV_KILO_PREFIX},
    {'K', 1e3, EV_KILO_PREFIX},
    {'m', 1e-3, EV_MILLI_PREFIX},
    {'u', 1e-6, EV_MICRO_PREFIX},
    {'n', 1e-9, EV_NANO_PREFIX},
    {'p', 1e-12, EV_PICO_PREFIX},
    {'f', 1e-15, EV_FEMTO_PREFIX},
    {'a', 1e-18, EV_ATTO_PREFIX},
    {'\0', 0.0, EV_NO_PREFIX}
};

/*-------------------------------------------
        isEngSuffix()
  -------------------------------------------*/
static int isEngSuffix(char ch)
{
    for (int ii = 0; suffix_table[ii].suffix != '\0'; ii++)
	if (suffix_table[ii].suffix == ch)
	    return ii;
    return -1;
}

extern int utl_system_defined_unit_scale;	// defined in /vobs/src/rtm/globals.cxx

bool isSystemDefinedUnit(const char *units, double *scale)
{
    if (!units || units[0] == '\0')
        return false;

    // Rewrote to use stdlib instead of Expr builtins. Reduced execution to 10% of previous for this function. .MED.
    static std::map<char, double> engineering_units = { { 'a', 1e-18 }, { 'f', 1e-15 }, { 'p', 1e-12 }, { 'n', 1e-9 }, { 'u', 1e-6 },
               { 'm', 1e-3 }, { 'K', 1e3 }, { 'k', 1e3 }, { 'M', 1e6 }, { 'G', 1e9 }, { 'T', 1e12 }, { 'P', 1e15 }, { 'E', 1e18 } };
    static std::set<std::string> primitive_units = { "SCALAR", "ANY_REAL", "INTEGER" };
    static std::map<std::string, double> system_units;
    int current_scale_level = EV_CURTP -> get_limit_scale_level();
    if (current_scale_level != utl_system_defined_unit_scale) {
        static std::map<std::string, double> ratio_units = { { "%", 1e-2 }, { "ppm", 1e-6 } };   // These are exceptions to scaling in Expr
        static std::vector<std::string> hidden_units = { "V2", "A2", "R", "S2", "S" };           // HELP. These are hidden in the ExprType::exprUnits array
        std::vector<std::string> AllUnits;
        int num_units = EV_DIM(ExprType::UnitNames);
        int ii = 0;
        for (ii = 0; ii < num_units; ii++) {
            if ((ExprType::UnitNames[ii] != NULL) && (strlen(ExprType::UnitNames[ii]) > 0) && (primitive_units.find(ExprType::UnitNames[ii]) == primitive_units.end())) {
                AllUnits.push_back(ExprType::UnitNames[ii]);
            }
        }
        for (ii = 0; ii < hidden_units.size(); ii++)
            AllUnits.push_back(hidden_units[ii]);
        num_units = AllUnits.size();
        for (ii = 0; ii < num_units; ii++) {
            double xscale = 1.0;
            if (current_scale_level) {
                auto it1 = ratio_units.find(AllUnits[ii]);
                if (it1 != ratio_units.end())
                    xscale = it1 -> second;
            }
            system_units[AllUnits[ii]] = xscale;
            
            std::string bunits = AllUnits[ii] + "/";
            for (int zz = 0; zz < num_units; zz++) {
                std::string dunits = bunits + AllUnits[zz];
                double yscale = xscale;
                if (current_scale_level) {
                    auto it2 = ratio_units.find(AllUnits[zz]);
                    if (it2 != ratio_units.end())
                        yscale /= it2 -> second;
                }
                system_units[dunits] = yscale;
            }
        }
        utl_system_defined_unit_scale = current_scale_level;
    }

    auto si1 = system_units.find(units);
    if (si1 != system_units.end()) {
        if (scale != NULL)
            *scale = si1 -> second;
        return true;
    } 

    if (strlen(units) > 1) {
        auto en1 = engineering_units.find(units[0]);
        if (en1 != engineering_units.end()) {
            si1 = system_units.find(&units[1]);
            if (si1 != system_units.end()) {
                if (scale != NULL)
                    *scale = si1 -> second * en1 -> second;
                return true;
            }
        }
    }

    return false;
}

void tr_get_eng_units(ExprType &expr_type, const char* units,
                      double &valueToScale, token_type* token)
{
  const char *nextChar = units;
  bool haveUnsigned = false;

  // See if the first character is an engineering suffix (the prefix to the unit) 
  if (nextChar  &&  *nextChar) {
    int suffix_index = isEngSuffix (*nextChar);
    UTL_UserDefinedUnit *userUnit = EV_CURTP->GetUserDefinedUnit(nextChar);
    if (userUnit) { // user defined unit
      valueToScale *= userUnit->getScale();
      if (!utlUserUnits) // save the first user unit
          utlUserUnits = userUnit;
    }
    else if (suffix_index != -1) {
      // The first character is a suffix, see if what follows is a unit.
      // If so then this is a suffix. 
      // D. Snitily, 6/97 - this check use to be for an upper case letter
      // because all units began with an upper case letter. But that is no
      // longer true with the addition of "s" for seconds.
      if (ExprType::isNextWordValidUnit(nextChar + 1)) {
        valueToScale *= suffix_table[suffix_index].factor;
        nextChar++;
      }
    }
    else if (*nextChar == 'U') {
      // this is an unsigned if there are no other characters
      // Note: unsigned was added to support SVs in Unison
      // We are not supporting it in legacy
      const char *nextNextChar = nextChar + 1;
      if (*nextNextChar == ' '  ||  *nextNextChar == '\0') {
        if (EV_CURTP->getSessionType() == EVX_UNISON_SESSION_TYPE) {
          haveUnsigned = true;
          expr_type.SetType(EXPR_UNSIGNED);
        }
        else
          exprNewError(__FILE__, __LINE__, ERR_EVERROR, NULL, "EXPR_UNSIGNED_ILLEGAL");
      }
    }

    // if we have a user unit or if there are no units
    // then the type is set to EXPR_REAL (this is a SCALAR)
    // otherwise parse the internal unit
    if (userUnit || (*nextChar == '\0')) {
      expr_type.SetType(EXPR_REAL);
    }
    else if (!haveUnsigned) {
      // parse the internal units
      //
      // we also need to call this for unrecognized units when user units are not ok
      // so that we get the error handling (it is either a true unit error or the
      // user is trying to specify a user unit in the wrong context)
      expr_type.SetType(nextChar, TRUE, token);
    }
  }
}



/*-------------------------------------------
        tr_get_eng_value()
  -------------------------------------------*/
/* Decodes an ASCII string containing the engineering notation
   representation of a floating point constant. The unit is a
   type such as "S" (for seconds) of "Hz" (for hertz). A typical
   input string might be "12.345nS" with suffix = "n" and the unit = "S". This routine
   recognizes the engineering suffix (multiplier i.e. nS is E-9) and scales
   the constant properly. */

double
tr_get_eng_value (token_type* token)
{

    // D. Snitily, 7/97
    // Replaced use of atof with strtod -- strtod returns a pointer to the
    // first character after the number it converted. This allowed us to
    // drop all assumptions about what characters can be included in the
    // number and in particular gave us the ability to add expontential
    // notation without having to add these characters to the ones searched.
    const char* token_str     = token->symbol;
    ExprType&   expr_type_ptr = token->TypePtr;
    char *nextChar = NULL;
    double temp  = 0.0;
    temp = strtod(token_str, &nextChar); /* This gets the mantissa (may be scaled
                                                   below by the engineering suffix) */

    // Process the engineering suffix and units
    if (nextChar  &&  *nextChar && nextChar != token_str) {
      // this sets the type of expr_type_ptr and scales the value in temp
      // we have told it user units are not ok in this context (with the false)
      tr_get_eng_units(expr_type_ptr, nextChar, temp, token);

      // this will do the value conversion if needed
      temp = expr_type_ptr.ConvertValueToInternal(temp);
        	
      return temp;
    }				       /* for ii */

    /* Get here if there are no suffixes. (e.g. an input string of "2.0") */
    expr_type_ptr.SetType(EXPR_REAL);
    TR_DEBUG2 (EXPR, BIT_17, 0, "lex: tr_get_eng_value(token=%s)=%g", token_str, temp);
    return temp;
}				       /* tr_get_eng_value() */

