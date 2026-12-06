VERSION ?= 1.0-1
ARCH ?= $(shell dpkg --print-architecture)
MAINTAINER = Fisenko Dmitry <xadezv@mail.ru>
CPPFLAGS += -I../libmysyslog -D_POSIX_C_SOURCE=200809L
CFLAGS ?= -O2 -g
CFLAGS += -std=gnu11 -Wall -Wextra -Wformat=2
CORE = ../libmysyslog/build/libmysyslog.so.1
STAGE = $(CURDIR)/build/$(PACKAGE)
DEB = $(PACKAGE)_$(VERSION)_$(ARCH).deb

.PHONY: all clean deb install
clean:
	@if [ -d build ]; then rm -r -- build; fi

deb: all
	mkdir -p "$(STAGE)/DEBIAN"
	$(MAKE) install DESTDIR="$(STAGE)"
	install -D -m 644 readme.md "$(STAGE)/usr/share/doc/$(PACKAGE)/README.md"
	printf '%s\n' 'Package: $(PACKAGE)' 'Version: $(VERSION)' \
		'Architecture: $(ARCH)' 'Maintainer: $(MAINTAINER)' \
		'Section: utils' 'Priority: optional' \
		'Depends: $(DEPENDS)' 'Description: $(DESCRIPTION)' \
		> "$(STAGE)/DEBIAN/control"
	dpkg-deb --root-owner-group --build "$(STAGE)" "build/$(DEB)"

build:
	mkdir -p $@

$(CORE): ../libmysyslog/mysyslog.c ../libmysyslog/mysyslog.h ../libmysyslog/driver.h
	$(MAKE) -C ../libmysyslog all
