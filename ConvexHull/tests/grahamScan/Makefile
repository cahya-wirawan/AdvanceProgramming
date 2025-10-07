# Makefile for QuickHull C++ project

# Directories
SRCDIR = .
OBJDIR = obj
INCDIR = ../include
BINDIR = bin

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I$(INCDIR)
DEBUG_FLAGS = -g -DDEBUG

# Target executable
TARGET = grahamscan

# Source files
SOURCES = main.cpp Tests.cpp grahamScan.cpp readcsv.cpp
OBJECTS = $(SOURCES:%.cpp=$(OBJDIR)/%.o)

# Default target
all: $(BINDIR)/$(TARGET)

# Create necessary directories
$(OBJDIR):
	mkdir -p $(OBJDIR)

$(BINDIR):
	mkdir -p $(BINDIR)

# Link object files to create executable
$(BINDIR)/$(TARGET): $(OBJECTS) | $(BINDIR)
	$(CXX) $(OBJECTS) -o $@

# Compile source files to object files
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Debug build
debug: CXXFLAGS += $(DEBUG_FLAGS)
debug: $(BINDIR)/$(TARGET)

# Clean build artifacts
clean:
	rm -rf $(OBJDIR) $(BINDIR)

# Clean and rebuild
rebuild: clean all

# Install (copy to a system directory)
install: $(BINDIR)/$(TARGET)
	cp $(BINDIR)/$(TARGET) /usr/local/bin/

# Uninstall
uninstall:
	rm -f /usr/local/bin/$(TARGET)

# Run the program
run: $(BINDIR)/$(TARGET)
	./$(BINDIR)/$(TARGET)

# Run with visualization mode
run-vis: $(BINDIR)/$(TARGET)
	./$(BINDIR)/$(TARGET) --mode=vis

# Run with test file
test: $(BINDIR)/$(TARGET)
	./$(BINDIR)/$(TARGET) ../../points.csv

# Show help
help:
	@echo "Available targets:"
	@echo "  all      - Build the project (default)"
	@echo "  debug    - Build with debug flags"
	@echo "  clean    - Remove build artifacts"
	@echo "  rebuild  - Clean and build"
	@echo "  install  - Install to /usr/local/bin"
	@echo "  uninstall- Remove from /usr/local/bin"
	@echo "  run      - Run the program"
	@echo "  run-vis  - Run with visualization mode"
	@echo "  test     - Run with test file (points.csv)"
	@echo "  help     - Show this help message"

# Declare phony targets
.PHONY: all debug clean rebuild install uninstall run run-vis test help