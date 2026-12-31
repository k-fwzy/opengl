CXX ?= g++
CC  ?= gcc

TARGET 	  := bin/main
BUILD_DIR := build

CPP_SRC := $(wildcard src/*.cpp)
C_SRC 	:= $(wildcard src/*.c)
CPP_OBJ := $(patsubst src/%.cpp,$(BUILD_DIR)/%.o,$(CPP_SRC))
C_OBJ 	:= $(patsubst src/%.c,$(BUILD_DIR)/%.o,$(C_SRC))
OBJ 	:= $(CPP_OBJ) $(C_OBJ)
DEPS 	:= $(OBJ:.o=.d)

CPPFLAGS += -Iheaders 					\
			-Iheaders/core-utils 		\
			-Iheaders/window 			\
			-Iheaders/shaders 			\
			-Iheaders/UI 				\
			-Iheaders/meshes 			\
			-Iheaders/physics			\
			-Ivendor/libraries/include

CXXFLAGS ?= -std=c++23 -O2 -Wall -Wextra -Wpedantic
CFLAGS 	 ?= -O2 -Wall -Wextra -Wpedantic
LDLIBS 	 += -lglfw -lGL -ldl

.PHONY: all 
		run 
		clean

all: $(TARGET)

$(TARGET): $(OBJ)
	@mkdir -p $(@D)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BUILD_DIR)/%.o: src/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR)/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

-include $(DEPS)
