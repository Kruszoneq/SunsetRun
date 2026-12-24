PYTHON ?= python3

.PHONY: build test
build:
	$(PYTHON) tools/build.py

test: build
	clang -std=c23 -O2 -fsanitize=address,undefined -fno-sanitize-recover=all -Isrc -Ibuild tests/test.c -o build/test
	./build/test
	$(PYTHON) tests/verify.py
