

# variables

# where we put all our binaries and other similar files
BUILDDIR:= target

# the files to compile
# ADD NEWLY CREATED FILES HERE:
override SRC :=	src/Transform.cpp \
		src/GraphicComponent.cpp \
		src/RectangleEntity.cpp \
		src/Player.cpp \
		src/Platform.cpp \
		src/PlatformGenerator.cpp \
		src/Platform.cpp \
		src/GameManager.cpp \
		src/main.cpp 

# the corresponding binary files
# they are obtained by replacing (syntactically) all instances of .cpp by .o
override OBJ :=	$(SRC:%.cpp=$(BUILDDIR)/%.o)
# name of the project
NAME := vatt



# compiler
CXX:= g++ # it is g++ by default, but good to know the option
# pre-compilation flags
override CPPFLAGS += -I include
# compile flags
override CXXFLAGS += -Wall -std=c++17

# linker (g++ is fine, just in case we want it to be custom)
LD := $(CXX)
# libraries used in the project
override LDLIBS += -lsfml-system -lsfml-graphics -lsfml-window
# flags for the linkage
override LDFLAGS += -pthread

# lmsfhqsdmjf
override RM := rm -rf

# the default rule for the makefile (must be the first one)
all:  $(NAME)

debug: 
	${MAKE} CXXFLAGS="-g -D_DEBUG" LDFLAGS=-g 

# main rule for the project
# the $^ sign means that all dependencies are compiled
# the -o option refers to the linkage step
# $@ means the resulting binary will be named NAME
$(NAME): $(OBJ)
	$(LD) $(LDFLAGS) $^ -o $@ $(LDLIBS) 

# cleans up everything nicely
clean:
	$(RM) $(BUILDDIR) $(NAME)


# rules in order to correctly take into account the .hpp files
$(BUILDDIR)/%.o: override CPPFLAGS += -MT $@ -MMD -MP -MF $(@:.o=.d)
$(BUILDDIR)/%.o: %.cpp
	@mkdir -p $(@D)
	$(COMPILE.cc) $< -o $@


# the targets that do not generate binaries
.PHONY := all clean

-include $(OBJ:.o=.d)

