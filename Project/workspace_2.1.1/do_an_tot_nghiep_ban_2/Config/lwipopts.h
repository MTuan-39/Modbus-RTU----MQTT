/*
 * lwipopts.h
 *
 * Cấu hình LwIP 2.1.x chạy đa luồng trên FreeRTOS cho STM32F407 Gateway
 */
#ifndef LWIPOPTS_H_
#define LWIPOPTS_H_

/* Chạy chế độ OS (FreeRTOS) */
#define NO_SYS                          0

/* Quản lý bộ nhớ nội bộ LwIP */
#define MEM_ALIGNMENT                   4
#define MEM_SIZE                        (10 * 1024)

#define MEMP_NUM_PBUF                   16
#define MEMP_NUM_UDP_PCB                4
#define MEMP_NUM_TCP_PCB                6
#define MEMP_NUM_TCP_PCB_LISTEN         4
#define MEMP_NUM_TCP_SEG                16
#define MEMP_NUM_SYS_TIMEOUT            10
#define MEMP_NUM_NETBUF                 8
#define MEMP_NUM_NETCONN                6

#define PBUF_POOL_SIZE                  8
#define PBUF_POOL_BUFSIZE               1524
#define LWIP_SUPPORT_CUSTOM_PBUF        1

/* Giao thức cốt lõi: ARP + IPv4 + ICMP (Ping) + TCP + UDP */
#define LWIP_ARP                        1
#define LWIP_ETHERNET                   1
#define LWIP_IPV4                       1
#define LWIP_IPV6                       0
#define LWIP_ICMP                       1
#define LWIP_UDP                        1
#define LWIP_TCP                        1
#define LWIP_DHCP                       0   /* IP tĩnh 192.168.10.100 */
#define LWIP_DNS                        0   /* Bật = 1 khi dùng tên miền Broker */
#define LWIP_IGMP                       0
#define LWIP_RAW                        0

/* Thông số TCP */
#define TCP_TTL                         255
#define TCP_QUEUE_OOSEQ                 0
#define TCP_MSS                         1460
#define TCP_SND_BUF                     (4 * TCP_MSS)
#define TCP_SND_QUEUELEN                (2 * TCP_SND_BUF / TCP_MSS)
#define TCP_WND                         (2 * TCP_MSS)
#define LWIP_TCP_KEEPALIVE              1

/* API tầng cao cho network_port & MQTT */
#define LWIP_NETCONN                    1
#define LWIP_SOCKET                     1
#define LWIP_COMPAT_SOCKETS             1
#define LWIP_POSIX_SOCKETS_IO_NAMES     0   /* Tránh trùng read/write/close của newlib */
#define LWIP_SO_RCVTIMEO                1
#define LWIP_SO_SNDTIMEO                1
#define LWIP_TIMEVAL_PRIVATE            0   /* Dùng struct timeval của <sys/time.h> */

/* Callback giám sát Link Up/Down */
#define LWIP_NETIF_LINK_CALLBACK        1
#define LWIP_NETIF_STATUS_CALLBACK      1

/* Phần cứng STM32F407 ETH MAC tự tính Checksum (Hardware Offloading) */
#define CHECKSUM_BY_HARDWARE            1
#if (CHECKSUM_BY_HARDWARE == 1)
  #define CHECKSUM_GEN_IP               0
  #define CHECKSUM_GEN_UDP              0
  #define CHECKSUM_GEN_TCP              0
  #define CHECKSUM_GEN_ICMP             0
  #define CHECKSUM_CHECK_IP             0
  #define CHECKSUM_CHECK_UDP            0
  #define CHECKSUM_CHECK_TCP            0
  #define CHECKSUM_CHECK_ICMP           0
#else
  #define CHECKSUM_GEN_IP               1
  #define CHECKSUM_GEN_UDP              1
  #define CHECKSUM_GEN_TCP              1
  #define CHECKSUM_GEN_ICMP             1
  #define CHECKSUM_CHECK_IP             1
  #define CHECKSUM_CHECK_UDP            1
  #define CHECKSUM_CHECK_TCP            1
  #define CHECKSUM_CHECK_ICMP           1
#endif

/* Cấu hình luồng tcpip_thread trên FreeRTOS (ưu tiên 5 > Modbus 4 > MQTT 3 > System 2) */
#define TCPIP_THREAD_NAME               "tcpip_thread"
#define TCPIP_THREAD_STACKSIZE          1024    /* words = 4096 bytes */
#define TCPIP_THREAD_PRIO               5
#define TCPIP_MBOX_SIZE                 12

#define DEFAULT_THREAD_STACKSIZE        512
#define DEFAULT_THREAD_PRIO             3
#define DEFAULT_RAW_RECVMBOX_SIZE       6
#define DEFAULT_UDP_RECVMBOX_SIZE       6
#define DEFAULT_TCP_RECVMBOX_SIZE       8
#define DEFAULT_ACCEPTMBOX_SIZE         6

#define LWIP_TCPIP_CORE_LOCKING         0
#define LWIP_STATS                      0

#endif /* LWIPOPTS_H_ */
