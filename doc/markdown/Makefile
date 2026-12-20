#
# create manpages from the markdown files, using lowdown(1)
#

LOWDOWN = lowdown
LOWDOWN_FLAGS = -s -Tman --parse-no-super --out-no-smarty

SRC1 = \
	fbrun.md \
	fbsetbg.md \
	fbsetroot.md \
	fluxbox-remote.md \
	fluxbox.md \
	startfluxbox.md

SRC5 = \
	fluxbox-apps.md \
	fluxbox-keys.md \
	fluxbox-menu.md \
	fluxbox-style.md

MAN = \
	$(SRC1:.md=.1) \
	$(SRC5:.md=.5)

MANdotIN = $(addsuffix .in,$(MAN))
DISTFILES = $(addprefix ../,$(MANdotIN))

# markdown has no include; a line "<!-- include file.md -->" is replaced by
# the content of file.md before lowdown sees it
INCLUDE = awk '/^<!-- include [^ ]+ -->$$/ { \
		f = $$3; \
		while ((getline line < f) > 0) { print line } \
		close(f); next \
	} { print }'

all: $(MAN)

dist: $(DISTFILES)

clean:
	rm -fv $(MAN)

%.1 : %.md
	$(INCLUDE) $< | $(LOWDOWN) $(LOWDOWN_FLAGS) -o $@

%.5 : %.md
	$(INCLUDE) $< | $(LOWDOWN) $(LOWDOWN_FLAGS) -o $@

../%.1.in: %.1
	cp $< $@

../%.5.in: %.5
	cp $< $@

# Dependencies:
#
# fluxbox-apps(5) and fluxbox-keys(5) both include client-patterns.md
fluxbox-keys.5 fluxbox-apps.5: client-patterns.md
