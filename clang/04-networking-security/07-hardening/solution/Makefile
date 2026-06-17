CC = gcc
OPT = -O2
WARN = -Wall -Wextra -std=c17 -g
HARDEN = -fstack-protector-strong -D_FORTIFY_SOURCE=2 -fpie -pie
LINK_HARDEN = -Wl,-z,relro,-z,now
SANITIZE = -fsanitize=address -fsanitize=undefined
CFLAGS = $(WARN) $(OPT) $(HARDEN) $(LINK_HARDEN) $(SANITIZE)

TARGET = vuln_harden_fixed

all: $(TARGET)

$(TARGET): $(TARGET).c
	$(CC) $(CFLAGS) -o $@ $^

check:
	@echo "=== Checking hardening for $(TARGET) ==="
	@echo "--- ELF Type (should be DYN for PIE) ---"
	readelf -h $(TARGET) | grep Type
	@echo "--- GNU_STACK (should be RW, not RWE for NX) ---"
	readelf -l $(TARGET) | grep -A1 GNU_STACK
	@echo "--- BIND_NOW (Full RELRO if present) ---"
	readelf -d $(TARGET) | grep -E "BIND_NOW|FLAGS"
	@echo "--- checksec output ---"
	-checksec --file=$(TARGET) 2>/dev/null || echo "checksec not installed (pip install pwntools)"

clean:
	rm -f $(TARGET)
