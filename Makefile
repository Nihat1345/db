TARGET      := main
BUILD_DIR   := ./build
INC_DIR     := ./include

CXX         := g++
CXXFLAGS    := -g3 -Wall -Wextra -pedantic -Wshadow -fsanitize=address -Werror -std=c++23 -O0 -I$(INC_DIR)
LDFLAGS  := -fsanitize=address
SRCS := $(shell find . -maxdepth 2 -type f -name '*.cpp' -print)
OBJS := $(patsubst ./%, $(BUILD_DIR)/%, $(SRCS:.cpp=.o))
DEPS := $(OBJS:.o=.d)
.PHONY: all clean run
all: $(BUILD_DIR)/$(TARGET)
$(BUILD_DIR)/$(TARGET): $(OBJS)
	@mkdir -p $(BUILD_DIR)
	@echo "Linking $@..."
	$(CXX) $(OBJS) -o $@ $(LDFLAGS) 
	@echo "Build successful!"
$(BUILD_DIR)/%.o: ./%.cpp
	@mkdir -p $(dir $@)
	@echo "Compiling $< -> $@"
	$(CXX) $(CXXFLAGS) -c $< -o $@
-include $(DEPS)
run: all
	@echo "Running $(TARGET)..."
	@./$(BUILD_DIR)/$(TARGET)
clean:
	@echo "Cleaning build directory..."
	@rm -rf $(BUILD_DIR)
	@echo "Done"
