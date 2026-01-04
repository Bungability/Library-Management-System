CXX = g++
CXXFLAGS = -Wall -std=c++17
TARGET = LibrarySim

# Just add the new .cpp files here!
SRCS = main.cpp Library.cpp LibraryItem.cpp Book.cpp Magazine.cpp 

OBJS = $(SRCS:.cpp=.o)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)