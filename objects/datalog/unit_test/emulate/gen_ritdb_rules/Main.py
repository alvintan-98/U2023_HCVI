#!/vobs/ui/unison_tools/python/venv/bin/python

import xml.etree.ElementTree as ET
from distutils.util import strtobool
from orderedattrdict import AttrDict
from collections import OrderedDict
from shutil import copyfile

from sqlalchemy.orm import Session
from sqlalchemy import create_engine, exc, desc, Column, Text
from sqlalchemy.interfaces import PoolListener

# Ignore sqlalchemy complaining about SQLite and decimal support
import warnings
warnings.filterwarnings("ignore", category=exc.SAWarning, message=".*support Decimal.*")

import argparse
import sys
import traceback
import os
import shutil
import subprocess
from pathlib import Path

# ----------------------------------------------------
# -- Support routines
# ----------------------------------------------------

def setup_variables(info):
    #      spec_entity, spec_attr, spec_type, rule,    value,   value2
    return info[0].strip(),     info[1].strip(),   info[2],   info[5], info[6], info[7]

def process_rinfo(obj, spec_attr):
    if spec_attr not in obj.info:
        obj.info[spec_attr] = AttrDict(name = spec_attr, 
                                       type = None,
                                       usage = OrderedDict(),
                                       usecases = [],
                                       val_closed = None,
                                       val_choice = [],
                                       val2_closed = None, 
                                       val2_choice = [],
                                       min_val = None, 
                                       max_val = None, 
                                       eid_type = None, 
                                       indexid = None)
    return obj.info[spec_attr]

def get_int_val(val):
    if val == None:
        return int(-1)
    return int(val)

# ----------------------------------------------------
# -- Main - Body
# ----------------------------------------------------

parser = argparse.ArgumentParser ()
parser.add_argument ("-f", "--file", help = "RITdb_input.csv file")

args = parser.parse_args ()

csv_file = None
try:
    if args.file:
        csv_file = args.file
    if not csv_file:
        print("need to specify a .csv file as input!")
        quit()
    if not os.path.isfile(csv_file):
        print("unable to find file ", csv_file)
        quit()
    
    # ----------------------------------------------------
    # -- Main : 
    # ----------------------------------------------------
    fp = open(csv_file, "r", newline = "\n", errors = 'ignore')
    if not fp:
        print("unable to open file ", csv_file)
        quit()

    print("  parsing file ", csv_file)

    entities = OrderedDict()   # One object per ENTITY_TYPE
    keywords = []              # Every entity and attr name
    data = []                  # all the input data, split by comma
    linenum = int(1)

    buff = fp.readline()       # Make a pass to collect all entity_types and attribute names
    buff = fp.readline()       # throw away the header
    while buff:
        buff = buff.replace("\r", "")   
        buff = buff.replace("\n", "")   
        arr = buff.split(",")
        bsize = len(arr)
        if (bsize > 7) and (arr[6] != "ENTITY_TYPE"):
            data.append(arr)
            spec_entity = arr[0].strip()
            spec_attr = arr[1].strip()
            if spec_entity not in entities:
                entities[spec_entity] = AttrDict(name = spec_entity, info = OrderedDict())
            obj = entities[spec_entity]
            if spec_attr not in keywords:
                keywords.append(spec_attr);
        buff = fp.readline()
        linenum += 1
    fp.close()

    for passnum in range(2):
        for ii in range(len(data)):
            spec_entity, spec_attr, spec_type, rule, value, value2 = setup_variables(data[ii])
            obj = entities[spec_entity]
            rinfo = process_rinfo(obj, spec_attr)
            if passnum == 0:
                if spec_attr.endswith("_EID") and not rinfo.eid_type:
                    rinfo.eid_type = "ANY"
                    rinfo.min_val = int(1)

                if rule == "attribute.name":       # not needed for now
                    not_used = True
                elif rule == "attribute.value":    # not in this pass
                    not_used = True
                elif rule == "attribute.value.type":
                   if value and (not rinfo.type):
                       rinfo.type = value
                elif rule == "attribute.value2":   # not in this pass
                    not_used = True
                elif rule == "attribute.value2.type":
                    if value and (value != "TEXT"):
                        print("Error: Entity {0}, attribute {1}: attribute.value2.type not set to TEXT ({2})!".format(spec_entity, spec_attr, value))
                elif rule == "ENTITY_TYPE":        # not needed for now
                    not_used = True
                elif rule == "rule.attribute":
                    if value:
                        if "entityID:" in value:
                            rinfo.eid_type = value.replace("entityID:", "")
                        
                elif rule == "rule.attribute.required":   # special rules for required field
                    not_used = True
                elif rule == "rule.attribute.value":
                    if (".." in value) and (len(value.strip().split("..")) == 2):
                        nval = value.strip();
                        arr2 = nval.split("..");
                        if arr2[0].isdigit():
                            rinfo.min_val = int(arr2[0])
                        if arr2[1].isdigit():
                            rinfo.max_val = int(arr2[1])
                    elif value == "closedList":
                        rinfo.val_closed = True
                    elif value == "openList":
                        rinfo.val_closed = False
                    elif (value == "positive integer") and not rinfo.min_val:
                        rinfo.min_val = int(0)
                    elif (value == ">=1") and not rinfo.min_val:
                        rinfo.min_val = int(1)
                elif rule == "rule.attribute.value2":
                    if value == "closedList":
                        rinfo.val2_closed = True
                    elif value == "openList":
                        rinfo.val2_closed = False
                elif (rule == "rule.entityid.uniquekey") or (rule == "rule.enitityid.uniquekey"):    # insure unique ids?
                    not_used = True
                elif rule == "rule.entity":        # special entity creation rules
                    not_used = True
                elif rule == "rule.indexid":
                   if value:
                       if value.isdigit():
                           rinfo.indexid = value
                       elif "entityID:" in value:
                           rinfo.indexid = value.replace("entityID:","")
                       elif "0 or alignedArray:" in value:
                           rinfo.indexid = "Array0"
                       elif "alignedArray:" in value:
                           rinfo.indexid = "Array1"
                       elif ("1..N" in value) or ("array" in value):
                           rinfo.indexid = "Array1"
                       elif "0..N" in value:
                           rinfo.indexid = "Array0"
                elif rule == "rule.usecase.optional":
                    if value:
                        rinfo.usage[value] = "optional"
                elif rule == "rule.usecase.required":
                    if value:
                        rinfo.usage[value] = "required"
                elif rule == "specified.entity.type":    # not needed for now
                    not_used = True
                elif rule == "rule.attribute.value.type":    # not needed for now
                    not_used = True
                elif rule == "rule.attribute.value2.type":    # not needed for now
                    not_used = True
                elif rule == "specified.usecase":
                    if value:
                        if value not in rinfo.usecases:
                            rinfo.usecases.append(value)
                        if value2 == "isRequired":
                            rinfo.usage[value] = "required"
                        elif value2 == "isOptional":
                            rinfo.usage[value] = "optional"
                elif rule == "stdf.record:field":        # not needed for now
                    not_used = True
                else:
                    print("Error: Entity {0}, attribute {1}: rule not recongized ({2})!".format(spec_entity, spec_attr, rule))
            elif passnum == 1:
                if rule == "attribute.value":
                    if value and (spec_attr != "ENTITY_TYPE"):
                        if ("0 " in value) and (" 359" in value):
                           rinfo.min_val = int(0)
                           rinfo.max_val = int(359);
                        elif "?" in value:
                           arr2 = value.split("?")
                           if len(arr2) == 2:
                               rinfo.min_val = int(arr2[0].strip())
                               rinfo.max_val = int(arr2[1].strip())
                        elif rinfo.val_closed != None:
                            if value not in rinfo.val_choice:
                                rinfo.val_choice.append(value)
                        elif (("1..N" in value) or ("1..n" in value)):
                            if not rinfo.min_val:
                                rinfo.min_val = int(1)
                        else:
                            print("Warning: Entity {0}, attribute {1}: attribute.value not recongized ({2})!".format(spec_entity, spec_attr, value))
                        
                elif rule == "attribute.value2":
                    if value and (rinfo.val2_closed != None) and (value not in rinfo.val2_choice):
                         rinfo.val2_choice.append(value)
#    for name in entities:
#        print("Entity {0}:".format(name))
#        ent = entities[name]
#        for attrname in ent.info:
#            print("    Attribute {0}:".format(attrname))
#            rinfo = ent.info[attrname]
#            print("        type        = {0}".format(rinfo.type))
#            print("        usage       = {0}".format(rinfo.usage))
#            print("        usecases    = {0}".format(rinfo.usecases))
#            print("        val_closed  = {0}".format(rinfo.val_closed))
#            print("        val_choice  = {0}".format(rinfo.val_choice))
#            print("        val2_closed = {0}".format(rinfo.val2_closed))
#            print("        val2_choice = {0}".format(rinfo.val2_choice))
#            print("        min_val     = {0}".format(rinfo.min_val))
#            print("        max_val     = {0}".format(rinfo.max_val))
#            print("        eid_type    = {0}".format(rinfo.eid_type))
#            print("        indexid     = {0}".format(rinfo.indexid))
    fp2 = open("RITdbRules.cpp", "w")
    fp2.write("\n// This file is auto generated by {0}/Main.py.\n".format(os.path.realpath("./")))
    fp2.write("// These rules were parsed from the most current RITdb input .xlsx file which was saved\n")
    fp2.write("// as .csv from the \"spec\" tab. The file for this version is:\n")
    fp2.write("// {0}\n".format(csv_file))
    fp2.write("// Save a new version and pass it into Main.py using the -f control.\n\n\n")
    fp2.write("enum bool3 { False, True, None };\n")
    fp2.write("typedef std::map<std::string, std::string> string_lu;\n")
    fp2.write("typedef std::set<std::string> string_set;\n")
    fp2.write("//                 type,        usage,     usecases,   val_closed, val_choice, val2_closed, val2_choice, min_val, max_val, eid_type,    indexid\n")
    fp2.write("typedef std::tuple<std::string, string_lu, string_set, bool3,      string_set, bool3,       string_set,  int,     int,     std::string, std::string> rule_base_type;\n\n")
    fp2.write("string_set RITdbKeywords {\n")
    keywords.sort()
    for ii in range(len(keywords)):
        fp2.write("    \"{0}\",\n".format(keywords[ii])) 
    fp2.write("};\n\n")
    fp2.write("std::map<std::string, std::map<std::string, rule_base_type> > RITdbEntities {\n")
    for name in sorted(entities):
        ent = entities[name]
        fp2.write("    {{ \"{0}\", {{    // Entity Type name\n".format(name))
        for attrname in sorted(ent.info):
            fp2.write("        {{ \"{0}\", {{    // attribute name\n".format(attrname))
            rinfo = ent.info[attrname]
            fp2.write("            rule_base_type {{ \"{0}\", {{   // type, usage\n".format(rinfo.type))
            for str1 in sorted(rinfo.usage):
                fp2.write("                {{ \"{0}\", \"{1}\" }},\n".format(str1, rinfo.usage[str1]))
            fp2.write("            }, { ")
            rinfo.usecases.sort()
            for ii in range(len(rinfo.usecases)):
                if ii > 0:
                    fp2.write(", ")
                fp2.write("\"{0}\"".format(rinfo.usecases[ii]))
            fp2.write("  },    // usecases\n")
            fp2.write("            {0}, {{ ".format(rinfo.val_closed))
            rinfo.val_choice.sort()
            for ii in range(len(rinfo.val_choice)):
                if ii > 0:
                    fp2.write(", ")
                fp2.write("\"{0}\"".format(rinfo.val_choice[ii]))
            fp2.write("  },    // val_closed, val_choice\n")
            fp2.write("            {0}, {{ ".format(rinfo.val2_closed))
            rinfo.val2_choice.sort()
            for ii in range(len(rinfo.val2_choice)):
                if ii > 0:
                    fp2.write(", ")
                fp2.write("\"{0}\"".format(rinfo.val2_choice[ii]))
            fp2.write("  },    // val2_closed, val2_choice\n")
            fp2.write("            {0}, {1}, \"{2}\", \"{3}\" }} }}  // min_val, max_val, eid_type, indexid\n".format(get_int_val(rinfo.min_val), get_int_val(rinfo.max_val), rinfo.eid_type, rinfo.indexid)) 
            fp2.write("        },\n")
        fp2.write("    } },\n")
    fp2.write("};\n")
    fp2.close()
        
except Exception as inst:
    print ("\nAn internal error occurred during argument.\n")
    traceback.print_last()
    print (inst)
    print ()

finally:
    # ----------------------------------------------------
    # -- Main - End
    # ----------------------------------------------------
    print("Done")
