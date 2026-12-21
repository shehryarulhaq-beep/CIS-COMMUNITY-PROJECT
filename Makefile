CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

all:
	$(CXX) $(CXXFLAGS) main.cpp -o cis_community

clean:
	rm -f cis_community cis_community.exe
