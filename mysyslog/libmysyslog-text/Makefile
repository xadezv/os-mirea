.DEFAULT_GOAL := all
PACKAGE = libmysyslog-text
DESCRIPTION = Text driver for mysyslog
DEPENDS = libc6 (>= 2.28), libmysyslog (= $(VERSION))
include ../package.mk

all: build/libmysyslog-text.so

build/libmysyslog-text.so: text.c ../libmysyslog/driver.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -fPIC -shared -o $@ $<

install: all
	install -D -m 755 build/libmysyslog-text.so "$(DESTDIR)/usr/lib/libmysyslog-text.so"
