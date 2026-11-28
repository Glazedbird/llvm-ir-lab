LLVM_CONFIG ?= llvm-config

.PHONY: run

run:
	cmake -S . -B build -DLLVM_DIR="$$($(LLVM_CONFIG) --cmakedir)"
	cmake --build build
	"$$($(LLVM_CONFIG) --bindir)/opt" -load-pass-plugin=./build/InstructionStats.so \
		-passes='function(instruction-stats)' -disable-output test.ll
