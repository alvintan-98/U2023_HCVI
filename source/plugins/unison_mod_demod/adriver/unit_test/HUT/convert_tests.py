import sys

#concatenate a list of strings into one string
def concatenate_list_data(list):
    result= ''
    for element in list:
        result += str(element)
    return result

def replace_string(string, old, new):
    tokens = string.split(old)
    new_tokens = [token + new for token in tokens[:-1]]
    new_tokens.append(tokens[-1])
    return concatenate_list_data(new_tokens)

# remove the last matching character in a string
def remove_last_matching_character(string, character):
    #find last matching character
    last_matching_character = string.rfind(character)
    #remove last matching character
    return string[:last_matching_character] + string[last_matching_character + 1:]


def strip_macro(macro, line):
    replacement_line = replace_string(line, macro, "")
    #replacement_line = replace_string(replacement_line, ");", ";")
    replacement_line = remove_last_matching_character(replacement_line, ")")
    return replacement_line

def find_exact_match(keyword, string):
    return string.find(keyword) != -1

def find_exact_match_in_list(keyword, list):
    for string in list:
        if find_exact_match(keyword, string):
            return list.index(string)
    return -1

def find_ifdef_wrapped_code(keyword, lines):
    #find ifdef
    target_def = "#ifdef " + keyword
    #find endif
    endif = "#endif"
    #find ifdef line
    target_loc = find_exact_match_in_list(target_def, lines)
    
    if target_loc == -1:
        return None
    
    generic_def = "#ifdef"
    wrapper_locs = find_code_wrappers(generic_def, endif, lines[target_loc:])

    if wrapper_locs == None:
        #throw error
        raise Exception("Error: no matching endif found for " + target_def)
    
    return target_loc + wrapper_locs[0], target_loc + wrapper_locs[1]

def remove_ifdef_wrapped_code(keyword, lines):
    locations = find_ifdef_wrapped_code(keyword, lines)

    if locations != None:
        lines = lines[:locations[0]] + lines[locations[1] + 1:]
        lines = remove_ifdef_wrapped_code(keyword, lines)
    
    return lines

def unwrap_ifdef_wrapped_code(keyword, lines):
    locations = find_ifdef_wrapped_code(keyword, lines)

    if locations != None:
        lines = lines[:locations[0]] + lines[locations[0] + 1:locations[1]] + lines[locations[1] + 1:]
        lines = unwrap_ifdef_wrapped_code(keyword, lines)

    return lines

# finds code wrapped by a start and end keyword
# while ignoring nested code
def find_code_wrappers(start_key, end_key, lines):
    #find start keyword line
    start_line = None
    for line_num in range(len(lines)):
        
        if find_exact_match(start_key, lines[line_num]):
            start_line = line_num
            find_code_wrappers(start_key, end_key, lines[line_num+1:])

        if find_exact_match(end_key, lines[line_num]):
            end_line = line_num
            return (start_line, end_line)
    return None
    

class ExampleTest:
    def __init__(self):
        self.macros_to_strip = ["VERBOSE(", "APPS("]
        self.macros_to_remove = ["VERBOSE_CHECK_CLOSE(", "HUT("]
        self.defines_to_remove = ["HUT_CODE", "MASTER_CODE"]

    def process_lines(self, lines):
            
        #remove ifdef wrapped code
        for define in self.defines_to_remove:
            lines = remove_ifdef_wrapped_code(define, lines)

        lines = unwrap_ifdef_wrapped_code("APPS_CODE", lines)

        #do line by line processing
        for line_num in range(len(lines)):
            lines[line_num] = self.process_line(lines[line_num])

        return lines

    def process_line(self, line):
        #ignore cpp define lines
        if find_exact_match("#define", line):
            return line
        
        #check if line contains a macro to remove
        for macro in self.macros_to_remove:
            if find_exact_match(macro, line):
                #remove line
                return ""
            
        #check if line contains a macro to strip
        for macro in self.macros_to_strip:
            if find_exact_match(macro, line):
                #strip macro
                line = strip_macro(macro, line)
                return line

        return line
    
class HutTest:
    def __init__(self):
        self.macros_to_strip = ["HUT("]
        self.macros_to_remove = ["APPS("]
        self.defines_to_remove = ["APPS_CODE", "MASTER_CODE"]

    def process_lines(self, lines):

        #remove ifdef wrapped code
        for define in self.defines_to_remove:
            lines = remove_ifdef_wrapped_code(define, lines)

        lines = unwrap_ifdef_wrapped_code("HUT_CODE", lines)

        #do line by line processing
        for line_num in range(len(lines)):
            lines[line_num] = self.process_line(lines[line_num])

        return lines

    def process_line(self, line):
        #ignore cpp define lines
        if find_exact_match("#define", line):
            return line
        
                #check if line contains a macro to remove
        for macro in self.macros_to_remove:
            if find_exact_match(macro, line):
                #remove line
                return ""
            
        #check if line contains a macro to strip
        for macro in self.macros_to_strip:
            if find_exact_match(macro, line):
                #strip macro
                line = strip_macro(macro, line)
                return line

        return line

def print_help():
    print("Usage: python -output_type convert_tests.py [input file] [output file]")
    print("Options:")
    print("-h, --help: print this help message")
    print("-E, --example: convert to example tests")
    print("-H, --hut: convert to hut tests")

def __main__(argv):
    #take argument as option to process
    opts = [opt for opt in sys.argv[1:] if opt.startswith("-")]
    args = [arg for arg in sys.argv[1:] if not arg.startswith("-")]

    #check if an option is given
    if len(opts) == 0:
        print_help()
        return
    
    #check if there are two arguments
    if len(args) != 2:
        print_help()
        return
    

    if "-h" in opts or "--help" in opts:
        print_help()
        return
    if "-E" in opts or "--example" in opts:
        print("Converting to example tests")
        test = ExampleTest()
    elif "-H" in opts or "--hut" in opts:
        print("Converting to hut tests")
        test = HutTest()

    #take first argument as file name
    file_name = args[0]
    #take second argument as output file name
    output_file_name = args[1]


    #open file
    file = open(file_name, "r")
    #read file
    lines = file.readlines()
    #close file
    file.close()
    #open file
    file = open(output_file_name, "w")
    
    lines = test.process_lines(lines)

    #process lines
    for line in lines:
        file.write(line)
    
    #close file
    file.close()

if __name__ == "__main__":
    __main__(sys.argv)