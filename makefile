wrightEthanA1: wrightEthanA1.o wrightEthanA1Main.o
	gcc wrightEthanA1.o wrightEthanA1Main.c -lm -o wrightEthanA1
wrightEthanA1.o: wrightEthanA1.c givenA1.h
	gcc -Wall -std=c99 -c wrightEthanA1.c
wrightEthanA1Main.o: wrightEthanA1Main.c givenA1.h
	gcc -Wall -std=c99 -c wrightEthanA1Main.c
clean:
	rm *.o wrightEthanA1
