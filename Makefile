CC=g++

loan: main.o
	$(CC) -o loan -std=c++11 main.o

main.o: main.cpp
	$(CC) -c -std=c++11 main.cpp

clean: 
	rm *.o *.out