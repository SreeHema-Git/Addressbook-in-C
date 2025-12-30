addressbook.exe : main.o contact.o file_implementation.o
	gcc -o addressbook.exe main.o contact.o file_implementation.o
main.o : main.c 
	gcc -c main.c 
contact.o : contact.c 
	gcc -c contact.c 
file_implementation.o : file_implementation.c 
	gcc -c file_implementation.c 
clean : 
	rm *.exe *.o
