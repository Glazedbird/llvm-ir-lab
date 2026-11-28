run:
	cmake --build build
	opt -load-pass-plugin=./build/InstructionStats.so     -passes='function(instruction-stats)'     -disable-output     test.ll