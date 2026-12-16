CXX = g++
CXXFLAGS = -std=c++11 -Wall -MMD -MP
SOURCES = $(wildcard src/*.cpp)
OBJECTS = $(SOURCES:.cpp=.o)

hotel.exe: $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@

-include $(OBJECTS:.o=.d)
