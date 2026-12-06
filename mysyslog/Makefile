.DEFAULT_GOAL := all
MODULES = libmysyslog libmysyslog-text libmysyslog-json libmysyslog-client libmysyslog-daemon mysyslog-meta
VERSION ?= 1.0-1
export VERSION

.PHONY: all clean deb repo $(MODULES)
all: $(MODULES)

libmysyslog-client libmysyslog-daemon: libmysyslog

$(MODULES):
	$(MAKE) -C $@ all

clean:
	@set -e; for module in $(MODULES); do $(MAKE) -C "$$module" clean; done
	@if [ -d build ]; then rm -r -- build; fi

deb: all
	@set -e; for module in $(MODULES); do $(MAKE) -C "$$module" deb; done

repo: deb
	install -d build/repo/pool
	@set -e; for module in $(MODULES); do \
	  arch=$$(dpkg --print-architecture); \
	  if [ "$$module" = mysyslog-meta ]; then arch=all; fi; \
	  install -m 644 "$$module/build/$${module}_$(VERSION)_$$arch.deb" build/repo/pool/; \
	done
	cd build/repo && apt-ftparchive packages pool > Packages
	gzip -knf build/repo/Packages
	cd build/repo && apt-ftparchive -o APT::FTPArchive::Release::Origin=Fisenko release . > ../Release.tmp
	mv build/Release.tmp build/repo/Release
	@if [ -n "$(SIGN_KEY)" ]; then \
	  gpg --batch --yes --local-user "$(SIGN_KEY)" --clearsign --output build/repo/InRelease build/repo/Release; \
	else \
	  test ! -f build/repo/InRelease || unlink build/repo/InRelease; \
	fi
