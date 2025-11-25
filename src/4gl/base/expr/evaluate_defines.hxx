//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily - Contractor
//
// Module: evaluate_defines.hxx
//
// Created: Sept 15, 1998
//
// Description:
//   These macros are used by evaluate during the processing of an expression
//   FUNCTION. In that processing there is a switch which handles functions
//   that have from 0 to 40 arguments, each argument must be explicitly
//   named, popped off the evaluation stack, and passed to the expression
//   function. Then, recently added was the necessity to do any array deallocation
//   of each stack entry after the function is done with it. This switch was
//   already unreadable, adding the deallocations was going to make it even
//   more so. So I moved all the existing pops and the new deallocations to
//   these macros. I know it's UGLY, but there wasn't any other way to
//   avoid adding to the readability problem. And since I was adding the
//   deallocate macros, I figured I might as well add the pop macros too.
//
#define POP_STACK_ARGS_1 \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_2 \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_3 \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_4 \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_5 \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_6 \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_7 \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_8 \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_9 \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_10 \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_11 \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_12 \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_13 \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_14 \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_15 \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_16 \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_17 \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_18 \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_19 \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_20 \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_21 \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_22 \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_23 \
    ExprValueType &f23 = stack.pop (); \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_24 \
    ExprValueType &f24 = stack.pop (); \
    ExprValueType &f23 = stack.pop (); \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_25 \
    ExprValueType &f25 = stack.pop (); \
    ExprValueType &f24 = stack.pop (); \
    ExprValueType &f23 = stack.pop (); \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_26 \
    ExprValueType &f26 = stack.pop (); \
    ExprValueType &f25 = stack.pop (); \
    ExprValueType &f24 = stack.pop (); \
    ExprValueType &f23 = stack.pop (); \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_27 \
    ExprValueType &f27 = stack.pop (); \
    ExprValueType &f26 = stack.pop (); \
    ExprValueType &f25 = stack.pop (); \
    ExprValueType &f24 = stack.pop (); \
    ExprValueType &f23 = stack.pop (); \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_28 \
    ExprValueType &f28 = stack.pop (); \
    ExprValueType &f27 = stack.pop (); \
    ExprValueType &f26 = stack.pop (); \
    ExprValueType &f25 = stack.pop (); \
    ExprValueType &f24 = stack.pop (); \
    ExprValueType &f23 = stack.pop (); \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_29 \
    ExprValueType &f29 = stack.pop (); \
    ExprValueType &f28 = stack.pop (); \
    ExprValueType &f27 = stack.pop (); \
    ExprValueType &f26 = stack.pop (); \
    ExprValueType &f25 = stack.pop (); \
    ExprValueType &f24 = stack.pop (); \
    ExprValueType &f23 = stack.pop (); \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_30 \
    ExprValueType &f30 = stack.pop (); \
    ExprValueType &f29 = stack.pop (); \
    ExprValueType &f28 = stack.pop (); \
    ExprValueType &f27 = stack.pop (); \
    ExprValueType &f26 = stack.pop (); \
    ExprValueType &f25 = stack.pop (); \
    ExprValueType &f24 = stack.pop (); \
    ExprValueType &f23 = stack.pop (); \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_31 \
    ExprValueType &f31 = stack.pop (); \
    ExprValueType &f30 = stack.pop (); \
    ExprValueType &f29 = stack.pop (); \
    ExprValueType &f28 = stack.pop (); \
    ExprValueType &f27 = stack.pop (); \
    ExprValueType &f26 = stack.pop (); \
    ExprValueType &f25 = stack.pop (); \
    ExprValueType &f24 = stack.pop (); \
    ExprValueType &f23 = stack.pop (); \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_32 \
    ExprValueType &f32 = stack.pop (); \
    ExprValueType &f31 = stack.pop (); \
    ExprValueType &f30 = stack.pop (); \
    ExprValueType &f29 = stack.pop (); \
    ExprValueType &f28 = stack.pop (); \
    ExprValueType &f27 = stack.pop (); \
    ExprValueType &f26 = stack.pop (); \
    ExprValueType &f25 = stack.pop (); \
    ExprValueType &f24 = stack.pop (); \
    ExprValueType &f23 = stack.pop (); \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_33 \
    ExprValueType &f33 = stack.pop (); \
    ExprValueType &f32 = stack.pop (); \
    ExprValueType &f31 = stack.pop (); \
    ExprValueType &f30 = stack.pop (); \
    ExprValueType &f29 = stack.pop (); \
    ExprValueType &f28 = stack.pop (); \
    ExprValueType &f27 = stack.pop (); \
    ExprValueType &f26 = stack.pop (); \
    ExprValueType &f25 = stack.pop (); \
    ExprValueType &f24 = stack.pop (); \
    ExprValueType &f23 = stack.pop (); \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_34 \
    ExprValueType &f34 = stack.pop (); \
    ExprValueType &f33 = stack.pop (); \
    ExprValueType &f32 = stack.pop (); \
    ExprValueType &f31 = stack.pop (); \
    ExprValueType &f30 = stack.pop (); \
    ExprValueType &f29 = stack.pop (); \
    ExprValueType &f28 = stack.pop (); \
    ExprValueType &f27 = stack.pop (); \
    ExprValueType &f26 = stack.pop (); \
    ExprValueType &f25 = stack.pop (); \
    ExprValueType &f24 = stack.pop (); \
    ExprValueType &f23 = stack.pop (); \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_35 \
    ExprValueType &f35 = stack.pop (); \
    ExprValueType &f34 = stack.pop (); \
    ExprValueType &f33 = stack.pop (); \
    ExprValueType &f32 = stack.pop (); \
    ExprValueType &f31 = stack.pop (); \
    ExprValueType &f30 = stack.pop (); \
    ExprValueType &f29 = stack.pop (); \
    ExprValueType &f28 = stack.pop (); \
    ExprValueType &f27 = stack.pop (); \
    ExprValueType &f26 = stack.pop (); \
    ExprValueType &f25 = stack.pop (); \
    ExprValueType &f24 = stack.pop (); \
    ExprValueType &f23 = stack.pop (); \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_36 \
    ExprValueType &f36 = stack.pop (); \
    ExprValueType &f35 = stack.pop (); \
    ExprValueType &f34 = stack.pop (); \
    ExprValueType &f33 = stack.pop (); \
    ExprValueType &f32 = stack.pop (); \
    ExprValueType &f31 = stack.pop (); \
    ExprValueType &f30 = stack.pop (); \
    ExprValueType &f29 = stack.pop (); \
    ExprValueType &f28 = stack.pop (); \
    ExprValueType &f27 = stack.pop (); \
    ExprValueType &f26 = stack.pop (); \
    ExprValueType &f25 = stack.pop (); \
    ExprValueType &f24 = stack.pop (); \
    ExprValueType &f23 = stack.pop (); \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_37 \
    ExprValueType &f37 = stack.pop (); \
    ExprValueType &f36 = stack.pop (); \
    ExprValueType &f35 = stack.pop (); \
    ExprValueType &f34 = stack.pop (); \
    ExprValueType &f33 = stack.pop (); \
    ExprValueType &f32 = stack.pop (); \
    ExprValueType &f31 = stack.pop (); \
    ExprValueType &f30 = stack.pop (); \
    ExprValueType &f29 = stack.pop (); \
    ExprValueType &f28 = stack.pop (); \
    ExprValueType &f27 = stack.pop (); \
    ExprValueType &f26 = stack.pop (); \
    ExprValueType &f25 = stack.pop (); \
    ExprValueType &f24 = stack.pop (); \
    ExprValueType &f23 = stack.pop (); \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_38 \
    ExprValueType &f38 = stack.pop (); \
    ExprValueType &f37 = stack.pop (); \
    ExprValueType &f36 = stack.pop (); \
    ExprValueType &f35 = stack.pop (); \
    ExprValueType &f34 = stack.pop (); \
    ExprValueType &f33 = stack.pop (); \
    ExprValueType &f32 = stack.pop (); \
    ExprValueType &f31 = stack.pop (); \
    ExprValueType &f30 = stack.pop (); \
    ExprValueType &f29 = stack.pop (); \
    ExprValueType &f28 = stack.pop (); \
    ExprValueType &f27 = stack.pop (); \
    ExprValueType &f26 = stack.pop (); \
    ExprValueType &f25 = stack.pop (); \
    ExprValueType &f24 = stack.pop (); \
    ExprValueType &f23 = stack.pop (); \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_39 \
    ExprValueType &f39 = stack.pop (); \
    ExprValueType &f38 = stack.pop (); \
    ExprValueType &f37 = stack.pop (); \
    ExprValueType &f36 = stack.pop (); \
    ExprValueType &f35 = stack.pop (); \
    ExprValueType &f34 = stack.pop (); \
    ExprValueType &f33 = stack.pop (); \
    ExprValueType &f32 = stack.pop (); \
    ExprValueType &f31 = stack.pop (); \
    ExprValueType &f30 = stack.pop (); \
    ExprValueType &f29 = stack.pop (); \
    ExprValueType &f28 = stack.pop (); \
    ExprValueType &f27 = stack.pop (); \
    ExprValueType &f26 = stack.pop (); \
    ExprValueType &f25 = stack.pop (); \
    ExprValueType &f24 = stack.pop (); \
    ExprValueType &f23 = stack.pop (); \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define POP_STACK_ARGS_40 \
    ExprValueType &f40 = stack.pop (); \
    ExprValueType &f39 = stack.pop (); \
    ExprValueType &f38 = stack.pop (); \
    ExprValueType &f37 = stack.pop (); \
    ExprValueType &f36 = stack.pop (); \
    ExprValueType &f35 = stack.pop (); \
    ExprValueType &f34 = stack.pop (); \
    ExprValueType &f33 = stack.pop (); \
    ExprValueType &f32 = stack.pop (); \
    ExprValueType &f31 = stack.pop (); \
    ExprValueType &f30 = stack.pop (); \
    ExprValueType &f29 = stack.pop (); \
    ExprValueType &f28 = stack.pop (); \
    ExprValueType &f27 = stack.pop (); \
    ExprValueType &f26 = stack.pop (); \
    ExprValueType &f25 = stack.pop (); \
    ExprValueType &f24 = stack.pop (); \
    ExprValueType &f23 = stack.pop (); \
    ExprValueType &f22 = stack.pop (); \
    ExprValueType &f21 = stack.pop (); \
    ExprValueType &f20 = stack.pop (); \
    ExprValueType &f19 = stack.pop (); \
    ExprValueType &f18 = stack.pop (); \
    ExprValueType &f17 = stack.pop (); \
    ExprValueType &f16 = stack.pop (); \
    ExprValueType &f15 = stack.pop (); \
    ExprValueType &f14 = stack.pop (); \
    ExprValueType &f13 = stack.pop (); \
    ExprValueType &f12 = stack.pop (); \
    ExprValueType &f11 = stack.pop (); \
    ExprValueType &f10 = stack.pop (); \
    ExprValueType &f9 = stack.pop (); \
    ExprValueType &f8 = stack.pop (); \
    ExprValueType &f7 = stack.pop (); \
    ExprValueType &f6 = stack.pop (); \
    ExprValueType &f5 = stack.pop (); \
    ExprValueType &f4 = stack.pop (); \
    ExprValueType &f3 = stack.pop (); \
    ExprValueType &f2 = stack.pop (); \
    ExprValueType &f1 = stack.pop ();

#define DEALLOCATE_ARRAY_IDS_1 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_2 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); 
#define DEALLOCATE_ARRAY_IDS_3 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_4 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_5 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_6 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_7 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_8 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_9 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_10 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_11 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_12 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_13 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_14 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_15 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_16 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_17 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_18 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_19 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_20 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_21 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_22 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_23 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate(); \
      if (f23.GetArrayId().IsValid()) f23.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_24 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate(); \
      if (f23.GetArrayId().IsValid()) f23.GetArrayId().Deallocate(); \
      if (f24.GetArrayId().IsValid()) f24.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_25 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate(); \
      if (f23.GetArrayId().IsValid()) f23.GetArrayId().Deallocate(); \
      if (f24.GetArrayId().IsValid()) f24.GetArrayId().Deallocate(); \
      if (f25.GetArrayId().IsValid()) f25.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_26 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate(); \
      if (f23.GetArrayId().IsValid()) f23.GetArrayId().Deallocate(); \
      if (f24.GetArrayId().IsValid()) f24.GetArrayId().Deallocate(); \
      if (f25.GetArrayId().IsValid()) f25.GetArrayId().Deallocate(); \
      if (f26.GetArrayId().IsValid()) f26.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_27 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate(); \
      if (f23.GetArrayId().IsValid()) f23.GetArrayId().Deallocate(); \
      if (f24.GetArrayId().IsValid()) f24.GetArrayId().Deallocate(); \
      if (f25.GetArrayId().IsValid()) f25.GetArrayId().Deallocate(); \
      if (f26.GetArrayId().IsValid()) f26.GetArrayId().Deallocate(); \
      if (f27.GetArrayId().IsValid()) f27.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_28 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate(); \
      if (f23.GetArrayId().IsValid()) f23.GetArrayId().Deallocate(); \
      if (f24.GetArrayId().IsValid()) f24.GetArrayId().Deallocate(); \
      if (f25.GetArrayId().IsValid()) f25.GetArrayId().Deallocate(); \
      if (f26.GetArrayId().IsValid()) f26.GetArrayId().Deallocate(); \
      if (f27.GetArrayId().IsValid()) f27.GetArrayId().Deallocate(); \
      if (f28.GetArrayId().IsValid()) f28.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_29 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate(); \
      if (f23.GetArrayId().IsValid()) f23.GetArrayId().Deallocate(); \
      if (f24.GetArrayId().IsValid()) f24.GetArrayId().Deallocate(); \
      if (f25.GetArrayId().IsValid()) f25.GetArrayId().Deallocate(); \
      if (f26.GetArrayId().IsValid()) f26.GetArrayId().Deallocate(); \
      if (f27.GetArrayId().IsValid()) f27.GetArrayId().Deallocate(); \
      if (f28.GetArrayId().IsValid()) f28.GetArrayId().Deallocate(); \
      if (f29.GetArrayId().IsValid()) f29.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_30 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate(); \
      if (f23.GetArrayId().IsValid()) f23.GetArrayId().Deallocate(); \
      if (f24.GetArrayId().IsValid()) f24.GetArrayId().Deallocate(); \
      if (f25.GetArrayId().IsValid()) f25.GetArrayId().Deallocate(); \
      if (f26.GetArrayId().IsValid()) f26.GetArrayId().Deallocate(); \
      if (f27.GetArrayId().IsValid()) f27.GetArrayId().Deallocate(); \
      if (f28.GetArrayId().IsValid()) f28.GetArrayId().Deallocate(); \
      if (f29.GetArrayId().IsValid()) f29.GetArrayId().Deallocate(); \
      if (f30.GetArrayId().IsValid()) f30.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_31 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate(); \
      if (f23.GetArrayId().IsValid()) f23.GetArrayId().Deallocate(); \
      if (f24.GetArrayId().IsValid()) f24.GetArrayId().Deallocate(); \
      if (f25.GetArrayId().IsValid()) f25.GetArrayId().Deallocate(); \
      if (f26.GetArrayId().IsValid()) f26.GetArrayId().Deallocate(); \
      if (f27.GetArrayId().IsValid()) f27.GetArrayId().Deallocate(); \
      if (f28.GetArrayId().IsValid()) f28.GetArrayId().Deallocate(); \
      if (f29.GetArrayId().IsValid()) f29.GetArrayId().Deallocate(); \
      if (f30.GetArrayId().IsValid()) f30.GetArrayId().Deallocate(); \
      if (f31.GetArrayId().IsValid()) f31.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_32 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate(); \
      if (f23.GetArrayId().IsValid()) f23.GetArrayId().Deallocate(); \
      if (f24.GetArrayId().IsValid()) f24.GetArrayId().Deallocate(); \
      if (f25.GetArrayId().IsValid()) f25.GetArrayId().Deallocate(); \
      if (f26.GetArrayId().IsValid()) f26.GetArrayId().Deallocate(); \
      if (f27.GetArrayId().IsValid()) f27.GetArrayId().Deallocate(); \
      if (f28.GetArrayId().IsValid()) f28.GetArrayId().Deallocate(); \
      if (f29.GetArrayId().IsValid()) f29.GetArrayId().Deallocate(); \
      if (f30.GetArrayId().IsValid()) f30.GetArrayId().Deallocate(); \
      if (f31.GetArrayId().IsValid()) f31.GetArrayId().Deallocate(); \
      if (f32.GetArrayId().IsValid()) f32.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_33 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate(); \
      if (f23.GetArrayId().IsValid()) f23.GetArrayId().Deallocate(); \
      if (f24.GetArrayId().IsValid()) f24.GetArrayId().Deallocate(); \
      if (f25.GetArrayId().IsValid()) f25.GetArrayId().Deallocate(); \
      if (f26.GetArrayId().IsValid()) f26.GetArrayId().Deallocate(); \
      if (f27.GetArrayId().IsValid()) f27.GetArrayId().Deallocate(); \
      if (f28.GetArrayId().IsValid()) f28.GetArrayId().Deallocate(); \
      if (f29.GetArrayId().IsValid()) f29.GetArrayId().Deallocate(); \
      if (f30.GetArrayId().IsValid()) f30.GetArrayId().Deallocate(); \
      if (f31.GetArrayId().IsValid()) f31.GetArrayId().Deallocate(); \
      if (f32.GetArrayId().IsValid()) f32.GetArrayId().Deallocate(); \
      if (f33.GetArrayId().IsValid()) f33.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_34 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate(); \
      if (f23.GetArrayId().IsValid()) f23.GetArrayId().Deallocate(); \
      if (f24.GetArrayId().IsValid()) f24.GetArrayId().Deallocate(); \
      if (f25.GetArrayId().IsValid()) f25.GetArrayId().Deallocate(); \
      if (f26.GetArrayId().IsValid()) f26.GetArrayId().Deallocate(); \
      if (f27.GetArrayId().IsValid()) f27.GetArrayId().Deallocate(); \
      if (f28.GetArrayId().IsValid()) f28.GetArrayId().Deallocate(); \
      if (f29.GetArrayId().IsValid()) f29.GetArrayId().Deallocate(); \
      if (f30.GetArrayId().IsValid()) f30.GetArrayId().Deallocate(); \
      if (f31.GetArrayId().IsValid()) f31.GetArrayId().Deallocate(); \
      if (f32.GetArrayId().IsValid()) f32.GetArrayId().Deallocate(); \
      if (f33.GetArrayId().IsValid()) f33.GetArrayId().Deallocate(); \
      if (f34.GetArrayId().IsValid()) f34.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_35 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate(); \
      if (f23.GetArrayId().IsValid()) f23.GetArrayId().Deallocate(); \
      if (f24.GetArrayId().IsValid()) f24.GetArrayId().Deallocate(); \
      if (f25.GetArrayId().IsValid()) f25.GetArrayId().Deallocate(); \
      if (f26.GetArrayId().IsValid()) f26.GetArrayId().Deallocate(); \
      if (f27.GetArrayId().IsValid()) f27.GetArrayId().Deallocate(); \
      if (f28.GetArrayId().IsValid()) f28.GetArrayId().Deallocate(); \
      if (f29.GetArrayId().IsValid()) f29.GetArrayId().Deallocate(); \
      if (f30.GetArrayId().IsValid()) f30.GetArrayId().Deallocate(); \
      if (f31.GetArrayId().IsValid()) f31.GetArrayId().Deallocate(); \
      if (f32.GetArrayId().IsValid()) f32.GetArrayId().Deallocate(); \
      if (f33.GetArrayId().IsValid()) f33.GetArrayId().Deallocate(); \
      if (f34.GetArrayId().IsValid()) f34.GetArrayId().Deallocate(); \
      if (f35.GetArrayId().IsValid()) f35.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_36 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate(); \
      if (f23.GetArrayId().IsValid()) f23.GetArrayId().Deallocate(); \
      if (f24.GetArrayId().IsValid()) f24.GetArrayId().Deallocate(); \
      if (f25.GetArrayId().IsValid()) f25.GetArrayId().Deallocate(); \
      if (f26.GetArrayId().IsValid()) f26.GetArrayId().Deallocate(); \
      if (f27.GetArrayId().IsValid()) f27.GetArrayId().Deallocate(); \
      if (f28.GetArrayId().IsValid()) f28.GetArrayId().Deallocate(); \
      if (f29.GetArrayId().IsValid()) f29.GetArrayId().Deallocate(); \
      if (f30.GetArrayId().IsValid()) f30.GetArrayId().Deallocate(); \
      if (f31.GetArrayId().IsValid()) f31.GetArrayId().Deallocate(); \
      if (f32.GetArrayId().IsValid()) f32.GetArrayId().Deallocate(); \
      if (f33.GetArrayId().IsValid()) f33.GetArrayId().Deallocate(); \
      if (f34.GetArrayId().IsValid()) f34.GetArrayId().Deallocate(); \
      if (f35.GetArrayId().IsValid()) f35.GetArrayId().Deallocate(); \
      if (f36.GetArrayId().IsValid()) f36.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_37 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate(); \
      if (f23.GetArrayId().IsValid()) f23.GetArrayId().Deallocate(); \
      if (f24.GetArrayId().IsValid()) f24.GetArrayId().Deallocate(); \
      if (f25.GetArrayId().IsValid()) f25.GetArrayId().Deallocate(); \
      if (f26.GetArrayId().IsValid()) f26.GetArrayId().Deallocate(); \
      if (f27.GetArrayId().IsValid()) f27.GetArrayId().Deallocate(); \
      if (f28.GetArrayId().IsValid()) f28.GetArrayId().Deallocate(); \
      if (f29.GetArrayId().IsValid()) f29.GetArrayId().Deallocate(); \
      if (f30.GetArrayId().IsValid()) f30.GetArrayId().Deallocate(); \
      if (f31.GetArrayId().IsValid()) f31.GetArrayId().Deallocate(); \
      if (f32.GetArrayId().IsValid()) f32.GetArrayId().Deallocate(); \
      if (f33.GetArrayId().IsValid()) f33.GetArrayId().Deallocate(); \
      if (f34.GetArrayId().IsValid()) f34.GetArrayId().Deallocate(); \
      if (f35.GetArrayId().IsValid()) f35.GetArrayId().Deallocate(); \
      if (f36.GetArrayId().IsValid()) f36.GetArrayId().Deallocate(); \
      if (f37.GetArrayId().IsValid()) f37.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_38 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate(); \
      if (f23.GetArrayId().IsValid()) f23.GetArrayId().Deallocate(); \
      if (f24.GetArrayId().IsValid()) f24.GetArrayId().Deallocate(); \
      if (f25.GetArrayId().IsValid()) f25.GetArrayId().Deallocate(); \
      if (f26.GetArrayId().IsValid()) f26.GetArrayId().Deallocate(); \
      if (f27.GetArrayId().IsValid()) f27.GetArrayId().Deallocate(); \
      if (f28.GetArrayId().IsValid()) f28.GetArrayId().Deallocate(); \
      if (f29.GetArrayId().IsValid()) f29.GetArrayId().Deallocate(); \
      if (f30.GetArrayId().IsValid()) f30.GetArrayId().Deallocate(); \
      if (f31.GetArrayId().IsValid()) f31.GetArrayId().Deallocate(); \
      if (f32.GetArrayId().IsValid()) f32.GetArrayId().Deallocate(); \
      if (f33.GetArrayId().IsValid()) f33.GetArrayId().Deallocate(); \
      if (f34.GetArrayId().IsValid()) f34.GetArrayId().Deallocate(); \
      if (f35.GetArrayId().IsValid()) f35.GetArrayId().Deallocate(); \
      if (f36.GetArrayId().IsValid()) f36.GetArrayId().Deallocate(); \
      if (f37.GetArrayId().IsValid()) f37.GetArrayId().Deallocate(); \
      if (f38.GetArrayId().IsValid()) f38.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_39 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate(); \
      if (f23.GetArrayId().IsValid()) f23.GetArrayId().Deallocate(); \
      if (f24.GetArrayId().IsValid()) f24.GetArrayId().Deallocate(); \
      if (f25.GetArrayId().IsValid()) f25.GetArrayId().Deallocate(); \
      if (f26.GetArrayId().IsValid()) f26.GetArrayId().Deallocate(); \
      if (f27.GetArrayId().IsValid()) f27.GetArrayId().Deallocate(); \
      if (f28.GetArrayId().IsValid()) f28.GetArrayId().Deallocate(); \
      if (f29.GetArrayId().IsValid()) f29.GetArrayId().Deallocate(); \
      if (f30.GetArrayId().IsValid()) f30.GetArrayId().Deallocate(); \
      if (f31.GetArrayId().IsValid()) f31.GetArrayId().Deallocate(); \
      if (f32.GetArrayId().IsValid()) f32.GetArrayId().Deallocate(); \
      if (f33.GetArrayId().IsValid()) f33.GetArrayId().Deallocate(); \
      if (f34.GetArrayId().IsValid()) f34.GetArrayId().Deallocate(); \
      if (f35.GetArrayId().IsValid()) f35.GetArrayId().Deallocate(); \
      if (f36.GetArrayId().IsValid()) f36.GetArrayId().Deallocate(); \
      if (f37.GetArrayId().IsValid()) f37.GetArrayId().Deallocate(); \
      if (f38.GetArrayId().IsValid()) f38.GetArrayId().Deallocate(); \
      if (f39.GetArrayId().IsValid()) f39.GetArrayId().Deallocate();
#define DEALLOCATE_ARRAY_IDS_40 \
      if (f1.GetArrayId().IsValid()) f1.GetArrayId().Deallocate(); \
      if (f2.GetArrayId().IsValid()) f2.GetArrayId().Deallocate(); \
      if (f3.GetArrayId().IsValid()) f3.GetArrayId().Deallocate(); \
      if (f4.GetArrayId().IsValid()) f4.GetArrayId().Deallocate(); \
      if (f5.GetArrayId().IsValid()) f5.GetArrayId().Deallocate(); \
      if (f6.GetArrayId().IsValid()) f6.GetArrayId().Deallocate(); \
      if (f7.GetArrayId().IsValid()) f7.GetArrayId().Deallocate(); \
      if (f8.GetArrayId().IsValid()) f8.GetArrayId().Deallocate(); \
      if (f9.GetArrayId().IsValid()) f9.GetArrayId().Deallocate(); \
      if (f10.GetArrayId().IsValid()) f10.GetArrayId().Deallocate(); \
      if (f11.GetArrayId().IsValid()) f11.GetArrayId().Deallocate(); \
      if (f12.GetArrayId().IsValid()) f12.GetArrayId().Deallocate(); \
      if (f13.GetArrayId().IsValid()) f13.GetArrayId().Deallocate(); \
      if (f14.GetArrayId().IsValid()) f14.GetArrayId().Deallocate(); \
      if (f15.GetArrayId().IsValid()) f15.GetArrayId().Deallocate(); \
      if (f16.GetArrayId().IsValid()) f16.GetArrayId().Deallocate(); \
      if (f17.GetArrayId().IsValid()) f17.GetArrayId().Deallocate(); \
      if (f18.GetArrayId().IsValid()) f18.GetArrayId().Deallocate(); \
      if (f19.GetArrayId().IsValid()) f19.GetArrayId().Deallocate(); \
      if (f20.GetArrayId().IsValid()) f20.GetArrayId().Deallocate(); \
      if (f21.GetArrayId().IsValid()) f21.GetArrayId().Deallocate(); \
      if (f22.GetArrayId().IsValid()) f22.GetArrayId().Deallocate(); \
      if (f23.GetArrayId().IsValid()) f23.GetArrayId().Deallocate(); \
      if (f24.GetArrayId().IsValid()) f24.GetArrayId().Deallocate(); \
      if (f25.GetArrayId().IsValid()) f25.GetArrayId().Deallocate(); \
      if (f26.GetArrayId().IsValid()) f26.GetArrayId().Deallocate(); \
      if (f27.GetArrayId().IsValid()) f27.GetArrayId().Deallocate(); \
      if (f28.GetArrayId().IsValid()) f28.GetArrayId().Deallocate(); \
      if (f29.GetArrayId().IsValid()) f29.GetArrayId().Deallocate(); \
      if (f30.GetArrayId().IsValid()) f30.GetArrayId().Deallocate(); \
      if (f31.GetArrayId().IsValid()) f31.GetArrayId().Deallocate(); \
      if (f32.GetArrayId().IsValid()) f32.GetArrayId().Deallocate(); \
      if (f33.GetArrayId().IsValid()) f33.GetArrayId().Deallocate(); \
      if (f34.GetArrayId().IsValid()) f34.GetArrayId().Deallocate(); \
      if (f35.GetArrayId().IsValid()) f35.GetArrayId().Deallocate(); \
      if (f36.GetArrayId().IsValid()) f36.GetArrayId().Deallocate(); \
      if (f37.GetArrayId().IsValid()) f37.GetArrayId().Deallocate(); \
      if (f38.GetArrayId().IsValid()) f38.GetArrayId().Deallocate(); \
      if (f39.GetArrayId().IsValid()) f39.GetArrayId().Deallocate(); \
      if (f40.GetArrayId().IsValid()) f40.GetArrayId().Deallocate(); 

#define PUSH_AND_HANDLE_RESULTS(arg) \
      if( tr_func_table[rpn_ptr->GetFunctionIndex()].Multivalued ) { \
	  arg.SetMultiSiteFlag( TRUE ); \
      }	\
      (stack.*stack_func)(arg);
      
      
