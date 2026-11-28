# SPDX-License-Identifier: GPL-2.0
ifneq ($(KERNELRELEASE),)
ccflags-y := -I$(src)/inc -g
obj-m := hello1.o hello2.o
else
KDIR ?= $(HOME)/repos/linux-stable

all:
	$(MAKE) -C $(KDIR) M=$(CURDIR) modules

clean:
	$(MAKE) -C $(KDIR) M=$(CURDIR) clean
endif
