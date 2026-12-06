.DEFAULT_GOAL := all
PACKAGE = libmysyslog
DESCRIPTION = Dynamic logging API for the mysyslog project
DEPENDS = libc6 (>= 2.28)
include ../package.mk

all: build/libmysyslog.so.1

build/libmysyslog.so.1: mysyslog.c mysyslog.h driver.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -fPIC -shared \
		-Wl,-soname,libmysyslog.so.1 -o $@ $< -ldl

install: all
	install -D -m 755 build/libmysyslog.so.1 "$(DESTDIR)/usr/lib/libmysyslog.so.1"
	ln -sfn libmysyslog.so.1 "$(DESTDIR)/usr/lib/libmysyslog.so"
	install -D -m 644 mysyslog.h "$(DESTDIR)/usr/include/mysyslog.h"
	install -D -m 644 driver.h "$(DESTDIR)/usr/include/mysyslog/driver.h"
