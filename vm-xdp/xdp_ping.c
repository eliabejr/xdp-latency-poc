/* 
 * xdp_ping.c - Programa XDP para processamento de ICMP (ping)
 * 
 * Compilação: clang -O2 -target bpf -c xdp_ping.c -o xdp_ping.o
 * Carregamento: ip link set dev <interface> xdpgeneric obj xdp_ping.o sec xdp
 */

typedef unsigned char __u8;
typedef unsigned short __u16;
typedef unsigned int __u32;
typedef unsigned long long __u64;

#define SEC(NAME) __attribute__((section(NAME), used))

#ifndef __always_inline
#define __always_inline inline __attribute__((always_inline))
#endif

/* Ações XDP */
#define XDP_ABORTED 0
#define XDP_DROP    1
#define XDP_PASS    2
#define XDP_TX      3
#define XDP_REDIRECT 4

/* Constantes de rede */
#define ETH_ALEN    6
#define ETH_P_IP    0x0800

/* Protocolos */
#define IPPROTO_ICMP 1

/* Tipos ICMP */
#define ICMP_ECHO       8
#define ICMP_ECHOREPLY  0

/* Estrutura do contexto XDP */
struct xdp_md {
    __u32 data;
    __u32 data_end;
    __u32 data_meta;
    __u32 ingress_ifindex;
    __u32 rx_queue_index;
    __u32 egress_ifindex;
};

/* Header Ethernet */
struct ethhdr {
    unsigned char h_dest[ETH_ALEN];
    unsigned char h_source[ETH_ALEN];
    __u16 h_proto;
} __attribute__((packed));

/* Header IP */
struct iphdr {
#if defined(__LITTLE_ENDIAN_BITFIELD) || defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    __u8 ihl:4,
         version:4;
#else
    __u8 version:4,
         ihl:4;
#endif
    __u8  tos;
    __u16 tot_len;
    __u16 id;
    __u16 frag_off;
    __u8  ttl;
    __u8  protocol;
    __u16 check;
    __u32 saddr;
    __u32 daddr;
} __attribute__((packed));

/* Header ICMP */
struct icmphdr {
    __u8  type;
    __u8  code;
    __u16 checksum;
    union {
        struct {
            __u16 id;
            __u16 sequence;
        } echo;
        __u32 gateway;
    } un;
} __attribute__((packed));

/* Helper para converter byte order */
static __always_inline __u16 bpf_htons(__u16 x)
{
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    return __builtin_bswap16(x);
#else
    return x;
#endif
}

/* Função para atualizar checksum ICMP */
static __always_inline __u16 update_icmp_csum(__u16 csum, __u8 old_type, __u8 new_type)
{
    __u32 sum = csum;
    sum = ~sum & 0xffff;
    sum += (~((__u16)old_type << 8) & 0xffff);
    sum += ((__u16)new_type << 8);
    sum = (sum & 0xffff) + (sum >> 16);
    sum = (sum & 0xffff) + (sum >> 16);
    return ~sum;
}

/* Programa XDP principal */
SEC("xdp")
int xdp_ping_func(struct xdp_md *ctx)
{
    void *data_end = (void *)(long)ctx->data_end;
    void *data = (void *)(long)ctx->data;
    
    /* Verificar header Ethernet */
    struct ethhdr *eth = data;
    if ((void *)(eth + 1) > data_end)
        return XDP_PASS;
    
    /* Verificar se é IPv4 */
    if (eth->h_proto != bpf_htons(ETH_P_IP))
        return XDP_PASS;
    
    /* Verificar header IP */
    struct iphdr *ip = (void *)(eth + 1);
    if ((void *)(ip + 1) > data_end)
        return XDP_PASS;
    
    /* Verificar se é ICMP */
    if (ip->protocol != IPPROTO_ICMP)
        return XDP_PASS;
    
    /* Verificar header ICMP */
    struct icmphdr *icmp = (void *)(ip + 1);
    if ((void *)(icmp + 1) > data_end)
        return XDP_PASS;
    
    /* Verificar se é ICMP Echo Request (ping) */
    if (icmp->type != ICMP_ECHO)
        return XDP_PASS;
    
    /* 1. Swap endereços MAC */
    unsigned char tmp_mac[ETH_ALEN];
    __builtin_memcpy(tmp_mac, eth->h_source, ETH_ALEN);
    __builtin_memcpy(eth->h_source, eth->h_dest, ETH_ALEN);
    __builtin_memcpy(eth->h_dest, tmp_mac, ETH_ALEN);
    
    /* 2. Swap endereços IP */
    __u32 tmp_ip = ip->saddr;
    ip->saddr = ip->daddr;
    ip->daddr = tmp_ip;
    
    /* 3. Mudar tipo ICMP para Echo Reply */
    __u8 old_type = icmp->type;
    icmp->type = ICMP_ECHOREPLY;
    
    /* 4. Atualizar checksum ICMP */
    icmp->checksum = update_icmp_csum(icmp->checksum, old_type, ICMP_ECHOREPLY);
    
    /* 5. Enviar pacote de volta */
    return XDP_TX;
}

char _license[] SEC("license") = "GPL";
