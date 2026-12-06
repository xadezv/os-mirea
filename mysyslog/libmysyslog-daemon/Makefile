.DEFAULT_GOAL := all
PACKAGE = libmysyslog-daemon
DESCRIPTION = Systemd logging demonstration service for mysyslog
DEPENDS = libc6 (>= 2.28), libmysyslog (= $(VERSION)), libmysyslog-text (= $(VERSION)), systemd, init-system-helpers
include ../package.mk

all: build/mysyslog-daemon

build/mysyslog-daemon: daemon.c ../libmysyslog/mysyslog.h $(CORE) | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $< $(CORE)

install: all
	install -D -m 755 build/mysyslog-daemon "$(DESTDIR)/usr/bin/mysyslog-daemon"
	install -D -m 644 mysyslog-daemon.service "$(DESTDIR)/lib/systemd/system/mysyslog-daemon.service"
	install -D -m 644 mysyslog.cfg "$(DESTDIR)/etc/mysyslog/mysyslog.cfg"
	install -m 755 postinst prerm postrm "$(DESTDIR)/DEBIAN/"
	printf '%s\n' /etc/mysyslog/mysyslog.cfg > "$(DESTDIR)/DEBIAN/conffiles"
