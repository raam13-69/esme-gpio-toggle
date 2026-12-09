CFLAGS += $(shell pkg-config --cflags libgpiod)
LDLIBS += $(shell pkg-config --libs libgpiod)

TARGET = esme-gpio-toggle
INSTALL_DIR ?= .install

all: $(TARGET)

$(TARGET): esme-gpio-toggle.c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $< $(LDLIBS)

clean:
	rm -f $(TARGET).o $(TARGET)

install: $(TARGET)
	install -D -m 0755 $(TARGET) $(INSTALL_DIR)/usr/bin/$(TARGET)
	install -D -m 0755 esme-gpio26-toggle $(INSTALL_DIR)/etc/init.d/esme-gpio26-toggle

.PHONY: all clean install

