# Linux Makefile for QSanguosha
# Author: pansz at github
#
# you can use the following to compile the first time:
#
#	make -f linux.mk
#
# This makefile only works for GNU Linux and don't try it on other platforms.
#

PREFIX:=/usr/local
OLDPWD:=$(PWD)
BUILD:=$(OLDPWD)_build
DEBUG_BUILD:=$(OLDPWD)_debugbuild

QMAKE ?= qmake
QMAKE_ARGS ?=

all: $(BUILD)/QSanguosha

debug: debugQSanguosha

debugQSanguosha: $(DEBUG_BUILD)/QSanguosha
	cp "$(DEBUG_BUILD)/QSanguosha" debugQSanguosha

$(BUILD)/Makefile: $(OLDPWD)/QSanguosha.pro
	mkdir -p "$(BUILD)"
	cd "$(BUILD)" && $(QMAKE) "$(OLDPWD)/QSanguosha.pro" CONFIG+=release $(QMAKE_ARGS)

$(DEBUG_BUILD)/Makefile: $(OLDPWD)/QSanguosha.pro
	mkdir -p "$(DEBUG_BUILD)"
	cd "$(DEBUG_BUILD)" && $(QMAKE) "$(OLDPWD)/QSanguosha.pro" CONFIG+=debug $(QMAKE_ARGS)

$(BUILD)/QSanguosha: $(BUILD)/Makefile
	$(MAKE) -C "$(BUILD)"

$(DEBUG_BUILD)/QSanguosha: $(DEBUG_BUILD)/Makefile
	$(MAKE) -C "$(DEBUG_BUILD)"

install: $(BUILD)/QSanguosha
	mkdir -p $(PREFIX)/games
	mkdir -p $(PREFIX)/share/QSanguosha
	rm -rf $(PREFIX)/share/QSanguosha/*
	install -s $(BUILD)/QSanguosha $(PREFIX)/games/QSanguosha
	cp -r acknowledgement $(PREFIX)/share/QSanguosha/.
	cp -r audio $(PREFIX)/share/QSanguosha/.
	cp -r backdrop $(PREFIX)/share/QSanguosha/.
	cp -r developers $(PREFIX)/share/QSanguosha/.
	cp -r diy $(PREFIX)/share/QSanguosha/.
	cp -r font $(PREFIX)/share/QSanguosha/.
	cp -r image $(PREFIX)/share/QSanguosha/.
	cp -r lang $(PREFIX)/share/QSanguosha/.
	cp -r lua $(PREFIX)/share/QSanguosha/.
	cp -r scenarios $(PREFIX)/share/QSanguosha/.
	cp -r skins $(PREFIX)/share/QSanguosha/.
	cp gpl-3.0.txt $(PREFIX)/share/QSanguosha/COPYING
	cp "$(BUILD)/sanguosha.qm" $(PREFIX)/share/QSanguosha/.
	cp sanguosha.qss $(PREFIX)/share/QSanguosha/.

clean:
	-cd $(BUILD) && $(MAKE) clean

distclean:
	-cd $(BUILD) && $(MAKE) distclean
	rm -f debugQSanguosha

.PHONY: all $(BUILD)/QSanguosha $(DEBUG_BUILD)/QSanguosha debug debugQSanguosha
