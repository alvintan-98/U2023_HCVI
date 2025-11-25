#!/usr/bin/python

import sqlite3
import argparse
import traceback
import os
import sys

# Global flags used for testing
disable_warnings = False
error_on_custom = True

# ----------------------------------------------------
# -- Support routines
# ----------------------------------------------------

def get_int_val(val):
    if val == None:
        return int(-1)
    return int(val)

def FormatStr(val):
    if val:
        if val.isdigit():
            return "{0}".format(val)
        return "\"{0}\"".format(val)
    return "None"

# ----------------------------------------------------
# -- SpecInfo class - Translates spec table of RITdb 
# -- spec file to intermediate form used for testing
# -- .ritdb content
# ----------------------------------------------------

class SpecInfo:
    def __init__ (self):
        self.keywords = dict()
        self.info = dict()

#    def __init__(self, keywords, info):
#        self.keywords = keywords
#        self.info = info

    def Valid(self):
        if (len(self.keywords) > 0) and (len(self.info) > 0):
            return True
        return False

    def LoadFile(self, filename):
        if filename:
            num_errors = int(0)
            conn = sqlite3.connect(filename)
            cursor = conn.cursor()
            for row in cursor.execute("SELECT specEntity, specAttribute, specType, name, value, value2 FROM spec;"):
                if self.AddSpecRow(row):
                    num_errors += 1

            return num_errors
        return int(0)

    # Current column definitions for the spec table
    #        `specEntity`    TEXT,
    #        `specAttribute` TEXT,
    #        `specType`      TEXT,
    #        `entityID`      INTEGER,
    #        `indexID`       INTEGER,
    #        `name`          TEXT,
    #        `value`         TEXT,
    #        `value2`        TEXT
    # Add a row from the parsed specification file and evaluate the rules.
    def AddSpecRow(self, rowarr):
        if len(rowarr) == 6:
            row = dict({ "specEntity" : rowarr[0].strip(), "specAttribute" : rowarr[1].strip(), "specType" : rowarr[2], "name" : rowarr[3], "value" : rowarr[4], "value2" : rowarr[5]})
            num_errors = int(0)
            name = row["specEntity"]
            if name not in self.info:
                self.info[name] = dict({ "name"       : name, 
                                         "usage"      : dict(),
                                         "attributes" : dict()})
            entity = self.info[name]
            if name not in self.keywords:
                self.keywords[name] = "entity"
            if row["specType"] == "ENTITY":
                if self.AddUsage(entity["usage"], row):
                    num_errors += 1
            elif row["specType"] == "ENTITY_ATTRIBUTE":
                aname = row["specAttribute"]
                if aname not in self.keywords:
                    self.keywords[aname] = "attribute"
                if aname not in entity["attributes"]:
                    entity["attributes"][aname] = dict({"name"        : aname,
                                                        "type"        : [],
                                                        "usage"       : dict(),
                                                        "val_closed"  : None,
                                                        "val_choice"  : [],
                                                        "val2_closed" : None,
                                                        "val2_choice" : [],
                                                        "min_val"     : None,
                                                        "max_val"     : None,
                                                        "eid_type"    : None,
                                                        "indexid"     : None})
                attr = entity["attributes"][aname]
                if self.AddUsage(attr["usage"], row):
                    num_errors += 1
                if self.AddType(attr, row):
                    num_errors += 1
                if self.AddIndexId(attr, row):
                    num_errors += 1
                if self.AddValue(attr, row):
                    num_errors += 1
                if self.AddValue2(attr, row):
                    num_errors += 1
            else:
                print("Unknown specType \"{0}\" found in Entity {1}, specAttribute {2}, name {3}. Row ignored.".format(row.specType, name, aname, row["name"]))
                num_errors += 1
            return num_errors;
        print("Empty row found in spec file!\n")
        return 1
                                     
    # Process rules for Usage by Usecase from specification
    def AddUsage(self, usage, row):
        if row["name"] and (row["name"] == "specified.usecase"):
            if row["value2"] == "isRequired":
                usage[row["value"]] = "required"
            elif row["value2"] == "isOptional":
                usage[row["value"]] = "optional"
            else:
                print("Unknown specified.usecase \"{0}\" for usecase {1} found in Entity {2}, specAttribute {3}. Row ignored.".format(row["value2"], row["value"], row["specEntity"], row["specAttribute"]))
                return 1
        return 0

    # Process rules for Type from specification
    def AddType(self, attr, row):
        if row["name"] and (row["name"] == "attribute.value.type"):
            if (row["value"] == "EID"):
                attr["type"] = [ row["value"] ]
                attr["min_val"] = int(1)
                if not attr["eid_type"]:
                    attr["eid_type"] = "ANY"
            elif (row["value"] == "TEXT") or (row["value"] == "INTEGER") or (row["value"] == "FLOAT"): 
                if row["value"] not in attr["type"]:
                    attr["type"].append(row["value"])
            elif (row["value"] == "BYTE_ARRAY") or (row["value"] == "DATETIME") or (row["value"] == "7_BIT_ASCII") or (row["value"] == "CBOR"):
                if row["value"] not in attr["type"]:
                    attr["type"].append(row["value"])
        return 0

    # Process rules for Index from specification
    def AddIndexId(self, attr, row):
        if row["name"] and (row["name"] == "rule.indexid"):
            if ("alignedArray" in row["value"]) or ("AlignedArray" in row["value"]):    # Stacy, please review AlignedArray token
                if "0 or alignedArray" in row["value"]:
                    attr["indexid"] = "Array0"
                else:
                    attr["indexid"] = "Array1"
            elif "entityID:" in row["value"]:
                attr["indexid"] = row["value"].replace("entityID:", "")
            elif ("1..N" in row["value"]) or ("1..n" in row["value"]):
                attr["indexid"] = "Array1"
            elif ("1..N" in row["value"]) or ("1..n" in row["value"]):
                attr["indexid"] = "Array0"
            elif row["value"].isdigit():
                attr["indexid"] = row["value"];
            else:
                print("Unknown value \"{0}\" for rule.indexid found in Entity {1}, specAttribute {2}. Row ignored.".format(row["value"], row["specEntity"], row["specAttribute"]))
                return 1
        return 0

    # Process rules for Value from specification
    def AddValue(self, attr, row):
        if row["name"] and (row["name"] == "rule.attribute.value"):
            if (".." in row["value"]) and (len(row["value"].strip().split("..")) == 2):
                nval = row["value"].strip();
                arr2 = nval.split("..");
                if arr2[0].isdigit():
                    attr["min_val"] = int(arr2[0])
                if arr2[1].isdigit():
                    attr["max_val"] = int(arr2[1])
            elif row["value"] == "closedList":
                attr["val_closed"] = True
            elif row["value"] == "openList":
                attr["val_closed"] = False
            elif (row["value"] == "positive integer") and not attr["min_val"]:
                attr["min_val"] = int(0)
            elif (row["value"] == ">=1") and not (attr["min_val"]):
                attr["min_val"] = int(1)
            elif (":" not in row["value"]) and ("units = " not in row["value"]):
                print("Unknown value \"{0}\" for rule.attribute.value found in Entity {1}, specAttribute {2}. Row ignored.".format(row["value"], row["specEntity"], row["specAttribute"]))
                return 1
        elif row["name"] and (row["name"] == "rule.attribute"):
            if "entityID:" in row["value"]:
                attr["eid_type"] = row["value"].replace("entityID:", "")
        elif row["name"] and (row["name"] == "rule.attribute.value.type"):
            if (row["value"] == "positive integer") and not attr["min_val"]:
                attr["min_val"] = int(0)
        elif row["name"] and (row["name"] == "attribute.value") and (attr["val_closed"] != None):
            if row["value"] not in attr["val_choice"]:
                attr["val_choice"].append(row["value"])
        return 0

    # Process rules for Value2 from specification.
    def AddValue2(self, attr, row):
        if row["name"] and (row["name"] == "rule.attribute.value2"):
            if row["value"] == "closedList":
                attr["val2_closed"] = True
            elif row["value"] == "openList":
                attr["val2_closed"] = False
            else:
                print("Unknown value \"{0}\" for rule.attribute.value2 found in Entity {1}, specAttribute {2}. Row ignored.".format(row["value"], row["specEntity"], row["specAttribute"]))
                return 1
        elif row["name"] and (row["name"] == "attribute.value2") and (attr["val2_closed"] != None):
            if row["value"] not in attr["val2_choice"]:
                attr["val2_choice"].append(row["value"])
        elif row["name"] and (row["name"] == "attribute.value2.type"):
            if row["value"] != "TEXT":
                print("Non value of TEXT \"{0}\" for attribute.value2.type found in Entity {1}, specAttribute {2}. Row ignored.".format(row["value"], row["specEntity"], row["specAttribute"]))
                return 1
        return 0

    # Save out a declaritive version of the object to a specified file name and object name. This is used to embed a specification
    # in this program based on a specification file. It is also good for evaluating change to the specification.
    def Save(self, filename, objname):
        if filename and objname:
            fp = open(filename, 'w')
            # Write out keywords variable
            fp.write("{0}_keywords = dict({{\n    ".format(objname))
            num = int(0)
            for kw in self.keywords:
                if (num > 0):
                    fp.write(",\n    ")
                fp.write("{0} : {1}".format(FormatStr(kw), FormatStr(self.keywords[kw])))
                num += 1
            fp.write("})\n\n")

            # Write out info variable
            num = int(0)
            fp.write("{0}_info = dict({{\n    ".format(objname))
            for ent in self.info:
                entity = self.info[ent]
                if num > 0:
                    fp.write(",\n    ")
                fp.write("{0} : dict({{\"name\" : {1}, \"usage\" : dict({{".format(FormatStr(ent), FormatStr(ent)))
                num2 = int(0)
                for usecase in entity["usage"]:
                    if num2 > 0:
                        fp.write(", ")
                    fp.write("{0} : {1}".format(FormatStr(usecase), FormatStr(entity["usage"][usecase])))
                    num2 += 1
                fp.write("}),\n")
                fp.write("        \"attributes\" : dict({\n            ")
                num2 = int(0)
                for aname in entity["attributes"]:
                    attr = entity["attributes"][aname] 
                    if num2 > 0:
                        fp.write(",\n            ")
                    fp.write("{0} : dict({{\"name\" : {1}, \"type\" : [".format(FormatStr(aname), FormatStr(attr["name"])))
                    num3 = int(0)
                    for ii in range(len(attr["type"])):
                        if num3 > 0:
                            fp.write(", ")
                        num3 += 1
                        fp.write(FormatStr(attr["type"][ii]))
                    fp.write("], \"usage\" : dict({")
                    num3 = int(0)
                    for usecase in attr["usage"]:
                        if num3 > 0:
                            fp.write(", ")
                        fp.write("{0} : {1}".format(FormatStr(usecase), FormatStr(attr["usage"][usecase])))
                        num3 += 1
                    fp.write("}),\n")
                    fp.write("               \"val_closed\" : {0}, \"val_choice\" : [".format(attr["val_closed"]))
                    num3 = int(0)
                    for ii in range(len(attr["val_choice"])):
                        if num3 > 0:
                            fp.write(", ")
                        fp.write("{0}".format(FormatStr(attr["val_choice"][ii])))
                        num3 += 1
                    fp.write("],\n")
                    fp.write("                \"val2_closed\" : {0}, \"val2_choice\" : [".format(attr["val2_closed"]))
                    num3 = int(0)
                    for ii in range(len(attr["val2_choice"])):
                        if num3 > 0:
                            fp.write(", ")
                        fp.write("{0}".format(FormatStr(attr["val2_choice"][ii])))
                        num3 += 1
                    fp.write("],\n")
                    fp.write("                \"min_val\" : {0}, \"max_val\" : {1}, \"eid_type\" : {2}, \"indexid\" : {3}}})".format (attr["min_val"], attr["max_val"], FormatStr(attr["eid_type"]), FormatStr(attr["indexid"])))
                    num2 += 1
                fp.write("})})")
                num += 1
            fp.write("\n})\n\n")
                
# ----------------------------------------------------
# -- TestInfo class - Tests specified RITdb database
# -- file for rules found in specification file.
# ----------------------------------------------------

def test_value(types, value):
    types_len = len(types)
    if (types_len > 0) and (value != None):
        res = True
        for type in types:
            if type == "TEXT":
                res = isinstance(value, (str, unicode))
            elif (type == "INTEGER") or (type == "EID"):
                res = isinstance(value, int)
            elif type == "FLOAT":
                res = isinstance(value, float)
            elif type == "DATETIME":
                res = isinstance(value, (str, unicode))
            elif type == "BYTE_ARRAY":
                res = True     # HELP - did not figure out how to test this
            elif type == "CBOR":
                res = True     # HELP - did not figure out how to test this
            elif type == "7_BIT_ASCII":
                res = isinstance(value, (str, unicode))
            if res == True:
                return True;
        return False
    return True

def IsRequired(usecase, usage):
    if usecase:
        if (usecase in usage) and (usage[usecase] == "required"):
            return True
    else:
        for ucase in usage:
            if usage[ucase] != "required":
                return False
        return True
    return False

def getKey(item):
    return int(item[0])


class TestInfo:
    def __init__ (self):
        self.eid_info = dict()
        self.entity_info = dict()
        self.rows = []
        self.filename = None
        self.usecase = None
        self.errors = dict()
        self.num_errors = int(0)

    def LoadFile(self, filename):
        if filename:
            self.filename = filename
            self.rows = []
            self.num_sequence_errors = int(0)
            num_errors = int(0)

            conn = sqlite3.connect(filename)
            cursor = conn.cursor()
            for row in cursor.execute("SELECT sequence, entityID, indexID, name, value, value2 FROM ritdb1;"):
                if self.AddRow(row):
                    num_errors += 1
            print("        found {0} rows in {1} ritdb1 table".format(len(self.rows), filename))
            return num_errors
        return int(0)

    # current column definitions for ritdb1 table
    #               sequence        INTEGER PRIMARY KEY,
    #               entityID        INTEGER NOT NULL,
    #               indexID         INTEGER NOT NULL,
    #               name            TEXT NOT NULL,
    #               value,
    #               value2          TEXT
    def AddRow(self, row):
        num_errors = int(0)
        self.rows.append(dict({ "seq" : row[0], "eid" : row[1], "indexid" : row[2], "name" : row[3], "value" : row[4], "value2" : row[5] }))
        if row[3] == "USECASE":
            self.usecase = row[4]
        return num_errors

    def ReadyTest(self):
        self.errors = dict()
        self.num_errors = int(0)

    def DoError(self, errorno, entity, format_str, vars):
        if errorno not in self.errors:
            self.errors[errorno] = dict({ "errorno" : errorno, "ent" : dict() })
        if entity not in self.errors[errorno]["ent"]:
            self.errors[errorno]["ent"][entity] = dict({ "str" : format_str.format(*vars), "order" : self.num_errors, "count" : int(1) })
        else:
            self.errors[errorno]["ent"][entity]["count"] += 1
        self.num_errors += 1

    def PrintErrors(self, error_limit):
        if self.num_errors > 0:
            strs = []
            for errorno in self.errors:
                for ent in self.errors[errorno]["ent"]:
                        addition = ""
                        if ent == "no_ent":
                            if self.errors[errorno]["ent"][ent]["count"] > 2:
                                addition = "\n           {0} additional errors of the same type".format(self.errors[errorno]["ent"][ent]["count"] - 1)
                            elif self.errors[errorno]["ent"][ent]["count"] > 1:
                                addition = "\n           {0} additional error of the same type".format(self.errors[errorno]["ent"][ent]["count"] - 1)
                            strs.append((self.errors[errorno]["ent"][ent]["order"], "    Error: {0}{1} - rule {2}".format(self.errors[errorno]["ent"][ent]["str"], addition, errorno)))
                        else:
                            if self.errors[errorno]["ent"][ent]["count"] > 2:
                                addition = "\n           {0} additional errors in other instances of same Entity type".format(self.errors[errorno]["ent"][ent]["count"] - 1)
                            elif self.errors[errorno]["ent"][ent]["count"] > 1:
                                addition = "\n           {0} additional error in other another instance of same Entity type".format(self.errors[errorno]["ent"][ent]["count"] - 1)
                            strs.append((self.errors[errorno]["ent"][ent]["order"], "    Error: {0}{1} - Entity \"{2}\", rule {3}".format(self.errors[errorno]["ent"][ent]["str"], addition, ent, errorno)))
 
            strs.sort(key=getKey)
            nerrors = len(strs)
            if (error_limit > 0) and (error_limit < nerrors):
                nerrors = error_limit
            for ii in range(nerrors):
                print(strs[ii][1])
            if self.num_errors > 1:
                print("Test of {0} FAILED with {1} overall errors".format(self.filename, self.num_errors))
            else:
                print("Test of {0} FAILED with {1} overall error".format(self.filename, self.num_errors))
        else:
            print("Test of {0} PASSED".format(test_file))


    def DoTest(self, error_limit, spec_info, cust_spec_info):
        num_rows = len(self.rows)
        if num_rows < 1:
            print("specified test file \"{0}\" does not have any rows. Cannot test.".format(self.filename))
            return 1
        if not spec_info.Valid():
            print("specified RITdb spec file passed in for test of file  \"{0}\". Cannot test.".format(self.filename))
            return 1
        cust_valid = cust_spec_info.Valid()

        # reset variables
        eid_info = dict()
        entity_info = dict()
        error_keywords = []
        self.ReadyTest()

        if self.usecase == None:
            self.DoError(int(1), "no_ent", "USECASE Attribute of RUN_INFO was not found in .ritdb file. All USECASE validation steps will be ignored.", "");
        for ii in range(num_rows):
            fields_good = True
            # test required fields
            seq = self.rows[ii]["seq"]
            eid = self.rows[ii]["eid"]
            indexid = self.rows[ii]["indexid"]
            name = self.rows[ii]["name"]
            value = self.rows[ii]["value"]
            value2 = self.rows[ii]["value2"]
            if (value == None) and (value2 == None):
                self.DoError(int(2), "no_ent", "Both value and value2 field of row {0} of test file \"{1}\" are NULL. At least one must be defined.", (ii, self.filename))
                fields_good = False
            
            if fields_good:     # if basic composition is incorrect, do not waste time testing the content
                # test if name is in specified spec file(s)
                if (name not in spec_info.keywords) and (name not in cust_spec_info.keywords):
                    if cust_valid:
                        if error_on_custom:
                            self.DoError(int(3), "no_ent", "name field \"{0}\" of row {1} of test file \"{2}\" not found in specified spec or customer information.", (name, ii, self.filename))
                    else:
                        self.DoError(int(4), "no_ent", "name field \"{0}\" of row {1} of test file \"{2}\" not found in specified spec information.", (name, ii, self.filename))

                if name == "ENTITY_TYPE":
                    if (value not in spec_info.keywords) and (value not in cust_spec_info.keywords):
                        if cust_valid:
                            if error_on_custom:
                                self.DoError(int(5), value, "ENTITY_TYPE value field \"{0}\" of row {1} of test file \"{2}\" not found in specified spec or customer information.", (value, ii, self.filename))
                        else:
                            self.DoError(int(6), value, "ENTITY_TYPE value field \"{0}\" of row {1} of test file \"{2}\" not found in specified spec information.", (value, ii, self.filename))
                    else:
                        if (value in spec_info.keywords) and (spec_info.keywords[value] == "attribute"):
                            self.DoError(int(7), value, "ENTITY_TYPE value field \"{0}\" of row {1} of test file \"{2}\" is an Attribute name in specified spec information.", (value, ii, self.filename))
                        elif (value in cust_spec_info.keywords) and (cust_spec_info.keywords[value] == "attribute"):
                            self.DoError(int(8), value, "ENTITY_TYPE value field \"{0}\" of row {1} of test file \"{2}\" is an Attribute name in specified customer information.", (value, ii, self.filename))
                    if value not in entity_info:
                        entity_info[value] = dict({ "name" : value, "eids" : [ eid ] })
                    else:
                        if eid in entity_info[value]["eids"]:
                            self.DoError(int(9), value, "entityID field \"{0}\" of row {1} of test file \"{2}\" is redundantly declared.", (name, ii, self.filename))
                        else:
                            entity_info[value]["eids"].append(eid)
                    if eid not in eid_info:   # if eid is already in eid_info then it would have been caught by entity_info test above
                        eid_info[eid] = dict({ "type" : value, "attrs" : [ name ] })
                else:    # Must be an attribute
                    if eid not in eid_info:
                        self.DoError(int(10), "no_ent", "entityID field \"{0}\" of Attribute in row {1} of test file \"{2}\" used before declared.", (name, ii, self.filename))
                    else:
                        entity_name = eid_info[eid]["type"]
                        entity_rule = None;
                        spec_desc = "spec information"
                        if entity_name in spec_info.info:
                            entity_rule = spec_info.info[entity_name]
                        elif cust_valid and (entity_name in cust_spec_info.info) and error_on_custom:
                            entity__rule = cust_spec_info.info[entity_name]
                            spec_desc = "customer information"
                        if entity_rule != None:    # if this is not true then there is an issue above
                            if name not in eid_info[eid]["attrs"]:
                                eid_info[eid]["attrs"].append(name)
                            if name not in entity_rule["attributes"]:
                                self.DoError(int(11), entity_name, "Invalid Attribute \"{0}\" for \"{1}\" Entity of {2} in row {3} of test file \"{4}\".", (name, entity_name, spec_desc, ii, self.filename))
                            else:
                                attr_rule = entity_rule["attributes"][name]
                                if self.usecase:
                                    # Test usecase
                                    if self.usecase not in attr_rule["usage"]:
                                        self.DoError(int(12), entity_name, "USECASE  \"{0}\" not found in  Attribute \"{1}\" in row {2} of test file \"{3}\".", (self.usecase, name, ii, self.filename))
                                # test value field data type
                                if not test_value(attr_rule["type"], value):
                                    self.DoError(int(13), entity_name, "value  \"{0}\" does not match any of specified type(s) \"{1}\" for Attribute \"{2}\" in row {3} of test file \"{4}\".", (value, attr_rule["type"], name, ii, self.filename))
                                # test value field EID if applicable
                                elif (len(attr_rule["type"]) == 1) and ("EID" in attr_rule["type"]):
                                    eid_val = int(value)            # test_value already verified this is safe
                                    if eid_val not in eid_info:
                                        self.DoError(int(14), entity_name, "EID in value \"{0}\" for Attribute \"{1}\" in row {2} of test file \"{3}\" has not been previously defined.", (eid_val, name, ii, self.filename))
                                    elif attr_rule["eid_type"] and (attr_rule["eid_type"] != "ANY") and (eid_info[eid_val]["type"] != attr_rule["eid_type"]):
                                        self.DoError(int(15), entity_name, "EID in value \"{0}\" for Attribute \"{1}\" in row {2} of test file \"{3}\" is EntityType {4}, expect {5}.", (eid_val, name, ii, self.filename, eid_info[eid_val]["type"], attr_rule["eid_type"]))
                                # test closed value choice
                                if (attr_rule["val_closed"] == True) and (value not in attr_rule["val_choice"]):
                                    self.DoError(int(16), entity_name, "value  \"{0}\" is not one of the specified choices \"{1}\" for Attribute \"{2}\" in row {3} of test file \"{4}\".", (value, attr_rule["val_choice"], name, ii, self.filename))
                                # test value minimum
                                if attr_rule["min_val"] and (int(attr_rule["min_val"]) >= 0) and (value < int(attr_rule["min_val"])):
                                    self.DoError(int(17), entity_name, "value  \"{0}\" is less than specified minimum value \"{1}\" for Attribute \"{2}\" in row {3} of test file \"{4}\".", (value, attr_rule["min_val"], name, ii, self.filename))
                                # test value maximum
                                if attr_rule["max_val"] and (int(attr_rule["max_val"]) >= 0) and (value > int(attr_rule["max_val"])):
                                    self.DoError(int(18), entity_name, "value  \"{0}\" is greater than specified maximum value \"{1}\" for Attribute \"{2}\" in row {3} of test file \"{4}\".", (value, attr_rule["max_val"], name, ii, self.filename))
                                # test closed value2 choice
                                if value2 and (attr_rule["val2_closed"] == True) and (value2 not in attr_rule["val2_choice"]):
                                    self.DoError(int(19), entity_name, "value2  \"{0}\" is not one of the specified choices \"{1}\" for Attribute \"{2}\" in row {3} of test file \"{4}\".", (value2, attr_rule["val2_choice"], name, ii, self.filename))
                                # test indexid field
                                if attr_rule["indexid"] != None:
                                    # test indexid zero rule
                                    if (attr_rule["indexid"] == int(0)):
                                        if (int(indexid) != int(0)):
                                            self.DoError(int(20), entity_name, "indexid \"{0}\" not equal to zero for Attribute \"{1}\" in row {2} of test file \"{3}\".", (indexid, name, ii, self.filename))
                                    # test indexid zero or array rule
                                    elif (attr_rule["indexid"] == "Array0"):
                                        if (int(indexid) < int(0)):
                                            self.DoError(int(21), entity_name, "indexid \"{0}\" is less than zero for Attribute \"{1}\" in row {2} of test file \"{3}\".", (indexid, name, ii, self.filename))
                                    # test indexid array rule
                                    elif (attr_rule["indexid"] == "Array1"): 
                                        if (int(indexid) < int(1)):
                                            self.DoError(int(22), entity_name, "indexid \"{0}\" is less than one for Attribute \"{1}\" in row {2} of test file \"{3}\".", (indexid, name, ii, self.filename))
                                    # test indexid type EID rule
                                    elif len(attr_rule["indexid"]) > 0:     # specific Entity type
                                        if indexid not in eid_info:
                                            self.DoError(int(23), entity_name, "indexid \"{0}\" for Attribute \"{1}\" in row {2} of test file \"{3}\" has not been previously defined.", (indexid, name, ii, self.filename))
                                        elif eid_info[indexid]["type"] != attr_rule["indexid"]:
                                            self.DoError(int(24), entity_name, "indexid \"{0}\" for Attribute \"{1}\" in row {2} of test file \"{3}\" is EntityType {4}, expect {5}.", (indexid, name, ii, self.filename, eid_info[indexid]["type"], attr_rule["indexid"]))

        # process required rules for Entity
        # spec_info
        for ent in spec_info.info:
            req = IsRequired(self.usecase, spec_info.info[ent]["usage"])
            if req:
                if ent not in entity_info:
                    self.DoError(int(25), ent, "Required Entity from spec information not found in test file \"{0}\"", (self.filename))
                elif len(entity_info[ent]["eids"]) == 0:
                    self.DoError(int(25), ent, "Required Entity from spec information not found in test file \"{0}\"", (self.filename))
        # cust_spec_info
        if cust_valid:
            for ent in cust_info.info:
                req = IsRequired(self.usecase, cust_spec_info.info[ent]["usage"])
                if req:
                    if ent not in entity_info:
                        self.DoError(int(26), ent, "Required Entity from customer information not found in test file \"{0}\"", (self.filename))
                    elif len(entity_info[ent]["eids"]) == 0:
                        self.DoError(int(26), ent, "Required Entity from customer information not found in test file \"{0}\"", (self.filename))
        # process required rules for Attribute
        # spec_info
        for eid in eid_info:
            entity_name = eid_info[eid]["type"]
            ent_info = None
            spec_name = "spec information"
            if entity_name in spec_info.info:
                ent_info = spec_info.info[entity_name]
            elif cust_valid and (entity_name in cust_spec_info.info):
                ent_info = cust_spec_info.info[entity_name]
                spec_name = "customer information"
            if ent_info:
                for attr_name in ent_info["attributes"]:
                    if IsRequired(self.usecase, ent_info["attributes"][attr_name]["usage"]):
                        if attr_name not in eid_info[eid]["attrs"]:
                            self.DoError(int(29), entity_name, "Required Attribute \"{0}\" for EID {1} from {2} not found in test file \"{3}\"", (attr_name, eid, spec_name, self.filename))
        return self.num_errors

# ----------------------------------------------------
# -- Built in specifications
# ----------------------------------------------------
# If introducing a new specification file, either RITdb spec or customer
# specific spec you can make it a default specification by executing
# this program with the -s <specification sqlite file> and the
# -o <output .py file> and the intermediate form that is used for
# testing will be output into the specified output file.
# By putting the content of the specified output file into the
# BuildInSpec.py file, the two structures will appear above the
# code below. You should be able to figure what to do from there.
# The default comes in the logic below in the main block.
from BuiltInSpecs import RITdb_P008_keywords, RITdb_P008_info
RITdb_P008 = SpecInfo()
RITdb_P008.keywords = RITdb_P008_keywords
RITdb_P008.info = RITdb_P008_info

# ----------------------------------------------------
# -- Main - Body
# ----------------------------------------------------

parser = argparse.ArgumentParser ()
parser.add_argument ("-s", "--spec", help = "optional SQLit Specification file")
parser.add_argument ("-c", "--customer", help = "optional Customer SQLite specifiction file")
parser.add_argument ("-o", "--output", help = "Output specification Python file")
parser.add_argument ("-t", "--test", help = "optional RITdb file to test content on")
parser.add_argument ("-f", "--flags", help = "optional w = disable warnings, c = no error on custom attributes")
parser.add_argument ("-l", "--limit", help = "limit number errors output. Default = unlimited.")


args = parser.parse_args ()

spec_file = None
cust_file = None
out_file = None
test_file = None
error_limit = int(-1)
try:
    if args.spec:
        if not os.path.isfile(args.spec):
            print("unable to find specification file: ", args.spec)
            quit()
        spec_file = args.spec
    if args.customer:
        cust_file = args.customer
        if not os.path.isfile(cust_file):
            print("unable to find customer file: ", cust_file)
            quit()
    if args.output:
        if not args.output.endswith(".py"):
            print("output file must have \".py\" extension. Nothing will be saved.")
        else:
            out_file = args.output
    if args.test:
        if not os.path.isfile(args.test):
            print("unable to find test file: ", args.test)
        test_file = args.test
    if args.flags:
        nflags = len(args.flags)
        for ii in range(nflags):
            if flags[ii] == 'w':
                disable_warnings = True
            elif flags[ii] == 'c':
                error_on_custom = False
    if args.limit and (int(args.limit) >= 0):
        error_limit = int(args.limit)

    spec_info = SpecInfo()
    num_errors = spec_info.LoadFile(spec_file)

    cust_spec_info = SpecInfo()
    num_errors += cust_spec_info.LoadFile(cust_file)

    if not spec_info.Valid():
        spec_info = RITdb_P008     #default specification
        print("using default RITdb_P008 spec file")

    if num_errors == 0:
        if out_file:
            print("Saving specification file...")
            objname = out_file.replace(".py", "")
            spec_info.Save(out_file, objname)
 
        if test_file:
            test_info = TestInfo()
            print("    Loading RITdb test file \"{0}\"".format(test_file))
            num_errors = test_info.LoadFile(test_file)
            if num_errors == 0:
                print("    Testing RITdb test file \"{0}\"".format(test_file))
                test_info.DoTest(error_limit, spec_info, cust_spec_info)
            if not test_info.PrintErrors(error_limit):
                sys.exit(1)
    else:
        print("{0} errors encountered parsing specification file, testing and output will not be performed.".format(num_errors))

except Exception as inst:
    print ("\nAn internal error occurred during argument.\n")
    print ("{0}, {1}".format(sys.exc_info()[0], sys.exc_info()[1]))
    traceback.print_last()
    print (inst)
    print ()

finally:
    # ----------------------------------------------------
    # -- Main - End
    # ----------------------------------------------------
    print("Done")
