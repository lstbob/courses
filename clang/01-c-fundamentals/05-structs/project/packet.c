#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <arpa/inet.h>

// TODO: Define a packed Ethernet header struct
//       - 6 byte destination MAC
//       - 6 byte source MAC
//       - 2 byte EtherType (big-endian)
//       Must be exactly 14 bytes

// TODO: Define a packed IPv4 header struct (20 bytes minimum)
//       - version/ihl (1 byte)
//       - dscp/ecn (1 byte)
//       - total length (2 bytes)
//       - identification (2 bytes)
//       - flags/fragment offset (2 bytes)
//       - TTL (1 byte)
//       - protocol (1 byte)
//       - header checksum (2 bytes)
//       - source IP (4 bytes)
//       - destination IP (4 bytes)

// TODO: Write a function that prints a MAC address from a 6-byte array
void print_mac(const uint8_t *mac)
{
    // TODO
}

// TODO: Write a function that prints an IPv4 address from a 4-byte array
void print_ip(const uint8_t *ip)
{
    // TODO
}

int main(void)
{
    // Simulated raw Ethernet + IPv4 packet (14 + 20 bytes)
    uint8_t raw_packet[] = {
        // Ethernet header
        0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF,  // dest MAC
        0x11, 0x22, 0x33, 0x44, 0x55, 0x66,  // src MAC
        0x08, 0x00,                            // EtherType: IPv4

        // IPv4 header
        0x45,                                  // version=4, IHL=5
        0x00,                                  // DSCP=0, ECN=0
        0x00, 0x3C,                            // total length = 60
        0xAB, 0xCD,                            // identification
        0x40, 0x00,                            // flags=010, offset=0
        0x40,                                  // TTL=64
        0x06,                                  // protocol=TCP (6)
        0x00, 0x00,                            // checksum (0 for demo)
        0xC0, 0xA8, 0x01, 0x01,               // src IP: 192.168.1.1
        0xC0, 0xA8, 0x01, 0x02                // dst IP: 192.168.1.2
    };

    // TODO: Cast raw_packet to struct EthHeader *
    //       Print dest MAC, src MAC, and EtherType (in hex)

    // TODO: Parse IPv4 header starting at offset 14
    //       Print total length, protocol, source and destination IPs

    return 0;
}
