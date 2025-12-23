ARCH := $(shell uname -m)
ifeq ($(ARCH),aarch64)
    BPF_ARCH := arm64
    ARCH_FLAGS := -D__TARGET_ARCH_arm64
else ifeq ($(ARCH),x86_64)
    BPF_ARCH := x86
    ARCH_FLAGS := -D__TARGET_ARCH_x86
else
    BPF_ARCH := $(ARCH)
    ARCH_FLAGS :=
endif

# Compilador e flags
CLANG := clang

# Flags de compilação BPF
BPF_CFLAGS := -O2 -target bpf -g
BPF_CFLAGS += $(ARCH_FLAGS)
BPF_CFLAGS += -I/usr/include/$(ARCH)-linux-gnu

# Arquivos fonte e objeto
XDP_SRC := xdp_ping.c
XDP_OBJ := xdp_ping.o

IFACE ?= eth0

.PHONY: all clean load unload info

all: $(XDP_OBJ)

# Compilar programa XDP
$(XDP_OBJ): $(XDP_SRC)
	@echo "Compilando para arquitetura: $(ARCH)"
	$(CLANG) $(BPF_CFLAGS) -c $< -o $@
	@echo ""
	@echo "Programa XDP compilado: $@"
	@echo ""
	@echo "Para carregar: make load IFACE=<interface>"
	@echo "Para descarregar: make unload IFACE=<interface>"

load: $(XDP_OBJ)
	@echo "Carregando XDP na interface $(IFACE) (modo genérico)..."
	ip link set dev $(IFACE) xdpgeneric obj $(XDP_OBJ) sec xdp
	@echo "Programa XDP carregado!"
	@ip link show $(IFACE) | grep -i xdp || true

unload:
	@echo "Descarregando XDP da interface $(IFACE)..."
	ip link set dev $(IFACE) xdpgeneric off 2>/dev/null || \
	ip link set dev $(IFACE) xdp off 2>/dev/null || \
	echo "Interface já sem XDP"

interfaces:
	@echo "=== Interfaces de Rede ==="
	@ip link show

clean:
	rm -f $(XDP_OBJ)
	@echo "Arquivos limpos."

help:
	@echo "Comandos disponíveis:"
	@echo "  make            - Compila programa XDP"
	@echo "  make load       - Carrega XDP na interface (IFACE=eth0)"
	@echo "  make unload     - Descarrega XDP da interface"
	@echo "  make interfaces - Lista interfaces de rede"
	@echo "  make info       - Mostra informações de arquitetura"
	@echo "  make clean      - Remove arquivos compilados"
