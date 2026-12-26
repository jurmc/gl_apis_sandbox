SRC_DIR := src
OBJ_DIR := obj
BIN_DIR := bin
SHDR_SRC_DIR := shdr_src
SHDR_GEN_DIR := shdr_gen

TARGET = $(BIN_DIR)/sokol-template-sapp

CC := gcc
CFLAGS := -MP -MMD -I hdr -I ~/sokol/sokol -I /home/jurmc/sokol/mattiasg_libs -I $(SHDR_GEN_DIR)/ -Wall
LDFLAGS := -ggdb -lm -lpthread -lX11 -lXi -lGL -lXcursor

SHDC := ~/sokol/sokol-tools/.fibs/dist/linux-make-release/sokol-shdc
SHDC_FLAGS = -l glsl430

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))
DEPS := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.d, $(SRCS))

SHDR_SRCS := $(wildcard $(SHDR_SRC_DIR)/*.glsl)
SHDR_GEN := $(patsubst $(SHDR_SRC_DIR)/%.glsl, $(SHDR_GEN_DIR)/%.glsl.h, $(SHDR_SRCS))

all: $(TARGET)

$(TARGET): $(SHDR_GEN) $(OBJS) | $(BIN_DIR)
	$(CC) $(LDFLAGS) $(OBJS) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(SHDR_GEN_DIR)/%.glsl.h: $(SHDR_SRC_DIR)/%.glsl | $(SHDR_GEN_DIR)
	$(SHDC) $(SHDC_FLAGS) -i $< -o $@

-include $(DEPS)

$(OBJ_DIR) $(SHDR_GEN_DIR) $(BIN_DIR):
	mkdir -p $@

.PHONY clean:
	rm -rf $(OBJ_DIR) $(SHDR_GEN_DIR) $(BIN_DIR) compile_commands.json
