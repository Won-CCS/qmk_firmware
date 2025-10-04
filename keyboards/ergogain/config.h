#pragma once

// ====== Split 基本設定 ======
#define MASTER_RIGHT            // 常に右手をUSB接続するなら（左なら MASTER_LEFT）
// #define SPLIT_POINTING_ENABLE   // スレーブ側のセンサレポートをマスターへ転送
// #define POINTING_DEVICE_RIGHT   // センサ実装が右手側なら（左なら POINTING_DEVICE_LEFT）

// ====== I2C（左右通信）RP2040 ======
// あなたの記述：GP0 = SCL, GP1 = SDA
// QMK/ChibiOSのI2C設定マクロ
#define SERIAL_USART_FULL_DUPLEX
#define SERIAL_USART_TX_PIN GP0   // 右手TX → 左手RX（クロス配線）
#define SERIAL_USART_RX_PIN GP1   // 右手RX ← 左手TX
#define SERIAL_USART_PIN_SWAP
// 速度が必要なら（任意）
// #define I2C1_SCL_PAL_MODE 3
// #define I2C1_SDA_PAL_MODE 3

// ====== PMW3610 ピン（glueで使用） ======
// PMW3610 pins
#define POINTING_DEVICE_SCLK_PIN         GP2
#define POINTING_DEVICE_SCLK_PIN_RIGHT   GP2
#define POINTING_DEVICE_SDIO_PIN         GP4
#define POINTING_DEVICE_SDIO_PIN_RIGHT   GP4
#define POINTING_DEVICE_CS_PIN           GP5
#define POINTING_DEVICE_CS_PIN_RIGHT     GP5
#define POINTING_DEVICE_MOTION_PIN       GP6
#define POINTING_DEVICE_MOTION_PIN_RIGHT GP6

// ====== 初期 CPI（任意） ======
#define PMW3610_CPI 1200

// 必要に応じて回転や反転（向きがズレる場合）
// #define POINTING_DEVICE_ROTATION_180
// #define POINTING_DEVICE_INVERT_X
// #define POINTING_DEVICE_INVERT_Y

// デバッグ（コンソールでログを出す）
#define POINTING_DEVICE_DEBUG