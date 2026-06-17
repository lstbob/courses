CC = gcc
OPT = -O2
WARN = -Wall -Wextra -std=c17 -g

# TODO: Enable these hardening flags one at a time
# HARDEN_CFLAGS = -fstack-protector-strong
# HARDEN_CFLAGS += -D_FORTIFY_SOURCE=2
# HARDEN_CFLAGS += -fpie -pie
# HARDEN_LDFLAGS = -Wl,-z,relro,-z,now
# SANITIZE = -fsanitize=address -fsanitize=undefined

CFLAGS = $(WARN) $(OPT) $(HARDEN_CFLAGS) $(SANITIZE)
LDFLAGS = $(HARDEN_LDFLAGS)

TARGET = secure_server

all: $(TARGET)

$(TARGET): $(TARGET).c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^

check:
	-checksec --file=$(TARGET) 2>/dev/null || echo "Install pwntools for checksec"

clean:
	rm -f $(TARGET)
