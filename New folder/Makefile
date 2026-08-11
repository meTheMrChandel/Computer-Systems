CC = gcc

simulator: main.o compiler.o memory.o processor.o
	$(CC) -o simulator main.o compiler.o memory.o processor.o

main.o: main.c compiler.h memory.h processor.h
	$(CC)  -c main.c

compiler.o: compiler.c compiler.h
	$(CC)  -c compiler.c

memory.o: memory.c memory.h
	$(CC)  -c memory.c

processor.o: processor.c processor.h memory.h
	$(CC)  -c processor.c

clean:
	del /Q *.o simulator.exe 2>nul || rm -f *.o simulator