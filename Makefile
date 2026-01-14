CXX = g++
CXXFLAGS = -Wall -O3 -I./include $(shell pkg-config --cflags libavcodec libavformat libswscale libavutil)
LDFLAGS = $(shell pkg-config --libs libavcodec libavformat libswscale libavutil)

TARGET = cpp_video_cli
SRC = $(wildcard src/*.cpp)
OBJ = $(SRC:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f src/*.o $(TARGET)
