////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1990 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. // 
//                         All Rights Reserved.                                   //
//                                                                                // 
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
//                                                                                // 
//      ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******            //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
//                                                                                // 
//  Module:   bgo_cell.hxx   -  header file for bgo_cell                          //
//                                                                                // 
//  Created:  Bala Kulasekaran    June 6, 1990                                    //
//                                                                                // 
//  Purpose:  This class implements the complex object bgo_cell, which is a       //
//            derived class from Bgo. A linkage to shared memory is provided by   //
//            a field that explicitly points to an evo_Cell class object. The     //
//            EVO_Cell class object is a derived sub-class from Expr. EVO_Cell    //
//            has a field that explicitly points to an EVO_Constraint object.     //
//            An application can create other derived classes from a bgo_cell.    //
//                                                                                // 
//  History:  Rev   Date   Intls  Comments                                        //
//            ---   ------ -----  ----------------------------------------------  //
//            1.0   6/6/90  BK    Initial Implementation                          //
//            1.1   7/8/91  VG    gcm enhancement project                         //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
         
#ifndef _bgo_cell_hxx_ 
#define _bgo_cell_hxx_ 
        
#ifndef _bgo_matrix_hxx_
#include  <bgo_matrix.hxx>          
#endif

#ifndef EXPR_HXX
#include  <expr.hxx>
#endif

class bgo_cell : public Bgo_matrix
{
   private:
      Expr *cellptr;          //  pointer to a Expr class object
   public:
      bgo_cell ( COORD *system, Gcm *GCm  ) : Bgo_matrix (system, GCm)
      {
          cellptr = NULL; // the constructor 
      } 
      ~bgo_cell () {};                         //  the destructor 
      void assign_evocell (Expr *cptr); //  assign a Expr object to bgo_cell
      /* inherit methods of Expr */

 // the methods for these prototype were removed 5-7-52 by MC, now dumping protos too 10-7-92 VG

 //     char *get_Constraint_String();        //  get the constraint string
 //     char *get_Constraint_Value            //  get the constraint value
 //            (ValueDisplayType vdt = NATURAL_FORMAT);
 //     void put_Constraint (char *name = NULL); // put constraint string
 //           
      /* inherit methods of Expr */

      const char * get_ExprVaryString ();            // returns the expr string for Vary tool
      char * get_ExprString ();                // returns the original ASCII expr
      char * get_ExprValue                     // get the value of the expr
             (ValueDisplayType vdt = NATURAL_FORMAT);
      void put_ExprString (char *str);  // put the expression string
      void put_ExprString (char *str, char *etype );  // put the expression string with units
      void put_ExprString (char *str, ExprType &new_type);  // put the expression string with ExprType
      char *get_ExprTypeString ();            // returns the expr type string
      char *get_ExprState ();                 // returns the expr state

	char * DisplayCell(enum ev_ExprDisplayMode mode = ev_ShowValue) {
		if(cellptr != NULL )	return(	(char *)cellptr->DisplayCell(mode));
	                                       else return (NULL);
	                     }
};

#endif                     






