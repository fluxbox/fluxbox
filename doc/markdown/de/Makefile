#
# create manpages from the markdown files, using lowdown(1)
#

LOWDOWN = lowdown
LOWDOWN_FLAGS = -s -Tman --parse-no-super --out-no-smarty

SRC1 = fluxbox.md
SRC5 =

MAN = $(SRC1:.md=.1) $(SRC5:.md=.5)

all : $(MAN)
clean:
	rm -fv $(MAN)

%.1 : %.md
	$(LOWDOWN) $(LOWDOWN_FLAGS) -o $@ $<

%.5 : %.md
	$(LOWDOWN) $(LOWDOWN_FLAGS) -o $@ $<
