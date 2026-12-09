
CFLAGS += $(shell pkg-config --cflags libgpiod)
LDLIBS  += $(shell pkg-config --libs libgpiod)

INSTALL_DIR ?= ./.install

TARGET = esme-gpio-toggle
OBJECTS = esme-gpio-toggle.o

.PHONY: all install clean

all: $(TARGET)

$(TARGET): $(OBJECTS)

install: $(TARGET)
	install -D -m 0755 $(TARGET) $(INSTALL_DIR)/usr/bin/$(TARGET)

clean:
	rm -f $(OBJECTS) $(TARGET)
