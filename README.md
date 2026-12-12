**C PREPROCESSOR IMPLEMENTATION**

1. Objectives
 
    To Develop a preprocessor tool that processes a C source file by performing comment removal, file
inclusion, and macro replacement.
    To generate an extended source file with  a .i extension.

2. Features

 Comment Removal
 Header File Inclusion
 Object-like Macro Expansion
 Function-like Macro Expansion
 Generation of '.i' Output File

3. Technologies Used
 
  Programming Language: C
  Compiler: GCC
  Operating System: Ubuntu
  Development Environment: Vi Editor

4. Module Description
 
   hdr_incl.c:
               This module is designed for headerfile inclusion. This function takes 2 arguments char pointer(char *s ) to store string(line from source code) and second one is FILE double pointer (FILE **FPD), it catches address of destination(.i ) file.
Header file gets open through stream/file pointer FILE *fph. and further logic copies line by line from header file to .i file.
cmnt_rmvl.c:
 
               This function is implemented to for comment removal . This Function has single argument i.e, char pointer(char *s) that hold address of string fetched from source file and this function searches and replaces single line comments(//) & multiline comments(/*  */) with spaces.
 
  macro_wo_arg.c:
                This is macro replacement function without arguments (object -like macros) , this function extracts macro name and body from macro definition statements(#define x 100) in source file  and stores them in char arrays named mn[] and mb[] in a structure name as mac .

  macro_w_arg.c:
                  This is the function which extracts macro name , formal parameters and macro body of function type macros and this function also stores them in char arrays mn[](MUL(A,B)),mb[] (A*B) and 2d array fp[][] (MUL(A,B))in a struct called mac_ar.
 
  pre_main.c:
                 The preprocessor main function, handles all events like opening source file , creating .i file and , calls  functions when required . It takes file name through command line arguements and uses some flags like hdr( to continuously monitor int main , cuz after main we don't include header file , then no need to call hdr_incl )and h,w,mw ( these flags helps to avoid copying hdr inclusion statement(#include <stdio.h> into .i file , similar functionality for remaining flags also) ,f (this flags helps to avoid replacing macros in "" ,and to replace only outside that  double quotes " ". Remaining logic replaces macros. In this  Single linked list has been used for while macro substitution logic.
  pre_hdr.h:
 
            This preprocessor header file contains required , header files for code implementation(stdio.h,stdlib.h and string.h ..) , structure declarations for macro replacement handler( mac ,   mac_ar)  and all the above functions declarations .
 
5. Compilation and Execution
 
    Command to compile Program : make
    Command to compile Program : ./pre  file_name
 
6. Test Cases and Results

   Test Case 1:
 
   Input: ./pre tst1.c
   Expected Output: tst1.i
 
  Test Case 2:
 
   Input: ./pre tst2.c
   Expected Output: tst2.i

  Test Case 3:
 
  Input: ./pre tst3.c
  Expected Output: tst3.i
 
 7. Limitation/ Future Enhancement:
 
   Now, This program does not support conditional compilation.

 8. Project credits
 
   Developed By: T. Prathyusha
   Project: C preprocessor Implementation
