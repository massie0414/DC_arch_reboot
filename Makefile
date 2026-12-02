#
# KallistiOS arch_reboot sample
#

TARGET = arch_reboot.elf
OBJS = main.o

FLYCAST = /c/flycast/flycast.exe

all: rm-elf $(TARGET)

include $(KOS_BASE)/Makefile.rules

clean: rm-elf
	-rm -f $(OBJS)

rm-elf:
	-rm -f $(TARGET)

$(TARGET): $(OBJS)
	kos-cc -o $(TARGET) $(OBJS)

# flycast で起動する
run: $(TARGET)
	$(FLYCAST) "$(shell cygpath -w $(CURDIR)/$(TARGET))" &

dist: $(TARGET)
	-rm -f $(OBJS)
	$(KOS_STRIP) $(TARGET)
