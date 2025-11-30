# compiler configuration
CC = gcc
CCFLAGS = -MMD -MP
TARGET_FLAGS = $(CCFLAGS)
TEST_FLAGS = $(CCFLAGS)


# targets and build paths
TARGET = ./bin/minish

BUILD_OBJS = ./build/builtins.o ./build/io.o ./build/parser.o ./build/util.o
MAIN_OBJ = ./build/minish.o
OBJS = $(MAIN_OBJ) $(BUILD_OBJS)

DEPS = $(OBJS:.o=.d)


# phony targets
.PHONY: all clean run rebuild info help


# default build rule
all: $(TARGET)


# link minish executable
$(TARGET): $(OBJS) | bin
	$(CC) $(CCFLAGS) $^ -o $@


# compilation rules
./build/%.o: ./src/%.c | build
	$(CC) $(CCFLAGS) -c $< -o $@


-include $(DEPS)


# directory creation rules
bin:
	@mkdir -p bin


build:
	@mkdir -p build


# utility targets
rebuild: clean all


info:
	@echo "CC        = $(CC)"
	@echo "CCFLAGS   = $(CCFLAGS)"
	@echo "TARGET    = $(TARGET)"


help:
	@echo "Available targets:"
	@echo "  all           - build main program and tests"
	@echo "  run           - run minish"
	@echo "  clean         - remove build artifacts"
	@echo "  rebuild       - clean and rebuild everything"
	@echo "  info          - show compiler and flags"


clean:
	@rm -rf bin build


# run targets
run: $(TARGET)
	$(TARGET)

