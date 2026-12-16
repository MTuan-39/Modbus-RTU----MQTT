/*
 * network_config.h
 *
 * Thông số cấu hình tầng Network & TCP cho STM32F407 Gateway
 */
#ifndef CONFIG_NETWORK_CONFIG_H_
#define CONFIG_NETWORK_CONFIG_H_

/* Chu kỳ quét trạng thái cáp Ethernet (Link Up/Down) */
#define NET_LINK_POLL_PERIOD_MS         500U

/* Timeout mặc định cho các thao tác TCP */
#define NET_TCP_CONNECT_TIMEOUT_MS      3000U
#define NET_TCP_SEND_TIMEOUT_MS         2000U
#define NET_TCP_RECV_TIMEOUT_MS         1000U

/* Thông số TCP Server trên Laptop dùng test ở Bước 4/4 Ngày 5 (Hercules TCP Server) */
#define NET_TEST_TCP_SERVER_IP          "192.168.10.1"
#define NET_TEST_TCP_SERVER_PORT        5000U

#endif /* CONFIG_NETWORK_CONFIG_H_ */
