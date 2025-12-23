# Projeto XDP - Avaliação de Latência com Express Data Path

Programa de Pós-graduação em Ciência da Computção UFPE - Mestrado
Disciplina: Redes de Computadores
Exercício Prático 3 - XDP (Express Data Path)
Professor: Dr. Djamel Sadok
Autor: Eliabe Serafim <esaj@cin.ufpe.br>

---

## Descrição

Este projeto implementa um ambiente Docker para avaliar a diferença de latência entre o processamento de pacotes ICMP (ping) usando XDP (Express Data Path).

---

## Arquitetura

```
┌─────────────────────────────────────────────────────────────┐
│               Docker Network (172.28.0.0/24)                │
├─────────────────┬─────────────────┬─────────────────────────┤
│   vm-xdp        │   vm-no-xdp     │   tester                │
│   172.28.0.10   │   172.28.0.20   │   172.28.0.30           │
│                 │                 │                         │
│  ┌───────────┐  │  ┌───────────┐  │  ┌───────────┐          │
│  │ XDP Prog  │  │  │  Kernel   │  │  │   ping    │          │
│  │ (eBPF)    │  │  │  Network  │  │  │  client   │          │
│  │           │  │  │  Stack    │  │  │           │          │
│  └───────────┘  │  └───────────┘  │  └───────────┘          │
└─────────────────┴─────────────────┴─────────────────────────┘
```

---

## Iniciando

### Pré-requisitos

- Docker Engine 20.10+
- Docker Compose 2.0+

### Passo 1: Construir as Imagens

```bash
cd xdp
docker-compose build
```

### Passo 2: Iniciar os Containers

```bash
docker-compose up -d
```

### Passo 3: Verificar Status

```bash
docker-compose ps
```

---

## Execução dos Testes

### 1. Acessar o container de teste:
```bash
docker-compose exec tester bash
```

### 2. Testar ping para container TRADICIONAL (sem XDP):
```bash
ping -c 10 172.28.0.20
```

### 3. Testar ping para container XDP:

Primeiro, abra outro terminal, carregue o programa XDP:
```bash
docker-compose exec vm-xdp bash
cd /xdp
make
make load IFACE=eth0
```

Depois, execute o ping do container tester:
```bash
ping -c 10 172.28.0.10
```

---

## Comandos Úteis

### Gerenciamento de Containers
```bash
# Parar todos os containers
docker-compose down

# Ver logs
docker-compose logs -f

# Reiniciar containers
docker-compose restart
```

### Gerenciamento XDP
Os comandos abaixo só funcionam dentro do container vm-xdp:
```bash
# Compilar programa XDP
cd /xdp && make

# Carregar XDP na interface
make load IFACE=eth0

# Verificar se XDP está carregado
ip link show eth0 | grep xdp

# Descarregar XDP
make unload IFACE=eth0

# Ver estatísticas
make stats

# Listar programas BPF
make list
```

---

## Links úteis

- [XDP Tutorial - xdp-project](https://github.com/xdp-project/xdp-tutorial)
- [eBPF Documentation](https://ebpf.io/what-is-ebpf/)
- [Cilium BPF Reference Guide](https://docs.cilium.io/en/stable/bpf/)

---

## Problemas Frequentes

### Erro: "Operation not permitted" ao carregar XDP

O container precisa de privilégios especiais. Verifique se está usando `--privileged` ou as capabilities corretas no docker-compose.yml.

### Erro: "libbpf not found"

```bash
# Dentro do container
apt-get update && apt-get install -y libbpf-dev
```

### XDP não responde ao ping

1. Verifique se o programa foi carregado:
   ```bash
   ip link show eth0 | grep xdp
   ```

2. Use modo genérico se o driver não suportar XDP nativo:
   ```bash
   ip link set dev eth0 xdpgeneric obj xdp_ping.o sec xdp
   ```

