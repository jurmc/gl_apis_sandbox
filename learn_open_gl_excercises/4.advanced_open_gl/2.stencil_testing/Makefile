SRC_DIR := src
OBJ_DIR := obj
BIN_DIR := bin

TARGET = $(BIN_DIR)/stencil_testing

CXX := g++
CXXFLAGS := -MP -MMD -I hdr -I ../../../deps/usr/local/include
LDFLAGS := -ggdb 
LDLIBS := -L ../../../deps/usr/local/lib/ -lglfw -l:glad.a

SRCS := $(wildcard $(SRC_DIR)/*.cc)
OBJS := $(patsubst $(SRC_DIR)/%.cc, $(OBJ_DIR)/%.o, $(SRCS))
DEPS := $(patsubst $(SRC_DIR)/%.cc, $(OBJ_DIR)/%.d, $(SRCS))

$(debug $SRCS)

all: $(TARGET)

$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CXX) $(LDFLAGS) $(OBJS) -o $@ $(LDLIBS) 

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cc | $(OBJ_DIR)
	$(CXX) -c $(CXXFLAGS) $< -o $@

-include $(DEPS)

$(OBJ_DIR) $(BIN_DIR):
	mkdir -p $@

.PHONY clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR) compile_commands.json
