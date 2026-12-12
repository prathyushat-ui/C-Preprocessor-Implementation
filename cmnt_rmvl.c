//preprocessor comment removal
#include"pre_hdr.h"

void cmnt_rmvl(char *s)
{
        char *p,*q;//      *p,*q;  to handle comment removal tasks 

        static int f=0;//   f; flag to determine multi-line comment terminator


        if(p=strstr(s,"//"))// searching for single line comment(//)
        {
                while(*p!='\n')
                        *p++=' ';// replacing the string with ' '(spaces)
        }
        else if(p=strstr(s,"/*"))// finding /*
        {        f=1;            //SET  flag 
                if(q=strstr(s,"*/"))// if multiline terminator found in same line ,then replace upto that
                        while(p<=(q+1))
                                *p++=' ';
                else                 // else replace spaces upto end of the line
                        while(*p!='\n')
                                *p++=' ';
        }
        else if(f==1)// flag is SET means this line is comment 
        {

                p=s;// pointing to starting of the line  
                if(q=strstr(s,"*/"))//searching */ if found
                {
                        while(p<=(q+1))
                                *p++=' ';// replace upto that terminator
                        f=0;// then CLEAR flag
                }
                else      // still */    not found 
                        while(*p!='\n')
                                *p++=' ';// then replace spaces upto end of then line  

        }



}

