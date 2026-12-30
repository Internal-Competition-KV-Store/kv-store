# *** NOTES ***
# The 'dir' is a Make command that gets the parent path of a valid path.

# Compiler to use.
CXX = clang++

# Compiler flags
CXXFLAGS = -std=c++20

# Build dir name
OBJDIR = build

# Binary Executable Name
TARGET = kvstore

# Source Files
SOURCES = ./main.cc ./map.cc ./utils/utils.cc

# Object Files
# 1.) ':' ---> Make a replacement. 
# 2.) '.cc' ---> Look for files that end with '.cc'. 
# 3.) '=' ---> Replace with.
# 3.) '.o' ---> The value to replace with.
OBJECTS := $(SOURCES:.cc=.o)

# This invokes the first chain of `Make`. It answers the question, what do we need to 
# make our binary. Answer: we need the object files!
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)

# Define the objects we need to create. When 'make' needs to create it, it will look for definitions
# in this file that satisfies the syntax requirment. AKA "$(OBJDIR)/%.o: %.cc" satisfies building 'build/main.o'.
.PHONY: objects
objects: $(OBJECTS)

# When using '%' (see below) --->
# LEFT CUTS     : RIGHT GLUES
# When using '%@' or '$<' (see below) --->
# OUTPUT ($@)   : INPUT ($<)
$(OBJDIR)/%.o: %.cc
	mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f a.out
	rm -f *.o
	rm -f *.pch
	rm -f ./http/*.pch
	rm -f ./utils/*.pch
	rm  -rf ./build