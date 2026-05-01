OBJ := $(patsubst %.c,%.o,$(wildcard *.c))
stegnography.exe : $(OBJ)
	gcc -o $@ $^
clean:
	//rm *.exe *.c
	rm -f *.o *.exe