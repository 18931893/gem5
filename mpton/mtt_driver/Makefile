obj-m += mtt_driver.o

# Update KDIR to the likely kernel source location
# Trying to find where the kernel source is.
# Based on ls output: /home/zzz/Desktop/linux
KDIR ?= /home/zzz/Desktop/linux

all:
	make -C $(KDIR) M=$(PWD) ARCH=riscv CROSS_COMPILE=riscv64-linux-gnu- KBUILD_MODPOST_WARN=1 modules

clean:
	make -C $(KDIR) M=$(PWD) clean
