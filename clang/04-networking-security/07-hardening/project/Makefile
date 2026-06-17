CC = gcc
CFLAGS = -Wall -Wextra -std=c17 -g

# TODO: Add hardening flags step by step:
# 1. Stack protector: -fstack-protector-strong
# 2. FORTIFY_SOURCE: -D_FORTIFY_SOURCE=2 (requires -O1 or higher)
# 3. PIE: -fpie -pie
# 4. RELRO: -Wl,-z,relro,-z,now
# 5. ASan: -fsanitize=address
# 6. UBSan: -fsanitize=undefined

# Uncomment and add each flag as you learn about it:
# HARDEN_FLAGS =

# BUG: The next line doesn't have adequate hardening
CFLAGS += -O0

TARGET = vuln_harden

all: $(TARGET)

$(TARGET): $(TARGET).c
	$(CC) $(CFLAGS) -o $@ $^

# TODO: Create a target to check hardening
# check:
# 	checksec --file=$(TARGET)

clean:
	rm -f $(TARGET)
