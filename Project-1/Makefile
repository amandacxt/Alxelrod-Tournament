# Thomas Daley
# September 13, 2021

# A generic build template for C/C++ programs

# executable name
EXE = tp1

# C compiler
CC = gcc
# C++ compiler
CXX = g++
# linker
LD = g++

# C flags
CFLAGS = 
# C++ flags
CXXFLAGS = 
# C/C++ flags
CPPFLAGS = -Wall -g
# dependency-generation flags
DEPFLAGS = -MMD -MP
# linker flags
LDFLAGS = -L/usr/X11R6/lib
# library flags
LDLIBS = -L$./lib

# build directories
BIN = bin
OBJ = obj
SRC = src

SOURCES := $(shell find $(SRC) -type f \( -name '*.c' -o -name '*.cc' -o -name '*.cpp' -o -name '*.cxx' \))

OBJECTS := \
	$(patsubst $(SRC)/%.c, $(OBJ)/%.o, $(filter %.c, $(SOURCES))) \
	$(patsubst $(SRC)/%.cc, $(OBJ)/%.o, $(filter %.cc, $(SOURCES))) \
	$(patsubst $(SRC)/%.cpp, $(OBJ)/%.o, $(filter %.cpp, $(SOURCES))) \
	$(patsubst $(SRC)/%.cxx, $(OBJ)/%.o, $(filter %.cxx, $(SOURCES)))
COMPILE.c = $(CC) $(DEPFLAGS) $(CFLAGS) $(CPPFLAGS) -c -o $@
# compile C++ source
COMPILE.cxx = $(CXX) $(DEPFLAGS) $(CXXFLAGS) $(CPPFLAGS) -c -o $@
# link objects
LINK.o = $(LD) $(LDFLAGS) $(LDLIBS) $(OBJECTS) -o $@ $(LIBS)

.DEFAULT_GOAL = all

.PHONY: all
all: $(BIN)/$(EXE)

$(BIN)/$(EXE): $(SRC) $(OBJ) $(BIN) $(OBJECTS)
	$(LINK.o)

$(SRC):
	mkdir -p $(SRC)

$(OBJ):
	mkdir -p $(OBJ)

$(BIN):
	mkdir -p $(BIN)

$(OBJ)/%.o:	$(SRC)/%.c
	@mkdir -p $(@D)
	$(COMPILE.c) $<

$(OBJ)/%.o:	$(SRC)/%.cc
	@mkdir -p $(@D)
	$(COMPILE.cxx) $<

$(OBJ)/%.o:	$(SRC)/%.cpp
	@mkdir -p $(@D)
	$(COMPILE.cxx) $<

$(OBJ)/%.o:	$(SRC)/%.cxx
	@mkdir -p $(@D)
	$(COMPILE.cxx) $<

# force rebuild
.PHONY: remake
remake:	clean $(BIN)/$(EXE)

# execute the program
.PHONY: run
run: $(BIN)/$(EXE)
	./$(BIN)/$(EXE)

# remove previous build and objects
.PHONY: clean
clean:
	$(RM) $(OBJECTS)
	$(RM) $(DEPENDS)
	$(RM) $(BIN)/$(EXE)

# remove everything except source
.PHONY: reset
reset:
	$(RM) -r $(OBJ)
	$(RM) -r $(BIN)

-include $(DEPENDS)
