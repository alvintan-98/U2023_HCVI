#!/usr/bin/python

# parse helgrind output from squish tests into 3 files.
# file with generated suppressions for stacks that include our code
# file with generated suppressions for stacks that do not include our code
# file with compiled xml output for stack that include our code
# automatically parses all xml files in $dt/helgrind if $dt is set
# otherwise uses current working dir
#
# be sure HELGRIND_GENERATE_SUPPRESSIONS is set to 'all'

import sys
import os
import xml.etree.ElementTree as ET

# see whether a frame of a stack is one of our functions
# or a 3rd party function. If the function is main or the
# WorkspaceTool application constructor, it gets a pass
def isOurFunction(frameElement):
    # no dir element in this frame, it's not ours
    dir = frameElement.find('dir')
    if dir is None:
        return False

    # directory doesn't start with /vobs, it's not ours
    if not dir.text.startswith('/vobs'):
        return False

    # check the function name
    fn = frameElement.find('fn')

    # shouldn't happen at this point, but if there is not function entry
    # assume it is ours
    if fn is None:
        return True

    # function is main or the WorkspaceToolApplication constructor
    # we aren't considering those ours since they appear in every stack in the main thread
    # SplashScreen gets a pass because it contains event loop processing calls, so it shows
    # up in the stack of unrelated issues
    if fn.text == 'main' or fn.text.startswith('WorkspaceToolApplication::') or (fn.text.find('SplashScreen') >= 0):
        return False

    return True
   
# iterate through a stack searching for entries that contain our code
def stackHasOurFunction(stackElement):
    for frame in stackElement:
        if isOurFunction(frame):
            return True
    return False

# search through an single issue reported by helgrind
# determine whether or not it involved our code and return
# the generated suppression if appropriate, otherwise
# return emtpy string
def parseError(errorTree, ourFunctions):
    try:
        isOurs = False

        index = 0

        # there could be several stacks in the report, the main one is the first
        stacks = errorTree.findall('stack')
        if (len(stacks) > 0):
            isOurs = stackHasOurFunction(stacks[0])

        # we can choose to match functions either that do or do not involve our 
        # code depending which report is being generated
        if isOurs == ourFunctions:
            suppression = errorTree.find('suppression')
            if suppression is not None:
                rawtext = suppression.find('rawtext')
                return rawtext.text

    except Exception as e:
                    exc_type, exc_obj, exc_tb = sys.exc_info()
                    fname = os.path.split(exc_tb.tb_frame.f_code.co_filename)[1]
                    print(exc_type, fname, exc_tb.tb_lineno)
    return ""

# Parse all of the xml files in a directory. $dt/helgrind if $dt is set
# otherwise the current working directory.
# helgrind outputs improperly formatted xml, so I grab one error tag
# at a time and parse it by itself.
def parseAllFiles(ourFunctions, output_suppressions, output_xml):
    try:
        unique_suppressions = set()

        dir = os.environ['dt']
        if dir:
            dir += '/helgrind' # use $dt/helgrind if possible
        else:
            dir = '.'
            
        files = os.listdir(dir)
        prefix = '<?xml version="1.0"?>\n'

        foundone = False

        error_intro = str()        # beginning of the output xml file
        error_text = str()         # contents of the output xml file
        suppressions_text = str()  # contents of the output suppressions file

        # loop over directory
        for filename in files:
            if filename.endswith(".xml"):
                print filename
                with open(dir + "/" + filename, 'r+') as file_a:
                    file_a_contents = file_a.read()
                

                # search through the file for error tags
                # the helgrind output is not properly formed, so we can't just parse
                # the whole thing
                filepos = 0
                while True:
                    # search for an error tag
                    start = file_a_contents.find("<error>", filepos) # start tag
                    if (start == -1):
                        break
                    end = file_a_contents.find("</error>", filepos)  # end tag
                    if (end == -1):
                        break

                    # if we haven't yet, get the file from the start to the first error
                    # we're going to stick this on the front of the output xml file to
                    # make it look like helgrind output. I'm not sure this is necessary
                    if filepos == 0 and not error_intro:
                        error_intro = file_a_contents[0:start]

                    filepos = end + len("</error>") + 1 # update search location to the end of the end tag

                    # this is the xml in text form for one error tag
                    errortext = file_a_contents[start:filepos] # get the whole tag
                    try:
                        tree = ET.fromstring(prefix + errortext) # slap a xml tag on the front so it will parse

                        # get the suppression from the parsed XML structure
                        suppression = parseError(tree, ourFunctions)

                        # we only want to see each issue once, so keep track of the unique issues we
                        # have already seen. The xml has a unique id, but it's per file
                        if suppression and suppression not in unique_suppressions:
                            unique_suppressions.add(suppression)
                            suppressions_text += suppression            # entry for the suppressions file
                            error_text += errortext                     # entry for the output xml

                    except Exception as e:
                        exc_type, exc_obj, exc_tb = sys.exc_info()
                        fname = os.path.split(exc_tb.tb_frame.f_code.co_filename)[1]
                        print(exc_type, fname, exc_tb.tb_lineno)

        # write the output xml file
        if output_xml and error_text:
            with open (output_xml, "w") as output_xml_file:
                output_xml_file.write(error_intro)
                output_xml_file.write(error_text)
                output_xml_file.write('</valgrind_output>') # close this tag

        # write the generated suppressions file
        if output_suppressions and suppressions_text:
            with open (output_suppressions, "w") as output_suppressions_file:
                output_suppressions_file.write(suppressions_text)
            
    except Exception as e:
        exc_type, exc_obj, exc_tb = sys.exc_info()
        fname = os.path.split(exc_tb.tb_frame.f_code.co_filename)[1]
        print(exc_type, fname, exc_tb.tb_lineno)

def main():
    try:
        if len(sys.argv) < 4:
            print "usage: ", sys.argv[0], " our_suppressions_file, not_our_suppressions_file, our_xml_file"
        else:
            our_suppressions_file = sys.argv[1]
            not_our_suppressions_file = sys.argv[2]
            our_xml_file = sys.argv[3]
            # get the entries with our code
            parseAllFiles(True, our_suppressions_file, our_xml_file)
            # get the entries that don't contain our code
            parseAllFiles(False, not_our_suppressions_file, "")

    except Exception as inst:
        print inst

if __name__ == "__main__":
    main()

