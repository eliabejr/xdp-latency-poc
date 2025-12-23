#!/bin/bash
echo "=========================================="
echo "  Container COM XDP "
echo "=========================================="
echo ""

echo "Interfaces de rede disponíveis:"
ip link show
echo ""

if [ -f /xdp/xdp_ping.o ]; then
    echo "-> Programa XDP compilado encontrado: /xdp/xdp_ping.o"
else
    echo "-> Tentando compilar programa XDP..."
    cd /xdp
    if make; then
        echo "-> Programa XDP compilado com sucesso!"
    else
        echo "[!] Aviso: Compilação XDP falhou."
    fi
fi

echo ""
echo "Para testar XDP (se compilado):"
echo "    1. Carregar XDP: make load IFACE=eth0"
echo "    2. Testar ping de outro container"
echo "    3. Descarregar: make unload IFACE=eth0"
echo ""

exec tail -f /dev/null
