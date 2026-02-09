CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pthread -I.
LDFLAGS = -pthread

# Directories
SRC_DIR = .
SCHED_DIR = scheduler
MEM_DIR = memory
DEADLOCK_DIR = deadlock
UTILS_DIR = utils

# Source Files
SRCS = $(SRC_DIR)/main.cpp \
       $(SCHED_DIR)/fcfs.cpp \
       $(SCHED_DIR)/sjf.cpp \
       $(SCHED_DIR)/round_robin.cpp \
       $(MEM_DIR)/fifo.cpp \
       $(MEM_DIR)/lru.cpp \
       $(MEM_DIR)/optimal.cpp \
       $(DEADLOCK_DIR)/banker.cpp \
       $(UTILS_DIR)/metrics.cpp \
       $(UTILS_DIR)/parser.cpp

# Object Files
OBJS = $(SRCS:.cpp=.o)

# Target
TARGET = os_simulator_app

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
