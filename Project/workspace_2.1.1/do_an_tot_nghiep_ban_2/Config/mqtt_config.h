/*
 * mqtt_config.h
 *
 * Thông số cấu hình kết nối MQTT Broker, Topic và chính sách QoS 1 / Reconnect
 */
#ifndef CONFIG_MQTT_CONFIG_H_
#define CONFIG_MQTT_CONFIG_H_

/* Địa chỉ MQTT Broker (Mosquitto chạy trên Laptop) */
#define MQTT_BROKER_IP                  "192.168.10.1"
#define MQTT_BROKER_PORT                1883U

/* Định danh thiết bị Gateway */
#define MQTT_GATEWAY_ID                 "stm32f407_gw_01"
#define MQTT_CLIENT_ID                  "stm32f407_gw_01"

/* Xác thực Broker (để NULL nếu Mosquitto cho phép anonymous) */
#define MQTT_USERNAME                   NULL
#define MQTT_PASSWORD                   NULL

/* Danh sách Topic chuẩn */
#define MQTT_TOPIC_TELEMETRY            "gateway/stm32f407_gw_01/telemetry"
#define MQTT_TOPIC_DIAGNOSTICS          "gateway/stm32f407_gw_01/diagnostics"
#define MQTT_TOPIC_STATUS               "gateway/stm32f407_gw_01/status"

/* Thông số giao thức MQTT 3.1.1 & QoS 1 */
#define MQTT_KEEP_ALIVE_SEC             30U
#define MQTT_CONNECT_TIMEOUT_MS         3000U
#define MQTT_PUBACK_TIMEOUT_MS          3000U
#define MQTT_PING_INTERVAL_MS           15000U

/* Chu kỳ Publish dữ liệu cảm biến định kỳ */
#define MQTT_TELEMETRY_PERIOD_MS        2000U

/* Kích thước vùng đệm tĩnh (bytes) */
#define MQTT_TX_BUF_SIZE                512U
#define MQTT_RX_BUF_SIZE                256U
#define MQTT_JSON_BUF_SIZE              384U

/* Chính sách Reconnect & báo lỗi xuống Diagnostics (Flash W25Q32) */
#define MQTT_RECONNECT_BASE_DELAY_MS    1000U
#define MQTT_RECONNECT_MAX_DELAY_MS     10000U
#define MQTT_FAIL_REPORT_THRESHOLD      3U

#endif /* CONFIG_MQTT_CONFIG_H_ */
