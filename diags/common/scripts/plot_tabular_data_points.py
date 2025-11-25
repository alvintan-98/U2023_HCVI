#!/usr/bin/env python

DEBUG_LVL = 0

# arguments are the plot files
import sys
print sys.version
fnames = sys.argv[1:]

# list the plot file names
print "\nFiles found:"
for i,fname in enumerate(fnames):
    print i+1,":",fname

# select files to plot
if len(fnames) is 1:
    files = fnames
else:
    print "\nSelect a single file to plot all columns"
    print " or select all files to plot a single col from all files"
    file_selection = raw_input("Enter File# or all:")
    if DEBUG_LVL:
        print file_selection
        print type(file_selection)
    if file_selection == 'all':
        print 'selected all files'
        files = fnames
    else:
        files = [fnames[int(file_selection) - 1]]
        print 'selected ' + files[0]

# open first file to determine column headers
f = open(fnames[0], 'r')   
headers = map(str.strip, f.readline().split('\t'))
f.close()

if DEBUG_LVL:
    print 
    print files
    print len(files)
    print bool(len(files) == 1)
    print 

# x axis label
x_label = headers[0]

# plot title and column list
if len(files) == 1:
    series_labels = headers[1:]
    files *= len(series_labels)
    plot_title = "Datafile: " + files[0].split('/')[-1].split(".")[0]   #strip off path and extension from filename to create plot title
    plot_title = plot_title.replace("_"," ")
    col_list = map(str, range(2,len(headers)+1))
else:
    print "\nColumns found:"
    for i,col in enumerate(headers[1:]):
        print i+1,":",col
    print "\nSelect a column to plot from all files"
    col_selection = int(input("Enter Col#:"))
    series_labels = [file.split('/')[-1].split('.')[0] for file in files]
    #files = files[col_selection - 1] * len(series_labels)
    plot_title = headers[col_selection]
    plot_title = plot_title.replace("_"," ")
    col_list = [str(col_selection+1)] * len(series_labels)

# build the gnuplot command string
gnu_string = ""
gnu_string += "set title \"" + plot_title + "\";\n"      
gnu_string += "set xlabel \"" + x_label + "\";\n"
gnu_string += "set palette  rgbformulae 3,2,2;\n"
gnu_string += "plot \"" + files[0] + "\" using 1:" + col_list[0] + " with points title \"" + series_labels[0].replace("_", " ") + "\""
for series_num,series in enumerate(series_labels[1:]):
	gnu_string += ", \"" + files[series_num+1] + "\" using 1:" + col_list[series_num+1] + " with points title \"" + series.replace("_"," ") + "\""

gnu_string += ";"

# temporary gnuplot command file 
import tempfile
f_gnu = tempfile.NamedTemporaryFile()
f_gnu.file.writelines(gnu_string)
f_gnu.file.close()

if DEBUG_LVL:
    print gnu_string
    print "saved gnuplot script file"

# use gnuplot in centos or /user/tools 
import os
import subprocess
rf_tools_exists = os.path.isfile("/user/tools/LINUX/bin/gnuplot")      
if not rf_tools_exists:
    if DEBUG_LVL:
        print "CENTOS GNUPLOT"
    ex = os.system("gnuplot -persist " + f_gnu.name)
elif rf_tools_exists:
    if DEBUG_LVL:
        print "USER TOOLS GNUPLOT"
    p = subprocess.Popen(['/user/tools/LINUX/bin/gnuplot'], stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    p.stdin.write('set terminal qt persist\n')
    p.stdin.flush()
    p.stdin.write(gnu_string+'\n')
    p.stdin.flush()

    print "\n PAUSED FOR ZOOMING --- press return to continue"
    ri = raw_input()
    print "CONTINUING"
    p.stdin.close()
    p.terminate()
    p.kill()

# save an image file
imagefilename = files[0].split(".")[0] + ".png"
print "\nDo You Want to Save this plot as an image file?"
print "Type in a file name, or hit enter to accept the default name"
print "Or enter 'q' to skip & quit"
selection = raw_input("[" + imagefilename + "]")

if (selection <> 'q'):
    if (len(selection) > 0):
        imagefilename = selection
    save_png_string  = "set terminal png ; \n";
    save_png_string += "set output '" + imagefilename + "' ;";
    save_png_string += "\n"
    gnu_string = save_png_string + gnu_string

    f_gnu = tempfile.NamedTemporaryFile()
    f_gnu.file.writelines(gnu_string)
    f_gnu.file.close()

    if not rf_tools_exists:
        ex = os.system("gnuplot -persist " + f_gnu.name)
    elif rf_tools_exists:
        ex = os.system("/user/tools/LINUX/bin/gnuplot -persist " + f_gnu.name)

    f_gnu.close()

