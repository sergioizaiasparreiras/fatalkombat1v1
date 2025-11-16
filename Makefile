########################################################################
####################### Makefile Template ##############################
########################################################################

# Compiler settings - Can be customized.
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
LDFLAGS = 

# Makefile settings - Can be customized.
APPNAME = myapp
EXT = .cpp
SRCDIR = src
OBJDIR = obj
INCDIR = include

############## Do not change anything from here downwards! #############
SRC = $(wildcard $(SRCDIR)/*$(EXT))
OBJ = $(SRC:$(SRCDIR)/%$(EXT)=$(OBJDIR)/%.o)
DEP = $(OBJ:$(OBJDIR)/%.o=%.d)
# UNIX-based OS variables & settings
RM = rm -f
RMDIR = rm -rf
DELOBJ = $(OBJ) $(DEP)
# Windows OS variables & settings
DEL = del
EXE = .exe
WDELOBJ = $(SRC:$(SRCDIR)/%$(EXT)=$(OBJDIR)\\%.o)

########################################################################
####################### Targets beginning here #########################
########################################################################

all: $(APPNAME)

# Builds the app
$(APPNAME): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# Creates the dependency rules
$(OBJDIR)/%.d: $(SRCDIR)/%$(EXT) | $(OBJDIR)
	@$(CXX) $(CXXFLAGS) -I$(INCDIR) -MM -MT $(@:%.d=%.o) $< > $@

# Include dependency files
-include $(DEP)

# Building rule for .o files and its .cpp in combination with all .h
$(OBJDIR)/%.o: $(SRCDIR)/%$(EXT) | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -I$(INCDIR) -o $@ -c $<

# Create obj directory if it doesn't exist
$(OBJDIR):
	@mkdir -p $(OBJDIR)

####################### Additional Useful Targets ######################

# Run the application
.PHONY: run
run: $(APPNAME)
	./$(APPNAME)

# Debug build
.PHONY: debug
debug: CXXFLAGS += -g -DDEBUG
debug: clean all

# Release build with optimization
.PHONY: release
release: CXXFLAGS += -O3 -DNDEBUG
release: clean all

# Show help
.PHONY: help
help:
	@echo "Available targets:"
	@echo "  all      - Build the application (default)"
	@echo "  debug    - Build with debug flags"
	@echo "  release  - Build with release optimization"
	@echo "  run      - Build and run the application"
	@echo "  clean    - Remove all generated files (Unix)"
	@echo "  cleanw   - Remove all generated files (Windows)"
	@echo "  cleandep - Remove dependency files (Unix)"
	@echo "  cleandepw - Remove dependency files (Windows)"
	@echo "  help     - Show this help message"

################### Cleaning rules for Unix-based OS ###################
# Cleans complete project
.PHONY: clean
clean:
	$(RM) $(DELOBJ) $(APPNAME)
	$(RMDIR) $(OBJDIR)

# Cleans only all files with the extension .d
.PHONY: cleandep
cleandep:
	$(RM) $(DEP)

#################### Cleaning rules for Windows OS #####################
# Cleans complete project
.PHONY: cleanw
cleanw:
	$(DEL) $(WDELOBJ) $(DEP) $(APPNAME)$(EXE)

# Cleans only all files with the extension .d
.PHONY: cleandepw
cleandepw:
	$(DEL) $(DEP)

########################################################################
############################### Info ###################################
########################################################################
$(info Makefile for C++ project loaded. Use 'make help' for available commands.)