CC ?= cc
CFLAGS ?= -std=c2x -O2 -Wall -Wextra -Wpedantic
CPPFLAGS += -Iinclude
SRC = src/lss.c src/infra.c src/exchange.c
HEADERS = include/vmar_lss/lss.h include/vmar_lss/infra.h
.PHONY: check clean
build:
	mkdir -p build
build/lss_test: $(SRC) $(HEADERS) tests/test_lss.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SRC) tests/test_lss.c -o $@
build/lss_infra_test: $(SRC) $(HEADERS) tests/test_infra.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SRC) tests/test_infra.c -o $@
build/lss_example: $(SRC) $(HEADERS) examples/basic.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SRC) examples/basic.c -o $@
build/lss_exchange: $(SRC) $(HEADERS) examples/exchange.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SRC) examples/exchange.c -o $@
check: build/lss_test build/lss_infra_test build/lss_example build/lss_exchange
	./build/lss_test
	./build/lss_infra_test
	./build/lss_example
	python3 tests/test_exchange.py ./build/lss_exchange
clean:
	rm -rf build
