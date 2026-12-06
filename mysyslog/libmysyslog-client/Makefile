.DEFAULT_GOAL := all
PACKAGE = libmysyslog-client
DESCRIPTION = Command line client for mysyslog
DEPENDS = libc6 (>= 2.28), libmysyslog (= $(VERSION))
include ../package.mk

all: build/mysyslog-client

build/mysyslog-client: client.c ../libmysyslog/mysyslog.h $(CORE) | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $< $(CORE)

install: all
	install -D -m 755 build/mysyslog-client "$(DESTDIR)/usr/bin/mysyslog-client"
