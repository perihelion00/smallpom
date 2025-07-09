CC      = cc
CFLAGS  = -Wall -Wextra -Wpedantic -Os -s
TARGET  = smallpom
MEDIA   = start.mp3 end.mp3

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) -o $(TARGET) main.c

install: $(TARGET)
	mkdir -p $(HOME)/.local/bin
	cp -f $(TARGET) $(HOME)/.local/bin/
	mkdir -p $(HOME)/.local/share/$(TARGET)
	cp -f $(MEDIA) $(HOME)/.local/share/$(TARGET)/

uninstall:
	rm -f $(HOME)/.local/bin/$(TARGET)
	rm -rf $(HOME)/.local/share/$(TARGET)

clean:
	rm -f $(TARGET)
