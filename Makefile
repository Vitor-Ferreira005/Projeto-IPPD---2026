
CC = g++

LDFLAGS = -fopenmp

TARGET = knight_tour_parallel.x 

SOURCE = knight_tour_parallel.cpp

ALL: $(TARGET)

knight_tour_parallel.x: $(SOURCE)
	$(CC) $< -o $@ $(LDFLAGS)

clean:
	rm -f $(TARGET) *.o
