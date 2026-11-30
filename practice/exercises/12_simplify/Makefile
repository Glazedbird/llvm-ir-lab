run:
	cmake --build build
	opt -load-pass-plugin=./build/SimpleSimplify.so \
		-passes='function(simple-simplify)' \
		-verify-each \
		-S test.ll -o after.ll