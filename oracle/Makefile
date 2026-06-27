CXX ?= c++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra

ANTLR4 ?= antlr4
ANTLR4_RUNTIME_INCLUDE ?= /usr/include/antlr4-runtime
ANTLR4_RUNTIME_LIB ?= antlr4-runtime

.PHONY: all check-deps oracle_runner subjects cjson csv ini mjs sexp tiny tri dot obj smoke clean

all: check-deps oracle_runner subjects

check-deps:
	@command -v $(ANTLR4) >/dev/null 2>&1 || { echo "Missing $(ANTLR4). Install antlr4."; exit 1; }
	@test -f "$(ANTLR4_RUNTIME_INCLUDE)/antlr4-runtime.h" || { echo "Missing ANTLR runtime headers at $(ANTLR4_RUNTIME_INCLUDE)."; exit 1; }

oracle_runner: oracle.cpp
	$(CXX) $(CXXFLAGS) oracle.cpp -o oracle_runner

subjects: cjson csv ini mjs sexp tiny tri dot obj

cjson:
	$(MAKE) -C subjects/cjson all

csv:
	$(MAKE) -C subjects/csv csv

ini:
	$(MAKE) -C subjects/ini all

mjs:
	$(MAKE) -C subjects/mjs mjs

sexp:
	$(MAKE) -C subjects/sexp-parser all

tiny:
	$(MAKE) -C subjects/tiny all

tri:
	$(MAKE) -C subjects/tri tri

dot: subjects/dot/dot_parser

obj: subjects/obj/obj_parser

subjects/dot/dot_parser: subjects/dot/DOT.g4 subjects/dot/main.cpp
	cd subjects/dot && $(ANTLR4) -Dlanguage=Cpp -listener DOT.g4
	$(CXX) $(CXXFLAGS) -I$(ANTLR4_RUNTIME_INCLUDE) \
		subjects/dot/main.cpp \
		subjects/dot/DOTBaseListener.cpp \
		subjects/dot/DOTLexer.cpp \
		subjects/dot/DOTListener.cpp \
		subjects/dot/DOTParser.cpp \
		-l$(ANTLR4_RUNTIME_LIB) -o subjects/dot/dot_parser

subjects/obj/obj_parser: subjects/obj/WavefrontOBJ.g4 subjects/obj/main.cpp
	cd subjects/obj && $(ANTLR4) -Dlanguage=Cpp -listener WavefrontOBJ.g4
	$(CXX) $(CXXFLAGS) -I$(ANTLR4_RUNTIME_INCLUDE) \
		subjects/obj/main.cpp \
		subjects/obj/WavefrontOBJBaseListener.cpp \
		subjects/obj/WavefrontOBJLexer.cpp \
		subjects/obj/WavefrontOBJListener.cpp \
		subjects/obj/WavefrontOBJParser.cpp \
		-l$(ANTLR4_RUNTIME_LIB) -o subjects/obj/obj_parser

smoke: all
	python3 -c "from oracle import validate; print(validate('{\"ok\": true}', fmt='json', suffix='.json', mode='status'))"

clean:
	rm -f oracle_runner
	rm -f subjects/dot/dot_parser subjects/obj/obj_parser
	$(MAKE) -C subjects/cjson clean || true
	$(MAKE) -C subjects/csv clean || true
	$(MAKE) -C subjects/ini clean || true
	$(MAKE) -C subjects/mjs clean || true
	$(MAKE) -C subjects/sexp-parser clean || true
	$(MAKE) -C subjects/tiny clean || true
	$(MAKE) -C subjects/tri clean || true
	find . -type d -name __pycache__ -prune -exec rm -rf {} +
