#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <arpa/inet.h>

struct __attribute__((packed)) EthHeader {
    uint8_t  dest[6];
    uint8_t  src[6];
    uint16_t type;
};

struct __attribute__((packed)) IPv4Header {
    uint8_t  version_ihl;
    uint8_t  dscp_ecn;
    uint16_t total_length;
    uint16_t identification;
    uint16_t flags_fragment;
    uint8_t  ttl;
    uint8_t  protocol;
    uint16_t checksum;
    uint8_t  src_ip[4];
    uint8_t  dst_ip[4];
};

void print_mac(const uint8_t *mac)
{
    printf("%02x:%02x:%02x:%02x:%02x:%02x",
           mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}

void print_ip(const uint8_t *ip)
{
    printf("%d.%d.%d.%d", ip[0], ip[1], ip[2], ip[3]);
}

int main(void)
{
    uint8_t raw_packet[] = {
        0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF,
        0x11, 0x22, 0x33, 0x44, 0x55, 0x66,
        0x08, 0x00,
        0x45, 0x00, 0x00, 0x3C, 0xAB, 0xCD,
        0x40, 0x00, 0x40, 0x06, 0x00, 0x00,
        0xC0, 0xA8, 0x01, 0x01, 0xC0, 0xA8, 0x01, 0x02
    };

    struct EthHeader *eth = (struct EthHeader *)raw_packet;

    printf("Ethernet Header:\n");
    printf("  Dest MAC: "); print_mac(eth->dest); printf("\n");
    printf("  Src MAC:  "); print_mac(eth->src); printf("\n");
    printf("  Type:     0x%04x\n", ntohs(eth->type));

    struct IPv4Header *ip = (struct IPv4Header *)(raw_packet + sizeof(struct EthHeader));

    uint8_t ihl = ip->version_ihl & 0x0F;
    uint16_t total_len = ntohs(ip->total_length);

    printf("\nIPv4 Header:\n");
    printf("  IHL:          %u (32-bit words)\n", ihl);
    printf("  Total Length: %u\n", total_len);
    printf("  Protocol:     %u\n", ip->protocol);
    printf("  TTL:          %u\n", ip->ttl);
    printf("  Src IP:       "); print_ip(ip->src_ip); printf("\n");
    printf("  Dst IP:       "); print_ip(ip->dst_ip); printf("\n");

    return 0;
}
