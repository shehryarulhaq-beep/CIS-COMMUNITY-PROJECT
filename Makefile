CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Isrc
SRCS     = $(wildcard src/*.cpp)
OBJS     = $(SRCS:.cpp=.o)

cis_community: $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f src/*.o cis_community
