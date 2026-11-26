# FILE: Makefile (WITH CAPITAL M!!)
obj-m := mygpio.o
ccflags-y := -std=gnu99 -Wno-declaration-after-statement

KERNELDIR = /lib/modules/$(shell uname -r)/build 

all default: modules
install: modules_install
dtb:
	dtc -@ -I dts -O dtb -o mygpio-dt.dtbo mygpio-dt.dts

modules modules_install help clean:
	$(MAKE) -C $(KERNELDIR) M=$(shell pwd) $@
