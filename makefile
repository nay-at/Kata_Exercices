CXX = clang++

CXXFLAGS += -std=c++17
CXXFLAGS += -Wall
CXXFLAGS += -Wextra
CXXFLAGS += -Wshadow
CXXFLAGS += -Wfloat-equal
CXXFLAGS += -O0
CXXFLAGS += -pthread

GTEST_LIBS = -lgtest -lgmock -lgmock_main

# Recherche récursive (les fichiers cachés et les dossiers de build sont ignorés).
CPP_FILES := $(shell find . -type f -name '*.cpp' -not -path './.*' -not -path './build/*')
HPP_FILES := $(shell find . -type f -name '*.hpp' -not -path './.*' -not -path './build/*')
OBJ_FILES := $(notdir $(CPP_FILES:.cpp=.o))

# Ajoute la racine et les dossiers contenant des headers aux chemins d'inclusion.
INCLUDE_DIRS := $(sort $(dir $(HPP_FILES)))
CXXFLAGS += -I. $(addprefix -I,$(INCLUDE_DIRS))

.PHONY: test test_filterout_failing clean

test: kata_tests
	./kata_tests

test_filterout_failing: kata_tests
	./kata_tests --gtest_filter=-*life_the_universe_and_everything

kata_tests: $(OBJ_FILES)
	$(CXX) $(CXXFLAGS) $^ $(GTEST_LIBS) -o $@

# Les objets sont à la racine ; le nom de la source peut être dans un sous-dossier.
%.o:
	@src=$$(find . -type f -name '$*.cpp' -not -path './.*' -not -path './build/*' -print -quit); \
	test -n "$$src" || { echo "Source introuvable pour $@"; exit 1; }; \
	$(CXX) $(CXXFLAGS) -MMD -MP -c "$$src" -o "$@"

-include $(OBJ_FILES:.o)

clean:
	rm -f $(OBJ_FILES) $(OBJ_FILES:.o=.d) kata_tests