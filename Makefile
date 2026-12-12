#make file for preprocessor mini project

C=cc

.PHONY: clean
pre : cmnt_rmvl.o hdr_incl.o macro_w_arg.o macro_wo_arg.o pre_main.o
        $(C)  $^  -o  $@

cmnt_rmvl.o: cmnt_rmvl.c
        $(C) -c $^
hdr_incl.o:  hdr_incl.c
        $(C) -c $^
macro_w_arg.o: macro_w_arg.c
        $(C) -c $^
macro_wo_arg.o: macro_wo_arg.c
        $(C) -c $^
pre_main.o: pre_main.c
        $(C) -c $^

clean : 
        @echo "Cleaning up..."
        @rm -vr *.o
