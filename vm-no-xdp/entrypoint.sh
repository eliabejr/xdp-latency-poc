#!/bin/bash
set -e

echo "=========================================="
echo "  Container SEM XDP"
echo "=========================================="
echo ""

echo "Interfaces de rede disponíveis:"
ip link show
echo ""

tail -f /dev/null
