CXX = g++

CXXFLAGS = -Wall -std=c++11

TARGET = circular_buffer_prog

all: $(TARGET)

$(TARGET): main.o
	$(CXX) $(CXXFLAGS) main.o -o $(TARGET)

main.o: main.cpp circular_buffer.h
	$(CXX) $(CXXFLAGS) -c main.cpp

clean:
	rm -f *.o $(TARGET)