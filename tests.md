PING PARA CONTAINER SEM XDP

PING 172.28.0.20 (172.28.0.20) 56(84) bytes of data.
64 bytes from 172.28.0.20: icmp_seq=1 ttl=64 time=2.34 ms
64 bytes from 172.28.0.20: icmp_seq=2 ttl=64 time=0.205 ms
64 bytes from 172.28.0.20: icmp_seq=3 ttl=64 time=0.196 ms
64 bytes from 172.28.0.20: icmp_seq=4 ttl=64 time=0.407 ms
64 bytes from 172.28.0.20: icmp_seq=5 ttl=64 time=0.374 ms
64 bytes from 172.28.0.20: icmp_seq=6 ttl=64 time=0.442 ms
64 bytes from 172.28.0.20: icmp_seq=7 ttl=64 time=0.191 ms
64 bytes from 172.28.0.20: icmp_seq=8 ttl=64 time=0.579 ms
64 bytes from 172.28.0.20: icmp_seq=9 ttl=64 time=0.111 ms
64 bytes from 172.28.0.20: icmp_seq=10 ttl=64 time=0.340 ms

--- 172.28.0.20 ping statistics ---
10 packets transmitted, 10 received, 0% packet loss, time 9189ms
rtt min/avg/max/mdev = 0.111/0.518/2.340/0.621 ms


-------------


PING PARA CONTAINER XDP

PING 172.28.0.10 (172.28.0.10) 56(84) bytes of data.
64 bytes from 172.28.0.10: icmp_seq=1 ttl=64 time=1.08 ms
64 bytes from 172.28.0.10: icmp_seq=2 ttl=64 time=0.097 ms
64 bytes from 172.28.0.10: icmp_seq=3 ttl=64 time=0.146 ms
64 bytes from 172.28.0.10: icmp_seq=4 ttl=64 time=0.107 ms
64 bytes from 172.28.0.10: icmp_seq=5 ttl=64 time=0.450 ms
64 bytes from 172.28.0.10: icmp_seq=6 ttl=64 time=0.160 ms
64 bytes from 172.28.0.10: icmp_seq=7 ttl=64 time=0.134 ms
64 bytes from 172.28.0.10: icmp_seq=8 ttl=64 time=0.121 ms
64 bytes from 172.28.0.10: icmp_seq=9 ttl=64 time=0.148 ms
64 bytes from 172.28.0.10: icmp_seq=10 ttl=64 time=0.119 ms

--- 172.28.0.10 ping statistics ---
10 packets transmitted, 10 received, 0% packet loss, time 9219ms
rtt min/avg/max/mdev = 0.097/0.256/1.082/0.291 ms

-------------


