/* main.cpp -
 * 
 * Whom: Steve Mertz <steve@dragon-ware.com>
 * Date: 20010610
 * Why:  To demonstrate how to the user interacts with the Options class
 *       for parsing and dealing with command line arguments.
 *
*/
/*
 * Copyright (c) 2001-2004 Steve Mertz <steve@dragon-ware.com>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without 
 * modification, are permitted provided that the following conditions are met:
 *
 * Redistributions of source code must retain the above copyright notice, this 
 * list of conditions and the following disclaimer.
 * 
 * Redistributions in binary form must reproduce the above copyright notice, 
 * this list of conditions and the following disclaimer in the documentation 
 * and/or other materials provided with the distribution.
 * 
 * Neither the name of Dragon Ware Computer Services nor the names of its 
 * contributors may be used to endorse or promote products derived from 
 * this software without specific prior written permission. 
 * 
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS 
 * ``AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT 
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR 
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE REGENTS 
 * OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, 
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT 
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, 
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY 
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT 
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE. 
 *
*/

#include <iostream>
#include "getopts.h"

int main(int argc, char **argv)
{
  Options listOpts;
  int switchInt;

  // Option 0 --     Short	Long		Description			       Take args?
  listOpts.addOption("f", 	"config", 	"Use this file for the config file.",    true);
  // Option 1 
  listOpts.addOption("v", 	"version",	"Display version",                       false);
  // Option 2 
  listOpts.addOption("", 	"quiet",	"Quiet mode [do not display copywrite]", false);
  // Option 3 
  listOpts.addOption("", 	"verbose",	"Verbose mode [write debug to screen]",  true);
  // Option 4 
  listOpts.addOption("s", 	"", 		"Some other option",    false);
  // Option 5 
  listOpts.addOption("o", 	"", 		"And another option with an argument.",    true);
  // Option 6 
  listOpts.addOption("", 	"", 		"And a final target option.",    true);

	/*
		This if statement just saves a little time at start up.  If we parse and use
		anything useful then go on and take care of the options/args.  Otherwise we can
		just skip it altogether.
	*/
  if (listOpts.parseOptions(argc, argv))
		while ((switchInt = listOpts.cycleOptions()) >= 0)
			{
				switch(switchInt)
					{
						case 0:		// Option '-f' '--config'
							std::cout << "We have a file to use: " << listOpts.getArgs(switchInt) << std::endl;
							break;
						case 1:		// Option 'v' 'version'
							std::cout << "Version: 0.2.0\n" << std::endl;
							break;
						case 2: 	// Option 'quiet'
                                                        std::cout << "We won't show the copyright stuff now.\n" << std::endl;
							break;
						case 3: 	// Option 'verbose'
                                                        std::cout << "We print out a lot to level: " << listOpts.getArgs(switchInt) << std::endl;
                                                        break;
						case 4: 	// Option 's'
							std::cout << "Some other option.\n" << std::endl;
							break;
						case 5: 	// Option 'o'
                                                        std::cout << "Another option with an argument: " << listOpts.getArgs(switchInt) << std::endl;
							break;
						case 6: 	// Optionless'
                                                        std::cout << "Target: " << listOpts.getArgs(switchInt) << std::endl;
							break;
						default:
                                                        // We really shouldn't need this but, hey, you never know.
                                                        break;
					}
			}
	return 0;
}
