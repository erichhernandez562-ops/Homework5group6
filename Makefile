CC=g++

a.out: main.o
	$(CC) -o a.out -std=c++11 main.o

main.o: main.cpp
	$(CC) -c -std=c++11 main.cpp

clean:
	rm -f *.o *.out