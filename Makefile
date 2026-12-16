SOURCES = $(wildcard src/*.cpp)
SOURCES += $(wildcard src/gpu/*.cpp)
SOURCES += $(wildcard src/render/*.cpp)

EXAMPLES = $(wildcard examples/*.cpp)

OBJECTS = $(SOURCES:src/%.cpp=out/%.o)

DEPENDS  = $(SOURCES:src/%.cpp=out/%.d)
DEPENDS += $(EXAMPLES:examples/%.cpp=out/examples/%.d)

SHADER_SOURCES = $(wildcard shader/*.comp)
SHADER_OBJECTS = $(SHADER_SOURCES:shader/%.comp=out/shader/%.spv)
SHADER_DEPENDS = $(SHADER_SOURCES:shader/%.comp=out/shader/%.spv.d)

CXX = clang++
CXXFLAGS = -Wall -Werror -Wextra -std=c++11 -ggdb -Iinclude
LDFLAGS = $(shell pkg-config --libs vulkan) $(shell pkg-config --libs glfw3)

GLSLC = glslc

NPROCS = $(shell nproc)

.PHONY: clean build all run/%
.PRECIOUS: out/examples/%.o

build:
	@ make -j$(NPROCS) --no-print-directory all

all: $(SHADER_OBJECTS) $(OBJECTS) out/ox.o

clean:
	@ rm -r out/

run/%: out/examples/%.o
	@ echo Running $<
	@ $<

out/%.o: src/%.cpp
	@ echo Compiling $< ...
	@ mkdir -p $(@D)
	@ $(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

out/shader/%.spv: shader/%.comp
	@ echo Compiling $< ...
	@ mkdir -p $(@D)
	@ $(GLSLC) -fshader-stage=compute -MD $< -o $@

out/examples/%.o: examples/%.cpp $(OBJECTS) | build
	@ mkdir -p out/examples/
	@ echo Compiling $< ...
	@ $(CXX) $(CXXFLAGS) $(LDFLAGS) $(OBJECTS) -MMD -MP $< -o $@

-include $(DEPENDS) $(SHADER_DEPENDS)
