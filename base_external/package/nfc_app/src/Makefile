CC ?= $(CROSS_COMPILE)gcc
CFLAGS ?= -g -Wall -Werror
#LDFLAGS += -lpthread -lnfc_nci_linux
LDLIBS = -lpthread -lnfc_nci_linux 
TARGET ?= nfcapp

SRCS = nfcapp.c

all: $(TARGET)

$(TARGET): $(SRCS)
	@$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)
	@chmod +x $@

clean:
	@rm -f $(TARGET)

.PHONY: all clean
