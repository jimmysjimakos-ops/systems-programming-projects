all: kernel.bin

kernel.bin:	linker.ld boot.o kernel.o gdt.o idt.o idt_asm.o pic.o gdt_asm.o isr.o isr_asm.o vga.o pmm.o string.o paging.o heap.o vmm.o itoa.o scheduler.o swtch.o mutex_lock.o keyboard.o shell.o clock.o pci.o e1000.o network.o arp.o
	i686-linux-gnu-ld -T linker.ld -m elf_i386 boot.o kernel.o gdt.o gdt_asm.o idt.o idt_asm.o pic.o isr.o isr_asm.o vga.o pmm.o string.o paging.o heap.o vmm.o itoa.o scheduler.o swtch.o mutex_lock.o keyboard.o shell.o clock.o pci.o e1000.o network.o arp.o -o kernel.bin

boot.o: src/boot.asm
	nasm -f elf32 src/boot.asm -o boot.o

kernel.o: src/kernel.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/kernel.c -o kernel.o

gdt.o:	src/gdt.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/gdt.c -o gdt.o

gdt_asm.o:	src/gdt_asm.asm
	nasm -f elf32 -g -F dwarf src/gdt_asm.asm -o gdt_asm.o

idt.o:	src/idt.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/idt.c -o idt.o

idt_asm.o:	src/idt_asm.asm
	nasm -f elf32 -g -F dwarf src/idt_asm.asm -o idt_asm.o

pic.o:	src/pic.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/pic.c -o pic.o

vga.o:	src/vga.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/vga.c -o vga.o

isr.o:	src/isr.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/isr.c -o isr.o

isr_asm.o:	src/isr_asm.asm
	nasm -f elf32 -g -F dwarf src/isr_asm.asm -o isr_asm.o

pmm.o:	src/pmm.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/pmm.c -o pmm.o

string.o:	src/string.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/string.c -o string.o

paging.o:	src/paging.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/paging.c -o paging.o

heap.o:	src/heap.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/heap.c -o heap.o

vmm.o:	src/vmm.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/vmm.c -o vmm.o

itoa.o:	src/itoa.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/itoa.c -o itoa.o

scheduler.o:	src/scheduler.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/scheduler.c -o scheduler.o

swtch.o:	src/swtch.asm
	nasm -f elf32 -g -F dwarf src/swtch.asm -o swtch.o

mutex_lock.o:	src/mutex_lock.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/mutex_lock.c -o mutex_lock.o

keyboard.o:	src/keyboard.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/keyboard.c -o keyboard.o

shell.o:	src/shell.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/shell.c -o shell.o

clock.o:	src/clock.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/clock.c -o clock.o

pci.o:	src/pci.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/pci.c -o pci.o

e1000.o:	src/e1000.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/e1000.c -o e1000.o

network.o:	src/network.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/network.c -o network.o

arp.o:	src/arp.c
	i686-linux-gnu-gcc -g -ffreestanding -Wall -Wextra -I include -c src/arp.c -o arp.o

iso: kernel.bin	
	cp kernel.bin iso/boot/kernel.bin
	grub-mkrescue -o pelikanos.iso iso

run: iso
	qemu-system-i386 -cdrom pelikanos.iso -netdev user,id=n0 -device e1000,netdev=n0

rundump: iso
	qemu-system-i386 -cdrom pelikanos.iso -netdev user,id=n0 -device e1000,netdev=n0 -object filter-dump,id=f0,netdev=n0,file=dump.pcap

clean:	
	rm -f boot.o kernel.o gdt.o gdt_asm.o idt.o idt_asm.o pic.o isr.o isr_asm.o vga.o pmm.o string.o paging.o heap.o vmm.o itoa.o scheduler.o swtch.o mutex_lock.o keyboard.o shell.o clock.o pci.o e1000.o network.o arp.o kernel.bin pelikanos.iso iso/boot/kernel.bin dump.pcap

debug: iso
	qemu-system-i386 -cdrom pelikanos.iso -netdev user,id=n0 -device e1000,netdev=n0 -s -S &
	gdb kernel.bin -ex "target remote localhost:1234"