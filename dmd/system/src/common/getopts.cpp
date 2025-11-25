/* getopts.cpp - 
 *
 * Whom: Steve Mertz <steve@dragon-ware.com>
 * Date: 20010610
 * Why: A exercise in converting my C based getopts() into an OO solution.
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



/* void Options::showHelp(char *progName)
 *
 * Whom: Steve Mertz <steve@dragon-ware.com>
 * Date: 20010610
 * Why:  Displays the info for the options which are entered from addOption()
 *
 * Notes: This method really needs to be cleaned up probably to replace the
 *        tabs with something more meaningful later on.
 *
 * Returns: Nothing
*/
void Options::showHelp(char *progName)
{
  std::string usageLine;

  std::cout << "Usage: " << progName << " [options [args]]\n" << std::endl;
  std::cout << "  --help,\t\t-h\t\tDisplays this information" << std::endl;

  for (int counter = 0; counter <= allNumbersUsed; counter++)
		{
			if (optionList[counter].internal == true) {
				continue;
			}
			if (!optionList[counter].shortName.empty() && !optionList[counter].longName.empty())
				{
					if (optionList[counter].takesArg)
						usageLine = "--" + optionList[counter].longName + "  <arg>,\t-" + 
							optionList[counter].shortName + "  <arg>\t";
					else
						usageLine = "--" + optionList[counter].longName + ",\t\t-" + 
							optionList[counter].shortName + "\t\t";
				}
			else if (!optionList[counter].longName.empty())
				{
					if (optionList[counter].takesArg)
						usageLine = "--" + optionList[counter].longName + "  <arg>\t\t\t";
					else
						usageLine = "--" + optionList[counter].longName + "\t\t\t\t";
				}
			else if (!optionList[counter].shortName.empty())
				{
					if (optionList[counter].takesArg)
						usageLine = "\t\t\t-" + optionList[counter].shortName + "  <arg>\t";
					else
						usageLine = "\t\t\t-" + optionList[counter].shortName + "\t\t";
				}
                        else
                                {
                                  usageLine = "\t\tNo Option\t\t";
                                }
			std::cout << "  " << usageLine << optionList[counter].description << std::endl;
		}
}



