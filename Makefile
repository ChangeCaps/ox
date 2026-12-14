SOURCES = $(wildcard src/*.cpp)
SOURCES += $(wildcard src/gpu/*.cpp)

OBJECTS = $(SOURCES:src/%.cpp=out/%.o)
DEPENDS = $(SOURCES:src/%.cpp=out/%.d)

CXX = clang++
CXXFLAGS = -Wall -Werror -Wextra -std=c++11 -ggdb -Iinclude
LDFLAGS = $(shell pkg-config --libs vulkan) $(shell pkg-config --libs glfw3)

NPROCS = $(shell nproc)

.PHONY: clean build all run/%
.PRECIOUS: out/examples/%.o

build:
	@ make -j$(NPROCS) --no-print-directory all

all: out/ox.so

clean:
	@ rm -r out/

run/%: out/examples/%.o
	@ echo Running $<
	@ $<

out/ox.so: $(OBJECTS)
	@ $(CXX) $(CXXFLAGS) $(LDFLAGS) $(OBJECTS) -shared -o out/ox.so

out/%.o: src/%.cpp
	@ echo Compiling $< ...
	@ mkdir -p $(@D)
	@ $(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

out/examples/%.o: examples/%.cpp | build
	@ mkdir -p out/examples/
	@ echo Compiling $< ...
	@ $(CXX) $(CXXFLAGS) out/ox.so $< -o $@

-include $(DEPENDS)
