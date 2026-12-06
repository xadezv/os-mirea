.DEFAULT_GOAL := all
PACKAGE = libmysyslog-json
DESCRIPTION = JSON Lines driver for mysyslog
JSON_RUNTIME ?= libjson-c3
DEPENDS = libc6 (>= 2.28), $(JSON_RUNTIME), libmysyslog (= $(VERSION))
include ../package.mk

all: build/libmysyslog-json.so

build/libmysyslog-json.so: json.c ../libmysyslog/driver.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -fPIC -shared -o $@ $< -ljson-c

install: all
	install -D -m 755 build/libmysyslog-json.so "$(DESTDIR)/usr/lib/libmysyslog-json.so"
