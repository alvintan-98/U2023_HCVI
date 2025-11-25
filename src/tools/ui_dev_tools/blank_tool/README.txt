blank_tool is a template for prototyping spreadsheet features. 

Steps to use it:

1. Create a local sauilib (/vobs/src/tools/ui_dev_tools/sauilib/README.txt).
2. Copy the contents of this directory (/vobs/src/tools/ui_dev_tools) to your working directory.
3. type gmake blank SAULIB=<where ever your saulib directory is - see step 1>

	Ex. my sauilib is at $HOME/Projects/sauilib

	gmake blank SAUILIB=$HOME/Projects/sauilib

will build the blank tool and link it to  your stand alone library.
