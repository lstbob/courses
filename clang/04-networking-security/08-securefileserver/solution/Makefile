CC = gcc
OPT = -O2
WARN = -Wall -Wextra -std=c17 -g
HARDEN_CFLAGS = -fstack-protector-strong -D_FORTIFY_SOURCE=2 -fpie -pie
HARDEN_LDFLAGS = -Wl,-z,relro,-z,now -z noexecstack
SANITIZE = -fsanitize=address -fsanitize=undefined

CFLAGS = $(WARN) $(OPT) $(HARDEN_CFLAGS) $(SANITIZE)
LDFLAGS = $(HARDEN_LDFLAGS)

TARGET = secure_server

all: $(TARGET)

$(TARGET): $(TARGET).c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^

# Debug build without sanitizers (faster, still hardened)
debug: CFLAGS = $(WARN) -O0 -g $(HARDEN_CFLAGS)
debug: LDFLAGS = $(HARDEN_LDFLAGS)
debug: $(TARGET)

check:
	@echo "=== Checking hardening ==="
	@echo "--- ELF Type (should be DYN) ---"
	readelf -h $(TARGET) | grep Type
	@echo "--- GNU_STACK (should be RW, not RWE) ---"
	readelf -l $(TARGET) | grep -A1 GNU_STACK
	@echo "--- RELRO / BIND_NOW ---"
	readelf -d $(TARGET) | grep -E "BIND_NOW|FLAGS"
	@echo "--- checksec ---"
	-checksec --file=$(TARGET) 2>/dev/null || echo "Install: pip install pwntools"
	@echo "--- FORTIFY symbols ---"
	-objdump -t $(TARGET) | grep __.*_chk 2>/dev/null || echo "No FORTIFY symbols found"

clean:
	rm -f $(TARGET) $(TARGET)_dbg
