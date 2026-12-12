// preprocessor header file inclusion
#include "pre_hdr.h"
int hdr_incl(char *s,FILE **FPD)
{
        FILE *fph;   //points to header file stream
        char *p,f[10],l[400],path[30];
        int sz,i=0;

               if(strchr(s,'#'))
               {
                     if(strstr(s,"include"))
                     {
                         if((p=strchr(s,'<'))||(p=strchr(s,'"')))
                           {
                                     char end=(*p=='<')?'>':'"';
                                      i=0,p++;
                                       while(*p!=end)
                                               f[i++]=*p++;// extracting header file name in b/w  < > or " "
                                               f[i]='\0';
                                       if(end=='>')
                                       {
                                       sprintf(path,"/usr/include/%s",f);// storing hdr file path 
                                       fph=fopen(path,"r");// opens header file from predefined path
                                       }
                                       else
                                               fph=fopen(f,"r");// opens hdr file from current directory
                                       if(fph==0)
                                       {
                                               printf(RED);
                                               printf("Error : Unable to include %s header file\n",f);
                                               printf(RESET);// generates error if hdr file not found
                                               return 0;
                                       }
                                      fseek(fph,0,SEEK_END);
                                       sz=ftell(fph);
                                       rewind(fph);
                                      while(fgets(l,sz,fph)!=0)
                                                     fputs(l,*FPD);// copying hdr file into .i file
                                       fclose(fph);

                                       return 1;
                               }
                       }
                 }
                 else
                         return 0;
}
