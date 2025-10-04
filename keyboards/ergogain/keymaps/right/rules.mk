# ポインティングデバイスを custom ドライバで使う
POINTING_DEVICE_ENABLE = yes
POINTING_DEVICE_DRIVER = pmw3610
MOUSEKEY_ENABLE = yes

# # スプリット構成
SPLIT_KEYBOARD = yes
# I2C で左右通信（以前の SOFT_SERIAL エラー回避のため serial は使わない）
SPLIT_TRANSPORT = serial
SERIAL_DRIVER = vendor

CONSOLE_ENABLE = yes

# 組み込みLED関連設定
RGBLIGHT_ENABLE = yes
WS2812_DRIVER = vendor