CFLAGS += -fPIC -g

ifeq ($(PREFIX),)
    PREFIX := /usr/local
endif

LIBDIR := $(PREFIX)/lib
INCDIR := $(PREFIX)/include

all: lcm1602a.a liblcm1602a.so

lcm1602a.a: lcm1602a.o
	$(AR) rcs lcm1602a.a lcm1602a.o

liblcm1602a.so: lcm1602a.o
	$(LD) -shared -o liblcm1602a.so $^

.PHONY: install
install: liblcm1602a.so lcm1602a.a
	@if ! [ "$(shell id -u)" = 0 ]; then \
	echo "You are not root, run make install as root" ;\
	exit 1 ;\
	fi
	install -d $(DESTDIR)$(LIBDIR)/
	install -d $(DESTDIR)$(INCDIR)/
	install -m 644 liblcm1602a.so lcm1602a.a $(DESTDIR)$(LIBDIR)/
	install -m 644 lcm1602a.h $(DESTDIR)$(INCDIR)/
	ldconfig

.PHONY: clean
clean:
	rm -f lcm1602a.a liblcm1602a.so lcm1602a.o

