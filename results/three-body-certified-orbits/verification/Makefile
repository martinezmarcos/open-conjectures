# Compila los programas de certificacion contra CAPD instalado en capd/install
CAPD_DIR := $(CURDIR)/capd/install
CAPD_CONFIG := $(CAPD_DIR)/bin/capd-config
CAPD_COMMIT := $(shell git -C capd/src rev-parse --short HEAD 2>/dev/null)
CXXFLAGS := -O2 -std=c++17 -DCAPD_VER_STR='"6.1.0 (git $(CAPD_COMMIT))"'

all: bin/certify bin/certify_mp bin/certify_ms

bin/certify: src/certify.cpp
	mkdir -p bin
	g++ $(CXXFLAGS) src/certify.cpp `$(CAPD_CONFIG) --cflags --libs` -lmpfr -lgmp -o $@

bin/certify_mp: src/certify.cpp
	mkdir -p bin
	g++ $(CXXFLAGS) -DCERT_MP src/certify.cpp `$(CAPD_CONFIG) --cflags --libs` -lmpfr -lgmp -o $@

bin/certify_ms: src/certify_ms.cpp
	mkdir -p bin
	g++ $(CXXFLAGS) -DCERT_MP src/certify_ms.cpp `$(CAPD_CONFIG) --cflags --libs` -lmpfr -lgmp -o $@

clean:
	rm -rf bin
